#!/usr/bin/env python3
"""Query Ghidra xrefs for CRI rodata addresses."""
import os
import pyghidra

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GHIDRA_DIR = os.path.join(ROOT, "tools", "ghidra", "ghidra_11.3.1_PUBLIC")
PROJECT = os.path.join(ROOT, "ghidra_workspace")
ARM9 = os.path.join(ROOT, "analysis", "arm9.bin")
LOAD = 0x02000800

TARGETS = {
    "FileSize_col": 0x0E3EF4,
    "ExtractSize_col": 0x0E3F00,
    "DataL_col": 0x0E3F54,
    "DataH_col": 0x0E3F5C,
    "CpkBufItoc": 0x0E40A8,
    "CpkBufHeader": 0x0E4054,
    "CriLosslessDecompLayla": 0x0E5410,
    "CriFsReaderCpk_str": 0x0E3B1C,
    "CriCpkCore": 0x0E300C,
    "data.cpk": 0x0CC072,
    "CPK_not_supported": 0x0E3C94,
    "CPK_open_slow": 0x0E3C68,
    "not_found_in_cpk": 0x0E3BF4,
}


def main():
    pyghidra.start(install_dir=GHIDRA_DIR)
    from pyghidra import open_program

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
        ref_mgr = program.getReferenceManager()
        fm = program.getFunctionManager()

        for label, off in TARGETS.items():
            addr = af.getAddress(LOAD + off)
            it = ref_mgr.getReferencesTo(addr)
            refs = []
            while it.hasNext():
                r = it.next()
                fr = r.getFromAddress()
                fn = fm.getFunctionContaining(fr)
                refs.append(
                    {
                        "from": str(fr),
                        "from_off": hex(fr.getOffset() - LOAD),
                        "type": str(r.getReferenceType()),
                        "fn": fn.getName() if fn else None,
                        "fn_off": hex(fn.getEntryPoint().getOffset() - LOAD) if fn else None,
                    }
                )
            print(f"\n{label} @0x{off:X}: {len(refs)} xrefs")
            for x in refs[:12]:
                print(f"  {x['from_off']} {x['type']} in {x['fn']} ({x['fn_off']})")


if __name__ == "__main__":
    main()
