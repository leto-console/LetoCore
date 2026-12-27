#include <gtest/gtest.h>

#include <Graphics/DirtyRegion.hpp>

namespace
{

constexpr int ScreenWidth = 160;
constexpr int ScreenHeight = 128;

Rect_i MakeRect(int x, int y, int w, int h)
{
        return Rect_i(Point2_i(x, y), Point2_i(w, h));
}

}

class TestDirtyRegion : public ::testing::Test
{
};

TEST_F(TestDirtyRegion, InitIsEmpty)
{
        DirtyRegion region;

        EXPECT_TRUE(region.IsEmpty());
        EXPECT_FALSE(region.Overflow());
        EXPECT_EQ(region.Count(), 0u);
}

TEST_F(TestDirtyRegion, AddSingleRect)
{
        DirtyRegion region;
        const Rect_i rect = MakeRect(10, 20, 30, 40);

        region.Add(rect);

        EXPECT_FALSE(region.IsEmpty());
        EXPECT_FALSE(region.Overflow());
        ASSERT_EQ(region.Count(), 1u);
        EXPECT_EQ(region.Rects()[0], rect);
}

TEST_F(TestDirtyRegion, AddEmptyRectIgnored)
{
        DirtyRegion region;

        region.Add(MakeRect(10, 10, 0, 10));
        region.Add(MakeRect(10, 10, 10, 0));
        region.Add(MakeRect(10, 10, -5, 10));
        region.Add(MakeRect(10, 10, 10, -5));

        EXPECT_TRUE(region.IsEmpty());
        EXPECT_EQ(region.Count(), 0u);
}

TEST_F(TestDirtyRegion, AddContainedRectIgnored)
{
        DirtyRegion region;
        const Rect_i outer = MakeRect(0, 0, 100, 100);

        region.Add(outer);
        region.Add(MakeRect(10, 10, 20, 20));
        region.Add(outer);

        ASSERT_EQ(region.Count(), 1u);
        EXPECT_EQ(region.Rects()[0], outer);
}

TEST_F(TestDirtyRegion, AddCoveringRectReplacesContained)
{
        DirtyRegion region;
        const Rect_i outer = MakeRect(0, 0, 100, 100);

        region.Add(MakeRect(10, 10, 20, 20));
        region.Add(MakeRect(50, 50, 20, 20));
        region.Add(outer);

        ASSERT_EQ(region.Count(), 1u);
        EXPECT_EQ(region.Rects()[0], outer);
}

TEST_F(TestDirtyRegion, ClipToScreenKeepsInsideRect)
{
        DirtyRegion region;
        const Rect_i inside = MakeRect(10, 20, 30, 40);

        region.Add(inside);
        region.ClipToScreen(ScreenWidth, ScreenHeight);

        ASSERT_EQ(region.Count(), 1u);
        EXPECT_EQ(region.Rects()[0], inside);
}

TEST_F(TestDirtyRegion, ClipToScreenTrimsOutsideParts)
{
        DirtyRegion region;

        region.Add(MakeRect(-10, -20, 30, 40));
        region.Add(MakeRect(150, 120, 50, 50));
        region.ClipToScreen(ScreenWidth, ScreenHeight);

        ASSERT_EQ(region.Count(), 2u);
        EXPECT_EQ(region.Rects()[0], MakeRect(0, 0, 20, 20));
        EXPECT_EQ(region.Rects()[1], MakeRect(150, 120, 10, 8));
}

TEST_F(TestDirtyRegion, ClipToScreenDropsFullyOutsideRects)
{
        DirtyRegion region;

        region.Add(MakeRect(-50, 10, 20, 20));
        region.Add(MakeRect(10, 200, 20, 20));
        region.Add(MakeRect(160, 0, 10, 10));
        region.Add(MakeRect(30, 30, 10, 10));
        region.ClipToScreen(ScreenWidth, ScreenHeight);

        ASSERT_EQ(region.Count(), 1u);
        EXPECT_EQ(region.Rects()[0], MakeRect(30, 30, 10, 10));
}

TEST_F(TestDirtyRegion, ClipToScreenZeroSizeClears)
{
        DirtyRegion region;
        region.Add(MakeRect(10, 10, 10, 10));

        region.ClipToScreen(0, ScreenHeight);

        EXPECT_TRUE(region.IsEmpty());
        EXPECT_EQ(region.Count(), 0u);
}

TEST_F(TestDirtyRegion, MergeOverlappingRects)
{
        DirtyRegion region;

        region.Add(MakeRect(0, 0, 10, 10));
        region.Add(MakeRect(5, 0, 10, 10));
        region.MergeIfProfitable();

        ASSERT_EQ(region.Count(), 1u);
        EXPECT_EQ(region.Rects()[0], MakeRect(0, 0, 15, 10));
}

