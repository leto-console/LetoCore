/**
 * @file MenuHolder.hpp
 * @date Mar 28, 2026
 * @author Rakhimov T.
 */

#ifndef INC_UI_MENU_MENU_HOLDER_HPP_
#define INC_UI_MENU_MENU_HOLDER_HPP_

#include "LetoCoreExport.h"

#include <Drawable/IDrawable.hpp>
#include <SceneManager/ISceneObject.hpp>
#include <Data/StaticText.hpp>
#include <Data/StaticListView.hpp>
#include <Input/Catchers/ButtonCatcher.hpp>
#include <Input/Catchers/EncoderCatcher.hpp>

enum class MenuHorizonAlignment : uint8_t
{
	LEFT,		// Выравнивание по левому краю
	CENTER,		// Выравнивание по центру
};

enum class MenuVerticalAlignment : uint8_t
{
	TOP,		// > наверху
	CENTER,		// > посередине
};

enum class MenuStyle : uint8_t
{
	STYLE_1,	// Стиль "> Элемент"
	STYLE_2,	// Стиль "> Элемент" с обводкой текста
	STYLE_3,	// Стиль "Элемент" с обводкой текста
};

class LETO_CORE_EXPORT MenuHolder : public ISceneObject
{
protected:
	int CharWidth = 8, CharHeight = 8;
	const LetoFont_V1* font{};
	LetoTextStyle_V1 style{1,1};
	MenuStyle menu_style = MenuStyle::STYLE_1;
	MenuHorizonAlignment horizon_align = MenuHorizonAlignment::LEFT;
	MenuVerticalAlignment vertical_align = MenuVerticalAlignment::TOP;

	int visible_elements{};				/// Количество видимых элементов меню (по умолчанию 8)

	int currentID{};					/// Индекс выделенной строки
	int topID{};						/// Индекс первой строки (сверху)

	bool reset_on_show{ true };			/// Сбрасывать ли автоматически меню при отображении
	bool ready_logic = false;			/// Включение логики `IsResultReady`
	bool ready = false;					/// В меню выбран элемент

	ButtonCatcher<MenuHolder> up_catcher, down_catcher, enter_cather;
	EncoderCatcher<MenuHolder> enc_catcher;

	void SubmitCatchers();
	
public:
	MenuHolder(uint8_t visible_elements = 8, Point2_i position = {}, bool ready_logic = false);

	void InitBaseCatchers();
	void EnableReadyLogic();	/// TODO: Сделать такую логику по умолчанию, пока что сохранено для обратной совместимости
	
	void ButtonCatchUp(uint8_t button_id);
	void ButtonCatchDown(uint8_t button_id);
	void ButtonCatchEnter(uint8_t button_id);
	void EncoderCatch(uint8_t encoder_id);

	void OnShow() override;
	void OnHide() override;

	virtual uint8_t Count() const = 0;
	virtual const StaticText32& GetText(int idx) const = 0;
	virtual RGBColor GetColor(int idx) const;
	virtual RGBColor GetAddColor(int idx) const;

	void SetCurrentID(uint8_t idx);
	uint8_t GetCurrentID() const { return currentID; }
	StaticText32 GetCurrentText() const { return GetText(currentID); }

	// Установить горизонтальное выравнивание
	void SetHorizonAlignment(MenuHorizonAlignment align);

	// Установить вертикальное выравнивание
	void SetVerticalAlignment(MenuVerticalAlignment align);

	void SetStyle(MenuStyle menu_style, const LetoFont_V1* font = nullptr, LetoTextStyle_V1 style = {1, 1});

	/// @brief Сбрасывать ли автоматически меню при отображении
	/// @param reset при `true` позиция курсора в `OnShow` в меню будет автоматически сброшена
	void SetResetOnShow(bool reset);

	void ResetCurrentID();

	bool IsResultReady(int& idx) const;
	void SubmitReady();

	virtual void Rotate(bool left);
	virtual void Up();
	virtual void Down();
	virtual void Enter();

	void Draw(IScreen& screen, Point2_i offset = {}) override;
	bool ProcessInput(const AppEvent& event) override;
	void Loop() override;
};

#endif
