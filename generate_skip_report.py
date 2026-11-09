#!/usr/bin/env python3
"""Generate a report of all skipped strings from the last build."""
import csv
import re
import sys

# Run build_english.py and capture stderr/stdout
import subprocess

result = subprocess.run([sys.executable, "build_english.py"], capture_output=True, text=True)

# Parse skipped strings
skipped = []
for line in result.stderr.split('\n') + result.stdout.split('\n'):
    # "SKIPPED ID03976#833: 'As its form...': 62 chars"
    m = re.match(r"  SKIPPED (ID\d+)#(\d+): (.+): (.+)", line)
    if m:
        skipped.append((m.group(1), m.group(2), m.group(3), m.group(4)))

# Parse skipped tables
skipped_tables = []
in_skipped = False
for line in result.stderr.split('\n') + result.stdout.split('\n'):
    if "skipped tables" in line:
        in_skipped = True
        continue
    if in_skipped and line.startswith("    "):
        skipped_tables.append(line.strip())
    elif in_skipped and not line.startswith("    "):
        in_skipped = False

with open("text/skipped_strings.csv", "w", encoding="utf-8", newline="") as f:
    w = csv.writer(f)
    w.writerow(["File", "Index", "English", "Reason"])
    for fid, idx, en, reason in skipped:
        w.writerow([fid, idx, en, reason])

with open("text/skipped_tables.txt", "w", encoding="utf-8") as f:
    f.write("Skipped tables (too large for slot or compression failure):\n")
    for t in skipped_tables:
        f.write(t + "\n")

print(f"Wrote {len(skipped)} skipped strings to text/skipped_strings.csv")
print(f"Wrote {len(skipped_tables)} skipped tables to text/skipped_tables.txt")
