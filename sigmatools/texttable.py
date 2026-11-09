"""Text table format (337 files, e.g. ID03976).

    u32 offset[i], u32 length[i]   for i in range(n)   (n = offset[0] // 8)
    UTF-8 strings, each NUL-terminated (length includes the NUL), stored contiguously.

Inline markup: literal backslash-n (two bytes) = line break, $cNN = colour (00 resets).
The game copies a string into a 0x180-byte buffer, so encoded length incl. NUL must be <= 384.
"""
import re
import struct

MAX_BYTES = 0x180
_JP = re.compile("[぀-ヿ一-鿿]")


def parse(data, require_japanese=True):
    """Return list of strings (without NUL), or None if `data` isn't a text table."""
    if len(data) < 16:
        return None
    first = struct.unpack_from("<I", data, 0)[0]
    if not first or first % 8 or first >= len(data) or first // 8 > 5000:
        return None
    out = []
    expect = first
    for i in range(first // 8):
        off, ln = struct.unpack_from("<II", data, i * 8)
        if off != expect or ln == 0 or off + ln > len(data) or data[off + ln - 1] != 0:
            return None
        try:
            out.append(data[off : off + ln - 1].decode("utf-8"))
        except UnicodeDecodeError:
            return None
        expect = off + ln
    if expect != len(data):
        return None
    if require_japanese and not any(_JP.search(s) for s in out):
        return None
    return out


def build(strings):
    head = bytearray(8 * len(strings))
    body = bytearray()
    for i, s in enumerate(strings):
        enc = s.encode("utf-8") + b"\0"
        struct.pack_into("<II", head, i * 8, len(head) + len(body), len(enc))
        body += enc
    return bytes(head + body)
