#include "pch.h"
#include "DefaultKeyboardHandler.h"
#include "DefaultKeyboardHandlerNative.h"
#include "InputHandler.h"
#include "KeyboardEvent.h"
#include "KeyState.h"
#include <msclr/gcroot.h>
#include <optional>
#include <Windows.h>

using namespace Kwerty::DviZe::Win;
using namespace Kwerty::DviZe::Win::Hooks;
using namespace msclr;
using namespace System;

bool InvokeCallback(DWORD key, KeyStateNative keyState, void* managedCallback)
{
    auto evt = gcnew KeyboardEvent((Key)key, (KeyState)keyState);

    auto& callback = *static_cast<gcroot<Action<KeyboardEvent^>^>*>(managedCallback);
    callback->Invoke(evt);

    return evt->Cancel;
}

namespace Kwerty::DviZe::Win::Hooks
{
    public ref class DefaultKeyboardHandler sealed : public InputHandler
    {
    private:
        initonly Nullable<Key> key;
        initonly Nullable<KeyState> keyState;
        initonly Action<KeyboardEvent^>^ callback;
        KeyboardHandlerState* pState;

    public:
        DefaultKeyboardHandler(Nullable<Key> key, Nullable<KeyState> keyState, Action<KeyboardEvent^>^ callback)
            : InputHandler(DefaultKeyboardHandlerNative::KeyboardProc, nullptr), key(key), keyState(keyState), callback(callback)
        {
        }

    protected:
        virtual void* OnInitializing() override
        {
            pState = new KeyboardHandlerState
            {
                .key = key.HasValue ? std::optional<DWORD>((DWORD)key.Value) : std::nullopt,
                .keyState = keyState.HasValue ? std::optional<KeyStateNative>((KeyStateNative)keyState.Value) : std::nullopt,
                .managedCallback = new gcroot<Action<KeyboardEvent^>^>(callback),
            };
            return pState;
        }

        virtual void OnDeinitializing() override
        {
            delete static_cast<gcroot<Action<KeyboardEvent^>^>*>(pState->managedCallback);
            delete pState;
        }
    };
}
