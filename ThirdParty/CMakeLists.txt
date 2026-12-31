include(FetchContent)

FetchContent_Declare(glfw
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG 3.4 GIT_SHALLOW TRUE SYSTEM)

FetchContent_Declare(spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.15.3 GIT_SHALLOW TRUE SYSTEM)

FetchContent_Declare(volk
        GIT_REPOSITORY https://github.com/zeux/volk.git
        GIT_TAG 1.4.350 GIT_SHALLOW TRUE SYSTEM)

FetchContent_Declare(VulkanHeaders
        GIT_REPOSITORY https://github.com/KhronosGroup/Vulkan-Headers.git
        GIT_TAG v1.4.350 GIT_SHALLOW TRUE SYSTEM)

set(VOLK_PULL_IN_VULKAN OFF)
FetchContent_MakeAvailable(glfw spdlog VulkanHeaders volk)
target_link_libraries(volk PUBLIC Vulkan::Headers)