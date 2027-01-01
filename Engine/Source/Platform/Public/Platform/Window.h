#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Event.h"
#include "Core/Types.h"

typedef struct VkInstance_T* VkInstance;
typedef struct VkSurfaceKHR_T* VkSurfaceKHR;

namespace Sapphire
{
    struct WindowDesc
    {
        std::string title;
        U32 width = 1920, height = 1080;
    };

    class Window
    {
    public:
        [[nodiscard]] static std::unique_ptr<Window> Create(WindowDesc desc);
        virtual ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        std::vector<Event> PollEvents();
        [[nodiscard]] bool IsOpen() const;

        U32 GetFramebufferWidth() const;
        U32 GetFramebufferHeight() const;

        static std::vector<const char*> GetRequiredPlatformExtension();
        [[nodiscard]] VkSurfaceKHR CreateVulkanSurface(VkInstance instance) const;

    private:
        Window(void* handle, WindowDesc desc);

        void AddEvent(Event e);

        WindowDesc m_Desc;
        void* m_Handle = nullptr;

        struct Callbacks;
        std::vector<Event> m_Events;
    };
}
