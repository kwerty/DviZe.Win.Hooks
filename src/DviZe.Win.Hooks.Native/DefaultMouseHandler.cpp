#include "pch.h"
#include "DefaultMouseHandler.h"
#include "DefaultMouseHandlerNative.h"
#include "InputHandler.h"
#include "MouseAction.h"
#include "MouseEvent.h"
#include <msclr/gcroot.h>
#include <optional>
#include <Windows.h>

using namespace Kwerty::DviZe::Win::Hooks;
using namespace msclr;
using namespace System;

bool InvokeCallback(MouseActionNative action, void* managedCallback)
{
    auto evt = gcnew MouseEvent((MouseAction)action);

    auto& callback = *static_cast<gcroot<Action<MouseEvent^>^>*>(managedCallback);
    callback->Invoke(evt);

    return evt->Cancel;
}

namespace Kwerty::DviZe::Win::Hooks
{
    public ref class DefaultMouseHandler sealed : public InputHandler
    {
    private:
        initonly Nullable<MouseAction> action;
        initonly Action<MouseEvent^>^ callback;
        MouseHandlerState* pState;

    public:
        DefaultMouseHandler(Nullable<MouseAction> action, Action<MouseEvent^>^ callback)
            : InputHandler(nullptr, DefaultMouseHandlerNative::MouseProc), action(action), callback(callback)
        {
        }

    protected:
        virtual void* OnInitializing() override
        {
            pState = new MouseHandlerState
            {
                .action = action.HasValue ? std::optional<MouseActionNative>((MouseActionNative)action.Value) : std::nullopt,
                .managedCallback = new gcroot<Action<MouseEvent^>^>(callback),
            };
            return pState;
        }

        virtual void OnDeinitializing() override
        {
            delete static_cast<gcroot<Action<MouseEvent^>^>*>(pState->managedCallback);
            delete pState;
        }
    };
}
