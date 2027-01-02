#pragma once

#include <functional>
#include <memory>
#include <string>
#include <vector>

#include "CommandList.h"
#include "Core/Types.h"

typedef struct VkInstance_T* VkInstance;
typedef struct VkSurfaceKHR_T* VkSurfaceKHR;

namespace Sapphire
{
    struct DeviceDesc
    {
        std::string applicationName;
        std::vector<const char*> requiredPlatformExtensions;
        std::function<VkSurfaceKHR(VkInstance)> pfnCreateSurface;
        U32 framebufferWidth, framebufferHeight;
        bool enableVSync = true;
        bool enableValidation = false;
    };

    class Device
    {
    public:
        [[nodiscard]] static std::unique_ptr<Device> Create(DeviceDesc desc);
        ~Device();

        [[nodiscard]] CommandList* BeginFrame() const;
        void EndFrame() const;

        void Resize(U32 width, U32 height) const;

        [[nodiscard]] TextureHandle GetBackbuffer() const;

    private:
        struct Impl;
        std::unique_ptr<Impl> m_Impl;

        explicit Device(std::unique_ptr<Impl> impl);
    };
}
