#pragma once

#include <memory>
#include <string>
#include <vector>

namespace Sapphire
{
    struct DeviceDesc
    {
        std::string applicationName;
        std::vector<const char*> requiredPlatformExtensions;
        bool enableValidation = false;
    };

    class Device
    {
    public:
        [[nodiscard]] static std::unique_ptr<Device> Create(DeviceDesc desc);
        ~Device();

    private:
        struct Impl;
        std::unique_ptr<Impl> m_Impl;

        explicit Device(std::unique_ptr<Impl> impl);
    };
}
