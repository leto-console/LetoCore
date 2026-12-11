/**
 * @file InitFonts.hpp
 * @date Dec 06, 2026
 * @author Rakhimov T.
 */

#pragma once

#include <Graphics/Fonts/base_6x6/base_6x6_font.hpp>
#include <Graphics/Fonts/mono_6x6/mono_6x6_font.hpp>
#include <Graphics/Fonts/mono_7x7/mono_7x7_font.hpp>

/**
 * @brief Инициализация системных шрифтов
 * @note Без инициализации шрифты не будут доступны в GlyphFont::Find
 */
inline void InitFonts()
{
    Base_6x6_Font.Init();
    Mono_6x6_Font.Init();

    Mono_7x7_Font.Init();
}
