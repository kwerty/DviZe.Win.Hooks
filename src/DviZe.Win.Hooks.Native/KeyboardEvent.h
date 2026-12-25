#pragma once

#include "KeyState.h"

namespace Kwerty::DviZe::Win::Hooks
{
    public ref class KeyboardEvent sealed
    {
    private:
        initonly Key key;
        initonly KeyState keyState;

    public:
        KeyboardEvent(Key key, KeyState keyState)
            : key(key), keyState(keyState)
        {
        }

        property Key Key
        {
            Kwerty::DviZe::Win::Key get()
            {
                return key;
            }
        }

        property KeyState KeyState
        {
            Kwerty::DviZe::Win::Hooks::KeyState get()
            {
                return keyState;
            }
        }

        property bool Cancel;
    };
}
