#!/usr/bin/env python3
"""
Build Sigma Harmonics English patch ROM.

Pipeline:
  1. Reinsert English strings from CSVs into CPK binaries (in-place size limit)
  2. Patch data.cpk inside the ROM (no repack — preserves offsets)
  3. Patch ARM9 for horizontal text layout (newline X/Y swap)
"""
import csv
import hashlib
import os
import struct
import sys
import tempfile

from hacktools import cmp_cri, cpk as cpk_module

from patch_horizontal_text import ARM9_PATCHES, apply_patches

ROOT = os.path.dirname(os.path.abspath(__file__))
ORIG_ROM = os.path.join(
    ROOT,
    "2581 - Sigma Harmonics (J)(Independent)",
    "2581 - Sigma Harmonics (J)(Independent).nds",
)
OUTPUT_ROM = os.path.join(ROOT, "sigma_harmonics_en_patch.nds")
EXTRACTED_DIR = os.path.join(ROOT, "extracted_cpk")
MODIFIED_DIR = os.path.join(ROOT, "modified_cpk")
CSV_FILES = [
    os.path.join(ROOT, "dialogue_story.csv"),
    os.path.join(ROOT, "menu_ui.csv"),
    os.path.join(ROOT, "tutorials.csv"),
]


def remove_nul(stream):
    for line in stream:
        yield line.replace("\x00", "")


def load_translations():
    translations_by_file = {}
    file_types = {}
    for csv_path in CSV_FILES:
        if not os.path.exists(csv_path):
            print(f"Warning: missing {csv_path}")
            continue
        with open(csv_path, "r", encoding="utf-8", errors="replace") as f:
            reader = csv.DictReader(remove_nul(f))
            for row in reader:
                if not row.get("English", "").strip():
                    continue
                bin_name = row["File"]
                if not bin_name.endswith(".bin"):
                    bin_name += ".bin"
                file_types[bin_name] = row["Type"]
                translations_by_file.setdefault(bin_name, []).append(row)
    return translations_by_file, file_types


def reinsert_table(file_path, file_translations):
    with open(file_path, "rb") as f:
        data = f.read()

    first_off = struct.unpack("<I", data[0:4])[0]
    num_strings = first_off // 8
    entries = []
    for s in range(num_strings):
        ent_off = s * 8
        offset, length = struct.unpack("<II", data[ent_off : ent_off + 8])
        entries.append((offset, length))

    last_orig_offset = max(offset + length for offset, length in entries) if entries else first_off
    remaining_data = data[last_orig_offset:]
    new_data = bytearray(first_off)

    trans_map = {}
    for row in file_translations:
        if row["Index"].strip():
            trans_map[int(row["Index"])] = row

    for s in range(num_strings):
        orig_off, orig_len = entries[s]
        orig_bytes = data[orig_off : orig_off + orig_len]
        has_null = orig_bytes and orig_bytes[-1] == 0
        orig_bytes_key = orig_bytes[:-1] if has_null else orig_bytes

        encoding = "utf-8"
        try:
            orig_bytes_key.decode("utf-8")
        except UnicodeDecodeError:
            encoding = "utf-16-le"

        trans_row = trans_map.get(s)
        if trans_row and trans_row["English"].strip():
            trans_text = trans_row["English"].replace("\\n", "\n").replace("\\r", "\r")
            trans_bytes = trans_text.encode(encoding)
        else:
            trans_bytes = orig_bytes_key

        if has_null:
            trans_bytes = trans_bytes + b"\x00"

        new_offset = len(new_data)
        new_length = len(trans_bytes)
        new_data.extend(trans_bytes)
        struct.pack_into("<II", new_data, s * 8, new_offset, new_length)

    new_data.extend(remaining_data)
    return bytes(new_data)


