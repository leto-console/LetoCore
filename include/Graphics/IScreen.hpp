/**
 * @file IScreen.hpp
 * @date Oct 19, 2025
 * @author Rakhimov T.
 */

#ifndef INC_GRAPHICS_ISCREEN_HPP_
#define INC_GRAPHICS_ISCREEN_HPP_

#include <Data/Point2.hpp>

#include <Graphics/RGBColor.hpp>
#include <Data/Rect.hpp>

#include <LetoAPI_V1/LetoAPI_V1_Def.h>

/**
 * @brief Интерфейс отрисовки на экране
 */
struct IScreen : public LetoHandleImpl<IScreen, LetoScreen_V1>
{
	virtual ~IScreen() = default;

	virtual int Width() const = 0;
	virtual int Height() const = 0;

	virtual void PixelSet(int x, int y, RGBColor color) = 0;
	virtual RGBColor PixelGet(int x, int y) = 0;

	virtual void FillScreen(RGBColor color) = 0;

	/**
	 * @brief Видимая область экрана в его системе координат.
	 *
	 * По умолчанию — весь экран. Экран, рисующий только свой тайл
	 * (ST7735_Screen), возвращает прямоугольник тайла.
	 */
	virtual Rect_i Viewport() const
	{
		return Rect_i(Point2_i(0, 0), Point2_i(Width(), Height()));
	}

	// Версии функций с Point2_i
	virtual void PixelSet(Point2_i data, RGBColor color)
	{
		PixelSet(data.x, data.y, color);
	}

	virtual RGBColor PixelGet(Point2_i data)
	{
		return PixelGet(data.x, data.y);
	}
};

#endif
