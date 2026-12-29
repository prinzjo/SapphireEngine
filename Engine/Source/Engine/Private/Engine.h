#pragma once

#include <Engine/Game.h>
#include <Platform/Window.h>

#include "Core/Time.h"

namespace Sapphire
{
    constexpr auto MAX_TIMESTEP = 0.25;
    constexpr auto FIXED_UPDATE_RATE = 120;
    constexpr auto FIXED_UPDATE_INTERVAL = 1.0 / FIXED_UPDATE_RATE;

    class Engine
    {
    public:
        explicit Engine(std::unique_ptr<IGame> game);
        ~Engine();

        void Run();

    private:
        void Initialize();
        void Shutdown();

        Time m_Time;

        std::unique_ptr<Window> m_Window;
        std::unique_ptr<IGame> m_Game;
    };
}
