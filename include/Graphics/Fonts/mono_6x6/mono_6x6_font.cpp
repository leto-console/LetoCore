#include "mono_6x6_font.hpp"

#include "sources/mono_6x6_ascii.h"
#include "sources/mono_6x6_rus.h"

const GlyphFont Mono_6x6_Font
(
    6, 
    LFT_V1_MONO_NORMAL, 
    GFP_BUILD_IN,
    __glyph_mono_6x6_ascii__,
    __glyph_mono_6x6_rus__
);
