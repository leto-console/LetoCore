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
        Rect_i Viewport() const override { return screen_->Viewport(); }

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
                const Rect_i full = screen_->Viewport();
                const int x1 = clip_.pos.x > full.pos.x ? clip_.pos.x : full.pos.x;
                const int y1 = clip_.pos.y > full.pos.y ? clip_.pos.y : full.pos.y;
                const int fx2 = full.pos.x + full.size.x;
                const int fy2 = full.pos.y + full.size.y;
                const int cx2 = clip_.pos.x + clip_.size.x;
                const int cy2 = clip_.pos.y + clip_.size.y;
                const int x2 = cx2 < fx2 ? cx2 : fx2;
                const int y2 = cy2 < fy2 ? cy2 : fy2;

                if (x1 <= full.pos.x && y1 <= full.pos.y && x2 >= fx2 && y2 >= fy2)
                {
                        screen_->FillScreen(color);
                        return;
                }

                for (int y = y1; y < y2; ++y)
                {
                        for (int x = x1; x < x2; ++x)
                                screen_->PixelSet(x, y, color);
                }
        }

        void SetClip(const Rect_i& clip) { clip_ = clip; }
        const Rect_i& Clip() const { return clip_; }

private:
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
