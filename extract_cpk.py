#!/usr/bin/env python3
"""Extract every file from data.cpk with correct ID->offset mapping and decompression.

Usage: python3 extract_cpk.py [data.cpk | game.nds] [outdir]
Defaults: unpacked_rom/data/data.cpk -> cpk_files/
Replaces cpk_unpack.py, whose output (extracted_cpk/) is mislabelled for ~4700 IDs.
"""
import os
import sys
from multiprocessing import Pool

from sigmatools import cpk

_CPK = None


def _init(path):
    global _CPK
    _CPK = path


def _job(args):
    entry, outdir = args
    with open(_CPK, "rb") as f:
        data = cpk.read(f, entry)
    with open(os.path.join(outdir, f"ID{entry.id:05d}.bin"), "wb") as out:
        out.write(data)
    return entry.id, len(data) == entry.extractsize


def main():
    src = sys.argv[1] if len(sys.argv) > 1 else "unpacked_rom/data/data.cpk"
    outdir = sys.argv[2] if len(sys.argv) > 2 else "cpk_files"
    tmp = None
    if src.lower().endswith(".nds"):
        src = tmp = cpk.cpk_path_from_rom(src)
    try:
        table = cpk.entries(src)
        os.makedirs(outdir, exist_ok=True)
        print(f"Extracting {len(table)} files to {outdir}/ ...")
        with Pool(initializer=_init, initargs=(src,)) as pool:
            results = pool.map(_job, [(e, outdir) for e in table.values()], chunksize=8)
        bad = [i for i, ok in results if not ok]
        print(f"Done. {len(results) - len(bad)} files match ExtractSize, {len(bad)} don't.")
        if bad:
            print("Mismatched IDs:", bad[:20])
            return 1
        return 0
    finally:
        if tmp:
            os.remove(tmp)


if __name__ == "__main__":
    sys.exit(main())
