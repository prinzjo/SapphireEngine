#include "Engine.h"

#include <Core/Assert.h>
#include <Core/Log.h>

#include <algorithm>
#include <utility>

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

        m_Time.Initialize();
        F64 fixedUpdateTime = 0.0;

        while (m_Window->IsOpen())
        {
            Window::PollEvents();

            const F64 ts = std::min(m_Time.Tick(), MAX_TIMESTEP);
            fixedUpdateTime += ts;

            while (fixedUpdateTime >= FIXED_UPDATE_INTERVAL)
            {
                m_Game->FixedUpdate(FIXED_UPDATE_INTERVAL);
                fixedUpdateTime -= FIXED_UPDATE_INTERVAL;
            }

            m_Game->Update(ts);
        }

        Shutdown();
    }

    void Engine::Initialize()
    {
        WindowDesc windowDesc;
        windowDesc.title = "Sapphire Engine";
        m_Window = std::make_unique<Window>(windowDesc);

        m_Game->Initialize();
    }

    void Engine::Shutdown()
    {
        m_Game->Shutdown();
    }
}
