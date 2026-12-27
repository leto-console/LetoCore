/**
 * @file DirtyRegion.hpp
 * @brief Набор «грязных» прямоугольников кадра (без динамической памяти)
 */

#pragma once

#include <cstddef>
#include <cstdint>

#include <Data/Point2.hpp>
#include <Data/Rect.hpp>
#include <Data/StaticList.hpp>

/**
 * @brief Накопитель прямоугольников, требующих перерисовки.
 *
 * Хранит не более MaxRects прямоугольников; при переполнении выставляет
 * Overflow(), и вызывающая сторона обязана перерисовать весь экран.
 * Область каждого прямоугольника — полуоткрытая: [x, x + w) × [y, y + h).
 */
class DirtyRegion
{
public:
        static constexpr size_t MaxRects = 16;

        /**
         * @brief Добавить прямоугольник.
         *
         * Пустые прямоугольники игнорируются. Прямоугольник, уже покрытый
         * имеющимися областями, не добавляется; покрытые им области удаляются.
         * Если список полон, сначала выполняется слияние (MergeIfProfitable());
         * если места всё равно нет — выставляется Overflow().
         */
        void Add(const Rect_i& rect)
        {
                if (overflow_ || IsEmptyRect(rect))
                        return;

                for (;;)
                {
                        bool covered = false;
                        for (size_t i = 0; i < rects_.Count(); ++i)
                        {
                                if (Contains(rects_[i], rect))
                                {
                                        covered = true;
                                        break;
                                }
                        }
                        if (covered)
                                return;

                        for (size_t i = rects_.Count(); i-- > 0;)
                        {
                                if (Contains(rect, rects_[i]))
                                        rects_.Erase(&rects_[i]);
                        }

                        if (!rects_.Full())
                        {
                                rects_.Push(rect);
                                return;
                        }

                        const size_t before = rects_.Count();
                        MergeIfProfitable();
                        if (rects_.Count() == before)
                        {
                                overflow_ = true;
                                rects_.Clear();
                                return;
                        }
                }
        }

        /**
         * @brief Обрезать области экраном width × height.
         *
         * Области, целиком лежащие вне экрана, удаляются. При переполнении
         * состояние не меняется: оно и так означает полный экран.
         */
        void ClipToScreen(int width, int height)
        {
                if (overflow_)
                        return;

                if (width <= 0 || height <= 0)
                {
                        rects_.Clear();
                        return;
                }

                const Rect_i screen(Point2_i(0, 0), Point2_i(width, height));

                size_t i = 0;
                while (i < rects_.Count())
                {
                        const Rect_i clipped = Intersect(rects_[i], screen);
                        if (IsEmptyRect(clipped))
                        {
                                rects_.Erase(&rects_[i]);
                        }
                        else
                        {
                                rects_[i] = clipped;
                                ++i;
                        }
                }
        }

        /**
         * @brief Слить пары областей, если это выгодно.
         *
         * Две области заменяются их габаритом, если площадь габарита не больше
         * суммы площадей (перекрытие или общая граница): передаётся меньше или
         * столько же пикселей, но одним прямоугольником. Повторяется до
         * устойчивого состояния.
         */
        void MergeIfProfitable()
        {
                if (overflow_)
                        return;

                bool merged = true;
                while (merged)
                {
                        merged = false;
                        for (size_t i = 0; i < rects_.Count() && !merged; ++i)
                        {
                                for (size_t j = i + 1; j < rects_.Count(); ++j)
                                {
                                        const Rect_i mergedRect = BoundingBox(rects_[i], rects_[j]);
                                        if (Area(mergedRect) > Area(rects_[i]) + Area(rects_[j]))
                                                continue;

                                        rects_[i] = mergedRect;
                                        rects_.Erase(&rects_[j]);
                                        merged = true;
                                        break;
                                }
                        }
                }
        }

        void Clear()
        {
                rects_.Clear();
                overflow_ = false;
        }

        bool IsEmpty() const { return !overflow_ && rects_.Empty(); }
        bool Overflow() const { return overflow_; }
        size_t Count() const { return rects_.Count(); }

        const StaticList<Rect_i, MaxRects>& Rects() const { return rects_; }

private:
        static bool IsEmptyRect(const Rect_i& rect)
        {
                return rect.size.x <= 0 || rect.size.y <= 0;
        }

        static bool Contains(const Rect_i& outer, const Rect_i& inner)
        {
                return (
                        inner.pos.x >= outer.pos.x &&
                        inner.pos.y >= outer.pos.y &&
                        inner.pos.x + inner.size.x <= outer.pos.x + outer.size.x &&
                        inner.pos.y + inner.size.y <= outer.pos.y + outer.size.y
                );
        }

        static Rect_i Intersect(const Rect_i& a, const Rect_i& b)
        {
                const int x1 = a.pos.x > b.pos.x ? a.pos.x : b.pos.x;
                const int y1 = a.pos.y > b.pos.y ? a.pos.y : b.pos.y;
                const int ax2 = a.pos.x + a.size.x;
                const int bx2 = b.pos.x + b.size.x;
                const int ay2 = a.pos.y + a.size.y;
                const int by2 = b.pos.y + b.size.y;
                const int x2 = ax2 < bx2 ? ax2 : bx2;
                const int y2 = ay2 < by2 ? ay2 : by2;

                if (x2 <= x1 || y2 <= y1)
                        return Rect_i{};

                return Rect_i(Point2_i(x1, y1), Point2_i(x2 - x1, y2 - y1));
        }

        static Rect_i BoundingBox(const Rect_i& a, const Rect_i& b)
        {
                const int x1 = a.pos.x < b.pos.x ? a.pos.x : b.pos.x;
                const int y1 = a.pos.y < b.pos.y ? a.pos.y : b.pos.y;
                const int ax2 = a.pos.x + a.size.x;
                const int bx2 = b.pos.x + b.size.x;
                const int ay2 = a.pos.y + a.size.y;
                const int by2 = b.pos.y + b.size.y;
                const int x2 = ax2 > bx2 ? ax2 : bx2;
                const int y2 = ay2 > by2 ? ay2 : by2;

                return Rect_i(Point2_i(x1, y1), Point2_i(x2 - x1, y2 - y1));
        }

        static int64_t Area(const Rect_i& rect)
        {
                if (IsEmptyRect(rect))
                        return 0;

                return static_cast<int64_t>(rect.size.x) * rect.size.y;
        }

        StaticList<Rect_i, MaxRects> rects_{};
        bool overflow_{};
};