def reinsert_robust(file_path, file_translations):
    with open(file_path, "rb") as f:
        data = bytearray(f.read())

    sorted_trans = sorted(
        file_translations, key=lambda r: int(r["Offset"], 16), reverse=True
    )

    for row in sorted_trans:
        offset = int(row["Offset"], 16)
        jp_text = row["Japanese"]
        en_text = row["English"]
        if not en_text.strip():
            continue

        orig_text_clean = jp_text.replace("\\n", "\n").replace("\\r", "\r")
        orig_bytes = orig_text_clean.encode("utf-8")
        orig_len = len(orig_bytes)
        file_slice = data[offset : offset + orig_len]
        if file_slice != orig_bytes:
            continue

        trans_text_clean = en_text.replace("\\n", "\n").replace("\\r", "\r")
        trans_bytes = trans_text_clean.encode("utf-8")

        is_null_terminated = (
            offset + orig_len < len(data) and data[offset + orig_len] == 0
        )
        if is_null_terminated:
            trans_bytes = trans_bytes + b"\x00"
            orig_len_with_null = orig_len + 1
        else:
            orig_len_with_null = orig_len

        if len(trans_bytes) > orig_len_with_null:
            return None

        data[offset : offset + orig_len_with_null] = trans_bytes

    return bytes(data)


def decompress_cpk_entry(cpk_path, entry):
    with open(cpk_path, "rb") as f:
        f.seek(entry.fileoffset)
        data = bytearray(f.read(entry.filesize))
    if data[:8] == b"\x00" * 8:
        data[:8] = b"CRILAYLA"
        return cmp_cri.decompressCRILAYLA(bytes(data))
    return bytes(data)


def load_original_bin(bin_name, cpk_path, id_to_entry):
    orig_path = os.path.join(EXTRACTED_DIR, bin_name)
    if os.path.exists(orig_path):
        with open(orig_path, "rb") as f:
            return f.read()
    try:
        file_id = int(bin_name.replace("ID", "").replace(".bin", ""))
    except ValueError:
        return None
    entry = id_to_entry.get(file_id)
    if entry is None:
        return None
    return decompress_cpk_entry(cpk_path, entry)


def build_modified_cpk(id_to_entry, cpk_path):
    """Reinsert translations; only keep files that fit their CPK slot."""
    os.makedirs(MODIFIED_DIR, exist_ok=True)
    translations_by_file, file_types = load_translations()
    print(f"\n[1] Reinserting translations ({len(translations_by_file)} files in CSV)...")

    written = 0
    skipped_overflow = 0
    skipped_missing = 0

    for bin_name, file_trans in sorted(translations_by_file.items()):
        orig_bytes = load_original_bin(bin_name, cpk_path, id_to_entry)
        if orig_bytes is None:
            skipped_missing += 1
            continue

        orig_path = os.path.join(EXTRACTED_DIR, bin_name)
        if not os.path.exists(EXTRACTED_DIR):
            os.makedirs(EXTRACTED_DIR, exist_ok=True)
        if not os.path.exists(orig_path):
            with open(orig_path, "wb") as f:
                f.write(orig_bytes)

        file_type = file_types.get(bin_name)
        if file_type == "Table":
            new_bytes = reinsert_table(orig_path, file_trans)
        elif file_type == "Robust":
            new_bytes = reinsert_robust(orig_path, file_trans)
        else:
            continue

        if new_bytes is None:
            skipped_overflow += 1
            continue

        try:
            file_id = int(bin_name.replace("ID", "").replace(".bin", ""))
        except ValueError:
            continue

        entry = id_to_entry.get(file_id)
        if entry and len(new_bytes) > entry.filesize:
            skipped_overflow += 1
            continue

        out_path = os.path.join(MODIFIED_DIR, bin_name)
        with open(out_path, "wb") as f:
            f.write(new_bytes)
        written += 1

    print(f"  Written: {written}")
    print(f"  Skipped (overflow): {skipped_overflow}")
    print(f"  Skipped (missing): {skipped_missing}")
    return written


