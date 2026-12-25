#pragma once

#include "DefaultKeyboardHandlerNative.h"
#include <Windows.h>

bool InvokeCallback(DWORD key, KeyStateNative keyState, void* managedCallback);
