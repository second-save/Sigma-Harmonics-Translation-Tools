# Sigma Harmonics — CRI CPK / CRILayla (reverse via PyGhidra)

## Stack

The game does **not** implement custom CPK parsing. It embeds **CRI Middleware** for Nintendo DS:

| Component | ARM9 string / class |
|-----------|---------------------|
| CPK core | `CriCpkCore`, `CriFsManagerCpkCommon` |
| File reader | `CriFsReaderCpk` |
| Decompressor | `CriLosslessDecompLayla` |
| I/O | `CriFsIoNitro` |
| UTF tables | `@UTF1`, `@UTF2`, columns `FileSize`, `ExtractSize`, `DataL`, `DataH` |

Version banner in ROM: `CRI CPK Analyzer/NITRO Ver.0.97.00 Build:Feb 16 2008`.

## How compression is decided

From decompiled `FUN_02088bbc` (CPK file open) and `FUN_02089b78` (ITOC row parser):

1. **ITOC** stores per-file `FileSize` (bytes in archive) and `ExtractSize` (decompressed size).
2. If `ExtractSize == 0`, it is copied from `FileSize` → treated as **uncompressed**.
3. On open, the reader stores:
   - `entry+0x30` = `FileSize`
   - `entry+0x2c` = `ExtractSize`
   - `entry+0x38` = **compressed flag** = `(FileSize < ExtractSize)`

4. When the flag is set, `FUN_0208d00c` feeds data through `CriLosslessDecompLayla` (`FUN_0208eca0` → Layla core).

**Critical rule for patching:** for CRILayla files you must keep **`ExtractSize > FileSize`** in the ITOC. If you set `ExtractSize = FileSize` or shrink `ExtractSize` near the slot size, CRI skips decompression and interprets compressed bytes as raw data → loading stutter / broken text.

## On-disk Layla format

- Payload is **CRILayla-compressed** with the first 8 bytes zeroed in ROM (signature stripped).
- Never store raw translated bytes with a zero header — that is still the Layla “compressed” marker.

## Correct patch pipeline

For files where original `FileSize != ExtractSize`:

1. Reinsert English into decompressed binary.
2. `compressCRILAYLA(new_data)`.
3. If compressed size ≤ slot: write to ROM, zero first 8 bytes, pad with zeros to slot.
4. **Do not modify ITOC** (keep original `ExtractSize`).

For files already uncompressed in ITOC (`FileSize == ExtractSize`):

1. Write raw padded data (no header manipulation).
2. No ITOC change.

If recompressed data does not fit the slot → keep original Japanese blob for that ID.

## PyGhidra tooling

```bash
# one-time
brew install openjdk@21
python3 -m venv .venv && source .venv/bin/activate
pip install tools/ghidra/ghidra_11.3.1_PUBLIC/Ghidra/Features/PyGhidra/pypkg/dist/pyghidra-*.whl capstone

export JAVA_HOME=/opt/homebrew/opt/openjdk@21
export GHIDRA_INSTALL_DIR=$PWD/tools/ghidra/ghidra_11.3.1_PUBLIC

python analysis/pyghidra_analyze_cpk.py
python analysis/pyghidra_decompile_all_cri.py
python analysis/cri_static_analysis.py
```

Key outputs: `analysis/cpk_analysis.json`, `analysis/decompiled_cri/`, `analysis/cri_decompile_all.json`.

## Text engine (separate from CPK)

Horizontal layout patches target game code (`MesText`, `CutSceneTextWnd`, `C3DFontMake`) — see `patch_horizontal_text.py`. CPK stutter is independent of those ARM9 edits.
