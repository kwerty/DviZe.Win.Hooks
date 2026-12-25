#include "CustomInputHandlerNative.h"
#include <Windows.h>

// C++/CLI makes everything managed by default, even plain C++ like this. That defeats the point of a native handler,
// since every key press would cross the native-to-managed boundary. Ensure that CompileAsManaged is set to false for
// your handler, and that PrecompiledHeader is set to NotUsing, as native code can't use a managed precompiled header.
// You can create a second one for native code if you like, but it only saves a fraction of a second when building.

bool CustomInputHandlerNative::KeyboardProc(UINT msg, KBDLLHOOKSTRUCT* param, void* state)
{
    if (param->flags & LLKHF_INJECTED)
    {
        return false;
    }

    auto s = static_cast<HandlerState*>(state);

    return s->leftButtonDown;
}

bool CustomInputHandlerNative::MouseProc(UINT msg, MSLLHOOKSTRUCT* param, void* state)
{
    if (param->flags & LLMHF_INJECTED)
    {
        return false;
    }

    auto s = static_cast<HandlerState*>(state);

    if (msg == WM_LBUTTONDOWN)
    {
        s->leftButtonDown = true;
    }
    else if (msg == WM_LBUTTONUP)
    {
        s->leftButtonDown = false;
    }

    return false;
}
