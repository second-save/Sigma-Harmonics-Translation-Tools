# Sigma Harmonics ROM Reverse Engineering & Translation Tools

Python tools to reverse engineer the Japanese Nintendo DS ROM of *Sigma Harmonics* (Square Enix, 2008, `CGMJ`) and translate it to English.

Requirements: `pip3 install hacktools` (used for `@UTF` table parsing and Layla compression).

---

## Current pipeline

### 1. `nds_unpack.py`
Unpacks the NitroROM filesystem.
```bash
python3 nds_unpack.py "path/to/game.nds" "unpacked_rom"
```
Produces `unpacked_rom/data/data.cpk` (~121.5 MB, game assets) and `unpacked_rom/data/sound_data.sdat`.

### 2. `extract_cpk.py`
Extracts all 8,652 files from `data.cpk` into `cpk_files/IDxxxxx.bin`, decompressing CRILayla entries. Accepts a `.cpk` or the `.nds` directly.
```bash
python3 extract_cpk.py unpacked_rom/data/data.cpk cpk_files
```
Every file is checked against its ITOC `ExtractSize`.

### 3. `extract_text.py`
Dumps every text table into `text/strings.csv` (`File, Index, Japanese, English, Notes`). Re-running keeps existing English/Notes (matched by File+Index).
```bash
python3 extract_text.py
```

### 4. `migrate_translations.py` (one-off)
Carries English from the old `dialogue_story.csv` / `menu_ui.csv` / `tutorials.csv` into `text/strings.csv` by matching the Japanese text. Translations of partial fragments are added as `hint:` notes; leftovers go to `text/unmatched_old_rows.csv`.

### 5. `build_test_horizontal_font.py`
Builds `sigma_test_horizontal_font.nds`: the original ROM with only the dialogue font's direction flag changed (see "Text rendering").

### 6. `build_english.py`
Builds `sigma_harmonics_en.nds` from the original ROM:
* Dialogue runs left to right in book mode (layout patch), with a full ASCII font (Tahoma 13, rotated like the Japanese glyphs).
* Every balloon type is drawn as a wide box along the bottom of the book-view screen, with the tail rotated to point at the portrait.
* Box and text sit at fixed positions.
* Translated tables (`TRANSLATED_TABLES`, currently the prologue ID04086) get their English from `text/strings.csv`, word-wrapped to the box.

