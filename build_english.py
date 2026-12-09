#!/usr/bin/env python3
"""Build the English ROM: book-mode horizontal dialogue, Latin font, new speech box.

Starts from the original Japanese ROM and applies:
  * Dialogue layout (FUN_0200D864): characters advance along +y (hardware down = left-to-right
    when the DS is held like a book) and lines step along -x.
  * Per-character sprites (FUN_0200D35C): fixed 16 px canvas, no per-width x nudge, ASCII space
    drawn as a proportional glyph (FUN_0200CD74).
  * Font ID04387: printable ASCII in one style (Tahoma 13), drawn upright then rotated 90° CW
    like the Japanese glyphs. Missing codes take never/least-used kanji slots.
  * Speech box: every balloon type is drawn by FUN_02046D38, patched to a wide box along the
    bottom of the book-view screen with the tail rotated to point at the portrait. The tail's
    six tiles in the balloon tile set are replaced by a 90°-rotated copy.
  * Fixed placement: the box (BG0 scroll) and the text start no longer follow each line's
    original balloon position.
  * Text: tables listed in TRANSLATED_TABLES get their English from text/strings.csv,
    word-wrapped to the box.

Usage: python3 build_english.py [original.nds] [output.nds]
"""
import csv
import hashlib
import os
import re
import struct
import sys
from collections import Counter
from pathlib import Path

from PIL import Image, ImageDraw, ImageFont

from sigmatools import cpk, layla_pack, nftr, nitrogfx, texttable
from sigmatools.layla_inplace import decode_inplace
import sigmatools.chunks as chunks

ROM = os.path.join("2581 - Sigma Harmonics (J)(Independent)",
                   "2581 - Sigma Harmonics (J)(Independent).nds")
OUT = "sigma_harmonics_en.nds"
STRINGS_CSV = os.path.join("text", "strings.csv")
# Dialogue tables (font ID04387, word-wrapped into the speech box)
DIALOGUE_TABLES = {
    "ID03976", "ID03978", "ID03980", "ID03984",
    "ID03986", "ID03988", "ID03990", "ID03992",
    "ID03996", "ID03998", "ID04000", "ID04002",
    "ID04004", "ID04006", "ID04008", "ID04010",
    "ID04016", "ID04018", "ID04020", "ID04022",
    "ID04024", "ID04026", "ID04028", "ID04030",
    "ID04032", "ID04034", "ID04036", "ID04038",
    "ID04040", "ID04042", "ID04044", "ID04046",
    "ID04048", "ID04050", "ID04052", "ID04054",
    "ID04056", "ID04058", "ID04060", "ID04062",
    "ID04064", "ID04066", "ID04068", "ID04070",
    "ID04072", "ID04078", "ID04080", "ID04082",
    "ID04084", "ID04086", "ID04088", "ID04090",
    "ID04092", "ID04094", "ID04096", "ID04098",
    "ID04100", "ID04102", "ID04104", "ID04106",
    "ID04108", "ID04110", "ID04112", "ID04114",
    "ID04116", "ID04118", "ID04120", "ID04122",
    "ID04124", "ID04126", "ID04128", "ID04130",
    "ID04132", "ID04134", "ID04136", "ID04138",
    "ID04140", "ID04142", "ID04144", "ID04146",
    "ID04148", "ID04150", "ID04152", "ID04156",
    "ID04158", "ID04160", "ID04162", "ID04164",
    "ID04166", "ID04168", "ID04170", "ID04172",
    "ID04174", "ID04176", "ID04178", "ID04180",
    "ID04182", "ID04184", "ID04186", "ID04188",
    "ID04190", "ID04192", "ID04194", "ID04196",
    "ID04198", "ID04200", "ID04202", "ID04204",
    "ID04206", "ID04208", "ID04210", "ID04212",
    "ID04214", "ID04216", "ID04218", "ID04220",
    "ID04222", "ID04224", "ID04226", "ID04228",
    "ID04230", "ID04232", "ID04234", "ID04236",
    "ID04238", "ID04240", "ID04242", "ID04244",
    "ID04246", "ID04248", "ID04250", "ID04252",
    "ID04254", "ID04256", "ID04258", "ID04260",
    "ID04262", "ID04264", "ID04266", "ID04268",
    "ID04270", "ID04272", "ID04274", "ID04276",
    "ID04278", "ID04280", "ID04282", "ID04284",
    "ID04286", "ID04288", "ID04290", "ID04292",
    "ID04294", "ID04296", "ID04298", "ID04300",
    "ID04302", "ID04304", "ID04306", "ID04308",
    "ID04310", "ID04312", "ID04314", "ID04316",
    "ID04318", "ID04320", "ID04322", "ID04324",
    "ID04326", "ID04328", "ID04330", "ID04332",
    "ID04334", "ID04336", "ID04338", "ID04340",
    "ID04342", "ID04344", "ID04346", "ID04348",
    "ID04350", "ID04352", "ID04354", "ID04356",
    "ID04358", "ID04360", "ID04362", "ID04364",
    "ID04366", "ID04368", "ID04370", "ID04372",
    "ID04374", "ID04376", "ID04378", "ID04380",
    "ID04382", "ID04384", "ID04386", "ID04398",
    "ID04400", "ID04402", "ID04404", "ID04406",
    "ID04408", "ID04410", "ID04412", "ID04414",
    "ID04416", "ID04418", "ID04420", "ID04422",
    "ID04424", "ID04426", "ID04428", "ID04430",
    "ID04432", "ID04434", "ID04436", "ID04438",
    "ID04440", "ID04442", "ID04444", "ID04446",
    "ID04448", "ID04450", "ID04452", "ID04454",
    "ID04456", "ID04458", "ID04460", "ID04462",
    "ID04466", "ID04468", "ID04470", "ID04472",
    "ID04474", "ID04476", "ID04478", "ID04480",
    "ID04482", "ID04486", "ID04488", "ID04490",
    "ID04494", "ID04496", "ID04498", "ID04502",
    "ID04504", "ID04506", "ID04508", "ID04510",
    "ID04512", "ID04514", "ID04532", "ID04534",
    "ID04536", "ID04538", "ID04540", "ID04542",
    "ID04544", "ID04546", "ID04548", "ID04550",
    "ID04552", "ID04554", "ID04558", "ID04560",
    "ID04562", "ID04564", "ID04566", "ID04568",
    "ID04570", "ID04572", "ID04574", "ID04576",
    "ID04578", "ID04580", "ID04582", "ID04584",
    "ID04586", "ID04588", "ID04590", "ID04592",
    "ID04594", "ID04596", "ID04598", "ID04600",
    "ID04602", "ID04604", "ID04606", "ID04608",
    "ID04610", "ID04612", "ID04614", "ID04618",
    "ID04620", "ID04622", "ID04624", "ID04626",
    "ID04628", "ID04630", "ID04632", "ID04634",
    "ID04636", "ID04638", "ID04640", "ID04642",
    "ID04646", "ID04648", "ID04650", "ID04652",
    "ID04654", "ID04658", "ID04660", "ID04662",
    "ID04664", "ID04668", "ID04670", "ID04672",
    "ID04674", "ID04676", "ID04678", "ID04680",
    "ID04682", "ID04684", "ID04686", "ID04688",
    "ID04690", "ID04692", "ID04734", "ID04736",
    "ID04743", "ID04745", "ID04747",
}
# Menu / UI tables (strings used verbatim; some have their own small fonts)
MENU_TABLES = {
    "ID03964", "ID03966", "ID04388", "ID04390",
    "ID04695", "ID04697", "ID04700", "ID04703",
    "ID04705", "ID04708", "ID04711", "ID04713",
    "ID04716", "ID04719", "ID04722", "ID04724",
    "ID04726", "ID04729", "ID04732", "ID04739",
    "ID04741", "ID04985", "ID05609", "ID06365",
    "ID06367", "ID06413", "ID06813",
}
TRANSLATED_TABLES = DIALOGUE_TABLES | MENU_TABLES
# Small per-screen fonts -> text tables they render (paired by character coverage).
# Tables that use the main dialogue font (4387) are omitted — it is already patched above.
MENU_FONTS = {
    3963: [3964],
    3965: [3966],
    4389: [4388],                           # item/menu prompts
    4391: [4390], 4392: [4390],            # deduction mini-game: shard names + descriptions
    5610: [5609, 6365], 5611: [5609, 6365], 5612: [5609, 6365],   # skill names + shiki-card text (ID04985/ID05609 twin ID04726)
    6814: [6813],                           # event/timeline titles
    4694: [4695], 4698: [4695],            # save screen prompts, hours, chapters
    4696: [4697],                           # save slot text ("No data", digits, errors)
    4699: [4700],                           # save screen location names
    4702: [4703], 4706: [4703],            # load screen
    4704: [4705],
    4707: [4708],                           # load screen location names (twin of ID04700)
    4710: [4711],
    4712: [4713],
    4715: [4716],
    4718: [4719],
    4721: [4722],
    4723: [4724],
    4725: [4726, 6365],
    4728: [4729],
    4731: [4732],
    4738: [4739],
    4740: [4741],
    6366: [6367],
    6414: [6413], 6415: [6413],             # dialogue-window location label (twin of ID04700)
}
MENU_TTF_SIZE = 9
MENU_SPACE_ADVANCE = 3
MENU_MAX_PX = 128                         # smallest menu text texture width

