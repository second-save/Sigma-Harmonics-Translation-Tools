#!/usr/bin/env python3
"""Dump all text tables from cpk_files/ into text/strings.csv.

Columns: File, Index, Japanese, English, Notes
Re-running keeps any English/Notes already present in the output (matched by File+Index),
so it is safe to run again after re-extracting.

Usage: python3 extract_text.py [cpk_files] [text/strings.csv]
"""
import csv
import os
import sys

from sigmatools import texttable

FIELDS = ["File", "Index", "Japanese", "English", "Notes"]


def main():
    src = sys.argv[1] if len(sys.argv) > 1 else "cpk_files"
    out = sys.argv[2] if len(sys.argv) > 2 else os.path.join("text", "strings.csv")

    existing = {}
    if os.path.exists(out):
        with open(out, encoding="utf-8", newline="") as f:
            for r in csv.DictReader(f):
                existing[(r["File"], r["Index"])] = r

    rows = []
    tables = 0
    for name in sorted(os.listdir(src)):
        if not name.endswith(".bin"):
            continue
        with open(os.path.join(src, name), "rb") as f:
            strings = texttable.parse(f.read())
        if strings is None:
            continue
        tables += 1
        fid = name[:-4]
        for i, s in enumerate(strings):
            old = existing.get((fid, str(i)), {})
            if old and old.get("Japanese") not in (None, s):
                print(f"warning: {fid}#{i} Japanese changed; keeping old English for review")
            rows.append({"File": fid, "Index": i, "Japanese": s,
                         "English": old.get("English", ""), "Notes": old.get("Notes", "")})

    os.makedirs(os.path.dirname(out) or ".", exist_ok=True)
    with open(out, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=FIELDS)
        w.writeheader()
        w.writerows(rows)
    done = sum(1 for r in rows if r["English"].strip())
    print(f"{tables} tables, {len(rows)} strings -> {out} ({done} translated)")


if __name__ == "__main__":
    main()
