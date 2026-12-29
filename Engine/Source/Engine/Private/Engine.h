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
        std::unique_ptr<IGame> m_Game;
    };
}