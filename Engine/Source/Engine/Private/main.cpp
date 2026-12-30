#include "Engine.h"

#include <Core/Log.h>

int main()
{
    Sapphire::Log log;

    Sapphire::Engine engine(Sapphire::CreateGame());
    return engine.Run();
}