"""Re-encode a tutorial GIF so it fits the device's flash.

Usage: python -I shrink_gif.py SRC DST [--colors N] [--step K]

- One global palette for the whole clip, no dithering: unchanged pixels stay
  identical between frames.
- Each frame stores only the rectangle that changed, without transparency:
  LVGL 9.5's GIF widget paints transparent pixels in the background colour
  instead of keeping the previous frame.
- Identical consecutive frames are merged (their durations add up).
- --step K keeps every K-th frame (K=2 halves the frame rate).
"""
import argparse
import struct

from PIL import Image, ImageChops


def lzw_encode(indices, min_code_size):
    """GIF-flavoured LZW: variable code width, clear code when the table is full."""
    clear = 1 << min_code_size
    eoi = clear + 1
    out = bytearray()
    bitbuf = 0
    bitcount = 0
    code_size = min_code_size + 1

    def emit(code):
        nonlocal bitbuf, bitcount
        bitbuf |= code << bitcount
        bitcount += code_size
        while bitcount >= 8:
            out.append(bitbuf & 0xFF)
            bitbuf >>= 8
            bitcount -= 8

    table = {}
    next_code = eoi + 1
    emit(clear)
    prefix = indices[0]
    for k in indices[1:]:
        key = (prefix, k)
        if key in table:
            prefix = table[key]
            continue
        emit(prefix)
        if next_code < 4096:
            table[key] = next_code
            next_code += 1
            if next_code > (1 << code_size) and code_size < 12:
                code_size += 1
        else:
            emit(clear)
            table.clear()
            next_code = eoi + 1
            code_size = min_code_size + 1
        prefix = k
    emit(prefix)
    emit(eoi)
    if bitcount:
        out.append(bitbuf & 0xFF)
    return bytes(out)


def sub_blocks(data):
    out = bytearray()
    for i in range(0, len(data), 255):
        chunk = data[i : i + 255]
        out.append(len(chunk))
        out += chunk
    out.append(0)
    return bytes(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("src")
    ap.add_argument("dst")
    ap.add_argument("--colors", type=int, default=128)
    ap.add_argument("--step", type=int, default=1)
    a = ap.parse_args()

    src = Image.open(a.src)
    frames, durations = [], []
    for i in range(src.n_frames):
        src.seek(i)
        d = src.info.get("duration", 40)
        if i % a.step == 0:
            frames.append(src.convert("RGB"))
            durations.append(d)
        else:
            durations[-1] += d
    w, h = frames[0].size

    # Palette from evenly spaced frames, so every scene is represented.
    sample = frames[:: max(1, len(frames) // 16)][:16]
    montage = Image.new("RGB", (w, h * len(sample)))
    for n, f in enumerate(sample):
        montage.paste(f, (0, h * n))
    colors = min(a.colors, 255)
    pal_img = montage.quantize(colors=colors, method=Image.Quantize.MEDIANCUT)
    pal = pal_img.getpalette()[: colors * 3]
    table_bits = max(1, (colors - 1).bit_length())
    table_len = 1 << table_bits
    transparent = 0
    pal += [0] * (table_len * 3 - len(pal))
    min_code = max(2, table_bits)

    quant = [f.quantize(palette=pal_img, dither=Image.Dither.NONE) for f in frames]

    # Merge identical consecutive frames.
    merged, merged_d = [quant[0]], [durations[0]]
    for q, d in zip(quant[1:], durations[1:]):
        if ImageChops.difference(q.convert("L"), merged[-1].convert("L")).getbbox() is None and \
                q.tobytes() == merged[-1].tobytes():
            merged_d[-1] += d
        else:
            merged.append(q)
            merged_d.append(d)

    out = bytearray(b"GIF89a")
    out += struct.pack("<HHBBB", w, h, 0x80 | 0x70 | (table_bits - 1), 0, 0)
    out += bytes(pal)
    out += b"\x21\xff\x0bNETSCAPE2.0\x03\x01\x00\x00\x00"  # loop forever

    prev = None
    for q, d in zip(merged, merged_d):
        cur = q.tobytes()
        if prev is None:
            x0, y0, x1, y1 = 0, 0, w, h
            idx = cur
            has_t = False
        else:
            diff = bytes(0 if a_ == b_ else 255 for a_, b_ in zip(cur, prev))
            x0, y0, x1, y1 = Image.frombytes("L", (w, h), diff).getbbox()
            idx = b"".join(cur[y * w + x0 : y * w + x1] for y in range(y0, y1))
            has_t = False
        delay = max(1, round(d / 10))
        # Graphic control: disposal 1 (keep), optional transparency.
        out += b"\x21\xf9\x04" + bytes([(1 << 2) | (1 if has_t else 0)])
        out += struct.pack("<HB", delay, transparent) + b"\x00"
        out += b"\x2c" + struct.pack("<HHHHB", x0, y0, x1 - x0, y1 - y0, 0)
        out.append(min_code)
        out += sub_blocks(lzw_encode(idx, min_code))
        prev = cur
    out += b"\x3b"
    open(a.dst, "wb").write(out)
    print(f"{a.dst}: {len(merged)} frames, {len(out) // 1024} KB")


if __name__ == "__main__":
    main()
