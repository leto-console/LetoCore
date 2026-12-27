#include <gtest/gtest.h>

#include <SceneManager/SceneManager.hpp>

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
                pixelSetCount++;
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
                fillCount++;
        }

        RGBColor At(int x, int y) const { return pixels[y][x]; }
        int FillCount() const { return fillCount; }
        int PixelSetCount() const { return pixelSetCount; }

private:
        RGBColor pixels[ScreenHeight][ScreenWidth]{};
        int fillCount{};
        int pixelSetCount{};
};

class TestScene : public IScene
{
public:
        TestScene(ISceneManager* scene_manager) : IScene{ scene_manager } { }

        void Draw(IScreen& screen) override
        {
                // Фон + метка в фиксированной точке, чтобы видеть, что сцена
                // рисуется даже в обрезанное окно
                screen.FillScreen(BlueColor);
                screen.PixelSet(1, 1, WhiteColor);
        }

        SCENE_NO_ARGS_BUILDER(TestScene)
};

class SwitchingScene : public TestScene
{
public:
        SwitchingScene(ISceneManager* scene_manager) : TestScene{ scene_manager } { }

        SCENE_NO_ARGS_BUILDER(SwitchingScene)
};

class TestSceneManagerDraw : public ::testing::Test
{
protected:
        class Manager : public SceneManager<4, 256, 512>
        {
        public:
                int sceneChangedCount{};

                void OnSceneChanged() override { sceneChangedCount++; }
        };

        Manager manager;
        FakeScreen screen;

        void ShowScene()
        {
                manager.AddSceneBuilder<TestScene>(1);
                manager.SwitchScene(1);
                manager.Loop();
        }
};

TEST_F(TestSceneManagerDraw, DrawFallbackPaintsFullScreen)
{
        ShowScene();

        manager.Draw(screen);

        EXPECT_EQ(screen.FillCount(), 2);
        EXPECT_EQ(screen.At(0, 0), BlueColor);
        EXPECT_EQ(screen.At(ScreenWidth - 1, ScreenHeight - 1), BlueColor);
        EXPECT_EQ(screen.At(1, 1), WhiteColor);
}

TEST_F(TestSceneManagerDraw, DrawClippedPaintsOnlyRect)
{
        ShowScene();

        manager.DrawClipped(screen, MakeRect(4, 2, 4, 3));

        EXPECT_EQ(screen.FillCount(), 0);

        for (int y = 0; y < ScreenHeight; ++y)
        {
                for (int x = 0; x < ScreenWidth; ++x)
                {
                        const bool inside = x >= 4 && x < 8 && y >= 2 && y < 5;
                        const RGBColor expected = inside
                                ? ((x == 1 && y == 1) ? WhiteColor : BlueColor)
                                : BlackColor;
                        EXPECT_EQ(screen.At(x, y), expected) << x << "," << y;
                }
        }
}

TEST_F(TestSceneManagerDraw, DrawClippedInsideRectPaintsBackgroundAndObjects)
{
        ShowScene();

        manager.DrawClipped(screen, MakeRect(0, 0, 4, 4));

        EXPECT_EQ(screen.At(1, 1), WhiteColor);
        EXPECT_EQ(screen.At(3, 3), BlueColor);
        EXPECT_EQ(screen.At(4, 4), BlackColor);
}

TEST_F(TestSceneManagerDraw, OnSceneChangedFiredOnSwitch)
{
        manager.AddSceneBuilder<TestScene>(1);
        manager.AddSceneBuilder<SwitchingScene>(2);

        EXPECT_EQ(manager.sceneChangedCount, 0);

        manager.SwitchScene(1);
        manager.Loop();
        EXPECT_EQ(manager.sceneChangedCount, 1);

        manager.SwitchScene(2);
        manager.Loop();
        EXPECT_EQ(manager.sceneChangedCount, 2);
}

TEST_F(TestSceneManagerDraw, DrawClippedClampsRectToScreen)
{
        ShowScene();

        manager.DrawClipped(screen, MakeRect(-4, -4, 6, 6));

        EXPECT_EQ(screen.At(0, 0), BlueColor);
        EXPECT_EQ(screen.At(1, 1), WhiteColor);
        EXPECT_EQ(screen.At(2, 2), BlackColor);
}

}