* **Menus** (`MENU_TABLES`): each menu screen has its own small font holding only the characters it needs (e.g. save screen: table ID04695 + fonts ID04694/04698; slot text ID04697 + ID04696; locations ID04700 + ID04699, with twins ID04708/ID06413 drawn by ID04707 and the dialogue-window label fonts ID06414/06415). `MENU_FONTS` maps fonts to tables. The builder rebuilds each font in place: glyphs still needed are kept, the rest become the Latin letters the English uses (Tahoma 9, 1-bit, rotated for flag-2/6 fonts). Menu strings are used verbatim; any wider than the Japanese are listed, and anything over 128 px fails the build.
* `FUN_0200D13C` (the menu text pre-processor) and `FUN_0200CE08` (the parser's character length) are patched to handle ASCII correctly.
* Identical copies of a file (same content and size) are always patched together.

Limits enforced per string: 3 lines, 46 characters (the longest Japanese string; the record buffer holds about 60), 384 bytes. Write plain English in the CSV and the builder inserts the `\n` breaks.
```bash
python3 build_english.py
```

### Shared library: `sigmatools/`
| Module | Purpose |
|---|---|
| `cpk.py` | Correct ID → offset table for `data.cpk`, file reading, locating the CPK inside a ROM |
| `layla.py` | Pure-Python CRILayla decompressor; compression via hacktools |
| `layla_pack.py` | `pack_for_slot()`: compress a file so it fills its original slot exactly and is safe for in-place decoding |
| `layla_inplace.py` | Exact model of the game's in-place Layla decoder, used for verification |
| `texttable.py` | Parse/build text tables (byte-exact round trip) |
| `nftr.py` | NitroSystem NFTR font parser |

---

## Findings

### CPK (`data.cpk`)
* CRI Middleware CPK, align 0x200. Files are stored in **ascending ID order**. `hacktools.cpk.readITOC` lays them out DataL-then-DataH instead, which gives the wrong offset for ~4,700 IDs. `sigmatools.cpk` recomputes offsets. The old `cpk_unpack.py` output (`extracted_cpk/`) and the old CSV file IDs are affected.
* Compressed entries are CRILayla with the 8-byte signature zeroed. See `analysis/CRI_CPK_REVERSE.md` for how the runtime decides to decompress.
* **The game decompresses in place** (`FUN_0208A9E4` → `FUN_0208EF20` → core `FUN_0208F0B0`). It loads the `FileSize`-byte blob at the start of an `ExtractSize`-byte buffer and takes the 0x100-byte raw prefix from the **last 0x100 bytes of the slot** (the header's `hoff` is ignored). It then decodes backwards, writing from the buffer's end. As a result:
  * zero padding *after* a recompressed blob becomes the prefix, and the file is garbage;
  * padding *before* the bitstream pushes it up into memory that the output overwrites before it's read.
  Both cause the black screen and stuttering sound after New Game. Always write compressed files with `sigmatools.layla_pack.pack_for_slot()`. It fills the slot exactly (turning back-references into literals as needed) and checks the result with `sigmatools.layla_inplace.decode_inplace()`, an exact model of the game's decoder.

### Text storage
* **337 text tables** (IDs ~3964–6813), 12,656 strings, ~160k Japanese characters:
  `u32 offset, u32 length` pairs (count = first offset / 8), then contiguous NUL-terminated UTF-8 strings.
* Markup: literal `\n` (backslash + n) = line break; `$cNN` = text colour (`$c00` resets; `$c02` highlights key terms).
* The game copies each string into a 0x180-byte buffer → **max 384 bytes per string including the NUL**.
* **798 `Sigma000` bytecode scripts** contain no text; they reference strings by table/index.

### Text rendering
* ARM9 loads at **0x02000000** (entry point 0x02000800). The older scripts in `analysis/` assume 0x02000800, so their absolute addresses are off by 0x800.
* Rendering uses NitroSystem's G2D text canvas on a BG layer:
  `FUN_02069E78` fetch string → `FUN_0200D13C` UTF-8 walk, `\n` → CRLF → `FUN_0200D084` canvas setup → `FUN_0200CF6C` draw (`NNS_G2dTextCanvasDrawText` at `FUN_02096260`). Fonts are NFTR, loaded by CPK ID in `FUN_0200CC78`.
* **Text direction comes from the font's NFTR glyph flags byte** (CGLP + 7), mapped in `FUN_0200CF6C` to a cursor vector:
  flags 3 (TBRL + ROT_90) → vertical for the player (tategaki); flags 2 (ROT_90) → horizontal (yokogaki).
  Main dialogue font **ID04387** (16×16, 3bpp, 1,561 glyphs) uses flags 3; the 9×9 UI fonts already use flags 2.
* **Dialogue rendering (speech balloons)** was confirmed with a RAM dump taken through melonDS' GDB stub. Each character is its own OBJ sprite:
  * `FUN_0200D638` parses the string: `$cNN` colour, `$wNNNNN` wait, literal `\n` line break, at most 3 lines.
  * `FUN_0200D864` lays it out: pen starts at (`x0`, `y0 − lineOffset`), with `x −= advance` per character; `lineOffset` comes from the table at `0x020CC0BC` (`[32] / [20,44] / [14,32,50]`).
  * `FUN_0200D35C` draws one glyph into an OBJ canvas with NitroSystem DrawText and returns `charWidth + 1`. Space and U+3000 use a fixed width of 15.
  * `FUN_0204723C` sets the start: `x0 = 256 − balloonX − T1`, `y0 = balloonY + T2`. T1/T2 are written by `FUN_020C1E4C` (side 0: 32, 68; side 1: 32, 84).
  * **The speech balloon is a BG tile layer, not a sprite.** `FUN_02047144` picks a map by balloon type (table at `0x020CF824`; type/2 → map, tiles, palette, e.g. type 13 → ID04781/04779/04780). For odd types it copies map rows 1–11 in reverse order with V-flip, then scrolls the layer by (`−((256 − balloonX) − 8·w)`, `−balloonY`). The old "balloon rect" patches at `0x02048D94` changed a 38×16 sprite in another set, not this balloon.
  * The font's direction flag only shifts the glyph inside its one-character canvas, so it can't change the text direction. Glyph bitmaps are stored rotated 90° clockwise.
* Fonts use per-glyph widths (CWDH), so proportional English works without code changes. ID04387 lacks most Latin letters, so they need to be added.

---

## Legacy scripts
`cpk_unpack.py`, `text_extractor.py`, `text_scanner.py`, the `build_*` / `reinsert_*` scripts, `analyze_text_engine.py` and `patch_horizontal_text.py` predate the findings above. They use the wrong CPK mapping or ARM9 base. In particular the ARM9 patches in `patch_horizontal_text.py` hit CRI table code and sprite constants, not the text engine. Don't use them for new builds.
