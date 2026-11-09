"""Exact model of the game's CRI Layla decoding (ARM9 FUN_0208EF20 / FUN_0208F0B0).

CriFsReaderCpk decompresses IN PLACE: the FileSize-byte blob sits at the start of an
ExtractSize-byte buffer; the last 0x100 bytes (raw prefix) are saved, then the bitstream is
read backwards from buf+FileSize-0x100 while output is written backwards from
buf+ExtractSize down to buf+0x100. If the write pointer overtakes the read pointer, input is
destroyed before it's read -> corrupt file -> hang. hoff in the header is ignored.
"""


def decode_inplace(blob, extract_size):
    file_size = len(blob)
    buf = bytearray(max(file_size, extract_size))
    buf[:file_size] = blob
    prefix = bytes(buf[file_size - 0x100 : file_size])
    ip = file_size - 0x100          # next byte read is buf[ip-1]
    op = extract_size               # next byte written is buf[op-1]
    lo = 0x100
    acc = 0
    nb = 0                          # bits in accumulator (masked to 32 bits like the ARM code)
    M = 0xFFFFFFFF

    def refill():
        nonlocal acc, nb, ip
        while nb < 0x19:
            ip -= 1
            if ip < 0:
                raise ValueError("read before buffer start")
            if ip >= op:            # byte already overwritten by output
                raise ValueError(f"in-place overrun: read 0x{ip:X} after write ptr 0x{op:X}")
            acc = ((acc << 8) | buf[ip]) & M
            nb += 8

    def take(n):
        nonlocal nb
        v = (acc >> (nb - n)) & ((1 << n) - 1)
        nb -= n
        return v

    while op != lo:
        refill()
        if take(1) == 0:
            op -= 1
            buf[op] = take(8)
            continue
        dist = take(13) + 3
        ln = 3
        x = take(2)
        ln += x
        if x == 3:
            x = take(3); ln += x
            if x == 7:
                x = take(5); ln += x
                if x == 31:
                    refill(); x = take(8); ln += x
                    while x == 255:
                        refill(); x = take(8); ln += x
        src = op + dist
        for _ in range(ln):
            op -= 1
            src -= 1
            if op < lo:
                raise ValueError("output underflow")
            buf[op] = buf[src]
    buf[:0x100] = prefix
    return bytes(buf[:extract_size])
