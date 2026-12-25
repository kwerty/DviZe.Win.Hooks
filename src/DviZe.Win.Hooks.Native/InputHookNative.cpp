#include "InputHookNative.h"
#include <algorithm>
#include <memory>
#include <unordered_map>
#include <vector>
#include <Windows.h>

namespace
{
    unsigned int nextHandlerId;
    std::unordered_map<unsigned int, HandlerInfo> handlers;
    auto keyboardFastIter = std::make_shared<const std::vector<const HandlerInfo*>>();
    auto mouseFastIter = std::make_shared<const std::vector<const HandlerInfo*>>();
}

LRESULT InputHookNative::KeyboardHookProc(int nCode, WPARAM wParam, LPARAM lParam)
{
    if (nCode >= 0)
    {
        auto p = reinterpret_cast<KBDLLHOOKSTRUCT*>(lParam);
        auto keyboardFastIter = ::keyboardFastIter;

        for (const auto* handler : *keyboardFastIter)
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
        auto mouseFastIter = ::mouseFastIter;

        for (const auto* handler : *mouseFastIter)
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
    auto keyboardFastIter = std::make_shared<std::vector<const HandlerInfo*>>();
    auto mouseFastIter = std::make_shared<std::vector<const HandlerInfo*>>();

    for (const auto& [_, handler] : handlers)
    {
        if (handler.keyboardProc != nullptr)
        {
            keyboardFastIter->push_back(&handler);
        }

        if (handler.mouseProc != nullptr)
        {
            mouseFastIter->push_back(&handler);
        }
    }

    auto handlerCmp = [](const HandlerInfo* a, const HandlerInfo* b)
    {
        return a->sessionId != b->sessionId
            ? a->sessionId < b->sessionId
            : a->priority < b->priority;
    };

    std::sort(keyboardFastIter->begin(), keyboardFastIter->end(), handlerCmp);
    std::sort(mouseFastIter->begin(), mouseFastIter->end(), handlerCmp);

    ::keyboardFastIter = keyboardFastIter;
    ::mouseFastIter = mouseFastIter;
}

unsigned int InputHookNative::RegisterHandler(HandlerInfo handler)
{
    auto handlerId = nextHandlerId++;
    handlers[handlerId] = handler;

    RebuildFastIter();

    return handlerId;
}

void InputHookNative::UnregisterHandler(unsigned int id)
{
    handlers.erase(id);

    RebuildFastIter();
}
