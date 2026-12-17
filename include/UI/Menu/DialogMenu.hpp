/**
 * @file DialogMenu.hpp
 * @date Feb 25, 2026
 * @author Rakhimov T.
 */

#ifndef INC_UI_DIALOG_MENU_HPP_
#define INC_UI_DIALOG_MENU_HPP_

#include <LetoAPI_V1/LetoAPI_V1.h>

#include <Drawable/IDrawable.hpp>
#include <SceneManager/ISceneObject.hpp>
#include <Input/SystemInputID.hpp>
#include <Input/Catchers/ButtonCatcher.hpp>
#include <Input/ButtonEvent.hpp>

#include <UI/Menu/ParamMenu.hpp>

#include <LetoFunctions/Draw.hpp>
#include <LetoFunctions/Font.hpp>
#include <LetoFunctions/Globals.hpp>

template <typename Param, uint8_t MaxSize>
class DialogParamMenu : public ISceneObject
{
protected:
	enum { TEXT_SIZE = 3 };

	StaticText32 text[TEXT_SIZE]{};
	ParamMenu<Param, MaxSize> menu;
	bool ready = false;

	uint32_t active_ms{};

	ButtonCatcher<DialogParamMenu> enter_catcher;

	const LetoFont_V1* font{};

public:
	DialogParamMenu() : menu{ 3 }
	{
		font = leto::font::FindFont(6, LFT_V1_MONO_NORMAL);
		menu.SetStyle(MenuStyle::STYLE_3, font);
		menu.SetHorizonAlignment(MenuHorizonAlignment::CENTER);
		menu.Enable();
		Disable();
	}

	void InitBaseCatchers()
	{
		menu.InitBaseCatchers();
		ButtonCatchEnter(SYSTEM_BTN_ENTER);
		ButtonCatchEnter(SYSTEM_BTN_RIGHT);
	}

	void OnShow() override
	{
		ResetCurrentID();
	}

	void ButtonCatchUp(uint8_t button_id) 		{ menu.ButtonCatchUp(button_id); }
	void ButtonCatchDown(uint8_t button_id)		{ menu.ButtonCatchDown(button_id); }
	void ButtonCatchEnter(uint8_t button_id)	{ enter_catcher.Catch(button_id, _BCM_SINGLE_PRESS); }

	void SetText(int level, const StaticText32& text)
	{
		if (level >= TEXT_SIZE)
			return;
		this->text[level] = text;
	}

	void AppendMenuItem(const StaticText32& text, Param param)
	{
		menu.AppendMenuItem(text, param);
	}

	void Clear()
	{
		menu.Clear();
	}

	void ResetCurrentID()
	{
		menu.ResetCurrentID();
	}

	// Флаг готовности результата
	bool IsResultReady(Param& param) const
	{
		if (!IDrawable::IsActive() || !ready)
			return false;
		param = menu.GetCurrentParam();
		return true;
	}

	// Включить отображение
	void Enable()
	{
		ISceneObject::Enable();
		ready = false;
		menu.Capture(true);
		menu.ResetCurrentID();
		active_ms = leto_api_v1->Globals->GetCurrentMs();
	}

	// Снять с отображения
	void Disable()
	{
		ISceneObject::Disable();
		ready = false;
		menu.Capture(false);
	}

	void Draw(IScreen& screen, Point2_i offset = {}) override
	{
		if (!IsActive())
			return;
		
		Point2_i pos = position + offset;

		int left{ 64 }, right{ };
		int up{ 4 }, down{ 65 };
		for (int i = 0; i < TEXT_SIZE; ++i)
		{
			int w_2 = leto::graphics::GetTextWidth(text[i], font) / 2;
			if (pos.x - w_2 < left)
				left = pos.x - w_2;
			if (pos.x + w_2 > right)
				right = pos.x + w_2;
		}
		for (int i = 0; i < menu.Count(); ++i)
		{
			int w_2 = leto::graphics::GetTextWidth(menu.GetText(i), font) / 2;
			if (pos.x - w_2 < left)
				left = pos.x - w_2;
			if (pos.x + w_2 > right)
				right = pos.x + w_2;
		}

		left -= 4;
		right += 4;

		// Меню с рамками
		constexpr int margin = 2;
		leto_api_v1->Graphics->DrawRoundRect(IScreen::ToHandle(&screen), left-margin, up-margin, right-left+2*margin, down-up+2*margin, 6, 0, BlackColor);
		leto_api_v1->Graphics->DrawRoundRect(IScreen::ToHandle(&screen), left, up, right-left, down-up, 6, 1, WhiteColor);

		// TODO: offset's
		for (int i = 0; i < TEXT_SIZE; ++i)
		{
			leto::graphics::DrawString(
				IScreen::ToHandle(&screen),
				{pos.x - static_cast<int>(leto::graphics::GetTextWidth(text[i], font)) / 2, 8 * (i + 1)},
				text[i],
				font,
				WhiteColor,
				BlackColor
			);
		}

		menu.Draw(screen, {pos.x, 36});
	}

	bool ProcessInput(const AppEvent& input) override
	{
		if (menu.ProcessInput(input))
			return true;
		else if ((enter_catcher.ProcessInput(input)) && leto::globals::GetCurrentMs() - active_ms > 200)
			ready = true;

		return true;
	}

	void Loop() override
	{
		menu.MainLoop();
	}
};

#endif
