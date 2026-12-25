#pragma once

#include <Windows.h>

using KEYBOARDPROC = bool(*)(UINT msg, KBDLLHOOKSTRUCT* param, void* state);
using MOUSEPROC = bool(*)(UINT msg, MSLLHOOKSTRUCT* param, void* state);

struct HandlerInfo
{
    KEYBOARDPROC keyboardProc;
    MOUSEPROC mouseProc;
    void* state;
    int sessionId;
    int priority;
};

namespace InputHookNative
{
    LRESULT KeyboardHookProc(int nCode, WPARAM wParam, LPARAM lParam);

    LRESULT MouseHookProc(int nCode, WPARAM wParam, LPARAM lParam);

    void RegisterHandler(unsigned int id, HandlerInfo handler);

    void UnregisterHandler(unsigned int id);
}
