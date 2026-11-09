#!/usr/bin/env python3
"""
Patch Sigma Harmonics ARM9 for horizontal English dialogue layout.

Changes:
  1. Swap X/Y cursor deltas on line break (tategaki -> yokogaki)
  2. Reposition CutSceneTextWnd from right column to bottom of screen
  3. Widen text column and reduce vertical stride to horizontal line height
"""
import argparse
import hashlib
import os
import struct
import sys

ROM_ARM9_OFFSET = 0x4000


def _p(arm9_offset, original_u32, patched_u32, desc):
    return {
        "arm9_offset": arm9_offset,
        "original": struct.pack("<I", original_u32),
        "patched": struct.pack("<I", patched_u32),
        "desc": desc,
    }


# All verified against CGMJ ARM9 (MD5 412076f4db26ab5eb109e7fd864a3f28).
ARM9_PATCHES = [
    _p(0x08FBD4, 0x15940010, 0x15940014, "Swap newline X/Y load #1"),
    _p(0x08FBD8, 0x15941014, 0x15941010, "Swap newline X/Y load #2"),
    # CutSceneTextWnd text cursor anchors (was right column x=236, y=16)
    _p(0x0487A8, 0xE3A010EC, 0xE3A01008, "Dialogue text X: 236 -> 8"),
    _p(0x0487AC, 0xE3A02010, 0xE3A02084, "Dialogue text Y: 16 -> 132"),
    _p(0x048804, 0xE3A010EC, 0xE3A01008, "Secondary text X: 236 -> 8"),
    _p(0x048808, 0xE3A02024, 0xE3A02084, "Secondary text Y: 36 -> 132"),
    _p(0x048844, 0xE3A010EA, 0xE3A01008, "Nameplate text X: 234 -> 8"),
    _p(0x048848, 0xE3A02040, 0xE3A02084, "Nameplate text Y: 64 -> 132"),
    _p(0x04884C, 0xE3A0300F, 0xE3A0302C, "Nameplate lines: 15 -> 44"),
    # Main speech balloon rect (was x=240,y=38,w=90,h=96)
    _p(0x048D94, 0xE3A020F0, 0xE3A02008, "Balloon X: 240 -> 8"),
    _p(0x048D9C, 0xE3A02026, 0xE3A02084, "Balloon Y: 38 -> 132"),
    _p(0x048DAC, 0xE3A0205A, 0xE3A020F0, "Balloon width: 90 -> 240"),
    _p(0x048DB4, 0xE3A01060, 0xE3A0102C, "Balloon height: 96 -> 44"),
    # Font column width + vertical stride -> horizontal line height
    _p(0x0469DC, 0xE3A0203C, 0xE3A020F0, "Text column width: 60 -> 240"),
    _p(0x048C64, 0xE3A0008C, 0xE3A00014, "Glyph row stride: 140 -> 20"),
    _p(0x048CE0, 0xE289908C, 0xE2899014, "Column step: 140 -> 20"),
    _p(0x048E08, 0xE3A0A08C, 0xE3A0A014, "Line stride init: 140 -> 20"),
    _p(0x048E44, 0xE289908C, 0xE2899014, "Column step loop: 140 -> 20"),
]

PATCH_SWAP_NEWLINE_XY = ARM9_PATCHES[0]  # backwards compat for build_en_patch import


def read_arm9_bounds(rom):
    arm9_off = struct.unpack_from("<I", rom, 0x20)[0]
    arm9_size = struct.unpack_from("<I", rom, 0x2C)[0]
    return arm9_off, arm9_off + arm9_size


def apply_patches(rom, patches=None, dry_run=False):
    if patches is None:
        patches = ARM9_PATCHES
    rom = bytearray(rom)
    applied = []
    skipped = []

    for patch in patches:
        off = ROM_ARM9_OFFSET + patch["arm9_offset"]
        orig = patch["original"]
        new = patch["patched"]

        if off + len(orig) > len(rom):
            skipped.append((patch["desc"], "offset out of ROM range"))
            continue

        actual = bytes(rom[off : off + len(orig)])
        if actual != orig:
            skipped.append(
                (patch["desc"], f"bytes mismatch at ROM 0x{off:X}: {actual.hex()}")
            )
            continue

        if not dry_run:
            rom[off : off + len(new)] = new
        applied.append(patch)

    return bytes(rom), applied, skipped


def main():
    parser = argparse.ArgumentParser(
        description="Patch Sigma Harmonics for horizontal text layout"
    )
    parser.add_argument("input_rom", help="Original Japanese .nds ROM")
    parser.add_argument("output_rom", nargs="?", help="Output patched .nds")
    parser.add_argument("--dry-run", action="store_true")
    args = parser.parse_args()

    if not os.path.exists(args.input_rom):
        print(f"Error: ROM not found: {args.input_rom}")
        return 1

    output = args.output_rom
    if not output and not args.dry_run:
        base, ext = os.path.splitext(args.input_rom)
        output = f"{base}_horizontal{ext or '.nds'}"

    with open(args.input_rom, "rb") as f:
        rom = f.read()

    new_rom, applied, skipped = apply_patches(rom, dry_run=args.dry_run)

    print("Sigma Harmonics — Horizontal Text Layout Patch")
    print("=" * 60)
    print(f"Input:  {args.input_rom}")
    print(f"MD5:    {hashlib.md5(rom).hexdigest()}")
    arm9_start, arm9_end = read_arm9_bounds(rom)
    print(f"ARM9:   ROM 0x{arm9_start:X} - 0x{arm9_end:X}")
    print()

    if applied:
        print(f"Applied {len(applied)} patches:")
        for p in applied:
            rom_off = ROM_ARM9_OFFSET + p["arm9_offset"]
            print(f"  + {p['desc']} (ROM 0x{rom_off:X})")

    if skipped:
        print(f"\nSkipped {len(skipped)}:")
        for desc, reason in skipped:
            print(f"  - {desc}: {reason}")

    if not applied:
        return 1

    if args.dry_run:
        print("\nDry run complete.")
        return 0

    with open(output, "wb") as f:
        f.write(new_rom)
    print(f"\nOutput: {output}")
    print(f"MD5:    {hashlib.md5(new_rom).hexdigest()}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