ARM9_ROM_OFFSET = 0x4000
ARM9_BASE = 0x02000000
FONT_ID = 4387
TILES_ID = 4779                          # balloon tiles (byte-identical twins patched too)

TTF = "font_STIXGeneral.ttf"
TTF_SIZE = 13
BASELINE = 12                            # baseline row in the upright 16x16 cell
SPACE_ADVANCE = 4

# ── chunk glyph config ─────────────────────────────────────────────────────
CHUNK_SLOTS = 1200                      # max multi-letter chunks we can store

# Box, in BG0 map cells (8x8). Hardware: x = col*8, y = row*8 (layer scroll fixed at 0).
BOX_COLS = (0, 8)                        # hw x 0-71   (book view: bottom 72 px)
BOX_ROWS = (1, 22)                       # hw y 8-183  (book view: x 8-183)
TAIL_COL = BOX_COLS[1]                   # tail cells: cols 8-10 (overlaps the box's right border)
TAIL_ROW = 5                             # tail cells: rows 5-6
# Text start (hardware): x0 - lineOffset gives each line's sprite x; lines centre on x0-24.
TEXT_X0 = 60
TEXT_Y0 = 16
LINE_PX = 156                            # max line length (book-view px)
MAX_LINES = 3                            # FUN_0200D638 stops at the 3rd line break
MAX_RECORDS = 60                         # engine record buffer holds 60 (glyph + line break entries)

