#include "pch.h"
#include "CustomInputHandlerNative.h"

using namespace Kwerty::DviZe::Win::Hooks;

namespace ExampleApp1
{
    public ref class CustomInputHandler sealed : public InputHandler
    {
    private:
        HandlerState* pState;

    public:
        CustomInputHandler()
            : InputHandler(CustomInputHandlerNative::KeyboardProc, CustomInputHandlerNative::MouseProc)
        {
        }

    protected:
        virtual void* OnInitializing() override
        {
            pState = new HandlerState
            {
                .leftButtonDown = false,
            };
            return pState;
        }

        virtual void OnDeinitializing() override
        {
            delete pState;
        }
    };
}
