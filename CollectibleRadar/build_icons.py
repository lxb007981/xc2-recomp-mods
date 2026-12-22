"""Build two local XC2 3.0.1 map icon overrides from the player's own dump."""
from hashlib import sha256
from pathlib import Path
from struct import pack_into, unpack_from
import sys
import zlib

MOD = Path(__file__).resolve().parent
FILES = {
    "mnu018_icon.wilay": "d4a880244a09d80159d76110a8933988e2eae29fb32f77256de8bbfbe5a4cbb5",
    "dlc3_mnu018_icon.wilay": "207c2a054c03082a4ed4c3e44f4cefa4cbea377454cfa0a7b18340708594d5c8",
}

# Original 32-unit sprites. Both arrow slots lie outside the fixed chest body.
INK = (20, 13, 31)
GOLD = (255, 204, 49)
LIGHT = (255, 250, 155)
SHADE = (209, 102, 12)


def pixel(x, y, variant):
    skill, direction = divmod(variant, 3)
    x = abs(x - 16)
    if y < 8 or y >= 24:
        if not direction:
            return None
        h = y if direction == 1 else 32 - y
        if h < 0.25 or h > 8 or x > h * 1.22:
            return None
        if h > 6.75 or x > (h - 2.1) * 1.22:
            return INK
        return (255, 249, 236) if direction == 1 else (85, 247, 255)
    # Bevel the lid and base. Two dark rails separate the brass straps.
    if x > min(13.5, y + 2.25, 35.75 - y):
        return None
    if x > min(12, y, 33.5 - y) or y < 9.5 or y >= 22.5:
        return INK
    if skill:
        radius = x + abs(y - 16) * .88
        if radius < 6.5:
            if radius > 4.6:
                return INK
            if radius < 1.8:
                return (245, 255, 255)
            return (41, 224, 255) if y < 16 else (28, 132, 255)
    elif x < 3.8 and 12.5 <= y < 20:
        if x > 2.5 or y < 13.75 or y > 18.75 or (x < 1 and 15 <= y < 18):
            return INK
        return LIGHT
    if 14.5 <= y < 16.25 or 6 <= x < 7.25:
        return INK
    if y < 11 or y < 17.5 and y >= 16.25 or 7.25 <= x < 9:
        return LIGHT
    if y > 21 or x >= 10.5 or 13.5 <= y < 14.5:
        return SHADE
    return GOLD if y < 15 or x > 7 else (248, 153, 22)


def distance(a, b):
    return sum((x - y) ** 2 for x, y in zip(a, b))


def bc7(block):
    """Encode one 4x4 BC7 mode 5 block with independent RGB and opacity."""
    colors = list(dict.fromkeys(p for p in block if p)) or [INK]
    a, b = max(((a, b) for a in colors for b in colors), key=lambda pair: distance(*pair))
    palette = [tuple(((3 - i) * lo + i * hi) // 3 for lo, hi in zip(a, b))
               for i in range(4)]
    index = {p: min(range(4), key=lambda i: distance(p, palette[i])) for p in colors}
    indices = [index.get(p, 0) for p in block]
    # The first index of each plane omits its high bit.
    if indices[0] >= 2:
        a, b = b, a
        indices = [3 - i for i in indices]
    bits = 0x20
    for i in range(3):
        bits |= ((a[i] >> 1) | ((b[i] >> 1) << 7)) << (8 + i * 14)
    bits |= (255 if block[0] else 255 << 8) << 50
    for i, value in enumerate(indices):
        shift = 0 if i == 0 else 2 * i - 1
        bits |= value << (66 + shift)
        if bool(block[i]) != bool(block[0]):
            bits |= 3 << (97 + shift)
    return bits.to_bytes(16, "little")


def address(x, y):
    """Offset of a BC7 block in the map sheets' single 8-GOB-high tile row."""
    gob = (x // 4) * 8 + y // 8
    return gob * 512 + (x & 2) * 128 + (y & 6) * 32 + (x & 1) * 32 + (y & 1) * 16


def extend(source):
    # Keep the retail height. Adding rows crosses 256 pixels, where the
    # offline decoder and the in-game reader disagree on the tile layout.
    width, height = unpack_from("<II", source, -32)
    side = width // 4
    if side not in (64, 68) or (width, height) != (side * 4, side * 3):
        raise ValueError("Expected a 4x3 map icon sheet")
    new_width = side * 6
    size = (new_width + 15) // 16 * 8 * 512
    data = bytearray(4096 + size + 4096)
    # LAHD has absolute section offsets and a relative texture pointer.
    # The original 12 UV records end at 0x276. The texture starts at 4096.
    extra = 6 * 28
    data[:0x276] = source[:0x276]
    data[0x276 + extra:0x322 + extra] = source[0x276:0x322]
    for off in (0x18, 0x1c, 0x20, 0x24):
        pack_into("<I", data, off, unpack_from("<I", source, off)[0] + extra)
    pack_into("<II", data, 0x31a + extra, 4096 - 0x2fe - extra, size + 4096)
    pack_into("<4I2f", data, 0xfa, 18, 0, 6, 3, 1 / 6, 1 / 3)
    data[-40:] = source[-40:]
    pack_into("<I", data, len(data) - 40, size)
    pack_into("<I", data, len(data) - 32, new_width)
    for i in range(18):
        pos = 0x126 + 28 * i
        row, col = divmod(i, 6)
        # Reuse the original row's vertical sampling and display dimensions,
        # including Torna's fractional UV inset and 68x69 display rectangle.
        template = 0x126 + row * 4 * 28
        data[pos:pos + 28] = source[template:template + 28]
        sx, sy, u = unpack_from("<3f", source, template + 8)
        pack_into("<3f", data, pos + 8, sx * width / new_width, sy,
                  (u * width + col * side) / new_width)

        # Keep each frame index and its original compressed pixels together.
        blocks = side // 4
        for y in range(blocks):
            for x in range(blocks):
                dest = 4096 + address(col * blocks + x, row * blocks + y)
                if i < 12:
                    src = 4096 + address(i % 4 * blocks + x, i // 4 * blocks + y)
                    block = source[src:src + 16]
                else:
                    block = bc7([pixel((4 * x + p % 4 + .5) * 32 / side,
                                       (4 * y + p // 4 + .5) * 32 / side, i - 12)
                                 for p in range(16)])
                data[dest:dest + 16] = block
    return data


def originals(game):
    sys.path.insert(0, str(game / "app/tools/mods"))
    from arh_index import load_arh_entries

    entries = {e["path"]: e for e in load_arh_entries(game / "romfs/bf2.arh")}
    with (game / "romfs/bf2.ard").open("rb") as archive:
        for name, digest in FILES.items():
            entry = entries["/menu/image/" + name]
            archive.seek(entry["offset"] + 48)
            source = zlib.decompress(archive.read(entry["comp"]))
            if sha256(source).hexdigest() != digest:
                raise ValueError(f"Unexpected 3.0.1 map atlas: {name}")
            yield name, source


if __name__ == "__main__":
    game = MOD.parent.parent
    output = MOD / "romfs/menu/image"
    files = {name: extend(src) for name, src in originals(game)}
    output.mkdir(parents=True, exist_ok=True)
    for name, data in files.items():
        (output / name).write_bytes(data)
        print("Built", name)
