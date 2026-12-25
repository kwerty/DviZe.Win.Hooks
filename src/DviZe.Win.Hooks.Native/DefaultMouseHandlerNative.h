#pragma once

#include <optional>
#include <Windows.h>

enum class MouseActionNative
{
    LeftButtonDown,
    LeftButtonUp,
    RightButtonDown,
    RightButtonUp,
    MiddleButtonDown,
    MiddleButtonUp,
    XButton1Down,
    XButton1Up,
    XButton2Down,
    XButton2Up,
    WheelUp,
    WheelDown,
};

struct MouseHandlerState
{
    std::optional<MouseActionNative> action;
    void* managedCallback;
};

namespace DefaultMouseHandlerNative
{
    bool MouseProc(UINT msg, MSLLHOOKSTRUCT* param, void* state);
}
