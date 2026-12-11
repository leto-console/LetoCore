/*
 * Сгенерировано fontmap2c.py — НЕ РЕДАКТИРОВАТЬ ВРУЧНУЮ.
 * Источник: mono_7x7_rus.bmp (129x41 px, 32 bpp, BI_BITFIELDS, bottom-up)
 * Сетка: 6 горизонтальных линий x 17 вертикальных -> 5 строк x 16 столбцов
 * Внутренние размеры ячеек: width=[7] px, height=[7] px
 * Глифов: 66 из 80 ячеек (пропущено пустых: 14 — залитых сплошь 14), байт битмапов: 462
 * Пустые (чистые и залитые сплошь) ячейки исключены --skip-empty: индекс
 * в массиве НЕ равен позиции кода; пропущенные ячейки с причинами
 * перечислены в .cpp, а имена битмапов несут hex row/col своей позиции.
 * Формат: page-major (SSD1306-native): pages=(height+7)/8,
 *         bitmap[x*pages + y/8], бит (1 << (y%8)); чёрный пиксель = 0, белый = 1.
 *         То есть 0x00 = столбец целиком чёрный, 0xFF = целиком белый.
 *         GetPixel()==true здесь означает «белый»: такую маску рисуют
 *         инверсно (пиксель ставится там, где бит сброшен).
 *
 * ЛОГИКА page-major УПАКОВКИ (почему именно так):
 *   1) высота режется на страницы по 8 пикселей: pages = (height + 7) / 8;
 *      height=8  -> pages=1 (1 байт на столбец), height=16 -> pages=2
 *      (2 байта на столбец: младший — строки y=0..7, старший — y=8..15),
 *      height=6  -> pages=1 (используются младшие 6 бит, старшие 2 = 1 — белый);
 *   2) внутри страницы бит 0 — САМЫЙ ВЕРХНИЙ пиксель (y = page*8 + 0),
 *      бит 7 — самый нижний (y = page*8 + 7), т.е. биты идут сверху вниз;
 *   3) байты упорядочены по столбцам: data[x * pages + page]. Для SSD1306
 *      это родной порядок обхода (страница -> колонка), поэтому буфер можно
 *      отдавать в окно RAM дисплея без перестановки байт;
 *   4) полярность: чёрный пиксель = 0, белый = 1 — байт 0x00 значит «столбец целиком
 *      чёрный», 0xFF — «целиком белый» (в т.ч. биты страницы
 *      за пределами height). Это AND-пробойка чёрного в белом
 *      экране (buffer &= glyph); для GlyphData::GetPixel(), где
 *      true значит «рисовать пиксель», нужна инверсная проверка.
 *      Пиксели цвета рамки в битмап не попадают, а размер глифа всегда
 *      берётся СТРОГО по сетке (даже для пустых ячеек — тогда их буфер
 *      целиком из 0xFF).
 */

#include <stdint.h>
#include <cstddef>

#include "mono_7x7_rus.h"

// ----------------------------------------------------------------------
// Приватные битмапы глифов: static — не видны за пределами этого файла.
// Имя: __glyph_<prefix>_<hex row><hex col>__, row/col — позиция в сетке,
// 0-based. Отдельные битмапы не объявлены в .h: это детали реализации.
// ----------------------------------------------------------------------

// --skip-empty: пустые ячейки исключены, битмапы для них не создаются
// (blank — нет ни одного чёрного пикселя; solid n/m — залита сплошь,
//  n/m — число чёрных пикселей; позиции — чтобы не путать индекс
//  массива с кодом символа):
//   row=4 col=2..15 (solid 49/49)

