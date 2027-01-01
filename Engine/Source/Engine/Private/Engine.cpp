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
            m_Input->BeginFrame();

            for (const auto& e : m_Window->PollEvents())
            {
                if (std::holds_alternative<WindowClosedEvent>(e))
                    m_IsRunning = false;
                else
                {
                    m_Input->OnEvent(e);
                    m_InputFixed->OnEvent(e);
                }
            }

            const F64 ts = std::min(m_Time.Tick(), kMaxTimestep);
            fixedUpdateTime += ts;

            while (fixedUpdateTime >= kFixedUpdateInterval)
            {
                m_Game->FixedUpdate(*m_InputFixed, kFixedUpdateInterval);
                m_InputFixed->BeginFrame();
                fixedUpdateTime -= kFixedUpdateInterval;
            }

            m_Game->Update(*m_Input, ts);
        }

        Shutdown();

        return 0;
    }

    bool Engine::Initialize()
    {
        WindowDesc windowDesc;
        windowDesc.title = "SapphireEngine";
        m_Window = Window::Create(windowDesc);

        if (m_Window == nullptr)
            return false;

        m_Input = std::make_unique<Input>();
        m_InputFixed = std::make_unique<Input>();

        DeviceDesc deviceDesc;
        deviceDesc.applicationName = "SapphireEngine";
        deviceDesc.requiredPlatformExtensions = Window::GetRequiredPlatformExtension();
        deviceDesc.pfnCreateSurface = [this](VkInstance instance)
        {
            return m_Window->CreateVulkanSurface(instance);
        };
        deviceDesc.framebufferWidth = m_Window->GetFramebufferWidth();
        deviceDesc.framebufferHeight = m_Window->GetFramebufferHeight();
        deviceDesc.enableVSync = true;
        #ifdef SAPPHIRE_ENABLE_RHI_VALIDATION
        deviceDesc.enableValidation = true;
        #endif
        m_Device = Device::Create(deviceDesc);

        if (m_Device == nullptr)
            return false;

        m_Game->Initialize();

        return true;
    }

    void Engine::Shutdown()
    {
        m_Game->Shutdown();
    }
}
