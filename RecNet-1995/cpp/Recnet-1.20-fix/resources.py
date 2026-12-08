# -*- coding: utf-8 -*-
"""Ricostruzione delle risorse grafiche RecNet in formato d'epoca:
ICO 32x32 a 16 colori (BITMAPINFOHEADER 4bpp + maschera AND) e BMP 4bpp."""
import struct, os

OUT = "."  # rigenera le risorse nella cartella corrente

# Palette VGA a 16 colori
PAL = [(0,0,0),(128,0,0),(0,128,0),(128,128,0),(0,0,128),(128,0,128),
       (0,128,128),(192,192,192),(128,128,128),(255,0,0),(0,255,0),
       (255,255,0),(0,0,255),(255,0,255),(0,255,255),(255,255,255)]
# mappa caratteri -> indice palette (usata solo per debug, disegno a primitive)
W, H = 32, 32

class Canvas:
    def __init__(self):
        self.px = [[None]*W for _ in range(H)]  # None = trasparente
    def set(self, x, y, c):
        if 0 <= x < W and 0 <= y < H:
            self.px[y][x] = c
    def rect(self, x0, y0, x1, y1, c, fill=False):
        for y in range(y0, y1+1):
            for x in range(x0, x1+1):
                if fill or x in (x0, x1) or y in (y0, y1):
                    self.set(x, y, c)
    def line(self, x0, y0, x1, y1, c, thick=1):
        dx, dy = abs(x1-x0), abs(y1-y0)
        sx = 1 if x0 < x1 else -1
        sy = 1 if y0 < y1 else -1
        err = dx - dy
        x, y = x0, y0
        while True:
            for ox in range(thick):
                for oy in range(thick):
                    self.set(x+ox, y+oy, c)
            if x == x1 and y == y1:
                break
            e2 = 2*err
            if e2 > -dy: err -= dy; x += sx
            if e2 < dx:  err += dx; y += sy
    def ellipse(self, cx, cy, rx, ry, c):
        for y in range(H):
            for x in range(W):
                dx, dy = (x-cx)/rx, (y-cy)/ry
            # riscritto sotto (evita sostituzione durante il ciclo)
        # algoritmo parametrico
        import math
        t = 0.0
        prev = None
        while t <= 2*math.pi+0.01:
            x = int(round(cx + rx*math.cos(t)))
            y = int(round(cy + ry*math.sin(t)))
            self.set(x, y, c)
            t += 0.02
    def ellipse_fill(self, cx, cy, rx, ry, c, outline=None):
        import math
        if outline is not None:
            self.ellipse(cx, cy, rx, ry, outline)
        for y in range(H):
            for x in range(W):
                if ((x-cx)/(rx+0.5))**2 + ((y-cy)/(ry+0.5))**2 <= 1:
                    self.set(x, y, c)
    def circle_fill(self, cx, cy, r, c, outline=None):
        import math
        for y in range(H):
            for x in range(W):
                d2 = (x-cx)**2 + (y-cy)**2
                if d2 <= r*r:
                    self.set(x, y, c)
                elif outline is not None and d2 <= (r+1)**2:
                    self.set(x, y, outline)

def recnet_icon():  # occhio
    c = Canvas()
    # palpebra
    c.ellipse_fill(16, 15, 13, 7, 15, outline=0)   # bianco con contorno nero
    c.circle_fill(16, 15, 4, 12, outline=0)        # iride blu
    c.circle_fill(16, 15, 2, 0)                    # pupilla nera
    # ciglia / raggio di luce
    c.line(16, 4, 16, 0, 11, thick=1)
    c.line(5, 9, 2, 6, 11)
    c.line(27, 9, 30, 6, 11)
    return c

def array_icon():  # griglia di pixel
    c = Canvas()
    c.rect(2, 2, 29, 29, 0)                        # cornice nera
    c.rect(3, 3, 28, 28, 7, fill=True)             # fondo argento
    for gy in range(4):
        for gx in range(4):
            x0, y0 = 5+gx*6, 5+gy*6
            col = 12 if (gx+gy) % 2 == 0 else 15
            c.rect(x0, y0, x0+3, y0+3, col, fill=True)
    return c

def bitmap_icon():  # cornice con paesaggio
    c = Canvas()
    c.rect(1, 3, 30, 28, 0)                        # cornice nera
    c.rect(3, 5, 28, 26, 14, fill=True)            # cielo ciano
    c.rect(3, 18, 28, 26, 10, fill=True)           # prato verde
    c.circle_fill(24, 10, 3, 11)                   # sole giallo
    c.line(6, 18, 11, 13, 2)                       # montagna verde scuro
    c.line(11, 13, 16, 18, 2)
    c.rect(29, 5, 30, 26, 8)                       # bordo grigio destro
    return c

def catchbox_icon():  # gripper a tre dita a 120 gradi
    import math
    c = Canvas()
    cx, cy = 16, 16
    for k in range(3):
        a = math.radians(90 + k*120)
        x1 = int(round(cx + 5*math.cos(a)))
        y1 = int(round(cy - 5*math.sin(a)))
        x2 = int(round(cx + 13*math.cos(a)))
        y2 = int(round(cy - 13*math.sin(a)))
        c.line(x1, y1, x2, y2, 6, thick=2)         # braccio teal
        c.rect(x2-1, y2-1, x2+2, y2+2, 9, fill=True)  # tip rosso
    c.circle_fill(cx, cy, 3, 8, outline=0)         # mozzo
    return c

def calculus_icon():  # calcolatrice
    c = Canvas()
    c.rect(4, 1, 27, 30, 0)                        # corpo nero
    c.rect(6, 3, 25, 8, 10, fill=True)             # display lime
    c.rect(6, 3, 25, 8, 2)
    for gy in range(3):
        for gx in range(3):
            x0, y0 = 6+gx*7, 11+gy*6
            c.rect(x0, y0, x0+5, y0+4, 11, fill=True)  # tasti gialli
    c.rect(20, 23, 25, 28, 9, fill=True)            # tasto rosso
    return c

