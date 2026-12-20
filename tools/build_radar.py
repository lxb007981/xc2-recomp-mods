"""Assemble radar.asm with the XC2 Recomp toolchain and check the player patch."""
import argparse
import os
from pathlib import Path
import re
import struct
import subprocess
import sys
from uuid import uuid4

TOOLS = Path(__file__).resolve().parent
PATCH = TOOLS.parent / "CollectibleRadar/exefs/CollectibleRadar.pchtxt"
BUILD_ID = "8BEF68ED1EEBC24BF7278040E63B83F6E417E2E2000000000000000000000000"


def read_source():
    """Each block has a module offset, byte budget and comment. @ targets are absolute."""
    parts = []
    asm = [".text"]
    for block in (TOOLS / "radar.asm").read_text(encoding="utf8").strip().split("\n\n"):
        header, *lines = block.splitlines()
        _, address, length, comment = header.split(" ", 3)
        start, size = int(address, 16), int(length)
        if size != len(lines) * 4 or start % 4:
            raise ValueError(f"Check instruction count and alignment at {address}")
        if parts and start < sum(parts[-1][:2]):
            raise ValueError(f"Unsorted or overlapping block at {address}")
        parts.append((start, size, comment))
        for i, line in enumerate(lines):
            pc = start + 4 * i
            asm.append(re.sub(r"@([0-9a-fA-F]+)", lambda m: f"#{int(m[1], 16) - pc}", line))
    return parts, "\n".join(asm) + "\n"


def text_section(obj):
    """Read .text from the little-endian AArch64 ELF object. No linker is involved."""
    if obj[:6] != b"\x7fELF\x02\x01" or struct.unpack_from("<H", obj, 18)[0] != 183:
        raise ValueError("Expected an ELF64 AArch64 object")
    table = struct.unpack_from("<Q", obj, 40)[0]
    stride, count, strings = struct.unpack_from("<HHH", obj, 58)
    sections = [struct.unpack_from("<IIQQQQIIQQ", obj, table + stride*i)
                for i in range(count)]
    names = sections[strings][4]
    index = next(i for i, s in enumerate(sections) if obj.startswith(b".text\0", names + s[0]))
    if any(s[1] in (4, 9) and s[7] == index for s in sections):
        raise ValueError("Unresolved .text relocations")
    start, size = sections[index][4:6]
    return obj[start:start + size]


def assemble(game, asm):
    tmp = game / "build" / ("radar-" + uuid4().hex)
    tmp.mkdir(parents=True)
    src, obj = tmp / "markers.s", tmp / "markers.o"
    try:
        src.write_bytes(asm.encode("ascii"))
        env = dict(os.environ, ZIG_GLOBAL_CACHE_DIR=str(game / "build/zig-cache"),
                   ZIG_LOCAL_CACHE_DIR=str(game / "build/zig-local"))
        subprocess.run([game / "app/tools/build/zig/zig.exe", "cc", "-target",
                        "aarch64-linux-gnu", "-c", src, "-o", obj], env=env, check=True)
        return text_section(obj.read_bytes())
    finally:
        src.unlink(missing_ok=True)
        obj.unlink(missing_ok=True)
        tmp.rmdir()


def generate(game):
    sys.path.insert(0, str(game / "app/tools/mods"))
    import capstone
    import exefs_patch

    nso = exefs_patch.patch_nso_bytes((game / "exefs/main").read_bytes(), [])
    if nso[64:96].hex().upper() != BUILD_ID:
        raise ValueError("Expected XC2 Switch 2 Edition 3.0.1 main")
    offset, base, size = struct.unpack_from("<III", nso, 16)
    original = nso[offset:offset + size]
    parts, asm = read_source()
    data = assemble(game, asm)
    if len(data) != sum(length for _, length, _ in parts):
        raise ValueError("Unexpected .text size")
    md = capstone.Cs(capstone.CS_ARCH_ARM64, 0)
    # ADRP uses the original module page, not the temporary object's page.
    pages = {0x2C6D8C: "0xe66000", 0x3DEAE8: "0xc31000"}
    out = ["// CollectibleRadar - XC2 3.0.1 / Recomp 0.4.1", "@nsobid-" + BUILD_ID,
           "@flag offset_shift 0x100", "", "@enabled"]
    for start, length, comment in parts:
        code, data = data[:length], data[length:]
        if not base <= start <= base + size - length:
            raise ValueError(f"Outside the text segment at {start:X}")
        old = original[start-base:start-base+length]
        out.extend(["", "// " + comment, "// Original " + old.hex().upper(),
                    f"{start:08X} {code.hex().upper()}"])
        for ins in md.disasm(code, start):
            if ins.mnemonic == "adrp" and not ins.op_str.endswith(pages.pop(ins.address)):
                raise ValueError(f"Unexpected page at {ins.address:X}")
    if pages:
        raise ValueError("Missing ADRP instruction")
    return "\r\n".join(out + ["@stop", ""]).encode("utf8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, help="XC2 Recomp installation root")
    parser.add_argument("--write", action="store_true", help="update the patch in this checkout")
    args = parser.parse_args()
    result = generate(args.game.resolve())
    if args.write:
        PATCH.write_bytes(result)
        print("Updated", PATCH)
    elif result != PATCH.read_bytes():
        raise SystemExit("Assembly differs from the committed CollectibleRadar patch")
    else:
        print("CollectibleRadar matches the assembled patch byte for byte.")
