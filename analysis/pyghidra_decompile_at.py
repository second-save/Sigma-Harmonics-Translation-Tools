#!/usr/bin/env python3
"""Decompile specific functions by offset."""
import os
import sys

import pyghidra

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GHIDRA = os.path.join(ROOT, "tools", "ghidra", "ghidra_11.3.1_PUBLIC")
ARM9 = os.path.join(ROOT, "analysis", "arm9.bin")
LOAD = 0x02000800
OUT = os.path.join(ROOT, "analysis", "decompiled_cri")


def main():
    targets = [int(x, 0) for x in sys.argv[1:]] or [
        0x08ADA8,
        0x08ACF8,
        0x08DEC4,
        0x08DEFC,
        0x08DD88,
        0x08B6C0,
    ]
    pyghidra.start(install_dir=GHIDRA)
    from pyghidra import open_program
    from pyghidra.core import _analyze_program
    from ghidra.app.decompiler import DecompInterface

    os.makedirs(OUT, exist_ok=True)
    with open_program(
        ARM9,
        project_location=os.path.join(ROOT, "ghidra_workspace"),
        project_name="sigma_arm9",
        analyze=False,
        language="ARM:LE:32:v5",
        loader="ghidra.app.util.opinion.BinaryLoader",
    ) as flat:
        prog = flat.getCurrentProgram()
        af = prog.getAddressFactory().getDefaultAddressSpace()
        prog.setImageBase(af.getAddress(LOAD), True)
        _analyze_program(flat, prog)
        de = DecompInterface()
        de.openProgram(prog)
        fm = prog.getFunctionManager()
        for t in targets:
            fn = fm.getFunctionContaining(af.getAddress(LOAD + t))
            if fn is None:
                print(f"0x{t:X}: no function")
                continue
            r = de.decompileFunction(fn, 60, None)
            code = r.getDecompiledFunction().getC() if r.decompileCompleted() else None
            path = os.path.join(OUT, f"{fn.getName()}_0x{t:05X}.c")
            with open(path, "w", encoding="utf-8") as f:
                f.write(f"// entry 0x{fn.getEntryPoint().getOffset() - LOAD:X}\n\n{code}")
            print(f"Wrote {path}")


if __name__ == "__main__":
    main()
