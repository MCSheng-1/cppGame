# -*- coding: utf-8 -*-
"""
MCS_cppGame 图标资源生成器
输出：
  assets/icon.png            512 px 主图（README / 文档用）
  assets/icon.ico            多尺寸图标（16/20/24/32/40/48/64/128/256，嵌入 exe）
  assets/social-preview.png  1280x640（GitHub 社交预览）
小尺寸自动降级：>=64 全细节，32~48 去角标，<=24 只留棋子圆盘。
"""
import os, struct, io
import numpy as np
from PIL import Image, ImageDraw, ImageFont, ImageFilter, ImageChops

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "assets")
os.makedirs(ASSETS, exist_ok=True)
N = 2048

C = dict(
    bg_top="#1D2A4D", bg_bot="#0A1020",
    white="#F6F8FD", red="#D8352F", amber="#F2B33D",
    cream="#F8F1E2", ink="#0B1122",
    tile_a="#2B3A61", tile_b="#22304F",
)
FONTS = {"sym": r"C:\Windows\Fonts\seguisym.ttf",
         "bold": r"C:\Windows\Fonts\segoeuib.ttf",
         "hei": r"C:\Windows\Fonts\simhei.ttf",
         "msyh": r"C:\Windows\Fonts\msyh.ttc",
         "msyhbd": r"C:\Windows\Fonts\msyhbd.ttc"}
_cache = {}


def font(key, size):
    k = (key, int(size))
    if k not in _cache:
        _cache[k] = ImageFont.truetype(FONTS[key], int(size))
    return _cache[k]


def glyph(char, fill, target_h, font_key="sym"):
    probe = font(font_key, 400)
    l, t, r, b = probe.getbbox(char, anchor="lt")
    big = font(font_key, int(400 * target_h / max(1, b - t)))
    img = Image.new("RGBA", (big.size * 3, big.size * 3), (0, 0, 0, 0))
    ImageDraw.Draw(img).text((big.size, big.size), char, font=big, fill=fill)
    img = img.crop(img.getbbox())
    w = max(1, round(img.width * target_h / img.height))
    return img.resize((w, target_h), Image.LANCZOS)


def paste_center(img, layer, cx, cy):
    img.alpha_composite(layer, (int(cx - layer.width / 2), int(cy - layer.height / 2)))


def vgrad(w, h, top, bot):
    a = np.array([int(top[i:i+2], 16) for i in (1, 3, 5)], dtype=float)
    b = np.array([int(bot[i:i+2], 16) for i in (1, 3, 5)], dtype=float)
    t = np.linspace(0, 1, h)[:, None, None]
    arr = (a[None, None, :] * (1 - t) + b[None, None, :] * t).astype(np.uint8)
    arr = np.repeat(arr, w, axis=1)
    return Image.fromarray(arr, "RGB").convert("RGBA")


def squircle_mask(n, r=0.225):
    m = Image.new("L", (n, n), 0)
    ImageDraw.Draw(m).rounded_rectangle([0, 0, n - 1, n - 1], radius=int(n * r), fill=255)
    return m


def base_canvas(n, r=0.225):
    m = squircle_mask(n, r)
    img = vgrad(n, n, C["bg_top"], C["bg_bot"])
    img.putalpha(m)
    glow = Image.new("L", (n, n), 0)
    ImageDraw.Draw(glow).ellipse([-n * 0.3, -n * 0.9, n * 1.3, n * 0.5], fill=32)
    glow = glow.filter(ImageFilter.GaussianBlur(n * 0.09))
    w = Image.new("RGBA", (n, n), (255, 255, 255, 0))
    w.putalpha(glow)
    out = Image.alpha_composite(img, w)
    out.putalpha(m)
    ImageDraw.Draw(out).rounded_rectangle(
        [n * 0.006, n * 0.006, n * 0.994, n * 0.994], radius=int(n * r),
        outline=(255, 255, 255, 26), width=max(2, int(n * 0.004)))
    return out


