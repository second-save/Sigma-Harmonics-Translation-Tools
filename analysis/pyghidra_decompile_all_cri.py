#!/usr/bin/env python3
"""Decompile all Ghidra functions in CRI CPK module and resolve CRI error strings."""
from __future__ import annotations

import json
import os
import re
import struct

import pyghidra

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GHIDRA_DIR = os.path.join(ROOT, "tools", "ghidra", "ghidra_11.3.1_PUBLIC")
PROJECT = os.path.join(ROOT, "ghidra_workspace")
ARM9 = os.path.join(ROOT, "analysis", "arm9.bin")
OUT = os.path.join(ROOT, "analysis", "cri_decompile_all.json")
OUT_DIR = os.path.join(ROOT, "analysis", "decompiled_cri")
LOAD = 0x02000800
CODE_LO, CODE_HI = 0x087000, 0x091000


def resolve_dat(data, addr):
    off = addr - LOAD
    if not (0 <= off < len(data)):
        return None
    end = data.find(b"\x00", off)
    s = data[off:end]
    if len(s) >= 4 and all(32 <= b < 127 for b in s[:100]):
        return s.decode("ascii")
    p = struct.unpack_from("<I", data, off)[0]
    if LOAD <= p < LOAD + len(data):
        s2 = data[p - LOAD : p - LOAD + 120].split(b"\x00")[0]
        if len(s2) >= 4 and all(32 <= b < 127 for b in s2[:100]):
            return s2.decode("ascii")
    return None


def score_code(code, resolved):
    blob = code + "\n".join(resolved)
    keys = [
        "ExtractSize",
        "FileSize",
        "Decomp",
        "Layla",
        "CRIL",
        "Cpk",
        "CPK",
        "ITOC",
        "DataL",
        "DataH",
        "ReaderCpk",
        "compress",
        "mount",
        "GetFileSize",
    ]
    return sum(1 for k in keys if k.lower() in blob.lower())


def main():
    data = open(ARM9, "rb").read()
    os.makedirs(OUT_DIR, exist_ok=True)
    pyghidra.start(install_dir=GHIDRA_DIR)
    from pyghidra import open_program
    from pyghidra.core import _analyze_program
    from ghidra.app.decompiler import DecompInterface

    with open_program(
        ARM9,
        project_location=PROJECT,
        project_name="sigma_arm9",
        analyze=False,
        language="ARM:LE:32:v5",
        loader="ghidra.app.util.opinion.BinaryLoader",
    ) as flat_api:
        program = flat_api.getCurrentProgram()
        af = program.getAddressFactory().getDefaultAddressSpace()
        program.setImageBase(af.getAddress(LOAD), True)
        _analyze_program(flat_api, program)

        decomp = DecompInterface()
        decomp.openProgram(program)
        func_mgr = program.getFunctionManager()

        rows = []
        it = func_mgr.getFunctions(True)
        while it.hasNext():
            fn = it.next()
            off = fn.getEntryPoint().getOffset() - LOAD
            if not (CODE_LO <= off <= CODE_HI):
                continue
            res = decomp.decompileFunction(fn, 20, None)
            if not res.decompileCompleted():
                continue
            code = res.getDecompiledFunction().getC()
            dats = sorted(set(re.findall(r"DAT_0([0-9a-fA-F]+)", code)))
            resolved = []
            for d in dats:
                s = resolve_dat(data, int(d, 16))
                if s:
                    resolved.append(s)
            sc = score_code(code, resolved)
            if sc == 0:
                continue
            row = {
                "off": off,
                "name": fn.getName(),
                "score": sc,
                "strings": resolved[:12],
                "code": code,
            }
            rows.append(row)
            with open(os.path.join(OUT_DIR, f"FUN_{off:06X}.c"), "w", encoding="utf-8") as f:
                f.write(f"// strings: {resolved[:4]}\n\n{code}")

        rows.sort(key=lambda r: (-r["score"], r["off"]))
        with open(OUT, "w", encoding="utf-8") as f:
            json.dump(rows, f, indent=2)

        print(f"Scored {len(rows)} CRI functions")
        for r in rows[:30]:
            print(f"  0x{r['off']:06X} score={r['score']} {r['strings'][:2]}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
