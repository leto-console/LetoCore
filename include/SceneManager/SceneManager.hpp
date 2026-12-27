/**
 * @file SceneManager.hpp
 * @date Aug 05, 2026
 * @author Rakhimov T.
 */

#pragma once

#include <SceneManager/IScene.hpp>
#include <SceneManager/ISceneBuilder.hpp>
#include <SceneManager/ISceneManager.hpp>
#include <LetoABI/AppEvent.h>
#include <Time/Timer.hpp>

#include <type_traits>
#include <utility>

#include <Data/ArenaAllocator.hpp>
#include <Data/RingFIFO_Static.hpp>

#include <Graphics/IDrawer.hpp>
#include <Graphics/ClippedScreen.hpp>
#include <Graphics/DirtyRegion.hpp>

template <uint32_t TScenesMaxCount, uint32_t TBuilderAllocSize, uint32_t TCommonAllocSize>
class SceneManager : public ISceneManager
{
protected:
	// ======================================== Main part ========================================
    ArenaAllocator<TBuilderAllocSize> builder_allocator;
    ArenaAllocator<TCommonAllocSize> common_allocator;

    const uint32_t scenesMaxCount = TScenesMaxCount;
    ISceneBuilder* sceneBuilders[TScenesMaxCount]{};

	uint32_t currentSceneID{};

	//===========================================================================================

    IAllocator& GetSceneAllocator() override final { return builder_allocator; }

	IScene* GetScene(uint32_t ID)
    {
        if (!GetBuilder(ID))
            return nullptr;
        return GetBuilder(ID)->GetObject();
    }
	IScene* GetCurrentScene() {	return GetScene(currentSceneID); }

	ISceneBuilder* GetBuilder(uint32_t ID)
    {
        if (!ID || ID >= scenesMaxCount)
            return nullptr;
        return sceneBuilders[ID];
    }
	ISceneBuilder* GetCurrentBuilder() { return GetBuilder(currentSceneID); }

	uint32_t switch_id{};
	bool switch_return{};

	void OnSceneSwitched()
    {
        if (!switch_id)
            return;

        //printf("OnSceneSwitched: %lu, %s\n", switch_id, switch_return ? "return" : "");

        if (GetBuilder(switch_id))
        {
            if (GetCurrentScene()) 
            {
                GetCurrentScene()->MainOnHide();
                GetCurrentBuilder()->MainDestroy(common_allocator);
            }
            GetBuilder(switch_id)->MainCreate(common_allocator)->MainOnShow();
            if (!switch_return)
                GetBuilder(switch_id)->SetPrevScene(currentSceneID);
            currentSceneID = switch_id;
            OnSceneChanged();

            //printf("Scene %lu switched to %lu\n", currentSceneID, switch_id);
        }
        else
        {
            //printf("Scene %lu not fount\n", switch_id);
        }

        switch_id = 0;
        switch_return = false;
    }

public:
	using ISceneManager::AddSceneBuilder;
	using ISceneManager::SwitchScene;

    //ISceneManager();
	~SceneManager() = default;

    IAllocator& GetCommonAllocator() override final { return common_allocator; }

	void AddSceneBuilder(uint32_t ID, ISceneBuilder* builder) override final
    {
        if (!ID || ID >= scenesMaxCount)
            return;
        sceneBuilders[ID] = builder;
    }

	void SwitchScene(uint32_t ID) override final
    {
        switch_id = ID;
        switch_return = false;
    }

	/**
	 * @brief Возврат на предыдущую сцену
	 */
	void Return() override final
    {
        uint32_t prev_id{};
        
        if (GetCurrentScene() && GetCurrentBuilder()->GetPrevScene(prev_id) && prev_id < scenesMaxCount)
        {
            switch_id = prev_id;
            switch_return = true;
        }
    }

	/// @brief Проверить, существует ли сцена с заданным идентификатор
	/// @param ID Идентификатор проверяемой сцены
	/// @return 
	bool IsExists(uint32_t ID) const override final
    {
        if (!ID || ID >= scenesMaxCount)
            return false;
        return sceneBuilders[ID];
    }

	uint32_t GetCurrentSceneID() const override final { return currentSceneID; }

	void ClearScenes() override
    {
        for (ISceneBuilder*& _builder : sceneBuilders)
        {
            if (!_builder) continue;
            _builder->MainDestroy(common_allocator);
            _builder = nullptr;
        }

        currentSceneID = 0;
        builder_allocator.Clear();
        common_allocator.Clear();
    }

	void Loop() override
    {
        if (GetCurrentScene()) 	
            GetCurrentScene()->MainLoop();
        
        OnSceneSwitched();
    }

        /// @brief Хук смены текущей сцены (SwitchScene/Return): сбросить dirty-состояние
        virtual void OnSceneChanged() { }

        /// @brief Полная перерисовка кадра: чёрный фон и текущая сцена
        void DrawFull(IScreen& screen)
    {
        screen.FillScreen(BlackColor);

        if (GetCurrentScene())
            GetCurrentScene()->MainDraw(screen);
    }

        /// @brief Перерисовать только прямоугольник кадра (фон + сцена), ограничив запись
        void DrawClipped(IScreen& screen, const Rect_i& rect)
    {
        ClippedScreen clipped(&screen, rect);
        clipped.FillScreen(BlackColor);

        if (GetCurrentScene())
            GetCurrentScene()->MainDraw(clipped);
    }

        /// @brief Fallback полного кадра (игры и прочие пользователи без dirty-состояния)
        void Draw(IScreen& screen) override
    {
        DrawFull(screen);
    }

	bool ProcessEvent(const AppEvent& event) override
    {
        return GetCurrentScene() && GetCurrentScene()->MainProcessInput(event);
    }
};
