#pragma once

#include "Core/Types.h"

#include <variant>

namespace Sapphire
{
    struct WindowClosedEvent{};
    struct FrameBufferSizeEvent{ I32 width, height; };

    using Event = std::variant<WindowClosedEvent, FrameBufferSizeEvent>;
}
