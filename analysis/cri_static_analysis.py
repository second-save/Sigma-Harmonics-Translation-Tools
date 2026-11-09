#!/usr/bin/env python3
"""
Deep static analysis of Sigma Harmonics CRI CPK path (capstone + rodata maps).
Complements PyGhidra when xrefs are sparse.
"""
import json
import os
import struct
import re

from capstone import Cs, CS_ARCH_ARM, CS_MODE_ARM, CS_MODE_THUMB

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ARM9 = os.path.join(ROOT, "analysis", "arm9.bin")
OUT = os.path.join(ROOT, "analysis", "cri_static_analysis.json")
LOAD = 0x02000800


def read_u32(data, off):
    return struct.unpack_from("<I", data, off)[0]


def find_ptr_refs(data, target_off):
    addr = LOAD + target_off
    pat = struct.pack("<I", addr)
    refs = []
    for i in range(0, len(data) - 3, 4):
        if data[i : i + 4] == pat:
            refs.append(i)
    return refs


def decode_bl_targets(data, start, end, base_addr=LOAD):
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    md.detail = True
    bls = []
    for insn in md.disasm(data[start:end], base_addr + start):
        if insn.mnemonic == "bl":
            bls.append(
                {
                    "from_off": insn.address - base_addr,
                    "to": hex(insn.operands[0].imm),
                    "to_off": insn.operands[0].imm - base_addr,
                }
            )
    return bls


def thumb_bls(data, start, end, base_addr=LOAD):
    md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
    bls = []
    for insn in md.disasm(data[start:end], base_addr + start + 1):
        if insn.mnemonic in ("bl", "blx"):
            if insn.operands:
                bls.append(
                    {
                        "from_off": insn.address - base_addr - 1,
                        "to_off": insn.operands[0].imm - base_addr,
                        "mnem": insn.mnemonic,
                    }
                )
    return bls


def main():
    data = open(ARM9, "rb").read()

    # CRI error strings cluster 0x0E2800-0x0E5600
    cri_strings = []
    cur = b""
    start = 0
    for i, b in enumerate(data):
        if 32 <= b < 127:
            if not cur:
                start = i
            cur += bytes([b])
        else:
            if len(cur) >= 6 and (
                b"Cri" in cur or b"Cpk" in cur or b"CPK" in cur or b"Layla" in cur
            ):
                cri_strings.append((start, cur.decode("ascii")))
            cur = b""

    key_symbols = {
        "CriLosslessDecompLayla": 0x0E5410,
        "CriFsDecompressor": 0x0E40C4,
        "CriFsReaderCpk": 0x0E3B1C,
        "CriCpkCore": 0x0E300C,
        "ExtractSize": 0x0E3F00,
        "FileSize": 0x0DE0F3,
        "DataL": 0x0E3F54,
        "DataH": 0x0E3F5C,
        "CpkBufItoc": 0x0E40A8,
        "data.cpk": 0x0CC072,
    }

    symbol_refs = {}
    for name, off in key_symbols.items():
        symbol_refs[name] = [hex(r) for r in find_ptr_refs(data, off)]

    # Typeinfo names (Itanium ABI)
    typeinfo = []
    for m in re.finditer(rb"\d+Cri\w+", data):
        off = m.start()
        refs = find_ptr_refs(data, off)
        if refs:
            typeinfo.append(
                {"name": m.group().decode(), "off": off, "refs": [hex(r) for r in refs]}
            )

    # UTF column names cluster
    utf_cols = {}
    for col in (b"FileSize", b"ExtractSize", b"FileOffset", b"ID", b"DataL", b"DataH", b"TocIndex"):
        off = data.find(col)
        if off >= 0:
            utf_cols[col.decode()] = {
                "off": off,
                "refs": [hex(r) for r in find_ptr_refs(data, off)],
            }

    # Find functions referencing CriCpkCore (known xref @0x87718)
    cpk_core_refs = find_ptr_refs(data, key_symbols["CriCpkCore"])
    cpk_funcs = {}
    for r in cpk_core_refs:
        # disassemble function containing ref
        fn_start = r
        while fn_start > 0:
            w = read_u32(data, fn_start - 4)
            if (w & 0xFFFF0000) == 0xE92D0000:  # push {..}
                break
            fn_start -= 4
            if r - fn_start > 0x200:
                break
        bls = decode_bl_targets(data, fn_start, min(fn_start + 0x200, len(data)))
        cpk_funcs[hex(fn_start)] = {
            "ref_at": hex(r),
            "bl_calls": bls[:20],
        }

    # Scan for zero-header check patterns: compare first word with 0
    # ldr rX, [rY]; cmp rX, #0 near calls to large functions
    zero_check_sites = []
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    # CRI code estimated 0x85000-0xC0000
    for insn in md.disasm(data[0x85000:0xC0000], LOAD + 0x85000):
        off = insn.address - LOAD
        if insn.mnemonic == "cmp" and "#0" in insn.op_str:
            # look ahead for bl within 8 insns
            window = data[off : off + 32]
            bls = decode_bl_targets(data, off, off + 32)
            if bls:
                zero_check_sites.append({"cmp_at": hex(off), "near_bl": bls})

    # Find Layla string area xrefs via substring search in code literals
    layla = key_symbols["CriLosslessDecompLayla"]
    layla_refs = find_ptr_refs(data, layla)
    # also search for pointer to "Layla" substring only
    layla_short = data.find(b"Layla")
    layla_short_refs = find_ptr_refs(data, layla_short)

    # Disassemble CriFsReaderCpk typeinfo ref function @0x8B468 area
    reader_ctor_area = 0x8B400
    reader_bls = decode_bl_targets(data, reader_ctor_area, reader_ctor_area + 0x300)
    reader_bls += thumb_bls(data, reader_ctor_area, reader_ctor_area + 0x300)

    # Map call graph from FUN_02087f04 (CriCpkCore ref)
    seed = 0x87704
    queue = [seed]
    seen = set()
    call_graph = {}
    while queue and len(seen) < 80:
        fn = queue.pop(0)
        if fn in seen:
            continue
        seen.add(fn)
        bls = decode_bl_targets(data, fn, min(fn + 0x400, len(data)))
        call_graph[hex(fn)] = bls[:15]
        for bl in bls:
            t = bl["to_off"]
            if 0x80000 <= t < 0xE0000 and t not in seen:
                queue.append(t)

    report = {
        "symbol_refs": symbol_refs,
        "typeinfo": typeinfo,
        "utf_columns": utf_cols,
        "cpk_core_funcs": cpk_funcs,
        "layla_refs": [hex(x) for x in layla_refs],
        "layla_short_refs": [hex(x) for x in layla_short_refs],
        "reader_ctor_bls": reader_bls[:40],
        "call_graph_from_87704": call_graph,
        "cri_string_count": len(cri_strings),
    }

    with open(OUT, "w", encoding="utf-8") as f:
        json.dump(report, f, indent=2)

    print(f"Wrote {OUT}")
    print("Symbol refs:")
    for k, v in symbol_refs.items():
        if v:
            print(f"  {k}: {v}")
    print(f"Typeinfo entries with refs: {len(typeinfo)}")
    for t in typeinfo[:10]:
        print(f"  {t['name']} refs={t['refs']}")
    print(f"Call graph nodes from 0x87704: {len(call_graph)}")


if __name__ == "__main__":
    main()