P = lambda a, o, n, d: (a, o, n, d)
ARM9_PATCHES = [
    # --- dialogue layout, FUN_0200D864 -------------------------------------------------------
    P(0x0200D894, 0xE58A9010, 0xE0490000, "layout init: r0 = x0 - lineOffset"),
    P(0x0200D898, 0xE0450000, 0xE58A0010, "layout init: pen.x = r0"),
    P(0x0200D89C, 0xE58A0014, 0xE58A5014, "layout init: pen.y = y0"),
    P(0x0200D8EC, 0xE0450000, 0xE0490000, "newline: r0 = x0 - lineOffset"),
    P(0x0200D8F0, 0xE58A9010, 0xE58A0010, "newline: pen.x = r0"),
    P(0x0200D8F4, 0xE58A0014, 0xE58A5014, "newline: pen.y = y0"),
    P(0x0200D920, 0xE59A1010, 0xE59A1014, "advance: r1 = pen.y"),
    P(0x0200D924, 0xE0410000, 0xE0810000, "advance: r0 = r1 + adv"),
    P(0x0200D928, 0xE58A0010, 0xE58A0014, "advance: pen.y = r0"),
    # --- per character, FUN_0200D35C / FUN_0200CD74 ------------------------------------------
    P(0x0200D3E8, 0xE1A041C0, 0xE3A04002, "char canvas width = 2 tiles"),
    P(0x0200D4B8, 0xB0877000, 0xE1A00000, "no per-width x nudge (1/2)"),
    P(0x0200D4C4, 0xC0477000, 0xE1A00000, "no per-width x nudge (2/2)"),
    P(0x0200CD78, 0xE3510020, 0xE351007F, "ASCII space drawn as a proportional glyph"),
    # --- FUN_0200CE08 char length: originally ANY byte 0x50-0x5F counted as 2 bytes (meant for
    # the "\n" escape, 0x5C), so "Si" in "Sigma" became one bogus char -> memory corruption.
    # Rewritten: '\' -> 2, ASCII -> 1, lead 0xC0/0xD0 -> 2, 0xE0 -> 3, else 1 (as before).
    P(0x0200CE08, 0xE5D00000, 0xE5D01000, "len: ldrb r1,[r0]"),
    P(0x0200CE0C, 0xE20000F0, 0xE351005C, "len: cmp r1,#'\\\\'"),
    P(0x0200CE10, 0xE3500080, 0x03A00002, "len: moveq r0,#2"),
    P(0x0200CE14, 0xCA000007, 0x012FFF1E, "len: bxeq lr"),
    P(0x0200CE18, 0xAA00000F, 0xE3510080, "len: cmp r1,#0x80"),
    P(0x0200CE1C, 0xE3500000, 0x33A00001, "len: movlo r0,#1 (ASCII)"),
    P(0x0200CE20, 0xCA000001, 0x312FFF1E, "len: bxlo lr"),
    P(0x0200CE24, 0x0A00000C, 0xE20110F0, "len: and r1,r1,#0xF0"),
    P(0x0200CE28, 0xEA000011, 0xE35100E0, "len: cmp r1,#0xE0"),
    P(0x0200CE2C, 0xE3500050, 0x03A00003, "len: moveq r0,#3"),
    P(0x0200CE30, 0x0A00000B, 0x012FFF1E, "len: bxeq lr"),
    P(0x0200CE34, 0xEA00000E, 0xE35100C0, "len: cmp r1,#0xC0"),
    P(0x0200CE38, 0xE35000D0, 0x135100D0, "len: cmpne r1,#0xD0"),
    P(0x0200CE3C, 0xCA000003, 0x03A00002, "len: moveq r0,#2"),
    P(0x0200CE40, 0xAA000007, 0x012FFF1E, "len: bxeq lr"),
    P(0x0200CE44, 0xE35000C0, 0xE3A00001, "len: mov r0,#1"),
    P(0x0200CE48, 0x0A000005, 0xE12FFF1E, "len: bx lr"),
    # --- FUN_0200D13C (menu text pre-processor): its byte classifier left the length unset
    # for most ASCII (0x10-0x2F, 0x40-0x7F), reusing the previous/uninitialised value. Now:
    # len = FUN_0200CE08(p) (fixed above), count every non-NUL char, then copy as before.
    P(0x0200D19C, 0xE20200F0, 0xE1A00001, "preproc: r0 = p"),
    P(0x0200D1A0, 0xE35000A0, 0xEBFFFF18, "preproc: bl FUN_0200CE08"),
    P(0x0200D1A4, 0xCA000009, 0xE1A06000, "preproc: len = r0"),
    P(0x0200D1A8, 0xAA000016, 0xE0891004, "preproc: r1 = p (memcpy source)"),
    P(0x0200D1AC, 0xE3500030, 0xE5D12000, "preproc: r2 = *p"),
    P(0x0200D1B0, 0xCA000003, 0xE3520000, "preproc: cmp r2,#0"),
    P(0x0200D1B4, 0xAA00000F, 0x12877001, "preproc: count++ unless NUL"),
    P(0x0200D1B8, 0xE3500000, 0xEA000014, "preproc: b copy"),
    # --- speech box: one drawer for all balloon types ----------------------------------------
    P(0x02046B18, 0xEB00010A, 0xEB000086, "even balloon types use FUN_02046D38 too"),
    # FUN_0200EAE0(buf, x, y, w, h, ...) loops x..x+w and y..y+h INCLUSIVE: w/h are last
    # offsets. The map buffer is 32x24, so h must be <= 23 (h = 24 overflowed into the next
    # heap block header and crashed the game when that block was freed).
    P(0x02046D48, 0xE3A0000C, 0xE3A00017, "box clear rect rows 0-23 (h = 23, inclusive)"),
    P(0x02046D68, 0xE3A01007, 0xE3A01000, "box clear rect x = 0"),
    P(0x02046D6C, 0xE3A03018, 0xE3A0300B, "box clear rect cols 0-11 (w = 11, inclusive)"),
    P(0x02046DBC, 0xE3A00010, 0xE3A00004, "box left   anim start 4"),
    P(0x02046DC4, 0xE3A01007, 0xE3A01000 | BOX_COLS[0], "box left   final"),
    P(0x02046DE0, 0xE3A00013, 0xE3A00004, "box right  anim start 4"),
    P(0x02046DE8, 0xE3A0101E, 0xE3A01000 | BOX_COLS[1], "box right  final"),
    P(0x02046E0C, 0xE3A00003, 0xE3A0000B, "box top    anim start 11"),
    P(0x02046E14, 0xE1A01000, 0xE3A01000 | BOX_ROWS[0], "box top    final"),
    P(0x02046E3C, 0xE3A00004, 0xE3A0000C, "box bottom anim start 12"),
    P(0x02046E44, 0xE3A0100B, 0xE3A01000 | BOX_ROWS[1], "box bottom final"),
    # tail: six cells, 3 wide x 2 tall, tile ids 4/5 (border), 7/8, 10/11 (tip), no flips
    P(0x02046E80, 0xE3A02001, 0xE3A02000 | TAIL_ROW, "tail tip   (row)"),
    P(0x02046E8C, 0xE3A01011, 0xE3A01000 | TAIL_COL + 2, "tail tip   (col)"),
    P(0x02046E90, 0xE2623A01, 0xE59F3094, "tail tip   mask = 0xFFF (literal)"),
    P(0x02046E9C, 0xE3A02001, 0xE3A02000 | TAIL_ROW + 1, "tail tip 2 (row)"),
    P(0x02046EA8, 0xE3A01012, 0xE3A01000 | TAIL_COL + 2, "tail tip 2 (col)"),
    P(0x02046EAC, 0xE2623A01, 0xE59F3078, "tail tip 2 mask = 0xFFF (literal)"),
    P(0x02046EC0, 0xE3A01011, 0xE3A01000 | TAIL_COL + 1, "tail mid   (col)"),
    P(0x02046EC4, 0xE3A02002, 0xE3A02000 | TAIL_ROW, "tail mid   (row)"),
    P(0x02046EDC, 0xE3A01012, 0xE3A01000 | TAIL_COL + 1, "tail mid 2 (col)"),
    P(0x02046EE0, 0xE3A02002, 0xE3A02000 | TAIL_ROW + 1, "tail mid 2 (row)"),
    P(0x02046EF8, 0xE3A01011, 0xE3A01000 | TAIL_COL, "tail base  (col)"),
    P(0x02046EFC, 0xE3A02003, 0xE3A02000 | TAIL_ROW, "tail base  (row)"),
    P(0x02046F18, 0xE3A01012, 0xE3A01000 | TAIL_COL, "tail base 2 (col)"),
    P(0x02046F1C, 0xE3A02003, 0xE3A02000 | TAIL_ROW + 1, "tail base 2 (row)"),
    P(0x02046F38, 0x0000080A, 0x0000000A, "tail tip   tile 10 (was 10 V-flipped)"),
    P(0x02046F3C, 0x0000080B, 0x0000000B, "tail tip 2 tile 11"),
    P(0x02046F40, 0x00000807, 0x00000007, "tail mid   tiles 7/8"),
    P(0x02046F44, 0x00000804, 0x00000004, "tail base  tiles 4/5"),
    # --- fixed placement -------------------------------------------------------------------
    P(0x020471C0, 0xE5912A20, 0xE3A02000, "box scroll x ignores balloon X"),
    P(0x020471CC, 0xE5913A24, 0xE3A03000, "box scroll y ignores balloon Y"),
    P(0x020472F8, 0xE594EA24, 0xE3A0E000, "text y0 ignores balloon Y"),
    P(0x02047318, 0xE5942A20, 0xE3A02000, "text x0 ignores balloon X"),
    P(0x020C1E50, 0xE3A03020, 0xE3A03000 | (256 - TEXT_X0), "text x0 = 256 - T1"),
    P(0x020C1E58, 0xE3A02044, 0xE3A02000 | TEXT_Y0, "text y0 (side 0)"),
    P(0x020C1E64, 0xE3A00054, 0xE3A00000 | TEXT_Y0, "text y0 (side 1)"),
]

