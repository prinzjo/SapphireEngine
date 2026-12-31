#pragma once

#include "KeyCodes.h"
#include "Core/Types.h"

#include <variant>

namespace Sapphire
{
    // clang-format off
    struct WindowClosedEvent{};
    struct FrameBufferSizeEvent{ I32 width, height; };

    struct KeyPressedEvent{ Key key; };
    struct KeyReleasedEvent{ Key key; };
    struct MouseButtonPressedEvent{ MouseButton button; };
    struct MouseButtonReleasedEvent{ MouseButton button; };

    struct MouseMovedEvent{ F64 xPos, yPos; };
    struct MouseEnteredEvent {};
    struct MouseScrolledEvent{ F64 xOffset, yOffset; };
    // clang-format on

    using Event = std::variant<WindowClosedEvent, FrameBufferSizeEvent, KeyPressedEvent, KeyReleasedEvent,
        MouseButtonPressedEvent, MouseButtonReleasedEvent, MouseMovedEvent, MouseEnteredEvent, MouseScrolledEvent>;
}
