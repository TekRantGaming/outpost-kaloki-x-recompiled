"""Makes the launcher's and Add to Steam's pictures (docs/steam/) from the
README screenshots, and the port's own wordmark (not the game's logo).

docs/steam/hero.png   1920 x 620  Home's background, Steam's header
docs/steam/cover.png   600 x 900  portrait card
docs/steam/wide.png    920 x 430  wide card (also Other TRG Projects)
docs/steam/logo.png   transparent wordmark (Home's logo, Steam's logo)
docs/steam/icon.png    512 x 512  the port's icon (docs/images/icon.png, redrawn)

python tools/make_art.py
"""
import os

from PIL import Image, ImageDraw, ImageFilter, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
IMAGES = os.path.join(ROOT, "docs", "images")
OUT = os.path.join(ROOT, "docs", "steam")


def cover_crop(img, w, h, cx=0.5, cy=0.5):
    """Scales img to cover w x h and crops around (cx, cy) as fractions."""
    scale = max(w / img.width, h / img.height)
    big = img.resize((round(img.width * scale), round(img.height * scale)), Image.LANCZOS)
    left = min(max(0, round(big.width * cx - w / 2)), big.width - w)
    top = min(max(0, round(big.height * cy - h / 2)), big.height - h)
    return big.crop((left, top, left + w, top + h))


def font(size):
    for name in ("seguibl.ttf", "ariblk.ttf", "arialbd.ttf"):
        path = os.path.join(os.environ.get("WINDIR", "C:\\Windows"), "Fonts", name)
        if os.path.exists(path):
            return ImageFont.truetype(path, size)
    return ImageFont.load_default()


def wordmark(width):
    """OUTPOST KALOKI X in cream with a dark green outline and a soft shadow."""
    f1, f2 = font(120), font(170)
    lines = [("OUTPOST", f1), ("KALOKI X", f2)]
    pad = 24
    boxes = [ImageDraw.Draw(Image.new("L", (1, 1))).textbbox((0, 0), t, font=f, stroke_width=10) for t, f in lines]
    w = max(b[2] - b[0] for b in boxes) + pad * 2
    h = sum(b[3] - b[1] for b in boxes) + pad * 3
    img = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    y = pad
    for (text, f), b in zip(lines, boxes):
        x = (w - (b[2] - b[0])) // 2 - b[0]
        shadow = Image.new("RGBA", img.size, (0, 0, 0, 0))
        ImageDraw.Draw(shadow).text((x + 8, y - b[1] + 10), text, font=f, fill=(0, 0, 0, 170), stroke_width=10,
                                    stroke_fill=(0, 0, 0, 170))
        img.alpha_composite(shadow.filter(ImageFilter.GaussianBlur(6)))
        ImageDraw.Draw(img).text((x, y - b[1]), text, font=f, fill=(245, 232, 176, 255), stroke_width=10,
                                 stroke_fill=(38, 72, 36, 255))
        y += b[3] - b[1] + pad
    ratio = width / img.width
    return img.resize((width, round(img.height * ratio)), Image.LANCZOS)


def main():
    os.makedirs(OUT, exist_ok=True)
    station = Image.open(os.path.join(IMAGES, "game-station.jpg")).convert("RGB")
    menu = Image.open(os.path.join(IMAGES, "game-menu.jpg")).convert("RGB")
    logo = wordmark(1400)
    logo.save(os.path.join(OUT, "logo.png"))

    hero = cover_crop(station, 1920, 620, 0.5, 0.45)
    hero.save(os.path.join(OUT, "hero.png"))

    wide = cover_crop(menu, 920, 430, 0.5, 0.5).convert("RGBA")
    wide.save(os.path.join(OUT, "wide.png"))

    cover_crop(menu, 600, 900, 0.28, 0.5).save(os.path.join(OUT, "cover.png"))

    icon = Image.open(os.path.join(IMAGES, "icon.png")).convert("RGBA").resize((512, 512), Image.LANCZOS)
    icon.save(os.path.join(OUT, "icon.png"))
    # The launcher's window icon and the exe icon.
    icon.save(os.path.join(ROOT, "launcher", "src", "icon.ico"), sizes=[(16, 16), (24, 24), (32, 32), (48, 48),
                                                                       (64, 64), (128, 128), (256, 256)])
    print("made", ", ".join(sorted(os.listdir(OUT))))


if __name__ == "__main__":
    main()
