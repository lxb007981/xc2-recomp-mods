"""Check the installed LAHD headers, UVs and decoded frames with Recomp's tools."""
import argparse
from pathlib import Path
import sys
from struct import unpack_from

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument("game", type=Path)
parser.add_argument("--preview", type=Path, help="Save the six new frames in a 3x2 grid")
args = parser.parse_args()
game = args.game.resolve()
mod = game / "mods/CollectibleRadar"
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "CollectibleRadar"))
sys.path.insert(0, str(game / "app/tools/pbr"))
from build_icons import originals, extend
from mibl_thumb import deswizzle_tegra_2d
from PIL import Image


def decode(data):
    resource = unpack_from("<I", data, 0x24)[0]
    offset, length = unpack_from("<II", data, resource + 28)
    assert resource + offset == 4096 and length == len(data) - 4096
    size, align, w, h = unpack_from("<4I", data, -40)
    assert length == size + align and data[-4:] == b"LBIM"
    return deswizzle_tegra_2d(data[4096:4096 + size], w, h, 4, 4, 16)


def frame_origin(u, v, w, h, side):
    # UVs include subpixel offsets. Torna's third row begins at 135.837
    # texels, just before the compressed frame boundary at 136.
    x, y = round(u * w / side) * side, round(v * h / side) * side
    assert abs(x - u * w) < .51 and abs(y - v * h) < .51
    return x, y


for name, original in originals(game):
    data = (mod / "romfs/menu/image" / name).read_bytes()
    assert data == extend(original)
    assert unpack_from("<4I", data, 0xfa) == (18, 0, 6, 3)
    assert unpack_from("<4I", data, 0x18) == (798, 906, 922, 934)
    ow, oh = unpack_from("<II", original, -32)
    w, h = unpack_from("<II", data, -32)
    side = ow // 4
    assert (w, h) == (6 * side, oh)
    assert h == 3 * side and 128 < h <= 256
    assert unpack_from("<I", data, -40)[0] == ((w + 15) // 16) * 4096
    raw = decode(data)
    native = decode(original)
    for i in range(12):
        p = 0x126 + 28 * i
        before = unpack_from("<6fHH", original, p)
        after = unpack_from("<6fHH", data, p)
        assert before[:2] == after[:2] and before[6:] == after[6:]
        assert abs(after[2] * w - before[2] * ow) < 1e-4
        assert after[3] == before[3]
        ox, oy = frame_origin(*before[4:6], ow, oh, side)
        x, y = frame_origin(*after[4:6], w, h, side)
        assert (ox, oy) == (i % 4 * side, i // 4 * side)
        assert (x, y) == (i % 6 * side, i // 6 * side)
        # Compare each native frame at the UV actually selected by its index.
        for dy in range(0, side, 4):
            a = (oy + dy) * ow + ox * 4
            b = (y + dy) * w + x * 4
            assert native[a:a + side * 4] == raw[b:b + side * 4], (name, i, dy)
    atlas = Image.frombytes("RGBA", (w, h), raw, "bcn", 7)
    preview = Image.new("RGBA", (side * 3, side * 2))
    for i in range(12, 18):
        u, v = unpack_from("<ff", data, 0x126 + 28 * i + 16)
        x, y = frame_origin(u, v, w, h, side)
        assert (x, y) == ((i - 12) * side, 2 * side)
        frame = atlas.crop((x, y, x + side, y + side))
        preview.paste(frame, (i % 3 * side, (i // 3 - 4) * side))
        top = side // 4
        alpha = frame.getchannel("A")
        assert bool(alpha.crop((0, 0, side, top)).getbbox()) == (i % 3 == 1)
        assert bool(alpha.crop((0, side - top, side, side)).getbbox()) == (i % 3 == 2)
        body = alpha.crop((0, top, side, side - top))
        if i == 12:
            mask = body.tobytes()
        assert mask == body.tobytes()
    if args.preview and side == 64:
        preview.save(args.preview)
    print(name, "native blocks, dimensions, UVs and six chest frames passed")
