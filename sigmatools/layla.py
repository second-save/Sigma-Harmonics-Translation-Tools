"""CRILAYLA (de)compression as used by Sigma Harmonics' data.cpk.

In the ROM the 8-byte "CRILAYLA" signature is zeroed. Layout of a blob:
    [0x00] signature (zeroed in ROM)     [0x08] u32 uncompressed size (excl. 0x100 prefix)
    [0x0C] u32 hoff                      [0x10 .. hoff+0x10) bitstream, read backwards
    [hoff+0x10 .. +0x100) first 0x100 bytes of the file, stored raw
"""
import struct
import subprocess
import sys

SIG = b"CRILAYLA"


def is_layla(blob):
    return blob[:8] in (SIG, b"\0" * 8) and len(blob) >= 0x110


def decompress(blob):
    src = bytes(blob)
    usize, hoff = struct.unpack_from("<II", src, 8)
    out = bytearray(usize + 0x100)
    out[0:0x100] = src[hoff + 0x10 : hoff + 0x110]
    ip = hoff + 0x10 - 1
    oend = 0x100 + usize - 1
    pool = left = done = 0

    def bits(n):
        nonlocal pool, left, ip
        v = 0
        while n:
            if left == 0:
                pool = src[ip]
                ip -= 1
                left = 8
            t = left if left < n else n
            v = (v << t) | ((pool >> (left - t)) & ((1 << t) - 1))
            left -= t
            n -= t
        return v

    while done < usize:
        if bits(1):
            boff = oend - done + bits(13) + 3
            ln = 3
            for width in (2, 3, 5, 8):
                x = bits(width)
                ln += x
                if x != (1 << width) - 1:
                    break
            else:
                while True:
                    x = bits(8)
                    ln += x
                    if x != 255:
                        break
            for i in range(ln):
                out[oend - done] = out[boff - i]
                done += 1
        else:
            out[oend - done] = bits(8)
            done += 1
    return bytes(out)


_COMPRESS = (
    "import sys;from hacktools import cmp_cri;"
    "sys.stdout.buffer.write(cmp_cri.compressCRILAYLA(sys.stdin.buffer.read()))"
)


def compress(data):
    """Compress with hacktools' C implementation (in a subprocess: it can segfault)."""
    r = subprocess.run([sys.executable, "-c", _COMPRESS], input=bytes(data),
                       capture_output=True, check=True)
    if r.stdout[:8] != SIG:
        raise RuntimeError("compressCRILAYLA returned unexpected data")
    return r.stdout

# For writing files back into the ROM use sigmatools.layla_pack.pack_for_slot: the game
# decompresses in place and needs the bitstream to fill the slot (see layla_inplace.py).
