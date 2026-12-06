#include <UI/Menu/MenuHolder.hpp>

#include <Input/ButtonEvent.hpp>
#include <Input/SystemInputID.hpp>

#include <LetoFunctions/Draw.hpp>
#include <LetoFunctions/Font.hpp>

MenuHolder::MenuHolder(uint8_t visible_elements, Point2_i position, bool ready_logic)
	: visible_elements{ visible_elements }, 
	up_catcher{ this, &MenuHolder::Up },
	down_catcher{ this, &MenuHolder::Down },
	enter_cather{ this, &MenuHolder::Enter },
	enc_catcher{ this, &MenuHolder::Rotate },
	ready_logic{ ready_logic }
{
	SetPosition(position);
	SetStyle(MenuStyle::STYLE_1);
}

void MenuHolder::InitBaseCatchers()
{
	ButtonCatchUp(SYSTEM_BTN_UP);
	ButtonCatchDown(SYSTEM_BTN_DOWN);
	ButtonCatchEnter(SYSTEM_BTN_ENTER);
	ButtonCatchEnter(SYSTEM_BTN_RIGHT);
	EncoderCatch(SYSTEM_ENC_MAIN);
}

void MenuHolder::EnableReadyLogic()
{
	ready_logic = true;
}

void MenuHolder::ButtonCatchUp(uint8_t button_id)
{
	up_catcher.Catch(button_id, BCM_SINGLE_PRESS | BCM_HOLD_REPETITION);
	up_catcher.SetHoldTime(200, 100);
}

void MenuHolder::ButtonCatchDown(uint8_t button_id)
{
	down_catcher.Catch(button_id, BCM_SINGLE_PRESS | BCM_HOLD_REPETITION);
	down_catcher.SetHoldTime(200, 100);
}

void MenuHolder::ButtonCatchEnter(uint8_t button_id)
{
	enter_cather.Catch(button_id, BCM_SINGLE_PRESS);
}

void MenuHolder::EncoderCatch(uint8_t encoder_id)
{
	enc_catcher.Catch(encoder_id, ECM_ROTATE);
}

void MenuHolder::OnShow()
{
	if (reset_on_show) 
		ResetCurrentID();
}

void MenuHolder::OnHide()
{
	enter_cather.Reset();
	up_catcher.Reset();
	down_catcher.Reset();
	enc_catcher.Reset();
}

RGBColor MenuHolder::GetColor(int idx) const
{
	return WhiteColor;
}

RGBColor MenuHolder::GetAddColor(int idx) const
{
    return GetColor(idx);
}

void MenuHolder::SetCurrentID(uint8_t idx)
{
	if (Count() == 0) idx = 0;
	else if (idx >= Count() - 1) idx = Count() - 1;
	currentID = idx;
}

void MenuHolder::SetStyle(MenuStyle menu_style, const LetoFont_V1* font, LetoTextStyle_V1 style)
{
	this->menu_style = menu_style;
	this->style = style;
	this->font = font;
	CharWidth = leto::graphics::GetTextWidth(">", font, style);
	CharHeight = leto::font::GetHeight(font) + 2;
	ResetCurrentID();
}

void MenuHolder::SetResetOnShow(bool reset)
{
	reset_on_show = reset;
}

void MenuHolder::SetHorizonAlignment(MenuHorizonAlignment align)
{
	this->horizon_align = align;
	ResetCurrentID();
}

void MenuHolder::SetVerticalAlignment(MenuVerticalAlignment align)
{
	this->vertical_align = align;
	ResetCurrentID();
}

void MenuHolder::ResetCurrentID()
{
	currentID = topID = 0;
	ready = false;
	if (vertical_align == MenuVerticalAlignment::CENTER)
	{
		topID = currentID - visible_elements / 2;
	}
}

bool MenuHolder::IsResultReady(int &idx) const
{
	if (!ready_logic || !IDrawable::IsActive() || !ready)
		return false;
	idx = currentID;
	return true;
}

