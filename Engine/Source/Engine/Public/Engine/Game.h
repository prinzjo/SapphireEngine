#pragma once

#include <memory>

namespace Sapphire
{
    class IGame
    {
    public:
        virtual ~IGame() = default;

        virtual void Initialize() {}
        virtual void Update(double ts [[maybe_unused]])  {}
        virtual void FixedUpdate(double ts [[maybe_unused]]) {}
        virtual void Shutdown() {}
    };

    extern std::unique_ptr<IGame> CreateGame();
}