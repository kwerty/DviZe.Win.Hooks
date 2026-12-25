#pragma once

#include "DefaultMouseHandlerNative.h"

namespace Kwerty::DviZe::Win::Hooks
{
    public enum class MouseAction
    {
        LeftButtonDown = (int)MouseActionNative::LeftButtonDown,
        LeftButtonUp = (int)MouseActionNative::LeftButtonUp,
        RightButtonDown = (int)MouseActionNative::RightButtonDown,
        RightButtonUp = (int)MouseActionNative::RightButtonUp,
        MiddleButtonDown = (int)MouseActionNative::MiddleButtonDown,
        MiddleButtonUp = (int)MouseActionNative::MiddleButtonUp,
        XButton1Down = (int)MouseActionNative::XButton1Down,
        XButton1Up = (int)MouseActionNative::XButton1Up,
        XButton2Down = (int)MouseActionNative::XButton2Down,
        XButton2Up = (int)MouseActionNative::XButton2Up,
        WheelUp = (int)MouseActionNative::WheelUp,
        WheelDown = (int)MouseActionNative::WheelDown,
    };
}
