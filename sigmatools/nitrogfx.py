"""Minimal NCLR / NCGR / NSCR readers and writers (4bpp/8bpp, 1D or 2D char layout)."""
import struct


def _block(data, magic):
    o = data.find(magic)
    if o < 0:
        raise ValueError(f"{magic} not found")
    return o


def read_nclr(data):
    o = _block(data, b"TTLP")
    depth = struct.unpack_from("<I", data, o + 8)[0]          # 3 = 4bpp, 4 = 8bpp
    size = struct.unpack_from("<I", data, o + 0x10)[0]
    off = struct.unpack_from("<I", data, o + 0x14)[0]
    raw = data[o + 8 + off : o + 8 + off + size]
    cols = []
    for i in range(len(raw) // 2):
        v = struct.unpack_from("<H", raw, 2 * i)[0]
        cols.append(((v & 31) * 255 // 31, (v >> 5 & 31) * 255 // 31, (v >> 10 & 31) * 255 // 31))
    return cols, depth


def read_ncgr(data):
    o = _block(data, b"RAHC")
    th, tw = struct.unpack_from("<HH", data, o + 8)
    depth = struct.unpack_from("<I", data, o + 0xC)[0]         # 3 = 4bpp, 4 = 8bpp
    size = struct.unpack_from("<I", data, o + 0x18)[0]
    off = struct.unpack_from("<I", data, o + 0x1C)[0]
    raw = data[o + 8 + off : o + 8 + off + size]
    bpp = 4 if depth == 3 else 8
    tsz = 64 * bpp // 8
    tiles = []
    for t in range(len(raw) // tsz):
        d = raw[t * tsz : (t + 1) * tsz]
        if bpp == 4:
            px = [v for b in d for v in (b & 15, b >> 4)]
        else:
            px = list(d)
        tiles.append(px)
    return tiles, bpp, (tw, th), o, off, size


def read_nscr(data):
    o = _block(data, b"NRCS")
    w, h = struct.unpack_from("<HH", data, o + 8)
    size = struct.unpack_from("<I", data, o + 0x10)[0]
    ents = [struct.unpack_from("<H", data, o + 0x14 + 2 * i)[0] for i in range(size // 2)]
    return ents, w, h, o


def render(scr_ents, w, h, tiles, pal, bpp, transparent=(0, 0, 0)):
    from PIL import Image
    img = Image.new("RGB", (w, h), transparent)
    tw = w // 8
    for i, e in enumerate(scr_ents[: tw * (h // 8)]):
        t = e & 0x3FF; hf = e >> 10 & 1; vf = e >> 11 & 1; p = e >> 12
        if t >= len(tiles):
            continue
        px = tiles[t]
        for y in range(8):
            for x in range(8):
                v = px[(7 - y if vf else y) * 8 + (7 - x if hf else x)]
                if v == 0:
                    continue
                c = pal[(p * 16 + v) if bpp == 4 else v]
                img.putpixel(((i % tw) * 8 + x, (i // tw) * 8 + y), c)
    return img
