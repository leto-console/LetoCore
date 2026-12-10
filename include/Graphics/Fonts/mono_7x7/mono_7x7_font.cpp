#include "mono_7x7_font.hpp"

#include "sources/mono_7x7_ascii.h"
#include "sources/mono_7x7_rus.h"

const GlyphFont Mono_7x7_Font
(
    7, 
    LFT_V1_MONO_NORMAL, 
    GFP_BUILD_IN,
    __glyph_mono_7x7_ascii__,
    __glyph_mono_7x7_rus__
);
