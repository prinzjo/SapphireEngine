#include "Engine.h"

#include <Core/Assert.h>

#include "Core/Log.h"

namespace Sapphire
{
    Engine::Engine(std::unique_ptr<IGame> game)
        : m_Game(std::move(game))
    {
        SAPPHIRE_ASSERT(m_Game != nullptr, "CreateGame must return a valid instance of Sapphire::IGame");
    }

    Engine::~Engine() = default;

    void Engine::Run()
    {
        Initialize();

        while (false /* window.IsOpen / m_IsRunning in the future */)
        {
            m_Game->FixedUpdate(1.f);
            m_Game->Update(1.f);
        }

        SAPPHIRE_INFO("Hello world");

        Shutdown();
    }

    void Engine::Initialize()
    {
        m_Game->Initialize();
    }

    void Engine::Shutdown()
    {
        m_Game->Shutdown();
    }
}
