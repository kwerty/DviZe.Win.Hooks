using System;

namespace Kwerty.DviZe.Win.Hooks;

[Flags]
public enum InputHookTypes
{
    Keyboard = 1 << 0,
    Mouse = 1 << 1,
}
