#pragma once

#include <optional>
#include <Windows.h>

enum class KeyStateNative
{
    Down,
    Up,
};

struct KeyboardHandlerState
{
    std::optional<DWORD> key;
    std::optional<KeyStateNative> keyState;
    void* managedCallback;
};

namespace DefaultKeyboardHandlerNative
{
    bool KeyboardProc(UINT msg, KBDLLHOOKSTRUCT* param, void* state);
}