def patch_rom_cpk(rom, modified_data, cpk_obj, cpk_rom_start, orig_cpk):
    id_to_entry = {e.id: e for e in cpk_obj.filetable if e.filetype == "FILE"}
    patched = 0
    truncated = 0
    reverted = 0

    for file_id, new_data in sorted(modified_data.items()):
        entry = id_to_entry.get(file_id)
        if entry is None:
            continue

        orig_size = entry.filesize
        rom_offset = cpk_rom_start + entry.fileoffset
        was_compressed = entry.filesize != entry.extractsize

        if was_compressed:
            # CRI Middleware (CriFsReaderCpk) marks a file compressed when
            # ITOC FileSize < ExtractSize. The Layla payload lives in the slot;
            # ExtractSize must stay at the original (large) value — never shrink
            # it to the new decompressed length or the engine skips decompression
            # and reads compressed bytes as raw data (stutter on New Game).
            comp = cmp_cri.compressCRILAYLA(new_data)
            if len(comp) > orig_size:
                reverted += 1
                continue
            write_data = bytearray(comp)
            if write_data[:8] == b"CRILAYLA":
                write_data[:8] = b"\x00" * 8
            if len(write_data) < orig_size:
                write_data.extend(b"\x00" * (orig_size - len(write_data)))
        else:
            if len(new_data) <= orig_size:
                write_data = bytearray(new_data + b"\x00" * (orig_size - len(new_data)))
            else:
                write_data = bytearray(new_data[:orig_size])
                truncated += 1

        rom[rom_offset : rom_offset + orig_size] = write_data
        patched += 1

    return patched, truncated, reverted


def main():
    print("=" * 60)
    print("Sigma Harmonics — English + Horizontal Layout Patch")
    print("=" * 60)

    if not os.path.exists(ORIG_ROM):
        print(f"Error: ROM not found: {ORIG_ROM}")
        return 1
    with open(ORIG_ROM, "rb") as f:
        rom = bytearray(f.read())

    fat_offset = struct.unpack_from("<I", rom, 0x48)[0]
    cpk_rom_start = struct.unpack_from("<I", rom, fat_offset)[0]
    cpk_rom_end = struct.unpack_from("<I", rom, fat_offset + 4)[0]
    orig_cpk = bytes(rom[cpk_rom_start:cpk_rom_end])

    with tempfile.NamedTemporaryFile(suffix=".cpk", delete=False) as tmp:
        cpk_temp = tmp.name
        tmp.write(orig_cpk)

    try:
        cpk_obj = cpk_module.readCPK(cpk_temp)
        id_to_entry = {e.id: e for e in cpk_obj.filetable if e.filetype == "FILE"}

        build_modified_cpk(id_to_entry, cpk_temp)

        print("\n[2] Patching CPK data inside ROM...")
        modified_data = {}
        for fname in os.listdir(MODIFIED_DIR):
            if not fname.endswith(".bin"):
                continue
            try:
                file_id = int(fname.replace("ID", "").replace(".bin", ""))
            except ValueError:
                continue
            with open(os.path.join(MODIFIED_DIR, fname), "rb") as f:
                modified_data[file_id] = f.read()
        print(f"  Loaded {len(modified_data)} modified binaries")

        patched, truncated, reverted = patch_rom_cpk(
            rom, modified_data, cpk_obj, cpk_rom_start, orig_cpk
        )
        print(f"  CPK files patched: {patched}")
        if reverted:
            print(f"  Reverted to Japanese (recompress overflow): {reverted}")
        if truncated:
            print(f"  Truncated (should be 0): {truncated}")
        print("  ITOC: unchanged (CRI requires ExtractSize > FileSize for Layla)")

        print("\n[3] Patching ARM9 horizontal text layout...")
        new_rom, applied, skipped = apply_patches(bytes(rom), ARM9_PATCHES)
        if skipped:
            for desc, reason in skipped:
                print(f"  SKIP {desc}: {reason}")
            return 1
        for p in applied:
            print(f"  + {p['desc']}")

        with open(OUTPUT_ROM, "wb") as f:
            f.write(new_rom)

        print(f"\n{'=' * 60}")
        print(f"Patch ROM: {OUTPUT_ROM}")
        print(f"MD5: {hashlib.md5(new_rom).hexdigest()}")
        print(f"{'=' * 60}")
        print("\nTest in DeSmuME or melonDS — hold the console sideways (book mode).")
        print("Known limits: fixed 13px char width; balloon graphics may need tile edits.")
        return 0
    finally:
        if os.path.exists(cpk_temp):
            os.remove(cpk_temp)


if __name__ == "__main__":
    sys.exit(main())