CHUNK_CODE = {}            # chunk string -> Unicode codepoint  (populated in main())


# ---------------------------------------------------------------------------------- font --
def render_glyph(ch, ttf):
    adv = max(2, round(ttf.getlength(ch)))
    img = Image.new("L", (16, 16), 0)
    ImageDraw.Draw(img).text((0, BASELINE), ch, fill=255, font=ttf, anchor="ls")
    up = [[round(img.getpixel((x, y)) * 7 / 255) for x in range(16)] for y in range(16)]
    rot = [[0] * 16 for _ in range(16)]
    for py in range(16):
        for px in range(16):
            rot[px][15 - py] = up[py][px]          # 90° clockwise, like the Japanese glyphs
    return rot, adv


def pack_bitmap(rows, bpp, size):
    bits = "".join(format(v, f"0{bpp}b") for row in rows for v in row)
    bits += "0" * (-len(bits) % 8)
    return bytes(int(bits[i:i + 8], 2) for i in range(0, len(bits), 8))[:size]


def japanese_char_counts():
    c = Counter()
    with open(STRINGS_CSV, encoding="utf-8") as f:
        for r in csv.DictReader(f):
            if r["File"] not in TRANSLATED_TABLES:
                c.update(r["Japanese"])
    return c


def patch_font(font):
    """Draw every chunk in CHUNK_CODE into its assigned glyph slot."""
    font = bytearray(font)
    cglp, cwdh, cmap = struct.unpack_from("<III", font, 0x20)
    gsz, bpp = struct.unpack_from("<H", font, cglp + 2)[0], font[cglp + 6]
    assert (font[cglp], font[cglp + 1], bpp, font[cglp + 7]) == (16, 16, 3, 3), "not original ID04387"
    first = struct.unpack_from("<H", font, cwdh)[0]
    scan, p = None, cmap
    while p:
        _, _, typ, nxt = struct.unpack_from("<HHHxxI", font, p)
        scan = p if typ == 2 else scan
        p = nxt
    n = struct.unpack_from("<H", font, scan + 0xC)[0]
    codes = dict(struct.unpack_from("<HH", font, scan + 0xE + 4 * i) for i in range(n))

    # remap codepoints for chunks so the CMAP stays sorted (required by the game)
    for chunk, cp in CHUNK_CODE.items():
        if cp not in codes:
            raise SystemExit(f"patch_font: codepoint U+{cp:04X} not in font")
        old_g = codes.get(cp)
        if old_g is not None:
            del codes[cp]
        codes[cp] = old_g
    for i, (c, g) in enumerate(sorted(codes.items())):
        struct.pack_into("<HH", font, scan + 0xE + 4 * i, c, g)

    # CGLP flags stay 3: our ARM9 layout patches assume the original glyph orientation

    def put_raw(g, bitmap, adv):
        font[cglp + 8 + g * gsz: cglp + 8 + (g + 1) * gsz] = bitmap.ljust(gsz, b'\x00')[:gsz]
        cw = adv - 1
        struct.pack_into("<bBB", font, cwdh + 8 + 3 * (g - first), cw - 16, 16, cw)

    for chunk, cp in CHUNK_CODE.items():
        g = nftr.lookup(font, cp)
        if g is None:
            raise SystemExit(f"patch_font: cannot lookup glyph for U+{cp:04X}")
        bitmap, adv = chunks.render_chunk_bitmap(chunk, font[cglp], font[cglp + 1],
                                                  BASELINE, font[cglp + 6])
        put_raw(g, bitmap, adv)

    print(f"  Patched {len(CHUNK_CODE)} chunk glyphs into font")
    return bytes(font)


