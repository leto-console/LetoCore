/**
 * @file IScene.hpp
 * @date Oct 19, 2025
 * @author Rakhimov T.
 */

#ifndef INC_SCENE_MANAGER_I_SCENE_HPP_
#define INC_SCENE_MANAGER_I_SCENE_HPP_

#include "LetoCoreExport.h"
#include <type_traits>

#include <Graphics/IScreen.hpp>
#include <LetoABI/AppEvent.h>
#include <Data/StaticList.hpp>
#include <SceneManager/ISceneObject.hpp>
#include <SceneManager/ISceneManager.hpp>

/**
 * @brief Интерфейс экранной сцены
 * @headerfile IScene.hpp <SceneManager/IScene.hpp>
 */
class IScene
{
protected:
	ISceneManager* scene_manager;

	/// TODO: Сделать двунаправленный связанный список, чтобы не привязываться к количеству объектов
	/// Объекты экранной сцены
	StaticList<ISceneObject*, 16> objects{};

public:
    IScene(ISceneManager* scene_manager) : scene_manager{ scene_manager } { }

	virtual ~IScene() = default;

	virtual void Draw(IScreen& screen) { };
	virtual void Loop() { };
	virtual bool ProcessInput(const AppEvent& event) { return false; };

	void AddObject(ISceneObject* object)
	{
		objects.Push(object);
	}

	template <typename Object, typename... Args>
	Object* AddObject(Args... args)
	{
		static_assert(std::is_base_of<ISceneObject, Object>::value);
		Object* object{};
		if (!objects.Full())
		{
			object = scene_manager->GetCommonAllocator().Make<Object>(std::forward<Args>(args)...);
			objects.Push(object);
		}
		return object;
	}

	/**
	 * @brief Функция, вызываемая при входе в сцену
	 */
	virtual void OnShow() {	}

	/**
	 * @brief Функция, вызываемая при выходе из сцены
	 */
	virtual void OnHide() {}

	/**
	 * @brief Главная функция, вызываемая при входе в сцену
	 */
	virtual void MainOnShow() 
	{
		OnShow();
		for (ISceneObject*& obj : objects)
			obj->OnShow();
	}

	/**
	 * @brief Главная функция, вызываемая при выходе из сцены
	 */
	virtual void MainOnHide() 
	{
		OnHide();
		for (ISceneObject*& obj : objects)
			obj->OnHide();
	}

	/**
	 * @brief Главная функция отрисовки сцены
	 */
	virtual void MainDraw(IScreen& screen) 
	{
		for (ISceneObject*& obj : objects.reversed())
			obj->MainDraw(screen);
		Draw(screen);
	}

	/**
	 * @brief Главная функция фоновой обработки
	 */
	virtual void MainLoop()
	{
		for (ISceneObject*& obj : objects)
			obj->MainLoop();
		Loop();
	}

	/**
	 * @brief Главная функция обработки событий
	 */
	virtual bool MainProcessInput(const AppEvent& event)
	{
		for (ISceneObject*& obj : objects)
		{
			if (obj->MainProcessInput(event)) 
				return true;
		}
		return ProcessInput(event);
	}
};

#endif
