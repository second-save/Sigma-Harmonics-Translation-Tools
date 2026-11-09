#!/usr/bin/env python3
"""One-off: carry English from the old CSVs (dialogue_story/menu_ui/tutorials) into text/strings.csv.

The old CSVs were built from mislabelled files, so their File/Offset columns are unreliable.
We match on the Japanese text instead. Old rows whose Japanese doesn't exist in any real
string are mostly fragments of real lines; their translations are added to Notes as hints
on the lines that contain them. The rest go to text/unmatched_old_rows.csv.

Usage: python3 migrate_translations.py
"""
import csv
import os
from collections import defaultdict

OLD = ["dialogue_story.csv", "menu_ui.csv", "tutorials.csv"]
NEW = os.path.join("text", "strings.csv")
UNMATCHED = os.path.join("text", "unmatched_old_rows.csv")


def main():
    with open(NEW, encoding="utf-8", newline="") as f:
        rows = list(csv.DictReader(f))
        fields = list(rows[0].keys())
    by_jp = defaultdict(list)
    for r in rows:
        by_jp[r["Japanese"]].append(r)

    matched_old = filled = conflicts = 0
    unmatched = []
    for path in OLD:
        with open(path, encoding="utf-8", errors="replace", newline="") as f:
            for old in csv.DictReader(line.replace("\x00", "") for line in f):
                en = old.get("English", "").strip()
                if not en:
                    continue
                targets = by_jp.get(old["Japanese"])
                if not targets:
                    unmatched.append({**old, "Source": path})
                    continue
                matched_old += 1
                for r in targets:
                    if not r["English"]:
                        r["English"] = en
                        r["Notes"] = (r["Notes"] + " migrated").strip()
                        filled += 1
                    elif r["English"] != en:
                        conflicts += 1

    # Most unmatched rows are fragments of real lines (the old extractor read partly garbled
    # data). Attach them as hints on the untranslated lines that contain them.
    hinted = 0
    still_unmatched = []
    for old in unmatched:
        hits = [r for r in rows if old["Japanese"] in r["Japanese"]]
        if not hits:
            still_unmatched.append(old)
            continue
        if len(old["Japanese"]) < 4 or len(hits) > 5:
            continue  # too short/common to be a useful hint (e.g. "った")
        hint = f"hint: {old['Japanese']} = {old['English'].strip()}"
        for r in hits:
            if not r["English"] and hint not in r["Notes"]:
                r["Notes"] = f"{r['Notes']} | {hint}".strip(" |")
                hinted += 1
    unmatched = still_unmatched

    with open(NEW, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=fields)
        w.writeheader()
        w.writerows(rows)
    if unmatched:
        with open(UNMATCHED, "w", encoding="utf-8", newline="") as f:
            w = csv.DictWriter(f, fieldnames=list(unmatched[0].keys()))
            w.writeheader()
            w.writerows(unmatched)
    print(f"old translated rows matched: {matched_old}, new rows filled: {filled}, "
          f"conflicts left untouched: {conflicts}, fragment hints added: {hinted}, "
          f"unmatched old rows: {len(unmatched)} -> {UNMATCHED}")


if __name__ == "__main__":
    main()
