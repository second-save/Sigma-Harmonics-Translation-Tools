"""Build CRILayla blobs that are safe for the game's in-place decoder and fill a slot exactly.

Why: CriFsReaderCpk decompresses in place (see layla_inplace.py) and takes the bitstream end
and raw prefix from the slot size (ITOC FileSize), not from the header. A blob smaller than
its slot can't simply be padded: zeros after it become the prefix; padding before the
bitstream pushes it up into memory the output overwrites. Instead we take hacktools'
compression, turn back-references into literals (starting with the part decoded first)
until the stream fills the slot, re-encode, and verify with the exact in-place model.
"""
import struct

from . import layla
from .layla_inplace import decode_inplace

LIT = 0


def _tokens(blob):
    """Decode a Layla blob into tokens: (0, byte) literal or (dist, length) back-reference.
    Tokens are in decode order (end of file first)."""
    src = bytes(blob)
    usize, hoff = struct.unpack_from("<II", src, 8)
    ip = hoff + 0x10 - 1
    pool = left = 0

    def bits(n):
        nonlocal pool, left, ip
        v = 0
        while n:
            if left == 0:
                pool = src[ip]; ip -= 1; left = 8
            t = min(left, n)
            v = (v << t) | ((pool >> (left - t)) & ((1 << t) - 1))
            left -= t; n -= t
        return v

    toks, done = [], 0
    while done < usize:
        if bits(1):
            dist = bits(13) + 3
            ln = 3
            for w in (2, 3, 5, 8):
                x = bits(w); ln += x
                if x != (1 << w) - 1:
                    break
            else:
                while True:
                    x = bits(8); ln += x
                    if x != 255:
                        break
            toks.append((dist, ln)); done += ln
        else:
            toks.append((LIT, bits(8))); done += 1
    return toks


def _cost(tok):
    if tok[0] == LIT:
        return 9
    v = tok[1] - 3
    if v < 3:
        return 16
    v -= 3
    if v < 7:
        return 19
    v -= 7
    if v < 31:
        return 24
    v -= 31
    return 24 + 8 * (v // 255 + 1)


def _encode(toks):
    out = bytearray()
    acc = nacc = 0

    def put(v, n):
        nonlocal acc, nacc
        acc = (acc << n) | v; nacc += n
        while nacc >= 8:
            nacc -= 8
            out.append((acc >> nacc) & 0xFF)
        acc &= (1 << nacc) - 1

    for kind, val in toks:
        if kind == LIT:
            put(0, 1); put(val, 8)
            continue
        put(1, 1); put(kind - 3, 13)
        v = val - 3
        if v < 3:
            put(v, 2); continue
        put(3, 2); v -= 3
        if v < 7:
            put(v, 3); continue
        put(7, 3); v -= 7
        if v < 31:
            put(v, 5); continue
        put(31, 5); v -= 31
        while v >= 255:
            put(255, 8); v -= 255
        put(v, 8)
    if nacc:
        out.append((acc << (8 - nacc)) & 0xFF)
    return bytes(reversed(out))     # decoder reads from the highest address down


def pack_for_slot(data, slot_size, max_gap=0x10, info=None):
    """Return a slot_size-byte blob (signature zeroed) that the game decodes to `data`, or None
    if the data doesn't compress small enough. If `info` is a dict, the unused gap between
    header and bitstream is stored in info["gap"]."""
    data = bytes(data)
    if len(data) <= 0x100:
        return None
    toks = _tokens(layla.compress(data))
    target_bits = (slot_size - 0x110) * 8
    bits = sum(_cost(t) for t in toks)
    if bits > target_bits:
        return None

    # reversed-file positions of each token, to expand back-references into literals
    # Token i produces rev[pos[i] : pos[i]+len]; a back-reference copies from pos[i]-dist.
    rev = data[0x100:][::-1]
    pos = []
    p = 0
    for t in toks:
        pos.append(p)
        p += 1 if t[0] == LIT else t[1]

    # Expand back-references into literals starting with the tokens decoded FIRST (end of the
    # file) until the stream fills the slot. In-place decoding starts with a large margin
    # (ExtractSize - FileSize + 0x100) between write and read pointers, so spending input early
    # is safe; padding the tokens decoded last would let the output overtake the input.
    out = []
    for i, t in enumerate(toks):
        if bits >= target_bits - 8 * max_gap or t[0] == LIT:
            out.append(t)
            continue
        dist, ln = t
        extra = 9 * ln - _cost(t)
        if bits + extra <= target_bits:
            out.extend((LIT, rev[pos[i] + k]) for k in range(ln))   # same bytes as the copy
            bits += extra
            continue
        # partial: first k bytes (decode order) as literals, the rest as a shorter copy
        best = None
        for k in range(1, ln - 2):
            tail = (dist, ln - k)
            nb = bits - _cost(t) + 9 * k + _cost(tail)
            if nb > target_bits:
                break
            best = (k, tail, nb)
        if best:
            k, tail, bits = best
            out.extend((LIT, rev[pos[i] + j]) for j in range(k))
            out.append(tail)
        else:
            out.append(t)
    toks = out

    stream = _encode(toks)
    gap = slot_size - 0x110 - len(stream)
    if gap < 0:
        return None
    blob = bytearray(0x10) + bytes(gap) + stream + data[:0x100]
    struct.pack_into("<II", blob, 8, len(data) - 0x100, slot_size - 0x110)
    blob = bytes(blob)
    if info is not None:
        info["gap"] = gap
    if decode_inplace(blob, len(data)) != data:
        raise RuntimeError(f"packed blob fails in-place verification (gap={gap})")
    return blob
