#!/usr/bin/env python3
"""
Analyze Sigma Harmonics ARM9 text rendering engine.

The game draws dialogue vertically in a column to the right of character
portraits (tategaki). English needs horizontal text at the bottom (yokogaki),
similar to Hilltop's Boku no Natsuyasumi 2 PS2 patch approach: rewrite how
the engine advances the cursor and handles line breaks, not just swap strings.

Key classes (ARM9 RTTI):
  - MesText
  - CutSceneTextWnd
  - C3DFontMake / C3DFontData
"""
import argparse
import struct
import sys

ARM9_LOAD_ADDR = 0x02000800
ROM_ARM9_OFFSET = 0x4000

TEXT_CLASSES = {
    "MesText": 0x0D1C3C,
    "CutSceneTextWnd": 0x0D1C64,
    "C3DFontMake": 0x0D9864,
    "C3DFontData": 0x0D9874,
}

PATCH_SITES = {
    "swap_newline_xy": {
        "desc": "Swap X/Y cursor deltas on line break (vertical -> horizontal)",
        "arm9_offset": 0x08FBD4,
        "original": struct.pack("<II", 0x15940010, 0x15941014),
        "patched": struct.pack("<II", 0x15940014, 0x15941010),
    },
    "font_metrics_x": {
        "desc": "Font struct X newline delta setup (feeds swap_newline_xy)",
        "arm9_offset": 0x08F614,
        "note": "str r0, [r4, #0x10] — value comes from layout config on stack",
    },
    "font_metrics_y": {
        "desc": "Font struct Y newline delta setup",
        "arm9_offset": 0x08F628,
        "note": "str r0, [r4, #0x14]",
    },
    "textbox_width_0x3c": {
        "desc": "CutSceneTextWnd init: mov r2, #0x3c (60px column width)",
        "arm9_offset": 0x0469DC,
        "original": struct.pack("<I", 0xE3A0203C),
        "note": "May need tuning for wider horizontal text box",
    },
    "fixed_char_width_13_thumb": {
        "desc": "Thumb fallback glyph advance: movs r0, #0xd (fixed 13px)",
        "arm9_offset": 0x08E121,
        "note": "Game ignores NFTR per-glyph widths; VFW hack needed here",
    },
    "char_advance_loop": {
        "desc": "Per-character advance: add r4, r4, r0 after glyph width lookup",
        "arm9_offset": 0x08F8A4,
        "note": "bl #GetGlyphWidth; add cursor, r4, r0",
    },
}


def read_arm9_from_rom(rom_path):
    with open(rom_path, "rb") as f:
        rom = f.read()
    arm9_off = struct.unpack_from("<I", rom, 0x20)[0]
    arm9_size = struct.unpack_from("<I", rom, 0x2C)[0]
    return rom, rom[arm9_off : arm9_off + arm9_size]


def verify_patch_site(arm9, name, site):
    off = site["arm9_offset"]
    if "original" not in site:
        return True, "info-only"
    orig = site["original"]
    actual = arm9[off : off + len(orig)]
    if actual == orig:
        return True, "match"
    return False, f"expected {orig.hex()} got {actual.hex()}"


def main():
    parser = argparse.ArgumentParser(description="Analyze Sigma Harmonics text engine")
    parser.add_argument("rom", nargs="?", help="Path to .nds ROM")
    args = parser.parse_args()

    rom_path = args.rom
    if not rom_path:
        import os

        rom_path = os.path.join(
            "2581 - Sigma Harmonics (J)(Independent)",
            "2581 - Sigma Harmonics (J)(Independent).nds",
        )

    print("Sigma Harmonics — Text Engine Analysis")
    print("=" * 60)
    rom, arm9 = read_arm9_from_rom(rom_path)
    print(f"ROM size: {len(rom):,} bytes")
    print(f"ARM9 size: {len(arm9):,} bytes")
    print(f"ARM9 load address: 0x{ARM9_LOAD_ADDR:08X}")
    print()

    print("Text engine classes (ARM9 RTTI strings):")
    for name, off in TEXT_CLASSES.items():
        end = arm9.index(b"\x00", off)
        print(f"  {name:20s} @ ARM9 0x{off:06X}  ROM 0x{ROM_ARM9_OFFSET + off:06X}")
    print()

    print("Patch sites:")
    all_ok = True
    for name, site in PATCH_SITES.items():
        ok, status = verify_patch_site(arm9, name, site)
        if not ok:
            all_ok = False
        rom_off = ROM_ARM9_OFFSET + site["arm9_offset"]
        flag = "OK" if ok else "MISMATCH"
        print(f"  [{flag}] {name}")
        print(f"         {site['desc']}")
        print(f"         ARM9 0x{site['arm9_offset']:06X}  ROM 0x{rom_off:06X}  ({status})")
        if "note" in site:
            print(f"         Note: {site['note']}")
    print()

    print("Approach (inspired by Hilltop / Boku no Natsuyasumi 2):")
    print("  1. Swap newline X/Y deltas so breaks go down instead of left")
    print("  2. Implement variable font width (replace fixed 13px advance)")
    print("  3. Reposition CutSceneTextWnd / speech balloon to bottom of screen")
    print("  4. Tune text box dimensions for longer English lines")
    print()
    if all_ok:
        print("Original ROM bytes match expected patch sites.")
        print("Run: python3 patch_horizontal_text.py <rom> <output.nds>")
    else:
        print("WARNING: Some bytes differ — verify ROM revision before patching.")
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
