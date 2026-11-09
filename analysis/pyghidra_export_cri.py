#!/usr/bin/env python3
"""Export all Ghidra functions in CRI address range + resolve DAT strings."""
from __future__ import annotations

import json
import os
import re

import pyghidra

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GHIDRA_DIR = os.path.join(ROOT, "tools", "ghidra", "ghidra_11.3.1_PUBLIC")
PROJECT = os.path.join(ROOT, "ghidra_workspace")
ARM9_BIN = os.path.join(ROOT, "analysis", "arm9.bin")
OUT = os.path.join(ROOT, "analysis", "cri_functions.json")
LOAD = 0x02000800

CRI_RODATA_LO = 0x0C5000
CRI_RODATA_HI = 0x0E6000
CRI_CODE_LO = 0x085000
CRI_CODE_HI = 0x0C0000


def resolve_string(data, addr):
    off = addr - LOAD
    if 0 <= off < len(data):
        end = data.find(b"\x00", off)
        if end > off:
            s = data[off:end]
            if all(32 <= b < 127 or b in (9, 10, 13) for b in s[:80]):
                return s.decode("ascii", "replace")
    return None


def main():
    data = open(os.path.join(ROOT, "analysis", "arm9.bin"), "rb").read()
    launcher = pyghidra.start(install_dir=GHIDRA_DIR)
    del launcher

    from pyghidra import open_program
    from pyghidra.core import _analyze_program
    from ghidra.app.decompiler import DecompInterface

    with open_program(
        ARM9_BIN,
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

        func_mgr = program.getFunctionManager()
        decomp = DecompInterface()
        decomp.openProgram(program)

        functions = []
        it = func_mgr.getFunctions(True)
        while it.hasNext():
            fn = it.next()
            off = fn.getEntryPoint().getOffset() - LOAD
            if not (CRI_CODE_LO <= off <= CRI_CODE_HI):
                continue
            res = decomp.decompileFunction(fn, 30, None)
            code = res.getDecompiledFunction().getC() if res.decompileCompleted() else ""
            dats = sorted(set(re.findall(r"DAT_0([0-9a-fA-F]+)", code)))
            strings = []
            for d in dats:
                addr = int(d, 16)
                s = resolve_string(data, addr)
                if s and len(s) >= 4:
                    strings.append({"addr": hex(addr), "off": addr - LOAD, "text": s[:120]})
            score = 0
            blob = code + " ".join(x["text"] for x in strings)
            for kw in (
                "Cpk",
                "CPK",
                "Extract",
                "Decomp",
                "Layla",
                "CRIL",
                "UTF",
                "ITOC",
                "FileSize",
                "Reader",
                "Mount",
                "compress",
            ):
                if kw.lower() in blob.lower():
                    score += 1
            if score >= 1 or strings:
                functions.append(
                    {
                        "off": off,
                        "entry": hex(fn.getEntryPoint().getOffset()),
                        "name": fn.getName(),
                        "size": fn.getBody().getNumAddresses(),
                        "score": score,
                        "strings": strings[:8],
                        "code_preview": code[:1500],
                    }
                )

        functions.sort(key=lambda x: (-x["score"], -len(x["strings"])))
        with open(OUT, "w", encoding="utf-8") as f:
            json.dump(functions, f, indent=2)

        print(f"Exported {len(functions)} scored CRI functions -> {OUT}")
        for fn in functions[:25]:
            ss = [x["text"][:40] for x in fn["strings"][:2]]
            print(f"  0x{fn['off']:06X} score={fn['score']} {fn['name']} {ss}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
