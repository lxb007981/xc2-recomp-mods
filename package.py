"""Build reproducible player and source archives using the Python standard library."""

from hashlib import sha256
from pathlib import Path
from zipfile import ZipFile, ZipInfo

ROOT = Path(__file__).resolve().parent
DIST = ROOT / "dist"
VERSION = "1.5.0"
BUILD_ID = "8BEF68ED1EEBC24BF7278040E63B83F6E417E2E2000000000000000000000000"
# The original AutoLoot release is unchanged. Review each patch before updating a digest.
MODS = {
    "AutoSalvage": ("1.0.0", "16b10949f68cbb5ac1a25e175d075ce36a3205756d8f85e9ae52a9764ee15a8d"),
    "AutoLoot": ("1.0.0", "69095ad4dbad07fc9ce586adc4427cdc11f40887d1fc9e8f673b9a855da35013"),
    "CollectibleRadar": ("1.3.1", "c927ad7e58b4a553c1f1efe46b57cd56cd79253a92da08a0fecf2bd6a412c149"),
}
PLAYER = {mod: (f"{mod}/exefs/{mod}.pchtxt", f"{mod}/README.txt") for mod in MODS}
PLAYER["CollectibleRadar"] += ("CollectibleRadar/build_icons.py",)
BUNDLE = tuple(name for paths in PLAYER.values() for name in paths)
SOURCE = BUNDLE + (
    ".gitattributes", ".gitignore", "README.md", "README.zh-CN.md",
    "PORTING.md", "RELEASE.md", "package.py", "tools/build_radar.py", "tools/radar.asm",
    "tests/checks.inc", "tests/run_radar.py", "tests/check_icons.py",
)


def read_inputs():
    # Explicit paths keep local dumps, build outputs and unrelated mods out.
    files = {}
    for name in SOURCE:
        path = ROOT / name
        if path.resolve() != path:
            raise ValueError(f"Unexpected link in input path: {name}")
        data = path.read_bytes()
        if not name.endswith(".pchtxt"):
            data = data.replace(b"\r\n", b"\n")
        files[name] = data

    used = set()
    for mod, (_, digest) in MODS.items():
        data = files[PLAYER[mod][0]]
        lines = [s.strip() for s in data.decode("utf8").splitlines()
                 if s.strip() and not s.lstrip().startswith("//")]
        header = [f"@nsobid-{BUILD_ID}", "@flag offset_shift 0x100", "@enabled"]
        if lines[:3] != header or lines[-1] != "@stop" or len(lines) < 5:
            raise ValueError(f"Unexpected patch format or Build ID in {mod}")
        for line in lines[3:-1]:
            address, code = line.split()
            start, size = int(address, 16), len(bytes.fromhex(code))
            span = range(start, start + size)
            if start % 4 or size % 4 or not size or used.intersection(span):
                raise ValueError(f"Misaligned or overlapping patch in {mod} at {address}")
            used.update(span)
        if sha256(data).hexdigest() != digest:
            raise ValueError(f"Review changes to {mod} before packaging")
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
    checksums = ""
    for mod, (version, _) in MODS.items():
        checksums += archive(f"{mod}-v{version}-xc2-3.0.1.zip", files, PLAYER[mod])
    checksums += archive(f"xc2-recomp-mods-v{VERSION}-xc2-3.0.1.zip", files, BUNDLE)
    checksums += archive(f"xc2-recomp-mods-v{VERSION}-source.zip", files, SOURCE,
                         prefix=f"xc2-recomp-mods-{VERSION}/")
    (DIST / "SHA256SUMS.txt").write_bytes(checksums.encode("ascii"))
    print(checksums, end="")


if __name__ == "__main__":
    main()
