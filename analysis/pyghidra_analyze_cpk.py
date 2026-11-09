#!/usr/bin/env python3
#@runtime PyGhidra
"""
PyGhidra analysis: Sigma Harmonics ARM9 CPK / CRILayla loading path.

Loads analysis/arm9.bin as ARM9 (0x02000800) and maps CRI Middleware symbols.
"""
from __future__ import annotations

import json
import os
import sys

import pyghidra

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GHIDRA_DIR = os.path.join(ROOT, "tools", "ghidra", "ghidra_11.3.1_PUBLIC")
ARM9_BIN = os.path.join(ROOT, "analysis", "arm9.bin")
OUT_JSON = os.path.join(ROOT, "analysis", "cpk_analysis.json")
LOAD_ADDR = 0x02000800

# Known ARM9 string offsets (file offset in arm9.bin)
CRI_STRINGS = {
    "CriLosslessDecompLayla": 0x0E5410,
    "CriFsDecompressor": 0x0E40C4,
    "CriFsReaderCpk": 0x0E3B1C,
    "CriCpkCore": 0x0E300C,
    "ExtractSize": 0x0E3F00,
    "FileSize": 0x0DE0F3,
    "CpkBufItoc": 0x0E40A8,
    "CpkBufToc": 0x0E408C,
    "CpkBufHeader": 0x0E4054,
    "data.cpk": 0x0CC072,
    "CRI CPK Analyzer": 0x0C5A45,
    "@UTF1": 0x0E5520,
    "@UTF2": 0x0E5580,
    "MesText": 0x0D1C3C,
    "CutSceneTextWnd": 0x0D1C64,
    "C3DFontMake": 0x0D9864,
}


def _define_string(mem, addr, label):
    from ghidra.program.model.data import StringDataType, TerminatedStringDataType

    try:
        mem.createLabel(addr, label, True)
    except Exception:
        pass
    try:
        mem.clearCodeUnits(addr, addr.add(64), False)
        mem.createData(addr, TerminatedStringDataType(), -1)
    except Exception:
        pass


def _refs_to(program, addr):
    from ghidra.program.model.symbol import RefType

    refs = []
    ref_mgr = program.getReferenceManager()
    it = ref_mgr.getReferencesTo(addr)
    while it.hasNext():
        r = it.next()
        from_addr = r.getFromAddress()
        fn = program.getFunctionManager().getFunctionContaining(from_addr)
        refs.append(
            {
                "from": str(from_addr),
                "from_off": from_addr.getOffset() - LOAD_ADDR,
                "type": str(r.getReferenceType()),
                "function": fn.getName() if fn else None,
                "func_entry": str(fn.getEntryPoint()) if fn else None,
                "func_entry_off": (fn.getEntryPoint().getOffset() - LOAD_ADDR) if fn else None,
            }
        )
    return refs


def _decompile_func(program, func):
    from ghidra.app.decompiler import DecompInterface

    if func is None:
        return None
    decomp = DecompInterface()
    decomp.openProgram(program)
    result = decomp.decompileFunction(func, 30, None)
    if result.decompileCompleted():
        return result.getDecompiledFunction().getC()
    return None


def main():
    if not os.path.exists(ARM9_BIN):
        print(f"Missing {ARM9_BIN}", file=sys.stderr)
        return 1

    launcher = pyghidra.start(install_dir=GHIDRA_DIR)
    del launcher

    from pyghidra import open_program

    project_dir = os.path.join(ROOT, "ghidra_workspace")
    os.makedirs(project_dir, exist_ok=True)

    with open_program(
        ARM9_BIN,
        project_location=project_dir,
        project_name="sigma_arm9",
        analyze=False,
        language="ARM:LE:32:v5",
        loader="ghidra.app.util.opinion.BinaryLoader",
    ) as flat_api:
        program = flat_api.getCurrentProgram()
        af = program.getAddressFactory().getDefaultAddressSpace()
        program.setImageBase(af.getAddress(LOAD_ADDR), True)

        from pyghidra.core import _analyze_program

        _analyze_program(flat_api, program)

        mem = program.getListing()
        func_mgr = program.getFunctionManager()

        # Label CRI strings
        for label, off in CRI_STRINGS.items():
            _define_string(mem, af.getAddress(LOAD_ADDR + off), label)

        report = {"strings": {}, "functions": {}, "decompile": {}}

        af = program.getAddressFactory().getDefaultAddressSpace()
        for label, off in CRI_STRINGS.items():
            addr = af.getAddress(LOAD_ADDR + off)
            refs = _refs_to(program, addr)
            report["strings"][label] = {
                "offset": off,
                "address": hex(LOAD_ADDR + off),
                "xref_count": len(refs),
                "xrefs": refs[:30],
            }

        # Collect unique functions touching CPK path
        cpk_funcs = {}
        for label in (
            "CriLosslessDecompLayla",
            "CriFsDecompressor",
            "CriFsReaderCpk",
            "CriCpkCore",
            "ExtractSize",
            "CpkBufItoc",
        ):
            for ref in report["strings"].get(label, {}).get("xrefs", []):
                fe = ref.get("func_entry_off")
                if fe is None:
                    continue
                fn = func_mgr.getFunctionAt(af.getAddress(LOAD_ADDR + fe))
                if fn and fe not in cpk_funcs:
                    cpk_funcs[fe] = fn

        for off, fn in sorted(cpk_funcs.items()):
            body = fn.getBody()
            report["functions"][hex(off)] = {
                "name": fn.getName(),
                "entry": hex(fn.getEntryPoint().getOffset()),
                "size": body.getNumAddresses(),
            }
            c = _decompile_func(program, fn)
            if c:
                report["decompile"][hex(off)] = c[:8000]

        # Search defined functions whose names contain Cri/Cpk
        named = []
        it = func_mgr.getFunctions(True)
        while it.hasNext():
            fn = it.next()
            n = fn.getName()
            if any(k in n for k in ("Cri", "Cpk", "Layla", "Decomp", "UTF")):
                off = fn.getEntryPoint().getOffset() - LOAD_ADDR
                named.append({"name": n, "offset": off, "entry": hex(fn.getEntryPoint().getOffset())})
        report["named_cri_functions"] = named[:200]

        # Scan for immediate CRILAYLA magic (unlikely) and 'Layla' constructor refs
        listing = program.getListing()
        layla_ctor_refs = report["strings"]["CriLosslessDecompLayla"]["xrefs"]

        with open(OUT_JSON, "w", encoding="utf-8") as f:
            json.dump(report, f, indent=2)

        print(f"Wrote {OUT_JSON}")
        print(f"CriLosslessDecompLayla xrefs: {len(layla_ctor_refs)}")
        for label in CRI_STRINGS:
            n = report["strings"][label]["xref_count"]
            if n:
                print(f"  {label}: {n} xrefs")
        print(f"CPK-related functions decompiled: {len(report['decompile'])}")
        print(f"Named CRI functions: {len(named)}")

    return 0


if __name__ == "__main__":
    raise SystemExit(main())
