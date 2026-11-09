"""data.cpk file table.

hacktools.cpk.readITOC lays files out as all DataL ids then all DataH ids. In this
game's CPK the data is stored in ascending ID order, so hacktools gives the wrong
offset for ~4700 of 8652 IDs. We reuse hacktools for the @UTF parsing and recompute
offsets ourselves; every compressed entry then has a consistent Layla header.
"""
import os
import struct
import tempfile
from collections import namedtuple

from hacktools import cpk as _hcpk

from . import layla

Entry = namedtuple("Entry", "id offset filesize extractsize")


def entries(cpk_path):
    """Return {id: Entry} with offsets relative to the start of data.cpk."""
    c = _hcpk.readCPK(cpk_path)
    files = [e for e in c.filetable if e.filetype == "FILE"]
    off = min(e.fileoffset for e in files)  # content offset (first file)
    align = c.align
    table = {}
    for e in sorted(files, key=lambda e: e.id):
        table[e.id] = Entry(e.id, off, e.filesize, e.extractsize)
        off += e.filesize
        if e.filesize % align:
            off += align - e.filesize % align
    return table


def is_compressed(entry):
    return entry.filesize != entry.extractsize


def read(fh, entry):
    """Read and (if needed) decompress one file from an open data.cpk handle."""
    fh.seek(entry.offset)
    raw = fh.read(entry.filesize)
    if is_compressed(entry) and raw[:8] == b"\0" * 8:
        return layla.decompress(raw)
    return raw


def rom_cpk_bounds(rom):
    """(start, end) of data.cpk inside the .nds image (file 0 in the FAT)."""
    fat = struct.unpack_from("<I", rom, 0x48)[0]
    return struct.unpack_from("<II", rom, fat)


def cpk_path_from_rom(rom_path):
    """Write the ROM's data.cpk to a temp file and return its path (caller deletes)."""
    with open(rom_path, "rb") as f:
        rom = f.read()
    start, end = rom_cpk_bounds(rom)
    fd, path = tempfile.mkstemp(suffix=".cpk")
    with os.fdopen(fd, "wb") as out:
        out.write(rom[start:end])
    return path
