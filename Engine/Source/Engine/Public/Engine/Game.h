#pragma once

#include <memory>

namespace Sapphire
{
    class Input;

    class IGame
    {
    public:
        virtual ~IGame() = default;

        virtual void Initialize() {}
        virtual void Update(const Input& input [[maybe_unused]], double ts [[maybe_unused]])  {}
        virtual void FixedUpdate(const Input& input [[maybe_unused]], double ts [[maybe_unused]]) {}
        virtual void Shutdown() {}
    };

    extern std::unique_ptr<IGame> CreateGame();
}