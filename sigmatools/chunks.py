"""Chunk-glyph encoder for dialogue text.

Splits English text into multi-letter chunks that each fit within a 16 px cell.
Every unique chunk gets a glyph bitmap and a codepoint in the font.
Colour codes ($cNN) are passed through unchanged.
"""
import re
from collections import Counter
from PIL import Image, ImageDraw, ImageFont

CHUNK_MAX = 16          # max pixel width per chunk
SPACE_ADV = 4           # advance for a literal space
TTF = "font_STIXGeneral.ttf"
TTF_SIZE = 13


_font_obj = None
def _ttf():
    global _font_obj
    if _font_obj is None:
        _font_obj = ImageFont.truetype(TTF, TTF_SIZE, layout_engine=ImageFont.Layout.BASIC)
    return _font_obj


_char_cache = {}

def _char_width(c):
    """Pixel width of a single char (whole pixels)."""
    if c == ' ':
        return SPACE_ADV
    if c not in _char_cache:
        _char_cache[c] = round(_ttf().getlength(c))
    return _char_cache[c]


def chunk_width(s):
    """Total pixel width of string s."""
    return sum(_char_width(c) for c in s)


def greedy_chunks(text):
    """Split text into the longest pieces where each piece fits in CHUNK_MAX px."""
    out, i = [], 0
    while i < len(text):
        k = i + 1
        while k < len(text) and chunk_width(text[i:k + 1]) <= CHUNK_MAX:
            k += 1
        out.append(text[i:k])
        i = k
    return out


MARKUP = re.compile(r"(\$[cC]\d\d)")


def _parts(line):
    """Split a line into alternating (is_code, text) segments."""
    out, pos = [], 0
    for m in MARKUP.finditer(line):
        if m.start() > pos:
            out.append((False, line[pos:m.start()]))
        out.append((True, m.group()))
        pos = m.end()
    if pos < len(line):
        out.append((False, line[pos:]))
    return out


def build_vocabulary(texts):
    """Given a list of English strings (already wrapped), return chunk frequencies and singles.

    Returns (Counter of chunk -> count, set of single chars needed).
    """
    freq = Counter()
    singles = set()
    for t in texts:
        for ln in t.split("\\n"):
            for is_code, seg in _parts(ln):
                if is_code:
                    continue
                chunks = greedy_chunks(seg)
                freq.update(chunks)
                singles |= set(seg)
    return freq, singles


def greedy_encode(seg, code):
    """Encode a text segment greedily using available chunk->codepoint mapping.
    Falls back to single chars for chunks not in the map."""
    out, i = [], 0
    while i < len(seg):
        k = i + 1
        while k < len(seg) and seg[i:k + 1] in code and chunk_width(seg[i:k + 1]) <= CHUNK_MAX:
            k += 1
        out.append(chr(code[seg[i:k]]))
        i = k
    return ''.join(out)


def encode_line(line, code):
    """Encode a single wrapped line using chunk->codepoint mapping."""
    out = []
    for is_code, seg in _parts(line):
        if is_code:
            out.append(seg)
        else:
            out.append(greedy_encode(seg, code))
    return ''.join(out)


def encode_and_count(lines, code):
    """Encode lines and count actual glyph + line-break records.
    Returns (encoded_string, records)."""
    parts = []
    records = 0
    for line in lines:
        for is_code, seg in _parts(line):
            if is_code:
                parts.append(seg)
            else:
                i = 0
                while i < len(seg):
                    k = i + 1
                    while k < len(seg) and seg[i:k + 1] in code and chunk_width(seg[i:k + 1]) <= CHUNK_MAX:
                        k += 1
                    parts.append(chr(code[seg[i:k]]))
                    records += 1
                    i = k
        parts.append("\\n")
        records += 1          # line break consumes one record
    # remove trailing \n, and don't count last break
    if parts and parts[-1] == "\\n":
        parts.pop()
        records -= 1
    return ''.join(parts), records  # each line break consumes one record


def wrap_text(text, max_px):
    """Word-wrap text into lines fitting within max_px pixels.
    Keeps explicit \\n breaks."""
    lines = []
    for para in text.split("\\n"):
        words = para.split(' ')
        cur = ''
        for w in words:
            trial = w if not cur else cur + ' ' + w
            # Remove colour codes for width calculation
            clean = MARKUP.sub('', trial)
            if chunk_width(clean) <= max_px:
                cur = trial
            else:
                if cur:
                    lines.append(cur)
                cur = w
        if cur:
            lines.append(cur)
    return lines


def render_chunk_bitmap(chunk, cell_w, cell_h, base, bpp):
    """Render a chunk into a rotated glyph bitmap for the DS.

    Returns (bitmap_bytes, advance_pixels).
    """
    top = (1 << bpp) - 1
    adv = chunk_width(chunk)
    # Upright image: width = cell_h (hardware x), height = cell_w (hardware y)
    # We draw the text upright, then rotate 90° CW for storage.
    im = Image.new('L', (cell_h, cell_w), 0)
    draw = ImageDraw.Draw(im)
    x = 0
    for c in chunk:
        if c == ' ':
            x += SPACE_ADV
            continue
        draw.text((x, base), c, font=_ttf(), fill=255, anchor='ls')
        x += _char_width(c)

    # Rotate 90° CW: stored[y][x] = upright[cell_h - 1 - x][y]
    rows = [[round(im.getpixel((x, y)) * top / 255) for x in range(cell_h)]
            for y in range(cell_w)]
    # After rotation: new_h = cell_h, new_w = cell_w
    rot = [[0] * cell_w for _ in range(cell_h)]
    for y in range(cell_w):
        for x in range(cell_h):
            v = rows[y][x]
            if v:
                rot[x][cell_w - 1 - y] = v

    # Pack into bits
    bits = ''.join(f'{v:0{bpp}b}' for r in rot for v in r)
    bits += '0' * (-len(bits) % 8)
    size = (cell_w * cell_h * bpp) // 8
    bitmap = bytes(int(bits[i:i + 8], 2) for i in range(0, len(bits), 8)).ljust(size, b'\x00')[:size]
    return bitmap, adv
