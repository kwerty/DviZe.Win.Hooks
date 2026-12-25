#pragma once

#include "MouseAction.h"

namespace Kwerty::DviZe::Win::Hooks
{
    public ref class MouseEvent sealed
    {
    private:
        initonly MouseAction action;

    public:
        MouseEvent(MouseAction action)
            : action(action)
        {
        }

        property MouseAction Action
        {
            MouseAction get()
            {
                return action;
            }
        }

        property bool Cancel;
    };
}