def reckon_icon():  # lente d'ingrandimento
    c = Canvas()
    c.circle_fill(12, 12, 8, 14, outline=4)         # lente ciano, cerchio navy
    c.line(18, 18, 28, 28, 4, thick=2)              # manico
    c.line(19, 18, 28, 27, 15)                      # riflesso
    return c

def recalib_icon():  # mirino di calibrazione
    c = Canvas()
    c.circle_fill(16, 16, 10, 15, outline=9)        # cerchio rosso su bianco? no: solo anello
    # ripristina trasparenza interna: ridisegno l'anello solo
    c2 = Canvas()
    import math
    for y in range(H):
        for x in range(W):
            d = math.sqrt((x-16)**2 + (y-16)**2)
            if 9 <= d <= 10.5:
                c2.set(x, y, 9)
    c2.line(16, 2, 16, 30, 9)
    c2.line(2, 16, 30, 16, 9)
    c2.circle_fill(16, 16, 2, 0)
    return c

def statcalc_bmp_pixels():  # grafico dell'errore 48x24
    import math
    w, h = 48, 24
    px = [[0]*w for _ in range(h)]                  # fondo nero
    for y in range(2, 21): px[y][4] = 7             # asse Y bianco
    for x in range(4, 45): px[20][x] = 7            # asse X bianco
    for i in range(40):                             # curva dell'errore
        x = 5 + i
        t = i / 39.0
        y = int(round(3 + 15*(1 - math.exp(-4.5*t))))  # dal 3 scende verso il 18
        y = min(y, 19)
        px[y][x] = 9
        if y+1 <= 19: px[y+1][x] = 12               # ombra blu sotto la curva
    return px, w, h

def pack4(row):  # riga di indici -> bytes 4bpp (low nibble = pixel pari)
    out = bytearray()
    for i in range(0, len(row), 2):
        hi = row[i] if row[i] is not None else 0
        lo = row[i+1] if i+1 < len(row) and row[i+1] is not None else 0
        out.append(((hi & 0xF) << 4) | (lo & 0xF))
    return bytes(out)

def write_ico(name, canvas):
    xor = bytearray()
    andm = bytearray()
    for y in range(H-1, -1, -1):                    # bottom-up
        row = [c if c is not None else 0 for c in canvas.px[y]]
        xor += pack4(row)
        abits = 0
        for x in range(W):
            if canvas.px[y][x] is None:
                abits |= (0x8000 >> x) if x < 16 else 0
        # 32 bit per riga (maschera 1bpp)
        and_row = 0
        for x in range(W):
            if canvas.px[y][x] is None:
                and_row |= 1 << (31 - x)
        andm += struct.pack(">I", and_row)
    xor = bytes(xor)
    hdr = struct.pack("<iiiHHIIiiII", 40, W, H*2, 1, 4, 0, len(xor)+len(andm), 0, 0, 16, 0)
    pal = b"".join(struct.pack("<BBBB", r, g, b, 0) for (r, g, b) in PAL)
    img = hdr + pal + xor + bytes(andm)
    data = struct.pack("<HHH", 0, 1, 1) + struct.pack("<BBBBHHII", W, H, 16, 0, 1, 4, len(img), 22) + img
    with open(os.path.join(OUT, name), "wb") as f:
        f.write(data)
    print("ICO", name, len(data), "byte")

def write_bmp(name, px, w, h):
    stride = ((w+1)//2 + 3) & ~3
    body = bytearray()
    for y in range(h-1, -1, -1):                    # bottom-up
        row = px[y] + [0]*(stride*2 - w)
        body += pack4(row)
    pal = b"".join(struct.pack("<BBBB", r, g, b, 0) for (r, g, b) in PAL)
    dib = struct.pack("<IiiHHIIiiII", 40, w, h, 1, 4, 0, len(body), 0, 0, 16, 0)
    offset = 14 + len(dib) + len(pal)
    fh = struct.pack("<2sIHHI", b"BM", offset + len(body), 0, 0, offset)
    with open(os.path.join(OUT, name), "wb") as f:
        f.write(fh + dib + pal + bytes(body))
    print("BMP", name, offset + len(body), "byte")

write_ico("RECNET.ICO", recnet_icon())
write_ico("ARRAY.ICO", array_icon())
write_ico("BITMAP.ICO", bitmap_icon())
write_ico("CATCHBOX.ICO", catchbox_icon())
write_ico("CALCULUS.ICO", calculus_icon())
write_ico("RECKON.ICO", reckon_icon())
write_ico("RECALIB.ICO", recalib_icon())
px, w, h = statcalc_bmp_pixels()
write_bmp("STATCALC.BMP", px, w, h)

# verifica di riletture
for f in ["RECNET.ICO","ARRAY.ICO","BITMAP.ICO","CATCHBOX.ICO","CALCULUS.ICO","RECKON.ICO","RECALIB.ICO"]:
    d = open(os.path.join(OUT,f),"rb").read()
    assert d[0:4] == b"\x00\x00\x01\x00" and d[4:6] == b"\x01\x00", f
    assert len(d) == 22 + 40 + 64 + 32*16 + 32*4, (f, len(d))
d = open(os.path.join(OUT,"STATCALC.BMP"),"rb").read()
assert d[0:2] == b"BM" and struct.unpack("<I", d[14:18])[0] == 40
assert struct.unpack("<ii", d[18:26]) == (48, 24)
print("VERIFICA STRUTTURALE: OK (7 ICO validi, BMP 48x24 valido)")
