#pragma once

#include <Engine/Game.h>
#include <Platform/Window.h>

#include "Core/Handle.h"
#include "Core/Pool.h"
#include "Core/Time.h"
#include "Engine/Input.h"
#include "RHI/Device.h"

namespace Sapphire
{
    constexpr auto kMaxTimestep = 0.25;
    constexpr auto kFixedUpdateRate = 120;
    constexpr auto kFixedUpdateInterval = 1.0 / kFixedUpdateRate;

    class Engine
    {
    public:
        explicit Engine(std::unique_ptr<IGame> game);
        ~Engine();

        I32 Run();

    private:
        bool Initialize();
        void Shutdown();

        Time m_Time;

        std::unique_ptr<Window> m_Window;
        std::unique_ptr<Input> m_Input;
        std::unique_ptr<Input> m_InputFixed;

        std::unique_ptr<Device> m_Device;

        std::unique_ptr<IGame> m_Game;

        bool m_IsRunning = false;
    };
}