def type2_codes(font):
    """Return set of codepoints that live in the font's type-2 CMAP block (the one we can remap)."""
    cglp, cwdh, cmap = struct.unpack_from("<III", font, 0x20)
    scan, p = None, cmap
    while p:
        _, _, typ, nxt = struct.unpack_from("<HHHxxI", font, p)
        scan = p if typ == 2 else scan
        p = nxt
    n = struct.unpack_from("<H", font, scan + 0xC)[0]
    return {c for c, _ in (struct.unpack_from("<HH", font, scan + 0xE + 4 * i) for i in range(n))}


def font_tables(font):
    cglp, cwdh, cmap = struct.unpack_from("<III", font, 0x20)
    scan, p = None, cmap
    while p:
        _, _, typ, nxt = struct.unpack_from("<HHHxxI", font, p)
        scan = p if typ == 2 else scan
        p = nxt
    n = struct.unpack_from("<H", font, scan + 0xC)[0]
    codes = dict(struct.unpack_from("<HH", font, scan + 0xE + 4 * i) for i in range(n))
    first = struct.unpack_from("<H", font, cwdh)[0]
    return cglp, cwdh, scan, n, codes, first


def char_widths(font):
    """{char: advance} for an NFTR (charWidth)."""
    cglp, cwdh, scan, n, codes, first = font_tables(font)
    return {chr(c): struct.unpack_from("<bBB", font, cwdh + 8 + 3 * (g - first))[2] for c, g in codes.items()}


def grow_font(font, extra, pairs):
    """Rebuild an NFTR with `extra` blank glyphs appended (CGLP + CWDH) and its type-2 CMAP
    block holding exactly `pairs`. Section order is kept; FINF and CMAP pointers are fixed up."""
    secs, o = [], struct.unpack_from("<H", font, 0xC)[0]
    while o + 8 <= len(font):
        size = struct.unpack_from("<I", font, o + 4)[0]
        secs.append([o, bytearray(font[o:o + size])])
        o += size
    cglp, cwdh, cmap = struct.unpack_from("<III", font, 0x20)
    newoff, out = {}, bytearray(font[:secs[0][0]])
    for old, b in secs:
        if old + 8 == cglp:
            gsz = struct.unpack_from("<H", b, 10)[0]
            n = (len(b) - 0x10) // gsz
            b = b[:0x10 + n * gsz] + bytes(extra * gsz)
        elif old + 8 == cwdh:
            first, last = struct.unpack_from("<HH", b, 8)
            struct.pack_into("<H", b, 10, last + extra)
            b = b[:0x10 + 3 * (last - first + 1)] + bytes(3 * extra)
        elif b[:4] == b"PAMC" and struct.unpack_from("<H", b, 12)[0] == 2:
            b = b[:0x16] + b"".join(struct.pack("<HH", c, g) for c, g in pairs)
            struct.pack_into("<H", b, 0x14, len(pairs))
        b += bytes(-len(b) % 4)
        struct.pack_into("<I", b, 4, len(b))
        newoff[old] = len(out)
        out += b
    fix = lambda p: newoff[p - 8] + 8 if p else 0
    struct.pack_into("<III", out, 0x20, fix(cglp), fix(cwdh), fix(cmap))
    p = fix(cmap)
    while p:                                  # CMAP chain: next pointer at block data + 8
        nxt = fix(struct.unpack_from("<I", out, p + 8)[0])
        struct.pack_into("<I", out, p + 8, nxt)
        p = nxt
    struct.pack_into("<I", out, 8, len(out))
    return out