def draw_disc(img, n, cx, cy, r, ring_w=0.072):
    d = ImageDraw.Draw(img)
    d.ellipse([cx - r * 1.04, cy - r * 1.04, cx + r * 1.04, cy + r * 1.04], fill=(0, 0, 0, 78))
    d.ellipse([cx - r, cy - r, cx + r, cy + r], fill=C["cream"])
    d.ellipse([cx - r, cy - r, cx + r, cy + r], outline=C["red"], width=max(2, int(r * ring_w)))
    d.ellipse([cx - r * 0.912, cy - r * 0.912, cx + r * 0.912, cy + r * 0.912],
              outline=C["red"], width=max(1, int(r * 0.026)))
    paste_center(img, glyph("\u5c07", C["red"], int(r * 1.04), "hei"), cx, cy + r * 0.015)


def draw_flag(img, n, cx, cy, h):
    d = ImageDraw.Draw(img)
    w = h * 0.11
    top = cy - h * 0.50
    d.rounded_rectangle([cx - w / 2, top, cx + w / 2, cy + h * 0.46], radius=w / 2, fill=C["white"])
    d.polygon([(cx + w * 0.1, top + h * 0.02), (cx + h * 0.56, top + h * 0.19),
               (cx + w * 0.1, top + h * 0.36)], fill=C["red"])


def grid_tiles(img, n, x0, y0, tile, gap, dim=0.85):
    d = ImageDraw.Draw(img)
    for r in range(3):
        for c in range(3):
            x, y = x0 + c * (tile + gap), y0 + r * (tile + gap)
            base = C["tile_a"] if (r + c) % 2 == 0 else C["tile_b"]
            rgb = tuple(int(int(base[i:i+2], 16) * dim + 10) for i in (1, 3, 5))
            d.rounded_rectangle([x, y, x + tile, y + tile], radius=int(n * 0.026), fill=rgb)


def render(level, n=N):
    """level: 'full' | 'mid' | 'mini'"""
    img = base_canvas(n)
    if level == "mini":
        draw_disc(img, n, n * 0.5, n * 0.5, n * 0.335)
        return img
    tile, gap = n * 0.222, n * 0.040
    span = tile * 3 + gap * 2
    x0, y0 = (n - span) / 2, (n - span) / 2
    grid_tiles(img, n, x0, y0, tile, gap)
    if level == "mid":
        draw_disc(img, n, n * 0.5, n * 0.5, n * 0.205)
        return img
    draw_flag(img, n, x0 + 2 * (tile + gap) + tile * 0.52, y0 + tile * 0.50, tile * 0.58)
    paste_center(img, glyph("\u2660", C["white"], int(tile * 0.50)),
                 x0 + tile * 0.5, y0 + 2 * (tile + gap) + tile * 0.50)
    draw_disc(img, n, n * 0.5, n * 0.5, n * 0.200)
    img.putalpha(ImageChops.multiply(img.getchannel("A"), squircle_mask(n)))
    return img


def level_for(px):
    return "full" if px >= 64 else ("mid" if px >= 32 else "mini")


def build_ico():
    sizes = [16, 20, 24, 32, 40, 48, 64, 128, 256]
    blobs = []
    for s in sizes:
        im = render(level_for(s), N).resize((s, s), Image.LANCZOS)
        buf = io.BytesIO()
        im.save(buf, format="PNG", optimize=True)
        blobs.append((s, buf.getvalue()))
    header = struct.pack("<HHH", 0, 1, len(blobs))
    offset = 6 + 16 * len(blobs)
    entries, data = b"", b""
    for s, blob in blobs:
        entries += struct.pack("<BBBBHHII", 0 if s >= 256 else s, 0 if s >= 256 else s,
                               0, 0, 1, 32, len(blob), offset)
        offset += len(blob)
        data += blob
    path = os.path.join(ASSETS, "icon.ico")
    with open(path, "wb") as f:
        f.write(header + entries + data)
    return path, sizes


