#pragma once

#include "DefaultMouseHandlerNative.h"
#include <Windows.h>

bool InvokeCallback(MouseActionNative action, void* managedCallback);
