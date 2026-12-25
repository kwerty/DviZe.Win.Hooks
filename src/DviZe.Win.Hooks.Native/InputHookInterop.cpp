#include "pch.h"
#include "InputHandler.h"
#include "InputHookNative.h"
#include "main.h"
#include <Windows.h>

using namespace Kwerty::DviZe::Win;
using namespace Kwerty::DviZe::Win::Hooks;
using namespace Microsoft::Win32::SafeHandles;
using namespace System;

namespace Kwerty::DviZe::Win::Hooks
{
    private ref class InputHookSafeHandle sealed : public SafeHandleZeroOrMinusOneIsInvalid
    {
    public:
        InputHookSafeHandle(HHOOK hook)
            : SafeHandleZeroOrMinusOneIsInvalid(true)
        {
            SetHandle(IntPtr(hook));
        }

    protected:
        virtual bool ReleaseHandle() override
        {
            auto h = reinterpret_cast<HHOOK>(handle.ToPointer());
            return UnhookWindowsHookEx(h);
        }
    };

    private ref class InputHookInterop abstract sealed
    {
    public:
        static InputHookSafeHandle^ InstallKeyboardHook()
        {
            auto keyboardHookHandle = SetWindowsHookEx(WH_KEYBOARD_LL, InputHookNative::KeyboardHookProc, GetModuleHandle(NULL), 0);
            if (keyboardHookHandle == NULL)
            {
                throw Win32ExceptionExtensions::FromError(NAMEOF(SetWindowsHookEx), GetLastError());
            }
            return gcnew InputHookSafeHandle(keyboardHookHandle);
        }

        static InputHookSafeHandle^ InstallMouseHook()
        {
            auto mouseHookHandle = SetWindowsHookEx(WH_MOUSE_LL, InputHookNative::MouseHookProc, GetModuleHandle(NULL), 0);
            if (mouseHookHandle == NULL)
            {
                throw Win32ExceptionExtensions::FromError(NAMEOF(SetWindowsHookEx), GetLastError());
            }
            return gcnew InputHookSafeHandle(mouseHookHandle);
        }

        static void RegisterHandler(InputHandler^ handler, int sessionId, int priority)
        {
            if (handler->initialized)
            {
                throw gcnew InvalidOperationException();
            }

            handler->initialized = true;
            
            auto state = handler->Initialize();

            handler->id = InputHookNative::RegisterHandler(HandlerInfo
            {
                .keyboardProc = (KEYBOARDPROC)handler->keyboardProc,
                .mouseProc = (MOUSEPROC)handler->mouseProc,
                .state = state,
                .sessionId = sessionId,
                .priority = priority,
            });
        }

        static void UnregisterHandler(InputHandler^ handler)
        {
            InputHookNative::UnregisterHandler(handler->id);

            handler->Deinitialize();
        }
    };
}
