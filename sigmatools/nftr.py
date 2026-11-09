import struct,sys
def parse(b):
    assert b[:4]==b"RTFN"
    hs=struct.unpack_from("<H",b,0xC)[0]
    # FINF
    o=hs; assert b[o:o+4]==b"FNIF"
    fsz=struct.unpack_from("<I",b,o+4)[0]
    ftype,height,unk,bw,bh,bwid,enc=struct.unpack_from("<BBHBBBB",b,o+8)
    cglp,cwdh,cmap=struct.unpack_from("<III",b,o+0x10)
    info=dict(height=height,default=(bw,bh,bwid),encoding=["UTF8","UTF16","SJIS","CP1252"][enc] if enc<4 else enc)
    c=cglp-8
    cw,ch,gsz,bl,mw,bpp,flags=struct.unpack_from("<BBHbBBB",b,c+8)
    info.update(cell=(cw,ch),glyph_bytes=gsz,bpp=bpp,flags=flags)
    nglyph=(struct.unpack_from("<I",b,c+4)[0]-0x10)//gsz
    info["glyphs"]=nglyph
    # CWDH
    w=cwdh-8; first,last=struct.unpack_from("<HH",b,w+8)
    widths=[struct.unpack_from("<bBB",b,w+0x10+3*i) for i in range(last-first+1)]
    info["widths_distinct"]=sorted(set(x[2] for x in widths))
    # CMAP
    cmapchars={}
    m=cmap
    while m and m<len(b):
        m8=m-8
        lo,hi,typ,nxt=struct.unpack_from("<HHHxxI",b,m8+8)
        if typ==0:
            off=struct.unpack_from("<H",b,m8+0x14)[0]
            for k in range(lo,hi+1): cmapchars[k]=off+k-lo
        elif typ==1:
            for k in range(lo,hi+1):
                g=struct.unpack_from("<H",b,m8+0x14+2*(k-lo))[0]
                if g!=0xFFFF: cmapchars[k]=g
        elif typ==2:
            n=struct.unpack_from("<H",b,m8+0x14)[0]
            for k in range(n):
                cc,g=struct.unpack_from("<HH",b,m8+0x16+4*k); cmapchars[cc]=g
        m=nxt
    info["mapped"]=len(cmapchars)
    return info,cmapchars,widths
def codes(x):
    """Return set of all mapped codepoints in an NFTR."""
    _, cmapchars, _ = parse(x)
    return set(cmapchars.keys())


def lookup(x, code):
    """Glyph index as the game finds it: the FIRST CMAP block whose range holds the code decides."""
    info, cmapchars, _ = parse(x)
    # Already parsed in cmapchars, but we need the first-match rule
    # Re-parse to follow the chain in order
    _, _, cmap = struct.unpack_from("<III", x, 0x20)
    p = cmap
    while p:
        m8 = p - 8
        lo, hi, typ, nxt = struct.unpack_from("<HHHxxI", x, m8 + 8)
        d = m8 + 0x14
        if lo <= code <= hi:
            if typ == 0:
                return struct.unpack_from("<H", x, d)[0] + code - lo
            if typ == 1:
                g, = struct.unpack_from("<H", x, d + 2 * (code - lo))
                return None if g == 0xFFFF else g
            for k in range(struct.unpack_from("<H", x, d)[0]):
                cc, g = struct.unpack_from("<HH", x, d + 2 + 4 * k)
                if cc == code:
                    return g
            return None
        p = nxt
    return None


if __name__=="__main__":
    for p in sys.argv[1:]:
        info,cm,w=parse(open(p,"rb").read())
        ks=sorted(cm)
        print(p.split("/")[-1],info)
        print("   sample chars:","".join(chr(k) for k in ks[:40]),"...", "".join(chr(k) for k in ks[-10:]))
