#include <Engine/Game.h>

class Sandbox final : public  Sapphire::IGame
{
public:
    void Initialize() override
    {

    }
};

std::unique_ptr<Sapphire::IGame> Sapphire::CreateGame()
{
    return std::make_unique<Sandbox>();
}