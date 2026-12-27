/**
 * @file Invalidation.hpp
 * @brief Общий хук инвалидации областей экрана для LetoCore/LetoUI/LetoOS
 */

#pragma once

#include <Data/Rect.hpp>

namespace leto::graphics
{

using InvalidationHandler = void(*)(const Rect_i& rect);

/**
 * @brief Установить обработчик инвалидации (вызывает SystemSceneManager в LetoOS).
 *
 * LetoCore и LetoUI не знают о LetoOS, поэтому «грязные» прямоугольники
 * передаются через этот хук. nullptr — сбросить обработчик.
 */
void SetInvalidationHandler(InvalidationHandler handler);

/**
 * @brief Пометить прямоугольник (экранные координаты) для перерисовки.
 */
void InvalidateRect(const Rect_i& rect);

}
