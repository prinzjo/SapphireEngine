#include "RHI/Device.h"

#include "Core/Log.h"
#include "DeviceImpl.h"
#include "Util.h"

#include <volk.h>

#include <utility>

namespace Sapphire
{
    std::unique_ptr<Device> Device::Create(DeviceDesc desc)
    {
        SAPPHIRE_ASSERT(desc.pfnCreateSurface != nullptr, "DeviceDesc::pfnCreateSurface is null");

        auto impl = std::make_unique<Impl>();
        impl->desc = std::move(desc);

        if (volkInitialize() != VK_SUCCESS)
        {
            SAPPHIRE_ERROR("Failed to initialize volk Vulkan loader");
            return nullptr;
        }

        if (!impl->CreateInstance())
            return nullptr;

        if (!impl->CreateSurface())
            return nullptr;

        if (!impl->CreateDevice())
            return nullptr;

        if (!impl->CreateSwapchain())
            return nullptr;

        return std::unique_ptr<Device>(new Device(std::move(impl)));
    }

    Device::Device(std::unique_ptr<Impl> impl)
        : m_Impl(std::move(impl))
    {
    }

    Device::~Device() = default;
}