/* glyph [row=0 col=0] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_00__[] = {
	0x80, 0xFE, 0x85, 0x85, 0x85, 0xFE, 0x80,
};

/* glyph [row=0 col=1] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_01__[] = {
	0x80, 0xFF, 0xC5, 0xC5, 0xC5, 0xB9, 0x80,
};

/* glyph [row=0 col=2] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_02__[] = {
	0x80, 0xFF, 0xC5, 0xC5, 0xC5, 0xFA, 0x80,
};

/* glyph [row=0 col=3] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_03__[] = {
	0x80, 0xFF, 0x81, 0x81, 0x81, 0x81, 0x80,
};

/* glyph [row=0 col=4] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_04__[] = {
	0xE0, 0xBC, 0xA2, 0xA1, 0xA2, 0xBC, 0xE0,
};

/* glyph [row=0 col=5] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_05__[] = {
	0x80, 0xFF, 0xC5, 0xC5, 0xC1, 0xC1, 0x80,
};

/* glyph [row=0 col=6] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_06__[] = {
	0x80, 0xFB, 0x84, 0xFF, 0x84, 0xFB, 0x80,
};

/* glyph [row=0 col=7] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_07__[] = {
	0x80, 0xA1, 0xC1, 0xC5, 0xC5, 0xBA, 0x80,
};

/* glyph [row=0 col=8] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_08__[] = {
	0x80, 0xFF, 0x88, 0x84, 0x82, 0xFF, 0x80,
};

/* glyph [row=0 col=9] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_09__[] = {
	0x80, 0xFC, 0xA1, 0x91, 0x89, 0xFC, 0x80,
};

/* glyph [row=0 col=10] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_0a__[] = {
	0x80, 0xFF, 0x84, 0x84, 0x8A, 0xF1, 0x80,
};

/* glyph [row=0 col=11] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_0b__[] = {
	0x80, 0xC0, 0xFF, 0x81, 0x81, 0xFF, 0x80,
};

/* glyph [row=0 col=12] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_0c__[] = {
	0x80, 0xFF, 0x82, 0x84, 0x82, 0xFF, 0x80,
};

/* glyph [row=0 col=13] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_0d__[] = {
	0x80, 0xFF, 0x84, 0x84, 0x84, 0xFF, 0x80,
};

/* glyph [row=0 col=14] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_0e__[] = {
	0x80, 0xBE, 0xC1, 0xC1, 0xC1, 0xBE, 0x80,
};

/* glyph [row=0 col=15] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_0f__[] = {
	0x80, 0xFF, 0x81, 0x81, 0x81, 0xFF, 0x80,
};

/* glyph [row=1 col=0] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_10__[] = {
	0x80, 0xFF, 0x85, 0x85, 0x85, 0x82, 0x80,
};

/* glyph [row=1 col=1] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_11__[] = {
	0x80, 0xBE, 0xC1, 0xC1, 0xC1, 0xA2, 0x80,
};

/* glyph [row=1 col=2] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_12__[] = {
	0x80, 0x81, 0x81, 0xFF, 0x81, 0x81, 0x80,
};

/* glyph [row=1 col=3] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_13__[] = {
	0x80, 0xC3, 0xC4, 0xC4, 0xA4, 0x9F, 0x80,
};

/* glyph [row=1 col=4] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_14__[] = {
	0x80, 0x8C, 0x92, 0xFF, 0x92, 0x8C, 0x80,
};

/* glyph [row=1 col=5] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_15__[] = {
	0x80, 0xF1, 0x8A, 0x84, 0x8A, 0xF1, 0x80,
};

/* glyph [row=1 col=6] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_16__[] = {
	0x80, 0xBF, 0xA0, 0xA0, 0xA0, 0xBF, 0xE0,
};

/* glyph [row=1 col=7] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_17__[] = {
	0x80, 0x83, 0x84, 0x84, 0x84, 0xFF, 0x80,
};

/* glyph [row=1 col=8] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_18__[] = {
	0x80, 0xFF, 0xC0, 0xFF, 0xC0, 0xFF, 0x80,
};

/* glyph [row=1 col=9] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_19__[] = {
	0x80, 0xBF, 0xA0, 0xBF, 0xA0, 0xBF, 0xE0,
};

/* glyph [row=1 col=10] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_1a__[] = {
	0x81, 0xFF, 0xC4, 0xC4, 0xC4, 0xB8, 0x80,
};

/* glyph [row=1 col=11] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_1b__[] = {
	0xFF, 0xC4, 0xC4, 0xC4, 0xB8, 0x80, 0xFF,
};

/* glyph [row=1 col=12] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_1c__[] = {
	0x80, 0xFF, 0xC4, 0xC4, 0xC4, 0xB8, 0x80,
};

/* glyph [row=1 col=13] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_1d__[] = {
	0x80, 0xA2, 0xC1, 0xC5, 0xC5, 0xBE, 0x80,
};

/* glyph [row=1 col=14] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_1e__[] = {
	0x80, 0xFF, 0x84, 0xBE, 0xC1, 0xBE, 0x80,
};

/* glyph [row=1 col=15] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_1f__[] = {
	0x80, 0xFA, 0x85, 0x85, 0x85, 0xFF, 0x80,
};

/* glyph [row=2 col=0] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_20__[] = {
	0x80, 0xA0, 0xD4, 0xD4, 0xD4, 0xF8, 0x80,
};

/* glyph [row=2 col=1] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_21__[] = {
	0x80, 0xBE, 0xC9, 0xC5, 0xC5, 0xB9, 0x80,
};

/* glyph [row=2 col=2] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_22__[] = {
	0x80, 0xFC, 0xD4, 0xD4, 0xD4, 0xA8, 0x80,
};

/* glyph [row=2 col=3] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_23__[] = {
	0x80, 0xFC, 0x84, 0x84, 0x84, 0x84, 0x80,
};

/* glyph [row=2 col=4] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_24__[] = {
	0xE0, 0xB8, 0xA4, 0xA2, 0xA4, 0xB8, 0xE0,
};

/* glyph [row=2 col=5] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_25__[] = {
	0x80, 0xB8, 0xD4, 0xD4, 0xD4, 0xD8, 0x80,
};

/* glyph [row=2 col=6] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_26__[] = {
	0x80, 0xEC, 0x90, 0xFC, 0x90, 0xEC, 0x80,
};

/* glyph [row=2 col=7] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_27__[] = {
	0x80, 0xC4, 0xC4, 0xD4, 0xD4, 0xA8, 0x80,
};

/* glyph [row=2 col=8] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_28__[] = {
	0x80, 0xFC, 0xA0, 0x90, 0x88, 0xFC, 0x80,
};

/* glyph [row=2 col=9] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_29__[] = {
	0x80, 0xFC, 0xA1, 0x91, 0x89, 0xFC, 0x80,
};

/* glyph [row=2 col=10] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_2a__[] = {
	0x80, 0xFC, 0x90, 0xA8, 0xC4, 0x80, 0x80,
};

/* glyph [row=2 col=11] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_2b__[] = {
	0x80, 0xC0, 0xFC, 0x84, 0x84, 0xFC, 0x80,
};

/* glyph [row=2 col=12] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_2c__[] = {
	0x80, 0xFC, 0x88, 0x90, 0x88, 0xFC, 0x80,
};

/* glyph [row=2 col=13] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_2d__[] = {
	0x80, 0xFC, 0x90, 0x90, 0x90, 0xFC, 0x80,
};

/* glyph [row=2 col=14] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_2e__[] = {
	0x80, 0xB8, 0xC4, 0xC4, 0xC4, 0xB8, 0x80,
};

/* glyph [row=2 col=15] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_2f__[] = {
	0x80, 0xFC, 0x84, 0x84, 0x84, 0xFC, 0x80,
};

/* glyph [row=3 col=0] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_30__[] = {
	0x80, 0xFC, 0x94, 0x94, 0x94, 0x88, 0x80,
};

/* glyph [row=3 col=1] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_31__[] = {
	0x80, 0xB8, 0xC4, 0xC4, 0xC4, 0xA8, 0x80,
};

/* glyph [row=3 col=2] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_32__[] = {
	0x80, 0x84, 0x84, 0xFC, 0x84, 0x84, 0x80,
};

/* glyph [row=3 col=3] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_33__[] = {
	0x80, 0xCC, 0xD0, 0xD0, 0xD0, 0xBC, 0x80,
};

/* glyph [row=3 col=4] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_34__[] = {
	0x98, 0xA4, 0x94, 0xFE, 0xA8, 0xA4, 0x98,
};

/* glyph [row=3 col=5] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_35__[] = {
	0x80, 0xC4, 0xA8, 0x90, 0xA8, 0xC4, 0x80,
};

/* glyph [row=3 col=6] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_36__[] = {
	0x80, 0xBC, 0xA0, 0xA0, 0xA0, 0xBC, 0xE0,
};

/* glyph [row=3 col=7] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_37__[] = {
	0x80, 0x8C, 0x90, 0x90, 0x90, 0xFC, 0x80,
};

/* glyph [row=3 col=8] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_38__[] = {
	0x80, 0xFC, 0xC0, 0xFC, 0xC0, 0xFC, 0x80,
};

/* glyph [row=3 col=9] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_39__[] = {
	0x80, 0xBC, 0xA0, 0xBC, 0xA0, 0xBC, 0xE0,
};

/* glyph [row=3 col=10] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_3a__[] = {
	0x80, 0x84, 0xFC, 0xD0, 0xD0, 0xA0, 0x80,
};

/* glyph [row=3 col=11] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_3b__[] = {
	0x80, 0xFC, 0xD0, 0xD0, 0xA0, 0x80, 0xFC,
};

/* glyph [row=3 col=12] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_3c__[] = {
	0x80, 0x80, 0xFC, 0xD0, 0xD0, 0xA0, 0x80,
};

/* glyph [row=3 col=13] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_3d__[] = {
	0x80, 0xA8, 0xC4, 0xD4, 0xD4, 0xB8, 0x80,
};

/* glyph [row=3 col=14] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_3e__[] = {
	0x80, 0xFC, 0x90, 0xB8, 0xC4, 0xB8, 0x80,
};

/* glyph [row=3 col=15] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_3f__[] = {
	0x80, 0xE8, 0x94, 0x94, 0x94, 0xFC, 0x80,
};

/* glyph [row=4 col=0] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_40__[] = {
	0x80, 0xFC, 0xD5, 0xD4, 0xC5, 0xC4, 0x80,
};

/* glyph [row=4 col=1] 7x7 px, pages=1, 7 bytes */
static const uint8_t __glyph_mono_7x7_rus_41__[] = {
	0x80, 0xB8, 0xD5, 0xD4, 0xD5, 0xD8, 0x80,
};

