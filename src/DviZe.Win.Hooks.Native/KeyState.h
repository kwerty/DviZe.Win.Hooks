#pragma once

#include "DefaultKeyboardHandlerNative.h"

namespace Kwerty::DviZe::Win::Hooks
{
    public enum class KeyState
    {
        Down = (int)KeyStateNative::Down,
        Up = (int)KeyStateNative::Up,
    };
}
