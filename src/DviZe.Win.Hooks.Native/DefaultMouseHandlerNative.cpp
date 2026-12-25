#include "DefaultMouseHandler.h"
#include "DefaultMouseHandlerNative.h"
#include <Windows.h>

bool DefaultMouseHandlerNative::MouseProc(UINT msg, MSLLHOOKSTRUCT* param, void* state)
{
    if (param->flags & LLMHF_INJECTED)
    {
        return false;
    }

    MouseActionNative action;

    switch (msg)
    {
    case WM_LBUTTONDOWN:
        action = MouseActionNative::LeftButtonDown;
        break;
    case WM_LBUTTONUP:
        action = MouseActionNative::LeftButtonUp;
        break;
    case WM_RBUTTONDOWN:
        action = MouseActionNative::RightButtonDown;
        break;
    case WM_RBUTTONUP:
        action = MouseActionNative::RightButtonUp;
        break;
    case WM_MBUTTONDOWN:
        action = MouseActionNative::MiddleButtonDown;
        break;
    case WM_MBUTTONUP:
        action = MouseActionNative::MiddleButtonUp;
        break;
    case WM_XBUTTONDOWN:
        action = GET_XBUTTON_WPARAM(param->mouseData) == XBUTTON1
            ? MouseActionNative::XButton1Down
            : MouseActionNative::XButton2Down;
        break;
    case WM_XBUTTONUP:
        action = GET_XBUTTON_WPARAM(param->mouseData) == XBUTTON1
            ? MouseActionNative::XButton1Up
            : MouseActionNative::XButton2Up;
        break;
    case WM_MOUSEWHEEL:
        action = GET_WHEEL_DELTA_WPARAM(param->mouseData) > 0
            ? MouseActionNative::WheelUp
            : MouseActionNative::WheelDown;
        break;
    default:
        return false;
    }

    auto s = static_cast<MouseHandlerState*>(state);

    if (s->action.has_value()
        && s->action.value() != action)
    {
        return false;
    }

    return InvokeCallback(action, s->managedCallback);
}