TEST_F(TestDirtyRegion, MergeAdjacentRects)
{
        DirtyRegion region;

        region.Add(MakeRect(0, 0, 10, 10));
        region.Add(MakeRect(10, 0, 10, 10));
        region.MergeIfProfitable();

        ASSERT_EQ(region.Count(), 1u);
        EXPECT_EQ(region.Rects()[0], MakeRect(0, 0, 20, 10));
}

TEST_F(TestDirtyRegion, MergeNotProfitableKeepsSeparateRects)
{
        DirtyRegion region;
        const Rect_i first = MakeRect(0, 0, 10, 10);
        const Rect_i second = MakeRect(50, 50, 10, 10);

        region.Add(first);
        region.Add(second);
        region.MergeIfProfitable();

        ASSERT_EQ(region.Count(), 2u);
        EXPECT_EQ(region.Rects()[0], first);
        EXPECT_EQ(region.Rects()[1], second);
}

TEST_F(TestDirtyRegion, MergeVerticalGapNotProfitable)
{
        DirtyRegion region;

        region.Add(MakeRect(0, 0, 10, 10));
        region.Add(MakeRect(0, 20, 10, 10));
        region.MergeIfProfitable();

        EXPECT_EQ(region.Count(), 2u);
}

TEST_F(TestDirtyRegion, MergeChainCollapsesToSingleRect)
{
        DirtyRegion region;

        region.Add(MakeRect(0, 0, 10, 10));
        region.Add(MakeRect(10, 0, 10, 10));
        region.Add(MakeRect(20, 0, 10, 10));
        region.Add(MakeRect(30, 0, 10, 10));
        region.MergeIfProfitable();

        ASSERT_EQ(region.Count(), 1u);
        EXPECT_EQ(region.Rects()[0], MakeRect(0, 0, 40, 10));
}

TEST_F(TestDirtyRegion, MergeDoesNotChangeEmptyRegion)
{
        DirtyRegion region;

        region.MergeIfProfitable();

        EXPECT_TRUE(region.IsEmpty());
        EXPECT_EQ(region.Count(), 0u);
}

TEST_F(TestDirtyRegion, OverflowOnCapacityExceeded)
{
        DirtyRegion region;

        for (size_t i = 0; i < DirtyRegion::MaxRects; ++i)
        {
                region.Add(MakeRect(static_cast<int>(i) * 10, 0, 4, 4));
                EXPECT_FALSE(region.Overflow()) << "i = " << i;
        }

        EXPECT_EQ(region.Count(), DirtyRegion::MaxRects);

        region.Add(MakeRect(0, 100, 4, 4));

        EXPECT_TRUE(region.Overflow());
        EXPECT_FALSE(region.IsEmpty());
        EXPECT_EQ(region.Count(), 0u);
}

TEST_F(TestDirtyRegion, OverflowIgnoresFurtherChanges)
{
        DirtyRegion region;

        for (size_t i = 0; i < DirtyRegion::MaxRects; ++i)
                region.Add(MakeRect(static_cast<int>(i) * 10, 0, 4, 4));
        region.Add(MakeRect(0, 100, 4, 4));

        region.Add(MakeRect(0, 110, 4, 4));
        region.MergeIfProfitable();
        region.ClipToScreen(ScreenWidth, ScreenHeight);

        EXPECT_TRUE(region.Overflow());
        EXPECT_EQ(region.Count(), 0u);
}

TEST_F(TestDirtyRegion, AddAtCapacityMergesBeforeOverflow)
{
        DirtyRegion region;

        for (size_t i = 0; i < DirtyRegion::MaxRects; ++i)
                region.Add(MakeRect(static_cast<int>(i) * 4, 0, 4, 2));
        ASSERT_EQ(region.Count(), DirtyRegion::MaxRects);

        region.Add(MakeRect(2, 10, 4, 2));

        EXPECT_FALSE(region.Overflow());
        ASSERT_EQ(region.Count(), 2u);
        EXPECT_EQ(region.Rects()[0], MakeRect(0, 0, 64, 2));
        EXPECT_EQ(region.Rects()[1], MakeRect(2, 10, 4, 2));
}

TEST_F(TestDirtyRegion, ClearResetsState)
{
        DirtyRegion region;

        for (size_t i = 0; i < DirtyRegion::MaxRects; ++i)
                region.Add(MakeRect(static_cast<int>(i) * 10, 0, 4, 4));
        region.Add(MakeRect(0, 100, 4, 4));
        ASSERT_TRUE(region.Overflow());

        region.Clear();

        EXPECT_TRUE(region.IsEmpty());
        EXPECT_FALSE(region.Overflow());
        EXPECT_EQ(region.Count(), 0u);

        region.Add(MakeRect(1, 1, 2, 2));
        ASSERT_EQ(region.Count(), 1u);
        EXPECT_EQ(region.Rects()[0], MakeRect(1, 1, 2, 2));
}
