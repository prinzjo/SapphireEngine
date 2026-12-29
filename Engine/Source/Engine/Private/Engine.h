#pragma once

#include <Engine/Game.h>

namespace Sapphire
{
    class Engine
    {
    public:
        explicit Engine(std::unique_ptr<IGame> game);
        ~Engine();

        void Run();

    private:
        void Initialize();
        void Shutdown();

        std::unique_ptr<IGame> m_Game;
    };
}