def patch_menu_font(font, needed, label):
    """Rebuild a small per-screen font: keep glyphs for chars still needed, turn the rest into
    the Latin chars the translated strings need, appending glyphs when there are too few."""
    font = bytearray(font)
    cglp, cwdh, scan, n, codes, first = font_tables(font)
    cw_, ch_, gsz = font[cglp], font[cglp + 1], struct.unpack_from("<H", font, cglp + 2)[0]
    bpp, flags, baseline = font[cglp + 6], font[cglp + 7], struct.unpack_from("<b", font, cglp + 4)[0]
    if flags not in (0, 2, 6):
        print(f"    {label}: unexpected format (bpp={bpp}, flags={flags}), skipping")
        return None
    needed = {ord(c) for c in needed}
    missing = sorted(needed - codes.keys())
    free = sorted({g for c, g in codes.items() if c not in needed})
    if len(missing) > len(free):
        extra = len(missing) - len(free)
        nglyphs = (struct.unpack_from("<I", font, cglp - 4)[0] - 0x10) // gsz
        free += range(nglyphs, nglyphs + extra)
        holders = [(0xFFF0 + i, 0) for i in range(extra)]   # room for the extra CMAP pairs
        font = grow_font(font, extra, sorted(codes.items()) + holders)
        cglp, cwdh, scan, n, codes, first = font_tables(font)
        for c, _ in holders:
            del codes[c]
        print(f"    {label}: grown by {extra} glyphs")
    # remap: drop codes whose glyphs we reuse, add the new codes
    reuse = free[:len(missing)]
    for c in [c for c, g in codes.items() if g in reuse]:
        del codes[c]
    for c, g in zip(missing, reuse):
        codes[c] = g
    pairs = sorted(codes.items())
    while len(pairs) < n:                    # keep the pair count (file size) unchanged
        pairs.append((0xFFFE - len(pairs), pairs[-1][1]))
        pairs.sort()
    for i, (c, g) in enumerate(pairs[:n]):
        struct.pack_into("<HH", font, scan + 0xE + 4 * i, c, g)

    ttf = ImageFont.truetype(TTF, MENU_TTF_SIZE)
    # upright drawing area: flags 0 -> cell as is; flags 2 (ROT_90) -> rotated cell
    up_w, up_h = (cw_, ch_) if flags == 0 else (ch_, cw_)
    base = min(up_h - 2, baseline if flags == 0 else up_h - 2)
    for c, g in zip(missing, reuse):
        ch = chr(c)
        img = Image.new("L", (up_w, up_h), 0)
        d = ImageDraw.Draw(img)
        d.fontmode = "1"
        if ch.strip():
            d.text((0, base), ch, fill=255, font=ttf, anchor="ls")
        adv = MENU_SPACE_ADVANCE if not ch.strip() else max(2, round(ttf.getlength(ch)) )
        up = [[(1 << bpp) - 1 if img.getpixel((x, y)) > 127 else 0 for x in range(up_w)] for y in range(up_h)]
        if flags == 0:
            rows = up
            gw = max([x + 1 for y in range(up_h) for x in range(up_w) if up[y][x]] or [1])
        elif flags == 2:                      # ROT_90: rotate CW like the Japanese glyphs
            rows = [[up[cw_ - 1 - bx][by] for bx in range(cw_)] for by in range(ch_)]
            gw = cw_                          # NNS draws glyphWidth bitmap columns: keep all
        else:                                 # ROT_270 (other-hand orientation): rotate CCW
            rows = [[up[bx][ch_ - 1 - by] for bx in range(cw_)] for by in range(ch_)]
            gw = cw_
        font[cglp + 8 + g * gsz: cglp + 8 + (g + 1) * gsz] = pack_bitmap(rows, bpp, gsz)
        struct.pack_into("<bBB", font, cwdh + 8 + 3 * (g - first), 0, min(gw, 255), adv)
    print(f"    {label}: {len(missing)} new glyphs in {len(free)} free slots "
          f"(cell {cw_}x{ch_}, flags {flags})")
    return bytes(font)


