#include "DefaultKeyboardHandler.h"
#include "DefaultKeyboardHandlerNative.h"
#include <Windows.h>

bool DefaultKeyboardHandlerNative::KeyboardProc(UINT msg, KBDLLHOOKSTRUCT* param, void* state)
{
    if (param->flags & LLKHF_INJECTED)
    {
        return false;
    }

    auto s = static_cast<KeyboardHandlerState*>(state);

    auto keyState = (msg == WM_KEYDOWN || msg == WM_SYSKEYDOWN) ? KeyStateNative::Down : KeyStateNative::Up;

    if (s->keyState.has_value()
        && s->keyState.value() != keyState)
    {
        return false;
    }

    auto key = param->vkCode;

    if (s->key.has_value()
        && s->key.value() != key)
    {
        return false;
    }

    return InvokeCallback(key, keyState, s->managedCallback);
}
