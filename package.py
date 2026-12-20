"""Build reproducible AutoLoot archives using only the Python standard library."""

from hashlib import sha256
from pathlib import Path
from zipfile import ZipFile, ZipInfo

ROOT = Path(__file__).resolve().parent
DIST = ROOT / "dist"
VERSION = "1.0.0"
BUILD_ID = "8BEF68ED1EEBC24BF7278040E63B83F6E417E2E2000000000000000000000000"
PATCH = "AutoLoot/exefs/AutoLoot.pchtxt"
PLAYER = (PATCH, "AutoLoot/README.txt")
SOURCE = PLAYER + (
    ".gitattributes", ".gitignore", "README.md", "README.zh-CN.md",
    "PORTING.md", "RELEASE.md", "package.py",
)


def read_inputs():
    # Explicit paths keep local dumps, build outputs and unrelated mods out.
    files = {}
    for name in SOURCE:
        path = ROOT / name
        if path.resolve() != path:
            raise ValueError(f"Unexpected link in input path: {name}")
        data = path.read_bytes()
        if name != PATCH:
            data = data.replace(b"\r\n", b"\n")
        files[name] = data

    lines = [s.strip() for s in files[PATCH].decode("utf-8").splitlines()
             if s.strip() and not s.lstrip().startswith("//")]
    if lines != [f"@nsobid-{BUILD_ID}", "@flag offset_shift 0x100", "@enabled",
                 "002DFA0C 488FA8520801271E", "@stop"]:
        raise ValueError("Unexpected patch for XC2 3.0.1. Review the port before packaging.")
    return files


def archive(filename, files, names, prefix=""):
    path = DIST / filename
    # Fixed timestamps and stored entries avoid host and zlib differences.
    with ZipFile(path, "w") as output:
        for name in sorted(names):
            info = ZipInfo(prefix + name, (1980, 1, 1, 0, 0, 0))
            info.create_system = 3
            info.external_attr = 0o100644 << 16
            output.writestr(info, files[name])
    return f"{sha256(path.read_bytes()).hexdigest()}  {filename}\n"


def main():
    files = read_inputs()
    DIST.mkdir(exist_ok=True)
    checksums = archive(f"AutoLoot-v{VERSION}-xc2-3.0.1.zip", files, PLAYER)
    checksums += archive(f"xc2-autoloot-v{VERSION}-source.zip", files, SOURCE,
                         prefix=f"xc2-autoloot-{VERSION}/")
    (DIST / "SHA256SUMS.txt").write_bytes(checksums.encode("ascii"))
    print(checksums, end="")


if __name__ == "__main__":
    main()
