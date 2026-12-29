#pragma once

#include <chrono>

#include "Types.h"

namespace Sapphire
{
    class Time
    {
    public:
        void Initialize();
        F64 Tick();

    private:
        std::chrono::steady_clock::time_point m_LastTime = std::chrono::steady_clock::now();
    };
}
