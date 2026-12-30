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

    I32 Engine::Run()
    {
        if (!Initialize())
            return EXIT_FAILURE;

        m_Time.Initialize();
        F64 fixedUpdateTime = 0.0;

        m_IsRunning = true;

        while (m_IsRunning)
        {
            for (const auto& e : m_Window->PollEvents())
            {
                if (std::holds_alternative<WindowClosedEvent>(e))
                    m_IsRunning = false;
            }

            const F64 ts = std::min(m_Time.Tick(), kMaxTimestep);
            fixedUpdateTime += ts;

            while (fixedUpdateTime >= kFixedUpdateInterval)
            {
                m_Game->FixedUpdate(kFixedUpdateInterval);
                fixedUpdateTime -= kFixedUpdateInterval;
            }

            m_Game->Update(ts);
        }

        Shutdown();

        return 0;
    }

    bool Engine::Initialize()
    {
        WindowDesc windowDesc;
        windowDesc.title = "Sapphire Engine";
        m_Window = Window::Create(windowDesc);

        if (m_Window == nullptr)
            return false;

        m_Game->Initialize();

        return true;
    }

    void Engine::Shutdown()
    {
        m_Game->Shutdown();
    }
}
