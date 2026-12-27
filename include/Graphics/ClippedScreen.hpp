/**
 * @file ClippedScreen.hpp
 * @brief Экран-обёртка, ограничивающая запись прямоугольным окном
 */

#pragma once

#include <Data/Point2.hpp>
#include <Data/Rect.hpp>

#include <Graphics/IScreen.hpp>

/**
 * @brief Обёртка над IScreen, пишущая только внутри окна.
 *
 * Позволяет рисовать сцену/объект без изменений в их коде, когда нужно
 * перерисовать только «грязный» прямоугольник или тайл: все записи
 * (PixelSet, FillScreen) вне окна отбрасываются. Окно полуоткрытое:
 * [pos.x, pos.x + size.x) × [pos.y, pos.y + size.y) и дополнительно
 * обрезается границами нижележащего экрана.
 */
class ClippedScreen : public IScreen
{
public:
        ClippedScreen(IScreen* screen, const Rect_i& clip)
                : screen_{ screen }, clip_{ clip }
        { }

        int Width() const override { return screen_->Width(); }
        int Height() const override { return screen_->Height(); }

        void PixelSet(int x, int y, RGBColor color) override
        {
                if (!Inside(x, y))
                        return;

                screen_->PixelSet(x, y, color);
        }

        RGBColor PixelGet(int x, int y) override
        {
                return screen_->PixelGet(x, y);
        }

        void FillScreen(RGBColor color) override
        {
                int x1, y1, x2, y2;
                EffectiveBounds(x1, y1, x2, y2);

                for (int y = y1; y < y2; ++y)
                {
                        for (int x = x1; x < x2; ++x)
                                screen_->PixelSet(x, y, color);
                }
        }

        void SetClip(const Rect_i& clip) { clip_ = clip; }
        const Rect_i& Clip() const { return clip_; }

private:
        void EffectiveBounds(int& x1, int& y1, int& x2, int& y2) const
        {
                const int width = screen_->Width();
                const int height = screen_->Height();

                x1 = clip_.pos.x < 0 ? 0 : clip_.pos.x;
                y1 = clip_.pos.y < 0 ? 0 : clip_.pos.y;
                x2 = clip_.pos.x + clip_.size.x;
                y2 = clip_.pos.y + clip_.size.y;

                if (clip_.pos.x + clip_.size.x > width)
                        x2 = width;
                if (clip_.pos.y + clip_.size.y > height)
                        y2 = height;

                if (x2 < x1)
                        x2 = x1;
                if (y2 < y1)
                        y2 = y1;
        }

        bool Inside(int x, int y) const
        {
                if (x < clip_.pos.x || y < clip_.pos.y)
                        return false;
                if (x - clip_.pos.x >= clip_.size.x || y - clip_.pos.y >= clip_.size.y)
                        return false;

                return x >= 0 && y >= 0 && x < screen_->Width() && y < screen_->Height();
        }

        IScreen* screen_;
        Rect_i clip_{};
};
