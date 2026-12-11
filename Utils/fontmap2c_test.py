#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
fontmap2c_test.py — тесты конвертера fontmap2c.py.

Строит синтетические BMP-карты (чёрный глиф / белый фон / цветная рамка), гоняет
их через run_pipeline и проверяет сетку, page-major-упаковку, полярность битов,
имена символов и запись .h/.cpp. Блоки про TTF дополнительно работают на реальных
скоммиченных картах include/Graphics/Fonts: advance, isFixedPitch, зазоры между
глифами, round-trip и опция --tracking.

Запуск:  python3 fontmap2c_test.py        (код 0 — всё прошло, 1 — есть FAIL)
"""

import os
import re
import struct
import sys
import tempfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from fontmap2c import (FRAME, FontmapError, INK_BIT_HIGH, INK_BIT_LOW,
                       ascii_preview, bmp_header_info, build_arg_parser,
                       load_bmp_raw, load_bmp_with_pillow, load_font_bitmap,
                       main, ru_plural, run_pipeline, write_outputs)

try:
    from fontTools.ttLib import TTFont
    HAVE_FONTTOOLS = True
except ImportError:
    HAVE_FONTTOOLS = False

try:
    import fontmap_ttf
    have_ttf = True
except ImportError:
    have_ttf = False

try:
    from PIL import Image, ImageDraw, ImageFont
    HAVE_PIL = True
except ImportError:
    HAVE_PIL = False


FONTS_DIR = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))),
                         'include', 'Graphics', 'Fonts')
# пары, которые в исходных картах нарисованы вплотную к границе ячейки
PROBLEM_PAIRS = {'rus': ('ДЦ', 'ЦЫ', 'дф'), 'ascii': ('%@', '~%')}


def read_map_cells(path, skip_empty, output_name):
    """Ячейки реальной карты: без --skip-empty все, с ним — только непустые."""
    args = [path, output_name, '--quiet'] + (['--skip-empty'] if skip_empty else [])
    res = run_pipeline(build_arg_parser().parse_args(args))
    return res['kept'] if skip_empty else res['cells']


def shipped_family(family):
    """(cells, codepoints) одной гарнитуры: ascii-карта + непустые rus-ячейки."""
    ascii_path = os.path.join(FONTS_DIR, family, 'sources', family + '_ascii.bmp')
    rus_path = os.path.join(FONTS_DIR, family, 'sources', family + '_rus.bmp')
    ascii_cells = read_map_cells(ascii_path, False, 'tmp_ascii')
    rus_cells = read_map_cells(rus_path, True, 'tmp_rus')
    return (ascii_cells + rus_cells,
            list(fontmap_ttf.ASCII_CODEPOINTS) + list(fontmap_ttf.RUS_CODEPOINTS))


def payload_bytes(path):
    """Байты битмапов .cpp: всё после приватных массивов, hex-значения."""
    with open(path, encoding='utf-8') as fh:
        text = fh.read()
    return re.findall(r'0x[0-9a-fA-F]{2}', text[text.index('// Приватные битмапы'):])


def pair_gap_px(ttf_path, left, right, size):
    """Пустых столбцов между чернилами left и right при печати строки left+right."""
    font = ImageFont.truetype(ttf_path, size)
    boundary = int(round(font.getlength(left)))
    width = int(font.getlength(left + right)) + size
    image = Image.new('L', (width, size * 2), 0)
    ImageDraw.Draw(image).text((0, size), left + right, font=font, fill=255, anchor='ls')
    pixels = image.load()
    columns = [x for x in range(width)
               if any(pixels[x, y] > 127 for y in range(size * 2))]
    left_cols = [x for x in columns if x < boundary]
    right_cols = [x for x in columns if x >= boundary]
    if not left_cols or not right_cols:
        return None              # у одного из глифов нет чернил в его ячейке
    return min(right_cols) - max(left_cols) - 1


BLACK = (0x00, 0x00, 0x00)
WHITE = (0xFF, 0xFF, 0xFF)
BLUE = (0x44, 0x88, 0xCC)
GRAY = (0x80, 0x80, 0x80)        # «серая» рамка: тоже FRAME (средняя яркость)
NEAR_BLACK = (0x01, 0x01, 0x01)  # фактический чёрный в base_6x6_*.bmp
NEAR_WHITE = (0xFE, 0xFE, 0xFE)


def write_test_bmp(path, rows, top_down=False):
    """Пишет несжатый 24bpp BMP; rows[0] — ВЕРХНЯЯ строка изображения."""
    h = len(rows)
    w = len(rows[0])
    row_bytes = ((w * 3 + 3) // 4) * 4
    chunks = []
    for y in range(h):
        line = bytearray()
        for r, g, b in rows[y]:
            line += bytes((b, g, r))
        line += bytes(row_bytes - len(line))          # паддинг строки до 4 байт
        chunks.append(line)
    if not top_down:
        chunks.reverse()                              # bottom-up: низ файла = верх
    pix = b''.join(chunks)
    hdr = 14 + 40
    with open(path, 'wb') as f:
        f.write(b'BM' + struct.pack('<IHHI', hdr + len(pix), 0, 0, hdr))
        f.write(struct.pack('<IiiHHIIiiII', 40, w, -h if top_down else h,
                            1, 24, 0, len(pix), 2835, 2835, 0, 0))
        f.write(pix)


def make_font_map(cols, cell_w, cell_h, rows_count=1, frame=1, ink=None):
    """
    Синтетическая карта: rows_count строк по cols ячеек cell_w x cell_h,
    толщина рамки `frame` px. ink(row, col, x, y) -> bool задает черные пиксели.
    """
    w = frame * (cols + 1) + cell_w * cols
    h = frame * (rows_count + 1) + cell_h * rows_count
    grid = [[BLUE for _ in range(w)] for _ in range(h)]
    for r in range(rows_count):
        for c in range(cols):
            x0 = frame + c * (cell_w + frame)
            y0 = frame + r * (cell_h + frame)
            for y in range(cell_h):
                for x in range(cell_w):
                    grid[y0 + y][x0 + x] = (BLACK if (ink and ink(r, c, x, y)) else WHITE)
    return grid


class Tester(object):
    def __init__(self):
        self.failed = 0
        self.tmp = os.path.join(tempfile.gettempdir(), 'fontmap2c_selftest')
        if not os.path.isdir(self.tmp):
            os.makedirs(self.tmp)

    def ok(self, name, cond, extra=''):
        sys.stdout.write('[%s] %s%s\n' % ('ok' if cond else 'FAIL', name,
                                          '' if cond or not extra else '  <- ' + str(extra)))
        if not cond:
            self.failed += 1

    def pipeline(self, image, output_name, *extra_args):
        opts = build_arg_parser().parse_args([image, output_name, '--quiet']
                                             + list(extra_args))
        return run_pipeline(opts)


def run_tests():
    t = Tester()
    p = lambda name: os.path.join(t.tmp, name)

    # 1) высота = 8  -> pages = 1, по 1 байту на столбец
    ink8 = lambda r, c, x, y: c == 0 and ((x == 0 and y == 0) or (x == 1 and y == 7))
    bmp8 = p('map_h8.bmp')
    write_test_bmp(bmp8, make_font_map(2, 5, 8, 1, 1, ink8))
    res = t.pipeline(bmp8, p('out_h8'))
    cells = res['cells']
    t.ok('h=8: pages=1', [c.pages for c in cells] == [1, 1], [c.pages for c in cells])
    t.ok('h=8: размер буфера = width*pages = 5',
         [len(c.bits) for c in cells] == [5, 5], [len(c.bits) for c in cells])
    t.ok('h=8: чёрный обнуляет бит -> [0] бит0=0 (верх), [1] бит7=0 (низ), фон 0xFF',
         list(cells[0].bits) == [0xFE, 0x7F, 0xFF, 0xFF, 0xFF], list(cells[0].bits))
    t.ok('h=8: размер глифа строго по сетке (5x8)',
         (cells[0].width, cells[0].height) == (5, 8),
         (cells[0].width, cells[0].height))
    t.ok('h=8: имена массивов',
         res['names'].bitmap(0, 0) == '__glyph_out_h8_00__'
         and res['names'].array() == '__glyph_out_h8__', res['names'].bitmap(0, 0))
    t.ok('h=8: .h только про публичный API (нет extern битмапов, размер явный)',
         '__glyph_out_h8_00__' not in res['header_text']
         and 'extern const GlyphData __glyph_out_h8__[2];' in res['header_text']
         and '_count' not in res['header_text'])
    t.ok('h=8: .cpp: static-битмап + публичный массив явного размера, без count',
         'static const uint8_t __glyph_out_h8_00__[] = {' in res['source_text']
         and '{ 5, 8, __glyph_out_h8_00__ },' in res['source_text']
         and 'const GlyphData __glyph_out_h8__[2] = {' in res['source_text']
         and '_count' not in res['source_text'])

    t.ok('ru_plural: формы рус числительного',
         [ru_plural(n, ('элемент', 'элемента', 'элементов'))
          for n in (1, 2, 5, 11, 21, 96)]
         == ['элемент', 'элемента', 'элементов', 'элементов', 'элемент', 'элементов'],
         [ru_plural(n, ('элемент', 'элемента', 'элементов'))
          for n in (1, 2, 5, 11, 21, 96)])

    # 2) высота = 16 -> pages = 2, по 2 байта на столбец
    ink16 = lambda r, c, x, y: c == 0 and ((x == 0 and y == 8)
                                           or (x == 1 and y == 15)
                                           or (x == 2 and y == 0))
    bmp16 = p('map_h16.bmp')
    write_test_bmp(bmp16, make_font_map(2, 3, 16, 1, 1, ink16))
    c16 = t.pipeline(bmp16, p('out_h16'))['cells'][0]
    t.ok('h=16: pages=2', c16.pages == 2, c16.pages)
    t.ok('h=16: размер буфера = width*pages = 6', len(c16.bits) == 6, len(c16.bits))
    t.ok('h=16: чёрные пиксели обнуляют биты: [1]=0xFE, [3]=0x7F, [4]=0xFE',
         list(c16.bits) == [0xFF, 0xFE, 0xFF, 0x7F, 0xFE, 0xFF], list(c16.bits))

    # 3) толстая рамка (3 px): внутренние размеры не включают рамку
    bmp3 = p('map_thick.bmp')
    write_test_bmp(bmp3, make_font_map(2, 6, 8, 2, frame=3,
                                       ink=lambda r, c, x, y: y == 0))
    res3 = t.pipeline(bmp3, p('out_thick'))
    t.ok('frame=3px: ширина глифа = 6 (не 8 и не 12)',
         {c.width for c in res3['cells']} == {6}, {c.width for c in res3['cells']})
    t.ok('frame=3px: высота глифа = 8',
         {c.height for c in res3['cells']} == {8}, {c.height for c in res3['cells']})
    t.ok('frame=3px: 2 строки x 2 столбца = 4 глифа',
         len(res3['cells']) == 4, len(res3['cells']))
    t.ok('frame=3px: в байтах обнулён только bit0 (верхний ряд чёрный)',
         all(set(c.bits) == {0xFE} for c in res3['cells']),
         [list(c.bits) for c in res3['cells']])

    # 3b) полярность бита (--bit-polarity): по умолчанию 0 = чёрный, high — прежний формат
    res_hi = t.pipeline(bmp3, p('out_thick_hi'), '--bit-polarity', 'high')
    t.ok('--bit-polarity high: прежний формат, bit0 = 1 на чёрном ряду',
         all(set(c.bits) == {0x01} for c in res_hi['cells']),
         [list(c.bits) for c in res_hi['cells']])
    t.ok('low и high дают взаимно дополнительные байты',
         all([b ^ 0xFF for b in hi.bits] == list(lo.bits)
             for lo, hi in zip(res3['cells'], res_hi['cells'])),
         [list(res3['cells'][0].bits), list(res_hi['cells'][0].bits)])
    t.ok('ink/empty (фильтры --skip-empty) от полярности не зависят',
         [(c.ink, c.empty) for c in res3['cells']]
         == [(c.ink, c.empty) for c in res_hi['cells']],
         [(c.ink, c.empty) for c in res3['cells']])
    t.ok('preview печатает # на чёрных пикселях при обеих полярностях',
         ascii_preview(res3['cells'], INK_BIT_LOW).count('#')
         == ascii_preview(res_hi['cells'], INK_BIT_HIGH).count('#') == 4 * 6,
         ascii_preview(res3['cells'], INK_BIT_LOW).count('#'))
    t.ok('в .cpp описана активно-низкая полярность (low)',
         'чёрный пиксель = 0' in res3['source_text']
         and 'чёрный пиксель = 1' not in res3['source_text'],
         [l.strip() for l in res3['source_text'].splitlines() if 'пиксель = ' in l][:2])
    t.ok('в .cpp при high описана прежняя полярность',
         'чёрный пиксель = 1, белый = 0' in res_hi['source_text'],
         [l.strip() for l in res_hi['source_text'].splitlines() if 'пиксель = ' in l][:2])

    bmp_sol6 = p('map_solid6.bmp')
    write_test_bmp(bmp_sol6, make_font_map(1, 6, 6, 1, 1,
                                           ink=lambda r, c, x, y: True))
    csol = t.pipeline(bmp_sol6, p('out_solid6'))['cells'][0]
    t.ok('сплошь чёрная ячейка 6x6 -> 0xC0 (биты 0..5 = чёрный, хвост страницы = белый)',
         list(csol.bits) == [0xC0] * 6, list(csol.bits))
    t.ok('сплошь чёрная ячейка: ink=36, empty=False (счёт по фактическим чёрным)',
         csol.ink == 36 and csol.empty is False, (csol.ink, csol.empty))
    res_sol6_hi = t.pipeline(bmp_sol6, p('out_solid6_hi'), '--bit-polarity', 'high')
    t.ok('--bit-polarity high: сплошь чёрная ячейка 6x6 -> 0x3F',
         list(res_sol6_hi['cells'][0].bits) == [0x3F] * 6,
         list(res_sol6_hi['cells'][0].bits))

    # 4) ориентация: bottom-up и top-down дают идентичный результат
    grid = make_font_map(3, 5, 12, 2, 1, lambda r, c, x, y: (x + y + c) % 4 == 0)
    bu, td = p('map_bu.bmp'), p('map_td.bmp')
    write_test_bmp(bu, grid, top_down=False)
    write_test_bmp(td, grid, top_down=True)
    r_bu = t.pipeline(bu, p('same'))
    r_td = t.pipeline(td, p('same'))
    t.ok('top-down == bottom-up (битмапы)',
         [c.bits for c in r_bu['cells']] == [c.bits for c in r_td['cells']])
    mark = '#include "same.h"'      # шапка отличается: в неё попадает путь к исходному BMP
    t.ok('top-down == bottom-up (тело .cpp)',
         r_bu['source_text'][r_bu['source_text'].index(mark):]
         == r_td['source_text'][r_td['source_text'].index(mark):])
    t.ok('ориентация определена из заголовка',
         r_bu['info']['top_down'] is False and r_td['info']['top_down'] is True)

    # 5) пустые ячейки: ширина по сетке, буфер целиком белый, глиф присутствует
    bmp5 = p('map_empty_cell.bmp')
    write_test_bmp(bmp5, make_font_map(2, 7, 8, 1, 1,
                                       ink=lambda r, c, x, y: c == 0 and y == 0))
    res5 = t.pipeline(bmp5, p('out_empty'))
    t.ok('пустая ячейка: width=7 по сетке, bits=0xFF (белый), empty=True',
         (res5['cells'][1].width, list(res5['cells'][1].bits), res5['cells'][1].empty)
         == (7, [0xFF] * 7, True),
         (res5['cells'][1].width, list(res5['cells'][1].bits)))
    t.ok('пустая ячейка попала в публичный массив',
         '{ 7, 8, __glyph_out_empty_01__ },' in res5['source_text'])

    # 5b) --skip-empty: пустые ячейки не создают битмапов и не попадают в массив
    res5b = t.pipeline(bmp5, p('out_skip'), '--skip-empty')
    t.ok('--skip-empty: cells по-сетке 2, записан 1 непустой',
         len(res5b['cells']) == 2 and [c.col for c in res5b['kept']] == [0],
         [c.col for c in res5b['kept']])
    t.ok('--skip-empty: битмап пустой ячейки не создан и его нет в массиве',
         '__glyph_out_skip_01__' not in res5b['source_text']
         and '{ 7, 8, __glyph_out_skip_00__ },' in res5b['source_text'])
    t.ok('--skip-empty: пропущенные позиции документированы в .cpp',
         'row=0 col=1' in res5b['source_text']
         and '--skip-empty' in res5b['source_text']
         and 'пропущено пустых: 1' in res5b['header_text'])
    t.ok('--skip-empty: .h предупреждает, что индекс != код',
         'НЕ равен номеру кода' in res5b['header_text']
         and 'НЕ равен номеру кода' not in res5['header_text'])
    bmp_all = p('map_all_empty.bmp')
    write_test_bmp(bmp_all, make_font_map(2, 5, 8, 1, 1, None))
    try:
        t.pipeline(bmp_all, p('out_skip_all'), '--skip-empty')
        t.ok('--skip-empty при полностью пустой карте -> FontmapError', False)
    except FontmapError as exc:
        t.ok('--skip-empty при полностью пустой карте -> FontmapError',
             'писать нечего' in str(exc), str(exc))

    # 5c) «русская таблица»: 5 строк x 16 столбцов, в 5-й строке только 2 символа
    def ink_ru(r, c, x, y):
        return not (r == 4 and c > 1) and (x == 0 or y == 15)
    bmp_ru = p('map_ru_partial.bmp')
    write_test_bmp(bmp_ru, make_font_map(16, 6, 16, 5, 1, ink_ru))
    res_ru = t.pipeline(bmp_ru, p('out_ru'))
    res_sk = t.pipeline(bmp_ru, p('out_ru_skip'), '--skip-empty')
    t.ok('русская таблица 5x16: 80 ячеек, 14 пустых (белых)',
         len(res_ru['cells']) == 80
         and sum(1 for c in res_ru['cells'] if c.empty) == 14,
         (len(res_ru['cells']), sum(1 for c in res_ru['cells'] if c.empty)))
    t.ok('--skip-empty: 80 ячеек -> 66 глифов, пустые строки 5 не созданы',
         len(res_sk['kept']) == 66
         and res_sk['source_text'].count('static const uint8_t') == 66
         and res_ru['source_text'].count('static const uint8_t') == 80
         and '__glyph_out_ru_skip_41__' in res_sk['source_text']
         and '__glyph_out_ru_skip_42__' not in res_sk['source_text'],
         (len(res_sk['kept']), res_sk['source_text'].count('static const uint8_t')))
    t.ok('--skip-empty: экономия байт = 14*12 = 168',
         sum(len(c.bits) for c in res_ru['cells']) - sum(len(c.bits) for c in res_sk['kept'])
         == 14 * 12, sum(len(c.bits) for c in res_sk['kept']))
    t.ok('--skip-empty: индекс [0] и hex-имена сохраняют позицию сетки',
         '/* [0] row=0 col=0' in res_sk['source_text']
         and '/* [65] row=4 col=1' in res_sk['source_text'],
         [ln for ln in res_sk['source_text'].splitlines() if 'row=4 col=1' in ln])
    t.ok('--skip-empty: .h сообщает число пропущенных ячеек (14), а не число диапазонов',
         'пропущено чистых 14' in res_sk['header_text']
         and 'пропущено 1)' not in res_sk['header_text'],
         [ln for ln in res_sk['header_text'].splitlines() if 'пропущено' in ln])

    # 5d) --skip-empty и залитая сплошь ячейка (= заливка хвоста таблицы чёрным)
    def ink_solid(r, c, x, y):
        if c == 0:
            return True                       # залита сплошь 6x16 = 96 px
        if c == 1:
            return y != 0                     # почти залита: 90/96
        return x == 0 and y == 5              # обычный глиф
    bmp_sol = p('map_solid.bmp')
    write_test_bmp(bmp_sol, make_font_map(3, 6, 16, 1, 1, ink_solid))
    res_sol = t.pipeline(bmp_sol, p('out_solid'), '--skip-empty')
    t.ok('solid: залитая сплошь ячейка пропущена, обычная — нет',
         [c.col for c in res_sol['kept']] == [1, 2],
         [(c.col, c.ink, c.skip_reason) for c in res_sol['cells']])
    t.ok('solid: причина пропуска — solid 96/96',
         'row=0 col=0 (solid 96/96)' in res_sol['source_text'],
         res_sol['skipped'])
    t.ok('solid: в баннере разбивка «залитых сплошь 1»',
         'залитых сплошь 1' in res_sol['header_text'],
         [ln for ln in res_sol['header_text'].splitlines() if 'пропущено' in ln])
    res_ks = t.pipeline(bmp_sol, p('out_keepsolid'), '--skip-empty', '--keep-solid')
    t.ok('solid: --keep-solid оставляет залитую ячейку глифом',
         [c.col for c in res_ks['kept']] == [0, 1, 2],
         [c.col for c in res_ks['kept']])
    res_cv = t.pipeline(bmp_sol, p('out_cov'), '--skip-empty', '--solid-coverage', '0.9')
    t.ok('solid: --solid-coverage 0.9 пропускает и почти залитую (90/96)',
         [c.col for c in res_cv['kept']] == [2]
         and '(solid 96/96)' in res_cv['source_text']
         and '(solid 90/96)' in res_cv['source_text'],
         [(c.col, c.ink, c.skip_reason) for c in res_cv['cells']])
    pv_sol = ascii_preview(res_sol['cells'])
    pv_keep = ascii_preview(res_ks['cells'])
    pv_blank = ascii_preview(t.pipeline(bmp5, p('out_skip2'), '--skip-empty')['cells'])
    t.ok('solid: --preview различает EMPTY / SOLID / used',
         'SOLID 96/96 (skipped by --skip-empty)' in pv_sol
         and 'EMPTY (skipped by --skip-empty)' in pv_blank
         and 'pages=2 SOLID 96/96' in pv_keep,
         [ln for ln in pv_keep.splitlines() if ln.startswith('--- ')])

    # 5e) узкий глиф в одном ряду: границы столбцов ищутся в полосе своего ряда
    grid_nw = make_font_map(4, 6, 8, 3, 1, lambda r, c, x, y: c in (1, 2) and x == 0)
    x0n, y0n = 1 + 2 * (6 + 1), 1 + 1 * (8 + 1)          # ячейка [row=1 col=2]
    for yy in range(8):
        grid_nw[y0n + yy][x0n + 5] = BLUE      # своя правая граница узкого глифа
    bmp_nw = p('map_narrow_cell.bmp')
    write_test_bmp(bmp_nw, grid_nw)
    res_nw = t.pipeline(bmp_nw, p('out_narrow'))
    by_row = dict((r, [c.width for c in res_nw['cells'] if c.row == r])
                  for r in range(3))
    t.ok('row 1: ширина глифа взята из своей границы ряда (5), другие ряды — 6',
         by_row == {0: [6, 6, 6, 6], 1: [6, 6, 5, 6], 2: [6, 6, 6, 6]}, by_row)
    frame_in = [(c.row, c.col) for c in res_nw['cells']
                if any(res_nw['mask'][c.y0 + y][c.x0 + x] == FRAME
                       for y in range(c.height) for x in range(c.width))]
    t.ok('внутри боксов не осталось пикселей рамки (нет фантомных 0xFF)',
         frame_in == [], frame_in)
    t.ok('узкий глиф: битмап на байт короче соседей',
         [len(c.bits) for c in res_nw['cells'] if c.row == 1] == [6, 6, 5, 6],
         [len(c.bits) for c in res_nw['cells'] if c.row == 1])
    t.ok('в .cpp width у каждого глифа свой',
         '{ 5, 8, __glyph_out_narrow_12__ },' in res_nw['source_text']
         and '{ 6, 8, __glyph_out_narrow_02__ },' in res_nw['source_text'],
         [ln.strip() for ln in res_nw['source_text'].splitlines()
          if 'glyph_out_narrow_12__ },' in ln])

    # 5f) ряд потерял внутренние разделители -> остаётся общая сетка, а не один
    #     глиф на всю ширину карты
    grid_ls = make_font_map(4, 6, 8, 3, 1, lambda r, c, x, y: c == 1 and x == 0)
    for yy in range(8):
        for xx in (7, 14, 21):
            grid_ls[y0n + yy][xx] = WHITE            # стёрты общие границы столбцов
    bmp_ls = p('map_lost_lines.bmp')
    write_test_bmp(bmp_ls, grid_ls)
    res_ls = t.pipeline(bmp_ls, p('out_lost'))
    t.ok('ряд без части общих границ: 12 ячеек по 6 px, а не 3 по 27',
         len(res_ls['cells']) == 12
         and {c.width for c in res_ls['cells']} == {6},
         sorted({c.width for c in res_ls['cells']}))

    # 6) запасной читатель (без Pillow) совпадает с побайтовым эталоном
    raw_rows = load_bmp_raw(bu, bmp_header_info(bu))
    t.ok('raw-читатель: bottom-up разобран верно', raw_rows == grid)
    t.ok('raw-читатель: top-down разобран так же',
         load_bmp_raw(td, bmp_header_info(td)) == grid)
    t.ok('pillow-читатель совпадает с raw',
         load_bmp_with_pillow(bu, bmp_header_info(bu)) == grid)

    # 7) ошибки: нет рамки / файл не BMP
    nb = p('no_frame.bmp')
    write_test_bmp(nb, make_font_map(2, 5, 8, 1, frame=0,
                                     ink=lambda r, c, x, y: x == 0))
    try:
        t.pipeline(nb, p('out_noframe'))
        t.ok('нет рамки -> FontmapError', False)
    except FontmapError as exc:
        t.ok('нет рамки -> FontmapError', 'не найден' in str(exc), str(exc))
    try:
        t.pipeline(__file__, p('out_bad'))
        t.ok('не .bmp -> FontmapError', False)
    except FontmapError as exc:
        t.ok('не .bmp -> FontmapError', '.bmp' in str(exc), str(exc))
    # 7b) фиксированная 3-цветная модель: near-black / near-white / серая рамка
    tc_grid = [[GRAY] * 8 for _ in range(10)]
    for y in range(1, 9):
        for x in range(1, 7):
            tc_grid[y][x] = NEAR_BLACK if x == 1 else NEAR_WHITE
    tc = p('map_three_color.bmp')
    write_test_bmp(tc, tc_grid)
    res_tc = t.pipeline(tc, p('out_three'))
    c_tc = res_tc['cells'][0]
    t.ok('3-цветная модель: #010101=INK, #FEFEFE=PAPER, #808080=FRAME',
         res_tc['frame_rgb'] == GRAY and len(res_tc['cells']) == 1
         and (c_tc.width, c_tc.height, c_tc.ink) == (6, 8, 8),
         (res_tc['frame_rgb'], len(res_tc['cells']),
          (c_tc.width, c_tc.height, c_tc.ink)))

    # 8) hex-имена: >16 строк / >16 столбцов -> 2 цифры на координату
    bmp8 = p('map_wide.bmp')
    write_test_bmp(bmp8, make_font_map(20, 4, 8, 18, 1,
                                       ink=lambda r, c, x, y: x == 0 and y == 0))
    res8 = t.pipeline(bmp8, p('out_wide'))
    t.ok('18 строк x 20 столбцов = 360 глифов',
         len(res8['cells']) == 360, len(res8['cells']))
    t.ok('hex-имена: 00->0000, (17,19)->1113',
         res8['names'].bitmap(0, 0) == '__glyph_out_wide_0000__'
         and res8['names'].bitmap(17, 19) == '__glyph_out_wide_1113__',
         res8['names'].bitmap(17, 19))

    # 9) имя массива — из basename output_name; цвет рамки определяется автоматически
    res9 = t.pipeline(bu, p('byname'))
    t.ok('имя битмапа строится из имени выхода',
         res9['names'].bitmap(0, 0) == '__glyph_byname_00__', res9['names'].bitmap(0, 0))
    t.ok('имя публичного массива == __glyph_<имя выхода>__',
         res9['names'].array() == '__glyph_byname__', res9['names'].array())
    t.ok('цвет рамки определён автоматически', res9['frame_rgb'] == BLUE,
         res9['frame_rgb'])

    # 10) запись файлов: UTF-8 без BOM и структура .h/.cpp
    h_path, c_path = write_outputs(r_bu)
    with open(h_path, 'rb') as f:
        head = f.read(3)
    t.ok('.h пишется в UTF-8 без BOM', head != b'\xef\xbb\xbf', head)
    with open(h_path, 'r', encoding='utf-8') as f:
        h_text = f.read()
    t.ok('.h содержит #pragma once и extern-массив явного размера',
         '#pragma once' in h_text
         and 'extern const GlyphData __glyph_same__[6];' in h_text
         and '_count' not in h_text)
    with open(c_path, 'rb') as f:
        t.ok('.cpp пишется в UTF-8 без BOM', f.read(3) != b'\xef\xbb\xbf')
    with open(c_path, 'r', encoding='utf-8') as f:
        c_text = f.read()
    t.ok('.cpp включает свой .h и определяет массив тем же размером',
         '#include "same.h"' in c_text
         and 'const GlyphData __glyph_same__[6] = {' in c_text
         and '_count' not in c_text)
    t.ok('.cpp документирует page-major упаковку',
         'page-major' in c_text and 'data[x * pages + page]' in c_text)
    t.ok('.h подключает Graphics/GlyphData.hpp',
         '#include "Graphics/GlyphData.hpp"' in h_text,
         [l for l in h_text.splitlines() if l.startswith('#include')])
    t.ok('.cpp не дублирует include GlyphData (берёт из своего .h)',
         '#include "Graphics/GlyphData.hpp"' not in c_text,
         [l for l in c_text.splitlines() if l.startswith('#include')])

    # 9) обмен с TTF: BMP -> TTF -> лист -> та же маска глифов
    if have_ttf:
        src = p('map_ttf.bmp')
        write_test_bmp(src, make_font_map(4, 4, 8, 1, 1,
                                          lambda r, c, x, y: c == 0 and y == x))
        r1 = t.pipeline(src, p('out_ttf_src'))
        cells1 = r1['kept']
        ttf_path = p('out.ttf')
        fontmap_ttf.build_ttf(cells1, list(range(32, 32 + len(cells1))), ttf_path,
                              tracking_px=1)
        sheet = p('rt.bmp')
        fontmap_ttf.build_sheet(ttf_path, list(range(32, 32 + len(cells1))),
                                4, 8, sheet)
        _w, _h, rows, _info = load_font_bitmap(sheet)
        stroke = tuple(fontmap_ttf.STROKE_RGB)
        got = []
        for index in range(len(cells1)):
            row, col = divmod(index, 16)
            x0, y0 = 1 + col * 5, 1 + row * 9
            got.append([[rows[y0 + y][x0 + x] == stroke for x in range(4)]
                        for y in range(8)])
        t.ok('ttf: BMP -> TTF -> лист сохраняет маску глифов',
             got == [fontmap_ttf.cell_rows(c) for c in cells1],
             got[:1] + [fontmap_ttf.cell_rows(cells1[0])])
    else:
        sys.stdout.write('[skip] fontTools не установлен — обмен с TTF не проверен\n')

    # 9a) один TTF на гарнитуру: 162 глифа, advance = (ширина ячейки + tracking)
    if have_ttf and HAVE_FONTTOOLS:
        upx = fontmap_ttf.UNITS_PER_PIXEL
        bad_adv, fixed_pitch, seen = [], {}, {}
        for family in ('base_6x6', 'mono_6x6', 'mono_7x7'):
            cells, codepoints = shipped_family(family)
            for tracking in (1, 0):
                ttf_path = p('adv_%s_%d.ttf' % (family, tracking))
                fontmap_ttf.build_ttf(cells, codepoints, ttf_path, tracking_px=tracking)
                font = TTFont(ttf_path)
                hmtx = font['hmtx']
                for cell, cp in zip(cells, codepoints):
                    want = (cell.width + tracking) * upx
                    got = hmtx['u%04X' % cp][0]
                    if got != want:
                        bad_adv.append((family, chr(cp), got, want))
                if tracking == 1:
                    fixed_pitch[family] = font['post'].isFixedPitch
                    seen[family] = len(cells)
                font.close()
        t.ok('ttf: advance каждого глифа = (ширина ячейки + tracking) * upx '
             '(три гарнитуры, ascii+rus в одном TTF)', bad_adv == [], bad_adv[:4])
        t.ok('ttf: одна гарнитура даёт 162 глифа (96 ascii + 66 rus)',
             seen == {'base_6x6': 162, 'mono_6x6': 162, 'mono_7x7': 162}, seen)

        # 9b) isFixedPitch: только у гарнитур с одинаковой шириной ячеек
        t.ok('ttf: mono_6x6 и mono_7x7 помечены моноширинными (post.isFixedPitch=1)',
             all(fixed_pitch[f] == 1 for f in ('mono_6x6', 'mono_7x7')), fixed_pitch)
        t.ok('ttf: base_6x6 (ячейки 1..6 px) помечен пропорциональным (isFixedPitch=0)',
             fixed_pitch['base_6x6'] == 0, fixed_pitch)
    else:
        sys.stdout.write('[skip] fontTools не установлен — advance/isFixedPitch не проверены\n')

    # 9c) русские и ascii глифы в одном TTF: зазоры при tracking=1
    if have_ttf and HAVE_FONTTOOLS and HAVE_PIL:
        touched_without, stuck_with, problem_stuck = [], [], []
        for family in ('base_6x6', 'mono_6x6', 'mono_7x7'):
            cells, codepoints = shipped_family(family)
            size = cells[0].height
            fonts = {}
            for tracking in (0, 1):
                ttf_path = p('gap_%s_%d.ttf' % (family, tracking))
                fontmap_ttf.build_ttf(cells, codepoints, ttf_path, tracking_px=tracking)
                fonts[tracking] = ttf_path
            flush_right, flush_left, inked = [], [], set()
            for cell, cp in zip(cells, codepoints):
                rows = fontmap_ttf.cell_rows(cell)
                columns = [x for x in range(cell.width)
                           if any(rows[y][x] for y in range(cell.height))]
                if not columns:
                    continue
                inked.add(chr(cp))
                if max(columns) == cell.width - 1:
                    flush_right.append(chr(cp))
                if min(columns) == 0:
                    flush_left.append(chr(cp))
            for left in flush_right:
                for right in flush_left:
                    gap0 = pair_gap_px(fonts[0], left, right, size)
                    gap1 = pair_gap_px(fonts[1], left, right, size)
                    if gap0 != 0:
                        touched_without.append((family, left + right, gap0))
                    if gap1 is None or gap1 < 1:
                        stuck_with.append((family, left + right, gap1))
            for kind, pairs in PROBLEM_PAIRS.items():
                for pair in pairs:
                    if pair[0] in inked and pair[1] in inked:
                        gap1 = pair_gap_px(fonts[1], pair[0], pair[1], size)
                        if gap1 is None or gap1 < 1:
                            problem_stuck.append((family, pair, gap1))
        t.ok('ttf: при tracking=0 глифы у границы ячейки слипаются '
             '(пара «правый край + левый край»)', touched_without == [],
             touched_without[:4])
        t.ok('ttf: при tracking=1 между чернилами соседей минимум 1 пустой столбец '
             '(ascii+rus одного TTF, три гарнитуры)', stuck_with == [], stuck_with[:4])
        t.ok('ttf: проблемные пары %s не касаются при tracking=1' % (PROBLEM_PAIRS,),
             problem_stuck == [], problem_stuck[:4])
    else:
        sys.stdout.write('[skip] нужны fontTools и Pillow — зазоры между глифами '
                         'не проверены\n')

    # 9d) round-trip: TTF -> два листа -> .h/.cpp; у mono битмапы совпадают побайтово
    if have_ttf and HAVE_PIL and HAVE_FONTTOOLS:
        payload_bad, mask_bad, widths = [], [], {}
        for family in ('base_6x6', 'mono_6x6', 'mono_7x7'):
            cells, codepoints = shipped_family(family)
            width = max(c.width for c in cells)
            height = cells[0].height
            ttf_path = p('rt_%s.ttf' % family)
            fontmap_ttf.build_ttf(cells, codepoints, ttf_path, tracking_px=1)
            for kind, cps, want_cells, solid in (
                    ('ascii', codepoints[:96], cells[:96], False),
                    ('rus', codepoints[96:], cells[96:], True)):
                sheet = p('rt_%s_%s.bmp' % (family, kind))
                out = p('rt_%s_%s' % (family, kind))
                fontmap_ttf.build_sheet(ttf_path, cps, width, height, sheet,
                                        solid_tail=solid)
                args = [sheet, out, '--quiet'] + (['--skip-empty'] if solid else [])
                res = run_pipeline(build_arg_parser().parse_args(args))
                got_cells = res['kept']
                if len(got_cells) != len(want_cells):
                    mask_bad.append((family, kind, 'count', len(got_cells)))
                    continue
                for cell, want in zip(got_cells, want_cells):
                    rows = fontmap_ttf.cell_rows(cell)
                    mask = [[rows[y][x] for x in range(min(cell.width, want.width))]
                            for y in range(height)]
                    want_rows = fontmap_ttf.cell_rows(want)
                    if mask != [[want_rows[y][x] for x in range(min(cell.width, want.width))]
                                for y in range(height)]:
                        mask_bad.append((family, kind, 'mask'))
                        break
                widths[(family, kind)] = {c.width for c in got_cells}
                write_outputs(res)
                if family != 'base_6x6':      # у пропорциональной ячейки выравниваются
                    shipped_cpp = os.path.join(FONTS_DIR, family, 'sources',
                                               '%s_%s.cpp' % (family, kind))
                    if payload_bytes(out + '.cpp') != payload_bytes(shipped_cpp):
                        payload_bad.append((family, kind))
        t.ok('ttf: TTF -> листы -> .cpp сохраняет маски всех гарнитур', mask_bad == [],
             mask_bad[:4])
        t.ok('ttf: mono_6x6 и mono_7x7 воспроизводятся побайтово как в репозитории',
             payload_bad == [], payload_bad)
        t.ok('ttf: у base_6x6 лист даёт универсальные ячейки шириной max',
             all(widths[('base_6x6', k)] == {6} for k in ('ascii', 'rus')), widths)
    else:
        sys.stdout.write('[skip] нужны fontTools и Pillow — round-trip карт '
                         'не проверен\n')

    # 9e) CLI: две карты -> один TTF, TTF -> две пары .h/.cpp, --codepoints удалён
    if have_ttf:
        ascii_path = os.path.join(FONTS_DIR, 'mono_7x7', 'sources', 'mono_7x7_ascii.bmp')
        rus_path = os.path.join(FONTS_DIR, 'mono_7x7', 'sources', 'mono_7x7_rus.bmp')
        rc = main([ascii_path, rus_path, '--to-ttf', p('cli.ttf'), '--quiet'])
        rc_zero = main([ascii_path, rus_path, '--to-ttf', p('cli0.ttf'),
                        '--quiet', '--tracking', '0'])
        if rc == 0 and rc_zero == 0 and HAVE_FONTTOOLS:
            adv_def = TTFont(p('cli.ttf'))['hmtx']['u0414'][0]
            adv_zero = TTFont(p('cli0.ttf'))['hmtx']['u0414'][0]
            t.ok('--tracking: по умолчанию 1 px, --tracking 0 даёт advance ячейки',
                 (adv_def, adv_zero) == (8 * 64, 7 * 64), (adv_def, adv_zero))
        else:
            t.ok('--to-ttf: CLI принял две карты', False, (rc, rc_zero))
        rc_back = main([p('cli_back'), '--from-ttf', p('cli.ttf'), '--cell', '7x7',
                        '--quiet'])
        produced = [p('cli_back_%s.cpp' % k) for k in ('ascii', 'rus')]
        t.ok('--from-ttf: пишет две пары .h/.cpp (<name>_ascii и <name>_rus)',
             rc_back == 0 and all(os.path.exists(f) for f in produced), produced)
        for argv, why in ((['x.bmp', 'x', '--tracking', '1'],
                           '--tracking без --to-ttf'),
                          (['x.bmp', 'x', '--to-ttf', 'x.ttf', '--tracking', '-1'],
                           '--tracking < 0'),
                          (['x.bmp', 'x', '--to-ttf', 'x.ttf', '--codepoints', '32-127'],
                           '--codepoints удалён')):
            try:
                main(argv)
                t.ok('CLI: ap.error, если %s' % why, False)
            except SystemExit as exc:
                t.ok('CLI: ap.error, если %s' % why, exc.code == 2, exc.code)
        # --to-ttf без второй карты — понятная ошибка, а не трейсбек
        t.ok('--to-ttf: без второй карты возвращает код 1 и объяснение',
             main([ascii_path, '--to-ttf', p('bad.ttf'), '--quiet']) == 1)

    sys.stdout.write('\n%s\n' % ('TESTS: ALL PASSED' if t.failed == 0
                                 else 'TESTS: %d FAILED' % t.failed))
    if t.failed:
        sys.stdout.write('промежуточные файлы: %s\n' % t.tmp)
    return 1 if t.failed else 0

if __name__ == '__main__':
    sys.exit(run_tests())