def build_png():
    big = render("full", N).resize((512, 512), Image.LANCZOS)
    p = os.path.join(ASSETS, "icon.png")
    big.save(p, optimize=True)
    return p


def build_preview_sheet():
    """尺寸检查表，仅用于人工核对（放在 _icon-drafts，不随仓库发布）"""
    out = os.path.join(ROOT, "_icon-drafts", "drafts_v3")
    os.makedirs(out, exist_ok=True)
    sizes = [256, 128, 64, 48, 32, 24, 16]
    pad, gap = 24, 22
    W = pad * 2 + sum(sizes) + gap * (len(sizes) - 1)
    H = pad * 2 + 256 + 40
    sheet = Image.new("RGB", (W, H), (245, 246, 250))
    d = ImageDraw.Draw(sheet)
    f = ImageFont.truetype(FONTS["bold"], 18)
    x = pad
    for s in sizes:
        im = render(level_for(s), N).resize((s, s), Image.LANCZOS)
        sheet.paste(im, (x, pad + 256 - s), im)
        d.text((x, pad + 256 + 8), f"{s}px", font=f, fill=(70, 74, 84))
        x += s + gap
    p = os.path.join(out, "final_sizes.png")
    sheet.save(p)
    return p


def build_social():
    W, H = 1280, 640
    img = vgrad(W, H, "#1B2749", "#070B16")
    # 背景网格纹理（单独图层做透明混合）
    tex = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    td = ImageDraw.Draw(tex)
    step = 150
    for gx in range(-step, W + step, step):
        for gy in range(-step, H + step, step):
            td.rounded_rectangle([gx, gy, gx + 104, gy + 104], radius=16,
                                 outline=(255, 255, 255, 17), width=2)
    img = Image.alpha_composite(img, tex)
    # 左下角光晕
    halo = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    ImageDraw.Draw(halo).ellipse([-120, 60, 620, 800], fill=(76, 106, 190, 60))
    halo = halo.filter(ImageFilter.GaussianBlur(90))
    img = Image.alpha_composite(img, halo)

    icon = render("full", N).resize((340, 340), Image.LANCZOS)
    img.alpha_composite(icon, (110, (H - 340) // 2))

    d = ImageDraw.Draw(img)
    f_title = ImageFont.truetype(FONTS["bold"], 84)
    f_sub = ImageFont.truetype(FONTS["msyh"], 36)
    f_small = ImageFont.truetype(FONTS["msyh"], 27)
    d.text((512, 196), "MCS_cppGame", font=f_title, fill=C["white"])
    d.text((514, 306), "OIer \u81ea\u5236 C++ \u5c0f\u6e38\u620f\u96c6", font=f_sub,
           fill=(162, 176, 208))
    d.rounded_rectangle([514, 380, 1178, 387], radius=3, fill=(255, 255, 255, 34))

    labels = [("\u6597\u5730\u4e3b", C["red"]), ("\u4e2d\u56fd\u8c61\u68cb", C["white"]),
              ("\u626b\u96f7", C["amber"])]
    x = 514
    for lbl, col in labels:
        w = int(d.textlength(lbl, font=f_small)) + 48
        d.rounded_rectangle([x, 418, x + w, 472], radius=27, outline=col, width=2)
        d.text((x + 24, 431), lbl, font=f_small, fill=col)
        x += w + 16

    d.text((514, 520), "C++ \u00b7 \u5355\u6587\u4ef6 Game.cpp \u00b7 \u65e0\u7b2c\u4e09\u65b9\u4f9d\u8d56 \u00b7 MIT License",
           font=f_small, fill=(122, 136, 168))
    p = os.path.join(ASSETS, "social-preview.png")
    img.convert("RGB").save(p, optimize=True)
    return p


if __name__ == "__main__":
    ico, sizes = build_ico()
    png = build_png()
    soc = build_social()
    prev = build_preview_sheet()
    chk = Image.open(ico)
    print("ico  ->", ico, chk.format, chk.size, "frames:", sizes)
    print("png  ->", png)
    print("soc  ->", soc)
    print("prev ->", prev)
