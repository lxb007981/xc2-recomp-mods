"""Run the radar checks against local XC2 Recomp lifts on Windows."""
import argparse
import os
from pathlib import Path
import re
import subprocess
from uuid import uuid4

TESTS = Path(__file__).resolve().parent
PAGES = {
    "7100e9a000": "areaRoot", "7101070000": "mapPage", "71011b1000": "palette",
    "7100e66000": "globals", "7100e6e000": "callbacks", "7100c31000": "icons",
}


def function(lift, offset):
    path = lift / f"c_{offset >> 18:04x}.cpp"
    text = path.read_text(encoding="utf8")
    start = text.index(f"void f_71{offset:08x}(")
    text = text[start:text.index("\n}", start) + 2]
    for address, page in PAGES.items():
        text = text.replace(f"0x{address}ULL", f"(uint64_t){page}")
    return text


def block(text, begin, end):
    return text[text.index("L_7100" + begin + ":"):text.index("L_7100" + end + ":")]


def harness(lift, baseline):
    pages = ", ".join(f"{name}[4096]" for name in PAGES.values())
    out = ['#include <nxrecomp/cxx.h>', '#include "funcs.h"', '#include <cstdio>',
           '#include <cstdlib>', 'void mock(Ctx*,unsigned);',
           f'alignas(16) unsigned char {pages};']
    for offset in [0x3df160, 0x53bdc0, 0x53bf60]:
        out.append(function(lift, offset))
        out.append(function(baseline, offset).replace("f_7100", "old_7100", 1))
    for offset in [0x66a510, 0x3c8180, 0x68afd0, 0x68b0d0, 0x68bf50, 0x68bf70,
                   0x53b4ac, 0x53b4b8, 0x53a7a0, 0x2c63e0,
                   0x53bf64, 0x789b20, 0x689340]:
        out.append(function(lift, offset))

    # Isolate the HUD, object list and hidden-filter blocks from their outer loops.
    hud = function(lift, 0x3ddd40)
    # Include group 5's destination lookup and native rejection branches.
    start = hud.index("if (cond(c, 1)) goto L_71003deacc;")
    start = hud.rindex("(void)(adds32(", 0, start)
    out.extend(["bool marker(Ctx*c) {", hud[start:hud.index("if (cond(c, 3)) goto L_71003de9d0;")],
                "return true;", block(hud, "3de314", "3de320"),
                "L_71003de9f8: L_71003dee74: L_71003dee7c: return false; }"])
    # Exercise the native marker write and pooled pane read, including the tint field.
    draw = function(lift, 0x4e0900)
    out.extend(["void storeMarker(Ctx*c) {", block(hud, "3de9d0", "3de9f8"), "}",
                "void drawMarker(Ctx*c) { goto L_71004e1070;",
                block(draw, "4e104c", "4e10d0"),
                "L_71004e10d0: return; L_71004e10d8: abort(); }"])
    out.extend(["void gate(Ctx*c) {", "goto L_71002c6d8c;",
                block(function(lift, 0x2c6c60), "2c6d50", "2c6db4"),
                "L_71002c6db4: abort();", "L_71002c6e40: return;", "}"])
    out.extend(["int visible(Ctx*c) {", block(draw, "4e0fd0", "4e0fe0"),
                "L_71004e0de0: return 1;", "L_71004e0dc0: return 0;", "}"])
    code = "\n".join(out)
    calls = set(re.findall(r"f_71([a-f0-9]+)\(c\)", code))
    defined = set(re.findall(r"void f_71([a-f0-9]+)\(", code))
    for addr in sorted(calls - defined):
        out.append(f"void f_71{addr}(Ctx*c){{mock(c,0x{addr});}}")
    out.append('#include "checks.inc"')
    return "\n".join(out) + "\n"


def run(game, baseline, lift=None):
    lift = lift or game / "build/lift/main"
    if lift == baseline:
        raise ValueError("Provide a baseline lift without CollectibleRadar")
    code = harness(lift, baseline)
    tmp = game / "build" / ("radar-test-" + uuid4().hex)
    tmp.mkdir()
    src, exe = tmp / "test.cpp", tmp / "test.exe"
    try:
        src.write_bytes(code.encode("utf8"))
        env = dict(os.environ, ZIG_GLOBAL_CACHE_DIR=str(game / "build/zig-cache"),
                   ZIG_LOCAL_CACHE_DIR=str(game / "build/zig-local"))
        subprocess.run([game / "app/tools/build/zig/zig.exe", "c++", "-std=c++20",
                        "-I", game / "app/third_party/nxrecomp/recomp/include",
                        "-I", lift, "-I", TESTS, src, "-o", exe], check=True, env=env, cwd=tmp)
        subprocess.run([exe], check=True, cwd=tmp)
    finally:
        for path in tmp.iterdir():
            path.unlink()
        tmp.rmdir()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("game", type=Path, help="Installation with CollectibleRadar built")
    parser.add_argument("baseline", type=Path, help="Saved build/lift/main without radar")
    parser.add_argument("--lift", type=Path, help="Use a separate patched main lift for testing")
    args = parser.parse_args()
    run(args.game.resolve(), args.baseline.resolve(), args.lift.resolve() if args.lift else None)
