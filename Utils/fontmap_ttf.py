#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
fontmap_ttf.py — обмен карт шрифтов LetoCore с TTF.

Два направления, обе стороны без потерь на скоммиченных гарнитурах:

  BMP -> TTF   каждая горизонтальная полоса штриха становится прямоугольником
               `glyf`; UPEM = height * units_per_pixel, lsb = xMin (иначе
               FreeType и Pillow сдвигают глиф на пиксель влево); advance
               каждого глифа — его собственная ширина ячейки плюс tracking_px.
  TTF -> BMP   растеризация с запасом units_per_pixel и усреднение площади до
               одной ячейки; результат — обычный лист, который дальше идёт
               немодифицированным путём fontmap2c.py.

Полярность: на карте штрих — БЕЛЫЙ пиксель, и в упакованном битмапе этому
соответствует бит = 1 (fontmap2c.py зовёт этот класс PAPER, а чёрный фон INK —
имена обратны видимому, верить байтам). Поэтому контур строится там, где бит
равен 1, и при обратной записи штрих снова белый на почти-чёрном фоне.

Соответствия «ячейка -> код символа» в артефактах нет: оно задаётся порядком
карт. Первая карта — всегда ASCII (96 ячеек), вторая — русская таблица IFont
(66 глифов), поэтому один TTF содержит обе и переопределять коды нечем.

