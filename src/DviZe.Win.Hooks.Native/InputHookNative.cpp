#include "InputHookNative.h"
#include <algorithm>
#include <unordered_map>
#include <vector>
#include <Windows.h>

namespace
{
    std::unordered_map<unsigned int, HandlerInfo> handlers;
    std::vector<const HandlerInfo*> keyboardFastIter;
    std::vector<const HandlerInfo*> mouseFastIter;
}

LRESULT InputHookNative::KeyboardHookProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode >= 0)
    {
        auto p = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);

        for (const auto* handler : keyboardFastIter)
        {
            if (handler->keyboardProc((UINT)wParam, p, handler->state))
            {
                return 1;
            }
        }
    }

    return CallNextHookEx(NULL, nCode, wParam, lParam);
}

LRESULT InputHookNative::MouseHookProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode >= 0)
    {
        auto p = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);

        for (const auto* handler : mouseFastIter)
        {
            if (handler->mouseProc((UINT)wParam, p, handler->state))
            {
                return 1;
            }
        }
    }

    return CallNextHookEx(NULL, nCode, wParam, lParam);
}

static void RebuildFastIter()
{
    keyboardFastIter = {};
    mouseFastIter = {};

    for (const auto& [_, handler] : handlers)
    {
        if (handler.keyboardProc != nullptr)
        {
            keyboardFastIter.push_back(&handler);
        }

        if (handler.mouseProc != nullptr)
        {
            mouseFastIter.push_back(&handler);
        }
    }

    auto handlerCmp = [](const HandlerInfo* a, const HandlerInfo* b)
    {
        return a->sessionId != b->sessionId
            ? a->sessionId < b->sessionId
            : a->priority < b->priority;
    };

    std::sort(keyboardFastIter.begin(), keyboardFastIter.end(), handlerCmp);
    std::sort(mouseFastIter.begin(), mouseFastIter.end(), handlerCmp);
}

void InputHookNative::RegisterHandler(unsigned int id, HandlerInfo handler)
{
    handlers[id] = handler;

    RebuildFastIter();
}

void InputHookNative::UnregisterHandler(unsigned int id)
{
    handlers.erase(id);

    RebuildFastIter();
}
