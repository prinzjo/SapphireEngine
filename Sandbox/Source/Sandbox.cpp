#include <Engine/Game.h>

#include <iostream>

class Sandbox final : public  Sapphire::IGame
{
public:
    void Initialize() override
    {
        std::cout << "Hello, world!" << std::endl;
    }
};

std::unique_ptr<Sapphire::IGame> Sapphire::CreateGame()
{
    return std::make_unique<Sandbox>();
}