// ----------------------------------------------------------------------
// Публичный массив глифов: порядок = непустые ячейки карты слева-направо, сверху-вниз.
// width/height — размеры строго по сетке рамки, а не по контенту символа.
// ----------------------------------------------------------------------
// Размер массива явный и совпадает с extern в "mono_7x7_rus.h": число глифов
// известно генератору, поэтому отдельная переменная count не нужна —
// потребитель берёт размер из типа: std::size(__glyph_mono_7x7_rus__) или
// sizeof(__glyph_mono_7x7_rus__) / sizeof(__glyph_mono_7x7_rus__[0]) == 66.
const GlyphData __glyph_mono_7x7_rus__[66] = {
	{ 7, 7, __glyph_mono_7x7_rus_00__ },    /* [0] row=0 col=0, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_01__ },    /* [1] row=0 col=1, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_02__ },    /* [2] row=0 col=2, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_03__ },    /* [3] row=0 col=3, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_04__ },    /* [4] row=0 col=4, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_05__ },    /* [5] row=0 col=5, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_06__ },    /* [6] row=0 col=6, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_07__ },    /* [7] row=0 col=7, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_08__ },    /* [8] row=0 col=8, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_09__ },    /* [9] row=0 col=9, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_0a__ },    /* [10] row=0 col=10, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_0b__ },    /* [11] row=0 col=11, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_0c__ },    /* [12] row=0 col=12, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_0d__ },    /* [13] row=0 col=13, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_0e__ },    /* [14] row=0 col=14, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_0f__ },    /* [15] row=0 col=15, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_10__ },    /* [16] row=1 col=0, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_11__ },    /* [17] row=1 col=1, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_12__ },    /* [18] row=1 col=2, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_13__ },    /* [19] row=1 col=3, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_14__ },    /* [20] row=1 col=4, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_15__ },    /* [21] row=1 col=5, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_16__ },    /* [22] row=1 col=6, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_17__ },    /* [23] row=1 col=7, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_18__ },    /* [24] row=1 col=8, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_19__ },    /* [25] row=1 col=9, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_1a__ },    /* [26] row=1 col=10, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_1b__ },    /* [27] row=1 col=11, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_1c__ },    /* [28] row=1 col=12, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_1d__ },    /* [29] row=1 col=13, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_1e__ },    /* [30] row=1 col=14, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_1f__ },    /* [31] row=1 col=15, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_20__ },    /* [32] row=2 col=0, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_21__ },    /* [33] row=2 col=1, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_22__ },    /* [34] row=2 col=2, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_23__ },    /* [35] row=2 col=3, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_24__ },    /* [36] row=2 col=4, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_25__ },    /* [37] row=2 col=5, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_26__ },    /* [38] row=2 col=6, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_27__ },    /* [39] row=2 col=7, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_28__ },    /* [40] row=2 col=8, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_29__ },    /* [41] row=2 col=9, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_2a__ },    /* [42] row=2 col=10, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_2b__ },    /* [43] row=2 col=11, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_2c__ },    /* [44] row=2 col=12, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_2d__ },    /* [45] row=2 col=13, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_2e__ },    /* [46] row=2 col=14, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_2f__ },    /* [47] row=2 col=15, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_30__ },    /* [48] row=3 col=0, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_31__ },    /* [49] row=3 col=1, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_32__ },    /* [50] row=3 col=2, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_33__ },    /* [51] row=3 col=3, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_34__ },    /* [52] row=3 col=4, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_35__ },    /* [53] row=3 col=5, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_36__ },    /* [54] row=3 col=6, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_37__ },    /* [55] row=3 col=7, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_38__ },    /* [56] row=3 col=8, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_39__ },    /* [57] row=3 col=9, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_3a__ },    /* [58] row=3 col=10, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_3b__ },    /* [59] row=3 col=11, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_3c__ },    /* [60] row=3 col=12, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_3d__ },    /* [61] row=3 col=13, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_3e__ },    /* [62] row=3 col=14, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_3f__ },    /* [63] row=3 col=15, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_40__ },    /* [64] row=4 col=0, pages=1, 7 bytes */
	{ 7, 7, __glyph_mono_7x7_rus_41__ },    /* [65] row=4 col=1, pages=1, 7 bytes */
};
