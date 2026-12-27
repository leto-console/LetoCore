#include <gtest/gtest.h>

#include <Graphics/Invalidation.hpp>
#include <Drawable/IDrawable.hpp>

namespace
{

Rect_i last_rect{};
int call_count = 0;

void TestHandler(const Rect_i& rect)
{
        last_rect = rect;
        call_count++;
}

class TestDrawable : public IDrawable
{
public:
        void Draw(IScreen&, Point2_i = {}) override { }
};

}

class TestInvalidation : public ::testing::Test
{
protected:
        void SetUp() override
        {
                call_count = 0;
                last_rect = Rect_i{};
                leto::graphics::SetInvalidationHandler(&TestHandler);
        }

        void TearDown() override
        {
                leto::graphics::SetInvalidationHandler(nullptr);
        }
};

TEST_F(TestInvalidation, InvalidateRectCallsHandler)
{
        const Rect_i rect(Point2_i(10, 20), Point2_i(30, 40));
        leto::graphics::InvalidateRect(rect);

        EXPECT_EQ(call_count, 1);
        EXPECT_EQ(last_rect.pos.x, 10);
        EXPECT_EQ(last_rect.pos.y, 20);
        EXPECT_EQ(last_rect.size.x, 30);
        EXPECT_EQ(last_rect.size.y, 40);
}

TEST_F(TestInvalidation, SetPositionInvalidatesObjectRect)
{
        TestDrawable drawable;
        drawable.SetSize({20, 10});
        drawable.SetPosition({5, 7});

        ASSERT_GE(call_count, 1);
        EXPECT_EQ(last_rect.pos.x, 5);
        EXPECT_EQ(last_rect.pos.y, 7);
}

TEST_F(TestInvalidation, SetActiveInvalidatesObjectRect)
{
        TestDrawable drawable;
        drawable.SetSize({20, 10});
        drawable.SetPosition({5, 7});
        call_count = 0;

        drawable.SetActive(false);

        ASSERT_EQ(call_count, 1);
        EXPECT_EQ(last_rect.size.x, 20);
        EXPECT_EQ(last_rect.size.y, 10);
}

TEST(TestInvalidationNoHandler, InvalidateWithoutHandlerIsSafe)
{
        leto::graphics::SetInvalidationHandler(nullptr);
        TestDrawable drawable;
        drawable.SetPosition({1, 2});
        drawable.SetSize({3, 4});
        drawable.Invalidate();

        EXPECT_FALSE(drawable.IsValid());
}
