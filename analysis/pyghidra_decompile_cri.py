#!/usr/bin/env python3
"""Decompile targeted ARM9 functions via PyGhidra."""
from __future__ import annotations

import json
import os
import sys

import pyghidra

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GHIDRA_DIR = os.path.join(ROOT, "tools", "ghidra", "ghidra_11.3.1_PUBLIC")
PROJECT = os.path.join(ROOT, "ghidra_workspace")
ARM9_BIN = os.path.join(ROOT, "analysis", "arm9.bin")
OUT_DIR = os.path.join(ROOT, "analysis", "decompiled")
LOAD = 0x02000800

# Seed offsets from static analysis + known CRI hotspots
TARGETS = [
    0x087704,  # CriCpkCore ref
    0x087A54,
    0x088054,
    0x088654,  # CriFsManagerCpkCommon area
    0x089454,
    0x08AF04,  # CriFsReaderCpk mount/open
    0x08B204,
    0x08B454,
    0x08B468,  # typeinfo ref
    0x08BC204, # @UTF2 parser
    0x08BD74,  # @UTF1
    0x0BC204,
    0x0B553C,
    0x0B5604,
    0x0B5654,
    0x08EB48,  # error logger called everywhere
    0x088000,
    0x088200,
    0x088400,
    0x088600,
    0x088800,
    0x088A00,
    0x088C00,
    0x088E00,
    0x089000,
    0x089200,
    0x089400,
    0x089600,
    0x089800,
    0x089A00,
    0x089C00,
    0x089E00,
    0x08A000,
    0x08A200,
    0x08A400,
    0x08A600,
    0x08A800,
    0x08AA00,
    0x08AC00,
    0x08AE00,
    0x08B000,
    0x08B200,
    0x08B400,
    0x08B600,
    0x08B800,
    0x08BA00,
    0x08BC00,
    0x08BE00,
]


def decompile_at(program, off):
    from ghidra.app.decompiler import DecompInterface

    af = program.getAddressFactory().getDefaultAddressSpace()
    addr = af.getAddress(LOAD + off)
    fn = program.getFunctionManager().getFunctionContaining(addr)
    if fn is None:
        fn = program.getFunctionManager().getFunctionAt(addr)
    if fn is None:
        return None, None
    decomp = DecompInterface()
    decomp.openProgram(program)
    res = decomp.decompileFunction(fn, 60, None)
    if res.decompileCompleted():
        return fn.getName(), res.getDecompiledFunction().getC()
    return fn.getName(), None


def main():
    os.makedirs(OUT_DIR, exist_ok=True)
    launcher = pyghidra.start(install_dir=GHIDRA_DIR)
    del launcher

    from pyghidra import open_program
    from pyghidra.core import _analyze_program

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

        results = {}
        hits = []
        for off in TARGETS:
            name, code = decompile_at(program, off)
            key = f"0x{off:06X}"
            if code:
                results[key] = {"name": name, "code": code}
                path = os.path.join(OUT_DIR, f"FUN_{off:06X}.c")
                with open(path, "w", encoding="utf-8") as f:
                    f.write(f"// {name} @ 0x{off:06X}\n\n{code}")
                if any(
                    k in code
                    for k in (
                        "Extract",
                        "Decomp",
                        "Layla",
                        "CRIL",
                        "compress",
                        "Cpk",
                        "ITOC",
                        "UTF",
                        "FileSize",
                        "Read",
                    )
                ):
                    hits.append(key)

        index = os.path.join(OUT_DIR, "index.json")
        with open(index, "w", encoding="utf-8") as f:
            json.dump({"decompiled": list(results.keys()), "keyword_hits": hits}, f, indent=2)

        print(f"Decompiled {len(results)} functions -> {OUT_DIR}")
        print(f"Keyword hits: {len(hits)}")
        for h in hits:
            print(f"  {h} ({results[h]['name']})")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
