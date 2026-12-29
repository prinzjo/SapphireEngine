#include "Platform/Window.h"

#include "Core/Log.h"

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

#include <utility>

namespace Sapphire
{
    static void GLFWErrorCallback(I32 error, const char* description);

    Window::Window(WindowDesc desc)
        : m_Desc(std::move(desc))
    {
        glfwSetErrorCallback(GLFWErrorCallback);

        if (glfwInit() != GLFW_TRUE)
        {
            SAPPHIRE_CRITICAL("Failed to initialize GLFW!");
            return;
        }

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

        m_Handle = glfwCreateWindow(static_cast<I32>(m_Desc.width), static_cast<I32>(m_Desc.height), m_Desc.title.c_str(),
            nullptr, nullptr);

        if (m_Handle == nullptr)
        {
            SAPPHIRE_CRITICAL("Failed to create GLFW Window!");
            glfwTerminate();
            return;
        }

        glfwSetWindowUserPointer(static_cast<GLFWwindow*>(m_Handle), this);
    }

    Window::~Window()
    {
        glfwDestroyWindow(static_cast<GLFWwindow*>(m_Handle));
        glfwTerminate();
    }

    void Window::PollEvents()
    {
        glfwPollEvents();
    }

    bool Window::IsOpen() const
    {
        if (m_Handle == nullptr) return false;
        return !glfwWindowShouldClose(static_cast<GLFWwindow*>(m_Handle));
    }

    static void GLFWErrorCallback(I32 error, const char* description)
    {
        SAPPHIRE_ERROR("GLFW Error: {} {}!", error, description);
    }
}
