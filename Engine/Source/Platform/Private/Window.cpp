#include "Platform/Window.h"

#include "Core/Log.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <utility>

namespace Sapphire
{
    static void GLFWErrorCallback(I32 error, const char* description);

    struct Window::Callbacks
    {
        static void Close(GLFWwindow* window);
        static void FramebufferSize(GLFWwindow* window, I32 width, I32 height);
    };

    Window::~Window()
    {
        glfwDestroyWindow(static_cast<GLFWwindow*>(m_Handle));
        glfwTerminate();
    }

    std::unique_ptr<Window> Window::Create(WindowDesc desc)
    {
        glfwSetErrorCallback(GLFWErrorCallback);

        if (glfwInit() != GLFW_TRUE)
        {
            SAPPHIRE_CRITICAL("Failed to initialize GLFW!");
            return nullptr;
        }

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

        GLFWwindow* window = glfwCreateWindow(static_cast<I32>(desc.width), static_cast<I32>(desc.height), desc.title.c_str(),
            nullptr, nullptr);

        if (window == nullptr)
        {
            SAPPHIRE_CRITICAL("Failed to create GLFW Window!");
            glfwTerminate();
            return nullptr;
        }

        glfwSetWindowCloseCallback(window, Callbacks::Close);
        glfwSetFramebufferSizeCallback(window, Callbacks::FramebufferSize);

        return std::unique_ptr<Window>(new Window(static_cast<void*>(window), std::move(desc)));
    }

    Window::Window(void* handle, WindowDesc desc)
        : m_Desc(std::move(desc)), m_Handle(handle)
    {
        glfwSetWindowUserPointer(static_cast<GLFWwindow*>(m_Handle), this);
    }

    void Window::AddEvent(const Event e)
    {
        m_Events.push_back(e);
    }

    std::vector<Event> Window::PollEvents()
    {
        glfwPollEvents();
        return std::exchange(m_Events, {});
    }

    bool Window::IsOpen() const
    {
        return !glfwWindowShouldClose(static_cast<GLFWwindow*>(m_Handle));
    }

    static void GLFWErrorCallback(I32 error, const char* description)
    {
        SAPPHIRE_ERROR("GLFW Error: {} {}!", error, description);
    }

    void Window::Callbacks::Close(GLFWwindow* window)
    {
        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
        self->AddEvent(WindowClosedEvent{});
    }

    void Window::Callbacks::FramebufferSize(GLFWwindow* window, const I32 width, const I32 height)
    {
        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
        self->AddEvent(FrameBufferSizeEvent{ .width = width, .height = height });
    }
}
