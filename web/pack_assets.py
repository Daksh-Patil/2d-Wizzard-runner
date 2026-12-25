"""Packs only the images the game loads into one file for the browser."""
import glob, io, json, struct
from PIL import Image

bg = "Desert Parallax by Cryptogene/"
files = [bg + f for f in ("9 Background.png", "8 Stars.png", "6 Sun.png", "5 Mountains.png",
                          "4 Layer4.png", "3 Layer3.png", "2 Layer2.png", "1 Layer1.png")]
files += ["tileset/tile.png", "tileset/leveldoor.png"]
for d in ("main character", "skeleton animation"):
    files += sorted(glob.glob(d + "/*/tile*.png"))
for d in ("idle", "walk", "1_atk", "take_hit", "death"):
    files += sorted(glob.glob(f"final boss/PNG files/{d}/*.png"))

index, blob = {}, b""
for f in files:
    im = Image.open(f).convert("RGBA")
    if f.startswith(bg):
        im = im.resize((1280, 720), Image.LANCZOS)   # drawn at window size anyway
    out = io.BytesIO()
    if f.startswith(bg): im.save(out, "WEBP", quality=88, method=6)
    else: im.save(out, "WEBP", lossless=True, method=6)
    index[f] = [len(blob), out.tell()]
    blob += out.getvalue()
head = json.dumps(index).encode()
open("web/public/assets.bin", "wb").write(struct.pack("<I", len(head)) + head + blob)
print(len(files), "images,", len(blob) // 1024, "KB")
