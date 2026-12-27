#include <gtest/gtest.h>

#include <cstring>

#include <Graphics/ClippedScreen.hpp>

namespace
{

constexpr int ScreenWidth = 16;
constexpr int ScreenHeight = 8;

Rect_i MakeRect(int x, int y, int w, int h)
{
        return Rect_i(Point2_i(x, y), Point2_i(w, h));
}

class FakeScreen : public IScreen
{
public:
        int Width() const override { return ScreenWidth; }
        int Height() const override { return ScreenHeight; }

        void PixelSet(int x, int y, RGBColor color) override
        {
                if (x < 0 || y < 0 || x >= ScreenWidth || y >= ScreenHeight)
                        return;

                pixels[y][x] = color;
                setCount++;
        }

        RGBColor PixelGet(int x, int y) override
        {
                if (x < 0 || y < 0 || x >= ScreenWidth || y >= ScreenHeight)
                        return BlackColor;

                return pixels[y][x];
        }

        void FillScreen(RGBColor color) override
        {
                for (int y = 0; y < ScreenHeight; ++y)
                        for (int x = 0; x < ScreenWidth; ++x)
                                pixels[y][x] = color;
                setCount += ScreenWidth * ScreenHeight;
        }

        RGBColor At(int x, int y) const
        {
                return pixels[y][x];
        }

        int SetCount() const { return setCount; }

private:
        RGBColor pixels[ScreenHeight][ScreenWidth]{};
        int setCount{};
};

}

class TestClippedScreen : public ::testing::Test
{
protected:
        FakeScreen base;
        ClippedScreen clipped{ &base, MakeRect(4, 2, 6, 4) };
};

TEST_F(TestClippedScreen, SizeForwardedToBaseScreen)
{
        EXPECT_EQ(clipped.Width(), ScreenWidth);
        EXPECT_EQ(clipped.Height(), ScreenHeight);
}

TEST_F(TestClippedScreen, PixelSetInsideClipPassesThrough)
{
        clipped.PixelSet(4, 2, WhiteColor);

        EXPECT_EQ(base.At(4, 2), WhiteColor);
        EXPECT_EQ(base.SetCount(), 1);
}

TEST_F(TestClippedScreen, PixelSetOutsideClipIgnored)
{
        clipped.PixelSet(3, 3, WhiteColor);
        clipped.PixelSet(3, 2, WhiteColor);
        clipped.PixelSet(10, 3, WhiteColor);
        clipped.PixelSet(4, 1, WhiteColor);
        clipped.PixelSet(4, 6, WhiteColor);
        clipped.PixelSet(0, 0, WhiteColor);

        for (int y = 0; y < ScreenHeight; ++y)
                for (int x = 0; x < ScreenWidth; ++x)
                        EXPECT_EQ(base.At(x, y), BlackColor) << x << "," << y;

        EXPECT_EQ(base.SetCount(), 0);
}

TEST_F(TestClippedScreen, ClipBoundaryIsHalfOpen)
{
        clipped.PixelSet(9, 5, WhiteColor);
        clipped.PixelSet(10, 5, WhiteColor);
        clipped.PixelSet(9, 6, WhiteColor);

        EXPECT_EQ(base.At(9, 5), WhiteColor);
        EXPECT_EQ(base.At(10, 5), BlackColor);
        EXPECT_EQ(base.At(9, 6), BlackColor);
}

TEST_F(TestClippedScreen, PixelGetForwardedOutsideClip)
{
        base.PixelSet(12, 1, WhiteColor);

        EXPECT_EQ(clipped.PixelGet(12, 1), WhiteColor);
        EXPECT_EQ(clipped.PixelGet(0, 0), BlackColor);
}

TEST_F(TestClippedScreen, FillScreenPaintsOnlyClipArea)
{
        clipped.FillScreen(WhiteColor);

        EXPECT_EQ(base.SetCount(), 6 * 4);

        for (int y = 0; y < ScreenHeight; ++y)
        {
                for (int x = 0; x < ScreenWidth; ++x)
                {
                        const bool inside = x >= 4 && x < 10 && y >= 2 && y < 6;
                        EXPECT_EQ(base.At(x, y), inside ? WhiteColor : BlackColor)
                                << x << "," << y;
                }
        }
}

TEST_F(TestClippedScreen, ClipOutsideScreenIsTruncated)
{
        ClippedScreen partial(&base, MakeRect(-2, -1, 5, 3));
        partial.FillScreen(WhiteColor);

        EXPECT_EQ(base.SetCount(), 3 * 2);
        EXPECT_EQ(base.At(0, 0), WhiteColor);
        EXPECT_EQ(base.At(2, 1), WhiteColor);
        EXPECT_EQ(base.At(3, 0), BlackColor);
        EXPECT_EQ(base.At(0, 2), BlackColor);
}

TEST_F(TestClippedScreen, ClipCompletelyOutsideScreenPaintsNothing)
{
        ClippedScreen outside(&base, MakeRect(20, 20, 5, 5));
        outside.FillScreen(WhiteColor);
        outside.PixelSet(20, 20, WhiteColor);

        EXPECT_EQ(base.SetCount(), 0);
}

TEST_F(TestClippedScreen, EmptyClipPaintsNothing)
{
        ClippedScreen empty(&base, MakeRect(2, 2, 0, 4));
        empty.FillScreen(WhiteColor);
        empty.PixelSet(2, 2, WhiteColor);

        EXPECT_EQ(base.SetCount(), 0);
}

TEST_F(TestClippedScreen, SetClipChangesWindow)
{
        clipped.SetClip(MakeRect(0, 0, 2, 2));

        clipped.PixelSet(4, 2, WhiteColor);
        clipped.PixelSet(1, 1, WhiteColor);

        EXPECT_EQ(base.At(4, 2), BlackColor);
        EXPECT_EQ(base.At(1, 1), WhiteColor);
}
