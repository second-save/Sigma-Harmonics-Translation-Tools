#!/usr/bin/env python3
"""Import English translations from the minhnhattonthat/sigma-harmonics-en repo.

Reads their script/*.json files and merges English into our text/strings.csv,
only filling in empty English cells so we don't overwrite any hand-edited text.
Also classifies tables as dialogue vs menu based on their tables.json metadata.
"""
import csv
import json
import os
import sys
from pathlib import Path

PREV_REPO = Path("/tmp/sigma-harmonics-en")
STRINGS_CSV = Path("text/strings.csv")
META_JSON = PREV_REPO / "tools/tables.json"


def load_prev_translations():
    """{file_id: {index: english}} from all script/*.json files."""
    out = {}
    for p in sorted((PREV_REPO / "script").glob("*.json")):
        fid = int(p.stem)
        with open(p, encoding="utf-8") as f:
            rows = json.load(f)
        for r in rows:
            idx = int(r["id"].split(":")[1])
            en = r.get("en", "")
            if en:
                out.setdefault(fid, {})[idx] = en
    return out


def load_meta():
    """{file_id: {'form': 'dlg'|'ui', 'font': int, 'cell': int}}"""
    with open(META_JSON, encoding="utf-8") as f:
        return {int(k): v for k, v in json.load(f).items()}


def merge():
    prev = load_prev_translations()
    meta = load_meta()

    # Read existing CSV
    rows = []
    with open(STRINGS_CSV, encoding="utf-8", newline="") as f:
        reader = csv.DictReader(f)
        for r in reader:
            rows.append(r)

    filled = 0
    skipped = 0
    total_prev = 0
    for r in rows:
        fid = int(r["File"][2:])
        idx = int(r["Index"])
        en = prev.get(fid, {}).get(idx, "")
        total_prev += bool(en)
        if en and not r["English"].strip():
            r["English"] = en
            filled += 1
        elif en and r["English"].strip():
            skipped += 1

    # Write updated CSV
    with open(STRINGS_CSV, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["File", "Index", "Japanese", "English", "Notes"])
        w.writeheader()
        w.writerows(rows)

    print(f"Previous repo has {total_prev} translated strings.")
    print(f"Filled {filled} empty cells, skipped {skipped} already-filled cells.")

    # Emit classification for build_english.py
    dlg = {f"ID{k:05d}" for k, v in meta.items() if v["form"] == "dlg"}
    ui = {f"ID{k:05d}" for k, v in meta.items() if v["form"] == "ui"}
    print(f"\nDIALOGUE_TABLES = {repr(dlg)}")
    print(f"MENU_TABLES = {repr(ui)}")
    print(f"\nTotal tables: {len(meta)} ({len(dlg)} dialogue, {len(ui)} UI)")

    # Also write a simple TSV of classifications for manual review
    with open("text/table_types.tsv", "w", encoding="utf-8") as f:
        f.write("File\tType\tFont\tCell\n")
        for k, v in sorted(meta.items()):
            f.write(f"ID{k:05d}\t{v['form']}\t{v['font']}\t{v['cell']}\n")
    print("Wrote text/table_types.tsv")


if __name__ == "__main__":
    merge()