void MenuHolder::SubmitReady()
{
	ready = false;
	SubmitCatchers();
}

void MenuHolder::SubmitCatchers()
{
	enter_cather.Reset();
	up_catcher.Reset();
	down_catcher.Reset();
	enc_catcher.Reset();
}

void MenuHolder::Rotate(bool left)
{
	if (left)	Up();
	else		Down();
}

void MenuHolder::Up()
{
	if (ready_logic && ready || currentID == 0) return;
	currentID--;

	if (vertical_align == MenuVerticalAlignment::CENTER)
	{
		topID = currentID - visible_elements / 2;
	}
	else
	{
		if (currentID < topID) topID = currentID;
	}
}

void MenuHolder::Down()
{
	if (ready_logic && ready || currentID >= Count() - 1) return;
	currentID++;

	if (vertical_align == MenuVerticalAlignment::CENTER)
	{
		topID = currentID - visible_elements / 2;
	}
	else
	{
		if (currentID >= topID + visible_elements) topID = currentID - visible_elements + 1;
	}
}

void MenuHolder::Enter()
{
	ready = true;
}

void MenuHolder::Draw(IScreen& screen, Point2_i offset)
{
	for (int i = topID; i < Count() && i < topID + visible_elements; i++)
	{
		if (i < 0)
			continue;

		int elem_offset_x = position.x + offset.x + 1;
		int elem_offset_y = position.y + offset.y + (i - topID) * CharHeight;

		if (vertical_align == MenuVerticalAlignment::CENTER)
		{
			elem_offset_y -= (visible_elements / 2) * CharHeight;
		}

		if (horizon_align == MenuHorizonAlignment::CENTER && menu_style == MenuStyle::STYLE_3)
		{
			elem_offset_x -= leto::graphics::GetTextWidth(GetText(i), font, style) / 2;
		}

		bool inverse = menu_style == MenuStyle::STYLE_1 ? false : i == currentID;
		LetoColor_V1 main_clr = inverse ? BlackColor : GetColor(i);
		LetoColor_V1 back_clr = inverse ? GetColor(i) : BlackColor;
		
		leto::graphics::DrawString(
			IScreen::ToHandle(&screen),
			{
				menu_style == MenuStyle::STYLE_3 ? elem_offset_x : CharWidth + elem_offset_x,
				elem_offset_y,
			},
			GetText(i),
			GlyphFont::ToHandle(GlyphFont::Find(6, LFT_V1_MONO_NORMAL)),
			main_clr,
			back_clr,
			style
		);
	}

	static constexpr StaticText<8> symbol = ">";

	if (menu_style != MenuStyle::STYLE_3 && Count() > 0)
	{
		if (vertical_align == MenuVerticalAlignment::CENTER)
		{
			leto::graphics::DrawString(
				IScreen::ToHandle(&screen),
				position + offset,
				symbol,
				GlyphFont::ToHandle(GlyphFont::Find(6, LFT_V1_MONO_NORMAL)),
				GetAddColor(currentID), 
				TransparentColor,	
				style
			);
			return;
		}
		
		int id = currentID - topID;

		if (id >= 0 || id < visible_elements)
		{
			leto::graphics::DrawString(
				IScreen::ToHandle(&screen),
				position + offset + Point2_i{0, id*CharHeight},
				symbol,
				GlyphFont::ToHandle(GlyphFont::Find(6, LFT_V1_MONO_NORMAL)),
				GetAddColor(currentID),
				TransparentColor,
				style
			);
		}
	}
}

bool MenuHolder::ProcessInput(const AppEvent& event)
{	
	if (ready_logic && ready) return true;

	if (up_catcher.ProcessInput(event) ||
		down_catcher.ProcessInput(event) ||
		ready_logic && enter_cather.ProcessInput(event) ||
		enc_catcher.ProcessInput(event))
		return true;

	return false;
}

void MenuHolder::Loop()
{
	up_catcher.Loop();
	down_catcher.Loop();
	enter_cather.Loop();
	enc_catcher.Loop();
}
