/**
 * @file IButtonCatcher.hpp
 * @date Jul 24, 2026
 * @author Rakhimov T.
 */

#ifndef INC_INPUT_CATCHER_I_BUTTON_CATCHER_HPP_
#define INC_INPUT_CATCHER_I_BUTTON_CATCHER_HPP_

#include "LetoCoreExport.h"

#include <cstdint>

#include <Data/StaticList.hpp>
#include <SceneManager/ISceneObject.hpp>
#include <Time/Timer.hpp>

enum ButtonCatcherMode : uint16_t
{
    _BCM_SINGLE_PRESS     = (1 << 0),    ///< Callback on single press
    _BCM_SINGLE_RELEASE   = (1 << 1),    ///< Callback on single release
    _BCM_DOUBLE_CLICK     = (1 << 2),    ///< Callback on double click
    _BCM_HOLD             = (1 << 3),    ///< Callback on hold
    _BCM_HOLD_REPETITION  = (1 << 4),    ///< Callback on hold with repetition
    _BCM_HOLD_MULTIPLY    = (1 << 5),    ///< Callback on hold multiply 
};

class LETO_CORE_EXPORT IButtonCatcher : public ISceneObject
{    
public:
    IButtonCatcher() = default;

    virtual void Callback() = 0;

    void Reset();

    // Отловить вывод требуемого типа
    void Catch(uint8_t _button_id, uint16_t _mode);

    void SetHoldTime(uint32_t _hold_ms, uint32_t _multiply_ms = 0);

    void Draw(IScreen& screen, Point2_i offset = {}) { (void) screen; (void) offset; }

    void Loop() override;

    // Обработать событие пользовательского ввода
    bool ProcessInput(const AppEvent& event) override;

private:
    StaticList<uint8_t, 4> button_id;
    bool button_pressed[4]{};

    uint16_t mode{};

    bool GetIdxByID(uint8_t& idx, uint32_t id) const;

    const uint32_t double_ms{ 200 };
    uint32_t hold_ms{}, multiply_ms{};
    Timer repeatition_timer;

    bool pressed{};
    bool holded{};
    bool multiplied{};
    uint32_t last_click_ms{};
};

#endif