tracking_px нужен потому, что часть глифов нарисована вплотную к границе ячейки
и при нулевом трекинге на ПК касается соседа. На обратную растеризацию это не
влияет: build_sheet ставит глиф в ячейку по её ширине, а не по advance.
"""

import struct

# --- палитра листа ----------------------------------------------------------
FRAME_RGB = (0x68, 0x89, 0xAF)   # сине-серая рамка, как в скоммиченных картах
STROKE_RGB = (0xFF, 0xFF, 0xFF)  # белый штрих
FIELD_RGB = (0x01, 0x01, 0x01)   # почти-чёрный фон (#010101 — фактический чёрный)

UNITS_PER_PIXEL = 64
GRID_COLS = 16

# Русская таблица IFont: 0x410..0x43F, затем 0x440..0x44F, затем Ё и ё.
RUS_CODEPOINTS = (list(range(0x410, 0x410 + 48))
                  + list(range(0x440, 0x440 + 16))
                  + [0x0401, 0x0451])
ASCII_CODEPOINTS = list(range(0x20, 0x20 + 96))

# Раскладка карт: первая карта — ASCII, вторая — русская таблица.
ASCII_CELLS = len(ASCII_CODEPOINTS)    # 96
RUS_CELLS = len(RUS_CODEPOINTS)        # 66


# --- BMP -> TTF -------------------------------------------------------------
def cell_rows(cell):
    """rows[y][x] -> True там, где нарисован штрих (бит = 1)."""
    return [[bool((cell.bits[x * cell.pages + (y >> 3)] >> (y & 7)) & 1)
             for x in range(cell.width)] for y in range(cell.height)]


def rows_to_contours(rows, width, height, k):
    """По прямоугольнику на полосу штриха; координаты y-up на сетке k."""
    contours = []
    for y, row in enumerate(rows):
        x = 0
        while x < width:
            if not row[x]:
                x += 1
                continue
            x0 = x
            while x < width and row[x]:
                x += 1
            top = (height - 1 - y) * k
            contours.append([(x0 * k, top + k), (x0 * k, top), (x * k, top), (x * k, top + k)])
    return contours


def build_ttf(cells, codepoints, out_path, family='LetoPixel',
              units_per_pixel=UNITS_PER_PIXEL, tracking_px=1):
    """
    Cells -> TTF: advance каждого глифа = (ширина его ячейки + tracking_px) * upx.
    Движок двигает курсор на ширину КАЖДОГО глифа (DrawString: point.x += width),
    поэтому пропорциональная карта остаётся пропорциональной. tracking_px
    существует, потому что часть глифов нарисована вплотную к границе ячейки и
    при нулевом трекинге на ПК касается соседа; обратная растеризация от него не
    зависит — build_sheet ставит глиф в ячейку по её ширине, а не по advance.
    """
    try:
        from fontTools.fontBuilder import FontBuilder
        from fontTools.pens.ttGlyphPen import TTGlyphPen
    except ImportError:
        raise RuntimeError('нужен fontTools: pip install fonttools')

    if not cells:
        raise ValueError('нет ячеек для конвертации')
    if len(cells) != len(codepoints):
        raise ValueError('ячеек %d, а кодов символов %d' % (len(cells), len(codepoints)))
    if tracking_px < 0:
        raise ValueError('tracking_px не может быть отрицательным: %d' % tracking_px)

    heights = {c.height for c in cells}
    if len(heights) != 1:
        raise ValueError('разная высота ячеек: %s' % sorted(heights))
    height = heights.pop()
    upem = height * units_per_pixel

    order = ['.notdef'] + ['u%04X' % cp for cp in codepoints]
    fb = FontBuilder(upem, isTTF=True)
    fb.setupGlyphOrder(order)
    fb.setupCharacterMap({cp: 'u%04X' % cp for cp in codepoints})

    glyphs = {'.notdef': TTGlyphPen(None).glyph()}
    metrics = {'.notdef': (upem // 2, 0)}
    for cell, cp in zip(cells, codepoints):
        contours = rows_to_contours(cell_rows(cell), cell.width, height, units_per_pixel)
        pen = TTGlyphPen(None)
        for contour in contours:
            pen.moveTo(contour[0])
            for point in contour[1:]:
                pen.lineTo(point)
            pen.closePath()
        name = 'u%04X' % cp
        glyphs[name] = pen.glyph()
        advance = (cell.width + tracking_px) * units_per_pixel
        x_min = min(p[0] for c in contours for p in c) if contours else 0
        metrics[name] = (advance, x_min)

    fb.setupGlyf(glyphs)
    fb.setupHorizontalMetrics(metrics)
    fb.setupHorizontalHeader(ascent=upem, descent=0)
    fb.setupNameTable({'familyName': family, 'styleName': 'Regular',
                       'uniqueFontIdentifier': family, 'fullName': family,
                       'psName': family})
    fb.setupOS2(sTypoAscender=upem, sTypoDescender=0,
                usWinAscent=upem, usWinDescent=0)
    fb.setupPost(isFixedPitch=len({c.width for c in cells}) == 1)
    fb.save(out_path)
    return out_path


# --- TTF -> BMP -------------------------------------------------------------
def write_bmp(path, pixels):
    """24-bit BI_RGB bottom-up — формат, который читает fontmap2c.load_font_bitmap."""
    height = len(pixels)
    width = len(pixels[0])
    stride = ((width * 3 + 3) // 4) * 4
    body = bytearray()
    for y in range(height - 1, -1, -1):
        line = bytearray()
        for pixel in pixels[y]:
            r, g, b = pixel
            line += bytes((b, g, r))
        body += line + b'\x00' * (stride - len(line))
    info = struct.pack('<IiiHHIIiiII', 40, width, height, 1, 24, 0,
                       len(body), 2835, 2835, 0, 0)
    with open(path, 'wb') as fh:
        fh.write(b'BM' + struct.pack('<IHHI', 14 + 40 + len(body), 0, 0, 14 + 40)
                 + info + bytes(body))
    return path


def glyph_bitmap(ttf_path, codepoint, width, height, units_per_pixel=32,
                 threshold=0.5, baseline_row=None):
    """Растеризация с запасом и усреднение площади до 1-битной ячейки."""
    try:
        from PIL import Image, ImageDraw, ImageFont
    except ImportError:
        raise RuntimeError('нужен Pillow: pip install pillow')

    font = ImageFont.truetype(ttf_path, height * units_per_pixel)
    image = Image.new('L', (width * units_per_pixel, height * units_per_pixel), 0)
    baseline = height if baseline_row is None else baseline_row
    ImageDraw.Draw(image).text((0, baseline * units_per_pixel), chr(codepoint),
                               font=font, fill=255, anchor='ls')
    pixels = image.load()
    area = units_per_pixel * units_per_pixel
    return [[sum(1 for dy in range(units_per_pixel) for dx in range(units_per_pixel)
                 if pixels[x * units_per_pixel + dx, y * units_per_pixel + dy] > 127) / area
             >= threshold
             for x in range(width)] for y in range(height)]


def build_sheet(ttf_path, codepoints, cell_width, cell_height, out_path,
                cols=GRID_COLS, threshold=0.5, baseline_row=None,
                units_per_pixel=32, solid_tail=False):
    """TTF -> обычный лист: 1 px рамка, по глифу в ячейке, слева-направо сверху вниз.

    solid_tail: незанятые ячейки последнего ряда залить сплошь — так нарисованы
    скоммиченные русские карты (хвост таблицы), иначе парсер видит там поле и
    сливает его с рамкой.
    """
    if not codepoints:
        raise ValueError('пустой список кодов символов')
    rows_n = (len(codepoints) + cols - 1) // cols
    width = 1 + cols * (cell_width + 1)
    height = 1 + rows_n * (cell_height + 1)
    pixels = [[FRAME_RGB] * width for _ in range(height)]
    for index, codepoint in enumerate(codepoints):
        row, col = divmod(index, cols)
        x0 = 1 + col * (cell_width + 1)
        y0 = 1 + row * (cell_height + 1)
        art = glyph_bitmap(ttf_path, codepoint, cell_width, cell_height,
                           units_per_pixel=units_per_pixel, threshold=threshold,
                           baseline_row=baseline_row)
        for y in range(cell_height):
            for x in range(cell_width):
                pixels[y0 + y][x0 + x] = STROKE_RGB if art[y][x] else FIELD_RGB
    if solid_tail:
        for index in range(len(codepoints), rows_n * cols):
            row, col = divmod(index, cols)
            x0 = 1 + col * (cell_width + 1)
            y0 = 1 + row * (cell_height + 1)
            for y in range(cell_height):
                for x in range(cell_width):
                    pixels[y0 + y][x0 + x] = STROKE_RGB
    return write_bmp(out_path, pixels)
