#!/usr/bin/env python3
"""Genera icon.png (48x48), banner.png (256x128) y audio.wav (silencio) para el CIA.
Usa las mismas letras de bloques que la pantalla de inicio. Requiere Pillow."""
import wave
from PIL import Image, ImageDraw

GLYPHS = {
    'B': [0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E], 'L': [0x10]*6 + [0x1F],
    'O': [0x0E,0x11,0x11,0x11,0x11,0x11,0x0E], 'X': [0x11,0x11,0x0A,0x04,0x0A,0x11,0x11],
    'Y': [0x11,0x11,0x0A,0x04,0x04,0x04,0x04], '3': [0x1E,0x01,0x01,0x0E,0x01,0x01,0x1E],
    'D': [0x1E,0x11,0x11,0x11,0x11,0x11,0x1E], 'S': [0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E],
}
RED, DARK = (0xD3, 0x1F, 0x2B), (0x8E, 0x12, 0x1B)

def width(s, cell):
    return len(s) * 5 * cell + (len(s) - 1) * cell

def block_text(d, s, x, y, cell, color):
    for ch in s:
        for r in range(7):
            for c in range(5):
                if GLYPHS[ch][r] & (1 << (4 - c)):
                    d.rectangle([x + c*cell, y + r*cell, x + (c+1)*cell - 1, y + (r+1)*cell - 1], fill=color)
        x += 6 * cell

# Banner 256x128
img = Image.new("RGB", (256, 128), (0xEC, 0xEC, 0xEC))
d = ImageDraw.Draw(img)
for i in range(4):
    x = i * 70 - 30
    d.polygon([(x, 0), (x + 100, 0), (x + 30, 128)], fill=(0xF6, 0xF6, 0xF6))
c1, c2, gap = 8, 4, 8
w1, wblo, w2 = width("BLOXY", c1), width("BLO", c1), width("3DS", c2)
x1 = (256 - w1) // 2
y1 = (128 - (7*c1 + gap + 7*c2)) // 2
x2, y2 = x1 + (wblo - w2) // 2, y1 + 7*c1 + gap
block_text(d, "BLOXY", x1 + 3, y1 + 3, c1, DARK)
block_text(d, "3DS", x2 + 2, y2 + 2, c2, DARK)
block_text(d, "BLOXY", x1, y1, c1, RED)
block_text(d, "3DS", x2, y2, c2, RED)
img.save("banner.png")

# Icono 48x48: fondo rojo con una "B" de bloques en blanco
ic = Image.new("RGB", (48, 48), RED)
block_text(ImageDraw.Draw(ic), "B", (48 - 25) // 2, (48 - 35) // 2, 5, (255, 255, 255))
ic.save("icon.png")

# Audio del banner: 1 segundo de silencio
with wave.open("audio.wav", "wb") as w:
    w.setnchannels(1); w.setsampwidth(2); w.setframerate(22050)
    w.writeframes(b"\x00\x00" * 22050)
