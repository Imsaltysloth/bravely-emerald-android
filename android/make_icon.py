import os, sys
from PIL import Image, ImageDraw
out = sys.argv[1]
os.makedirs(os.path.join(out, "mipmap-xxhdpi"), exist_ok=True)
im = Image.new("RGBA", (144, 144), (14, 40, 32, 255))
d = ImageDraw.Draw(im)
d.polygon([(72, 14), (122, 52), (104, 122), (40, 122), (22, 52)], fill=(38, 190, 120, 255))
d.polygon([(72, 14), (122, 52), (72, 70), (22, 52)], fill=(120, 235, 170, 255))
d.polygon([(72, 70), (122, 52), (104, 122)], fill=(24, 140, 90, 255))
im.save(os.path.join(out, "mipmap-xxhdpi", "ic_launcher.png"))
