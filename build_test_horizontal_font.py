#!/usr/bin/env python3
"""Test ROM: original Japanese ROM + dialogue font ID04387 glyph flags 3 -> 2.

Flags 3 (TBRL|ROT_90) makes the text canvas advance vertically for the player (tategaki);
flags 2 (ROT_90) advances horizontally (see README, "Text rendering"). No ARM9 changes.

Usage: python3 build_test_horizontal_font.py [original.nds] [output.nds]
"""
import hashlib
import os
import struct
import sys

from sigmatools import cpk, layla_pack
from sigmatools.layla_inplace import decode_inplace

ROM = os.path.join("2581 - Sigma Harmonics (J)(Independent)",
                   "2581 - Sigma Harmonics (J)(Independent).nds")
FONT_ID = 4387


def main():
    src = sys.argv[1] if len(sys.argv) > 1 else ROM
    out = sys.argv[2] if len(sys.argv) > 2 else "sigma_test_horizontal_font.nds"
    rom = bytearray(open(src, "rb").read())
    start, _ = cpk.rom_cpk_bounds(rom)
    tmp = cpk.cpk_path_from_rom(src)
    try:
        e = cpk.entries(tmp)[FONT_ID]
    finally:
        os.remove(tmp)
    slot = slice(start + e.offset, start + e.offset + e.filesize)

    font = bytearray(decode_inplace(bytes(rom[slot]), e.extractsize))
    assert font[:4] == b"RTFN"
    cglp = struct.unpack_from("<I", font, 0x20)[0]
    print(f"ID{FONT_ID:05d} glyph flags: {font[cglp + 7]} -> 2")
    font[cglp + 7] = 2

    blob = layla_pack.pack_for_slot(bytes(font), e.filesize)
    if blob is None:
        print("font no longer fits its slot")
        return 1
    rom[slot] = blob
    # verify from the final image, exactly as the game will read it
    assert decode_inplace(bytes(rom[slot]), e.extractsize) == bytes(font)
    with open(out, "wb") as f:
        f.write(rom)
    print(f"wrote {out}  md5 {hashlib.md5(rom).hexdigest()}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