# ----------------------------------------------------------------------------- balloon --
def patch_tiles(ncgr):
    """Replace the tail tiles (4,5 / 7,8 / 10,11, pointing down) with a copy rotated 90° CCW."""
    tiles, bpp, _, o, off, size = nitrogfx.read_ncgr(ncgr)
    assert bpp == 8 and len(tiles) == 12
    layout = [[4, 5], [7, 8], [10, 11]]                      # rows top->bottom, tip at bottom
    img = [[0] * 16 for _ in range(24)]
    for r, row in enumerate(layout):
        for c, t in enumerate(row):
            for i, v in enumerate(tiles[t]):
                img[r * 8 + i // 8][c * 8 + i % 8] = v
    # 90° counter-clockwise: new[y][x] = old[x][W-1-y] with old W=16, H=24 -> new 24 wide x 16 tall
    rot = [[img[x][15 - y] for x in range(24)] for y in range(16)]
    slot = {(0, 0): 4, (0, 1): 5, (1, 0): 7, (1, 1): 8, (2, 0): 10, (2, 1): 11}
    out = bytearray(ncgr)
    base = o + 8 + off
    for (c, r), t in slot.items():
        px = bytes(rot[r * 8 + y][c * 8 + x] for y in range(8) for x in range(8))
        out[base + t * 64: base + (t + 1) * 64] = px
    return bytes(out)


# -------------------------------------------------------------------------------- text --
MARKUP = re.compile(r"\$[cC]\d\d|\$[wW]\d{5}")


def text_width(s):
    """Pixel width using per-char TTF metrics (used for wrapping only)."""
    return sum(chunks._char_width(c) for c in MARKUP.sub("", s))


def wrap(en, where):
    """Word-wrap dialogue text, then chunk-encode it."""
    lines = []
    for para in en.split("\\n"):
        words = para.split(" ")
        cur = ""
        for w in words:
            cand = w if not cur else cur + " " + w
            if text_width(cand) <= LINE_PX:
                cur = cand
            else:
                if cur:
                    lines.append(cur)
                cur = w
        if cur:
            lines.append(cur)
    problems = []
    if len(lines) > MAX_LINES:
        problems.append(f"{len(lines)} lines")
    if any(text_width(l) > LINE_PX for l in lines):
        problems.append("word too long")
    # chunk-encode and count actual records
    encoded, records = chunks.encode_and_count(lines, CHUNK_CODE)
    if records > MAX_RECORDS:
        problems.append(f"{records} records")
    if len(encoded.encode()) + 1 > texttable.MAX_BYTES:
        problems.append("too many bytes")
    if problems:
        print(f"  SKIPPED {where}: {en!r}: " + ", ".join(problems))
        return None
    return encoded


def load_translations():
    tr = {}
    with open(STRINGS_CSV, encoding="utf-8") as f:
        for r in csv.DictReader(f):
            if r["File"] in TRANSLATED_TABLES and r["English"].strip():
                tr.setdefault(int(r["File"][2:]), {})[int(r["Index"])] = r["English"].strip()
    return tr


def patch_table(fid, english, menu, final):
    skipped = []
    def fn(table):
        strings = texttable.parse(table, require_japanese=False)
        for i, en in english.items():
            if menu:
                if len(en.encode()) + 1 > texttable.MAX_BYTES:
                    skipped.append(f"ID{fid:05d}#{i}: too many bytes")
                    continue
                strings[i] = en                  # verbatim (explicit \\n allowed)
            else:
                wrapped = wrap(en, f"ID{fid:05d}#{i}")
                if wrapped is None:
                    skipped.append(f"ID{fid:05d}#{i}")
                    continue
                strings[i] = wrapped
        final[fid] = strings
        return texttable.build(strings)
    return fn, skipped, lambda: False


# --------------------------------------------------------------------------------- ROM --
def _find_twin_ids(file_dict, fid, table):
    """Find all IDs whose stored file is byte-identical to fid's original."""
    old = file_dict[fid]
    e = table[fid]
    return [t for t, te in table.items()
            if (te['size'], te['usize']) == (e['size'], e['usize'])
            and file_dict.get(t) == old]


def main():
    src = sys.argv[1] if len(sys.argv) > 1 else ROM
    out = sys.argv[2] if len(sys.argv) > 2 else OUT
    rom = bytearray(open(src, "rb").read())

    # Load CPK via rebuild library
    from sigmatools import cpkbuild, rom as rom_module
    cpk_data = rom_module.get_cpk(rom)
    c = cpkbuild.Cpk(cpk_data)
    table = {f['id']: f for f in c.files}

    def read_file(fid):
        f = table[fid]
        raw = c.raw(f)
        if f['size'] != f['usize']:
            raw = cpkbuild.crilayla_decompress(raw)
        return raw

    translations = load_translations()

    # ── Build chunk vocabulary for dialogue ──────────────────────────────────
    print("Chunk vocabulary:")
    keep = Counter()
    with open(STRINGS_CSV, encoding="utf-8") as f:
        for r in csv.DictReader(f):
            if r["File"] not in TRANSLATED_TABLES:
                keep.update(r["Japanese"])
            elif not r["English"].strip():
                keep.update(r["Japanese"])

    font_raw = read_file(FONT_ID)
    t2 = type2_codes(font_raw)
    available = sorted(c for c in t2 if 0x4E01 <= c <= 0x9FFF and keep.get(chr(c), 0) == 0)

    wrapped = []
    for fid, english in translations.items():
        if f"ID{fid:05d}" not in DIALOGUE_TABLES:
            continue
        for en in english.values():
            lines = []
            for para in en.split("\\n"):
                words = para.split(" ")
                cur = ""
                for w in words:
                    trial = w if not cur else cur + " " + w
                    clean = MARKUP.sub("", trial)
                    if sum(chunks._char_width(c) for c in clean) <= LINE_PX:
                        cur = trial
                    else:
                        if cur:
                            lines.append(cur)
                        cur = w
                if cur:
                    lines.append(cur)
            if len(lines) <= MAX_LINES:
                wrapped.append("\\n".join(lines))

    freq, singles = chunks.build_vocabulary(wrapped)
    if len(available) < len(singles):
        raise SystemExit(f"Need {len(singles)} glyph slots, only {len(available)} CJK free")
    for ch in sorted(singles):
        CHUNK_CODE[ch] = available.pop(0)
    multi = 0
    for chunk, _ in freq.most_common():
        if len(chunk) == 1:
            continue
        if not available:
            break
        CHUNK_CODE[chunk] = available.pop(0)
        multi += 1
    print(f"  {len(singles)} singles + {multi} multi-char chunks; {len(available)} slots left")

    # ── Collect replacements (raw = uncompressed) ────────────────────────────
    replacements = {}   # {fid: (raw_bytes, extract_size) }

    print("Font:")
    new_font = patch_font(font_raw)
    for t in _find_twin_ids({FONT_ID: font_raw}, FONT_ID, table):
        replacements[t] = (new_font, len(new_font))

    print("Balloon tail tiles:")
    old_tiles = read_file(TILES_ID)
    new_tiles = patch_tiles(old_tiles)
    for t in _find_twin_ids({TILES_ID: old_tiles}, TILES_ID, table):
        replacements[t] = (new_tiles, len(new_tiles))

    print("Text:")
    final, original = {}, {}
    skipped_total = 0
    for fid, english in sorted(translations.items()):
        original[fid] = texttable.parse(read_file(fid), require_japanese=False)
        menu = f"ID{fid:05d}" in MENU_TABLES
        patcher, skipped, _ = patch_table(fid, english, menu, final)
        old = read_file(fid)
        new = patcher(old)
        if new is None:
            skipped_total += len(english)
            continue
        trans = len(english) - len(skipped)
        print(f"    {trans}/{len(english)} translated strings ({'menu' if menu else 'dialogue'})")
        if skipped:
            skipped_total += len(skipped)
            for s in skipped[:5]:
                print(f"      skipped: {s}")
            if len(skipped) > 5:
                print(f"      ... and {len(skipped) - 5} more")
        for t in _find_twin_ids({fid: old}, fid, table):
            replacements[t] = (new, len(new))

    if skipped_total:
        print(f"  Total skipped strings: {skipped_total}")

    print("Menu fonts:")
    def visible(strs):
        out = set()
        for x in strs:
            out |= set(MARKUP.sub("", x).replace("\\n", ""))
        return out
    def width(x, w):
        return max(sum(w.get(c, 0) for c in line) for line in MARKUP.sub("", x).split("\\n"))
    font_done = set()
    for font_id, tids in MENU_FONTS.items():
        if font_id in font_done:
            continue
        needed = set()
        for t in tids:
            needed |= visible(final.get(t) or texttable.parse(read_file(t), require_japanese=False))
        before = read_file(font_id)
        new_font = patch_menu_font(bytearray(before), needed, f"ID{font_id:05d}")
        if new_font is None:
            continue
        for t in _find_twin_ids({font_id: before}, font_id, table):
            replacements[t] = (new_font, len(new_font))
        font_done.update(_find_twin_ids({font_id: before}, font_id, table))
        old_w, new_w = char_widths(before), char_widths(new_font)
        for t in tids:
            for i, x in enumerate(final.get(t, [])):
                if x == original[t][i]:
                    continue
                wn, wo = width(x, new_w), width(original[t][i], old_w)
                if wn > MENU_MAX_PX:
                    print(f"    WARNING: ID{t:05d}#{i} {x!r}: {wn} px > {MENU_MAX_PX}")
                elif wn > wo:
                    print(f"    note: ID{t:05d}#{i} {x!r} is {wn} px (Japanese was {wo} px)")

    # ── Graphics ─────────────────────────────────────────────────────────────
    print("Graphics:")
    import json
    sys.path.insert(0, os.path.join(os.path.dirname(__file__), "graphics_tools"))
    import texedit, scredit, sprite, tex, gfx  # noqa: E402

    # Textures (font/textures.json)
    tex_recipes = {}
    tex_path = os.path.join("graphics", "textures.json")
    if os.path.exists(tex_path):
        tex_recipes = json.load(open(tex_path, encoding="utf-8"))
    for tid, recipe in tex_recipes.items():
        fid = int(tid)
        old = read_file(fid)
        try:
            _, new = texedit.apply(tid, recipe, old)
            for t in _find_twin_ids({fid: old}, fid, table):
                replacements[t] = (new, len(new))
            print(f"    texture ID{fid:05d}")
        except Exception as ex:
            print(f"    WARNING texture ID{fid:05d}: {ex}")

    # Screens (font/screens*.json)
    screen_recipes = {}
    for p in sorted(Path("graphics").glob("screens*.json")):
        d = json.load(open(p, encoding="utf-8"))
        screen_recipes.update(d)
    for sid, recipe in screen_recipes.items():
        n = int(sid)
        try:
            old_g = read_file(n)
            old_p = read_file(n + 1)
            old_s = read_file(n + 2)
            _, new_g, new_s = scredit.apply(old_g, old_p, old_s, recipe)
            for t in _find_twin_ids({n: old_g}, n, table):
                replacements[t] = (new_g, len(new_g))
            for t in _find_twin_ids({n + 2: old_s}, n + 2, table):
                replacements[t] = (new_s, len(new_s))
            print(f"    screen ID{n:05d}")
        except Exception as ex:
            print(f"    WARNING screen ID{n:05d}: {ex}")

    # Sprites (font/sprites.json)
    sprite_recipes = {}
    sprite_path = os.path.join("graphics", "sprites.json")
    if os.path.exists(sprite_path):
        sprite_recipes = json.load(open(sprite_path, encoding="utf-8"))
    for sid, recipe in sprite_recipes.items():
        n = int(sid)
        try:
            old_e = read_file(n - 1)
            old_g = read_file(n)
            old_p = read_file(n + 1)
            new_g = sprite.apply(old_e, old_g, old_p, recipe)
            for t in _find_twin_ids({n: old_g}, n, table):
                replacements[t] = (new_g, len(new_g))
            print(f"    sprite ID{n:05d}")
        except Exception as ex:
            print(f"    WARNING sprite ID{n:05d}: {ex}")

    # ── Rebuild CPK and ROM ─────────────────────────────────────────────────
    print("Rebuilding CPK...")
    new_cpk = c.build(replacements)
    print(f"  New CPK size: {len(new_cpk):,} bytes")
    rom = bytearray(rom_module.put_cpk(rom, new_cpk))

    print("ARM9:")
    for addr, orig, new, desc in ARM9_PATCHES:
        off = ARM9_ROM_OFFSET + addr - ARM9_BASE
        cur = struct.unpack_from("<I", rom, off)[0]
        if cur != orig:
            raise SystemExit(f"  {addr:08X}: expected {orig:08X}, found {cur:08X} ({desc})")
        struct.pack_into("<I", rom, off, new)
    print(f"  {len(ARM9_PATCHES)} patches applied")
    with open(out, "wb") as f:
        f.write(rom)
    print(f"wrote {out}  md5 {hashlib.md5(rom).hexdigest()}")


if __name__ == "__main__":
    main()
