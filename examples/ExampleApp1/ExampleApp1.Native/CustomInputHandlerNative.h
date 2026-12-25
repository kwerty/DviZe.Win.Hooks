#pragma once

#include <Windows.h>

struct HandlerState
{
    bool leftButtonDown;
};

namespace CustomInputHandlerNative
{
    bool KeyboardProc(UINT msg, KBDLLHOOKSTRUCT* param, void* state);

    bool MouseProc(UINT msg, MSLLHOOKSTRUCT* param, void* state);
}
