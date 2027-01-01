#include "Platform/Window.h"

#include "Core/Log.h"

#define GLFW_INCLUDE_NONE
#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#include <utility>

namespace Sapphire
{
    static void GLFWErrorCallback(I32 error, const char* description);

    static Key TranslateKey(I32 glfwKey);
    static MouseButton TranslateMouseButton(I32 glfwMouseButton);

    struct Window::Callbacks
    {
        static void Close(GLFWwindow* window);
        static void FramebufferSize(GLFWwindow* window, I32 width, I32 height);

        static void KeyCallback(GLFWwindow* window, I32 key, I32 scancode, I32 action, I32 mods);
        static void MouseButtonCallback(GLFWwindow* window, I32 button, I32 action, I32 mods);

        static void MousePositionCallback(GLFWwindow* window, F64 xpos, F64 ypos);
        static void MouseEnterCallback(GLFWwindow* window, I32 entered);
        static void MouseScrollCallback(GLFWwindow* window, F64 xoffset, F64 yoffset);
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

        glfwSetKeyCallback(window, Callbacks::KeyCallback);
        glfwSetMouseButtonCallback(window, Callbacks::MouseButtonCallback);

        glfwSetCursorPosCallback(window, Callbacks::MousePositionCallback);
        glfwSetCursorEnterCallback(window, Callbacks::MouseEnterCallback);
        glfwSetScrollCallback(window, Callbacks::MouseScrollCallback);

        return std::unique_ptr<Window>(new Window(static_cast<void*>(window), std::move(desc)));
    }

    Window::Window(void* handle, WindowDesc desc)
        : m_Desc(std::move(desc)), m_Handle(handle)
    {
        glfwSetWindowUserPointer(static_cast<GLFWwindow*>(m_Handle), this);

        F64 xPos, yPos;
        glfwGetCursorPos(static_cast<GLFWwindow*>(m_Handle), &xPos, &yPos);
        AddEvent(MouseMovedEvent{ .xPos = xPos, .yPos = yPos });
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

    U32 Window::GetFramebufferWidth() const
    {
        I32 width, height;
        glfwGetFramebufferSize(static_cast<GLFWwindow*>(m_Handle), &width, &height);

        return width;
    }

    U32 Window::GetFramebufferHeight() const
    {
        I32 width, height;
        glfwGetFramebufferSize(static_cast<GLFWwindow*>(m_Handle), &width, &height);

        return height;
    }

    std::vector<const char*> Window::GetRequiredPlatformExtension()
    {
        uint32_t extensionCount;
        const char** extensions = glfwGetRequiredInstanceExtensions(&extensionCount);

        if (extensions == nullptr)
        {
            SAPPHIRE_ERROR("GLFW found no Vulkan surface extensions");
            return {};
        }

        return std::vector(extensions, extensions + extensionCount);
    }

    VkSurfaceKHR Window::CreateVulkanSurface(VkInstance instance) const
    {
        VkSurfaceKHR surface;

        if (const VkResult res = glfwCreateWindowSurface(instance, static_cast<GLFWwindow*>(m_Handle), nullptr, &surface); res != VK_SUCCESS)
        {
            SAPPHIRE_ERROR("Failed to create GLFW Vulkan surface: {}", static_cast<int>(res));
            return nullptr;
        }

        return surface;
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

    void Window::Callbacks::KeyCallback(GLFWwindow* window, const I32 key, I32, const I32 action, I32)
    {
        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
        if (action == GLFW_PRESS)
            self->AddEvent(KeyPressedEvent{ .key = TranslateKey(key) });
        else if (action == GLFW_RELEASE)
            self->AddEvent(KeyReleasedEvent{ .key = TranslateKey(key) });
    }

    void Window::Callbacks::MouseButtonCallback(GLFWwindow* window, const I32 button, const I32 action, I32)
    {
        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
        if (action == GLFW_PRESS)
            self->AddEvent(MouseButtonPressedEvent{ .button = TranslateMouseButton(button) });
        else if (action == GLFW_RELEASE)
            self->AddEvent(MouseButtonReleasedEvent{ .button = TranslateMouseButton(button) });
    }

    void Window::Callbacks::MousePositionCallback(GLFWwindow* window, F64 xpos, F64 ypos)
    {
        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
        self->AddEvent(MouseMovedEvent{ .xPos = xpos, .yPos = ypos });
    }

    void Window::Callbacks::MouseEnterCallback(GLFWwindow* window, I32 entered)
    {
        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
        if (entered)
            self->AddEvent(MouseEnteredEvent{});
    }

    void Window::Callbacks::MouseScrollCallback(GLFWwindow* window, F64 xoffset, F64 yoffset)
    {
        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
        self->AddEvent(MouseScrolledEvent{ .xOffset = xoffset, .yOffset = yoffset });
    }

    Key TranslateKey(I32 glfwKey)
    {
        switch (glfwKey)
        {
            case GLFW_KEY_TAB:           return Key::eTab;
            case GLFW_KEY_LEFT:          return Key::eLeft;
            case GLFW_KEY_RIGHT:         return Key::eRight;
            case GLFW_KEY_UP:            return Key::eUp;
            case GLFW_KEY_DOWN:          return Key::eDown;
            case GLFW_KEY_PAGE_UP:       return Key::ePageUp;
            case GLFW_KEY_PAGE_DOWN:     return Key::ePageDown;
            case GLFW_KEY_HOME:          return Key::eHome;
            case GLFW_KEY_END:           return Key::eEnd;
            case GLFW_KEY_INSERT:        return Key::eInsert;
            case GLFW_KEY_DELETE:        return Key::eDelete;
            case GLFW_KEY_BACKSPACE:     return Key::eBackspace;
            case GLFW_KEY_SPACE:         return Key::eSpace;
            case GLFW_KEY_ENTER:         return Key::eEnter;
            case GLFW_KEY_ESCAPE:        return Key::eEscape;
            case GLFW_KEY_APOSTROPHE:    return Key::eApostrophe;
            case GLFW_KEY_COMMA:         return Key::eComma;
            case GLFW_KEY_MINUS:         return Key::eMinus;
            case GLFW_KEY_PERIOD:        return Key::ePeriod;
            case GLFW_KEY_SLASH:         return Key::eSlash;
            case GLFW_KEY_SEMICOLON:     return Key::eSemicolon;
            case GLFW_KEY_EQUAL:         return Key::eEqual;
            case GLFW_KEY_LEFT_BRACKET:  return Key::eLeftBracket;
            case GLFW_KEY_BACKSLASH:     return Key::eBackslash;
            case GLFW_KEY_RIGHT_BRACKET: return Key::eRightBracket;
            case GLFW_KEY_GRAVE_ACCENT:  return Key::eGraveAccent;
            case GLFW_KEY_CAPS_LOCK:     return Key::eCapsLock;
            case GLFW_KEY_SCROLL_LOCK:   return Key::eScrollLock;
            case GLFW_KEY_NUM_LOCK:      return Key::eNumLock;
            case GLFW_KEY_PRINT_SCREEN:  return Key::ePrintScreen;
            case GLFW_KEY_PAUSE:         return Key::ePause;
            case GLFW_KEY_KP_0:          return Key::eKp0;
            case GLFW_KEY_KP_1:          return Key::eKp1;
            case GLFW_KEY_KP_2:          return Key::eKp2;
            case GLFW_KEY_KP_3:          return Key::eKp3;
            case GLFW_KEY_KP_4:          return Key::eKp4;
            case GLFW_KEY_KP_5:          return Key::eKp5;
            case GLFW_KEY_KP_6:          return Key::eKp6;
            case GLFW_KEY_KP_7:          return Key::eKp7;
            case GLFW_KEY_KP_8:          return Key::eKp8;
            case GLFW_KEY_KP_9:          return Key::eKp9;
            case GLFW_KEY_KP_DECIMAL:    return Key::eKpDecimal;
            case GLFW_KEY_KP_DIVIDE:     return Key::eKpDivide;
            case GLFW_KEY_KP_MULTIPLY:   return Key::eKpMultiply;
            case GLFW_KEY_KP_SUBTRACT:   return Key::eKpSubtract;
            case GLFW_KEY_KP_ADD:        return Key::eKpAdd;
            case GLFW_KEY_KP_ENTER:      return Key::eKpEnter;
            case GLFW_KEY_KP_EQUAL:      return Key::eKpEqual;
            case GLFW_KEY_LEFT_SHIFT:    return Key::eLeftShift;
            case GLFW_KEY_LEFT_CONTROL:  return Key::eLeftControl;
            case GLFW_KEY_LEFT_ALT:      return Key::eLeftAlt;
            case GLFW_KEY_LEFT_SUPER:    return Key::eLeftSuper;
            case GLFW_KEY_RIGHT_SHIFT:   return Key::eRightShift;
            case GLFW_KEY_RIGHT_CONTROL: return Key::eRightControl;
            case GLFW_KEY_RIGHT_ALT:     return Key::eRightAlt;
            case GLFW_KEY_RIGHT_SUPER:   return Key::eRightSuper;
            case GLFW_KEY_MENU:          return Key::eMenu;
            case GLFW_KEY_0:             return Key::e0;
            case GLFW_KEY_1:             return Key::e1;
            case GLFW_KEY_2:             return Key::e2;
            case GLFW_KEY_3:             return Key::e3;
            case GLFW_KEY_4:             return Key::e4;
            case GLFW_KEY_5:             return Key::e5;
            case GLFW_KEY_6:             return Key::e6;
            case GLFW_KEY_7:             return Key::e7;
            case GLFW_KEY_8:             return Key::e8;
            case GLFW_KEY_9:             return Key::e9;
            case GLFW_KEY_A:             return Key::eA;
            case GLFW_KEY_B:             return Key::eB;
            case GLFW_KEY_C:             return Key::eC;
            case GLFW_KEY_D:             return Key::eD;
            case GLFW_KEY_E:             return Key::eE;
            case GLFW_KEY_F:             return Key::eF;
            case GLFW_KEY_G:             return Key::eG;
            case GLFW_KEY_H:             return Key::eH;
            case GLFW_KEY_I:             return Key::eI;
            case GLFW_KEY_J:             return Key::eJ;
            case GLFW_KEY_K:             return Key::eK;
            case GLFW_KEY_L:             return Key::eL;
            case GLFW_KEY_M:             return Key::eM;
            case GLFW_KEY_N:             return Key::eN;
            case GLFW_KEY_O:             return Key::eO;
            case GLFW_KEY_P:             return Key::eP;
            case GLFW_KEY_Q:             return Key::eQ;
            case GLFW_KEY_R:             return Key::eR;
            case GLFW_KEY_S:             return Key::eS;
            case GLFW_KEY_T:             return Key::eT;
            case GLFW_KEY_U:             return Key::eU;
            case GLFW_KEY_V:             return Key::eV;
            case GLFW_KEY_W:             return Key::eW;
            case GLFW_KEY_X:             return Key::eX;
            case GLFW_KEY_Y:             return Key::eY;
            case GLFW_KEY_Z:             return Key::eZ;
            case GLFW_KEY_F1:            return Key::eF1;
            case GLFW_KEY_F2:            return Key::eF2;
            case GLFW_KEY_F3:            return Key::eF3;
            case GLFW_KEY_F4:            return Key::eF4;
            case GLFW_KEY_F5:            return Key::eF5;
            case GLFW_KEY_F6:            return Key::eF6;
            case GLFW_KEY_F7:            return Key::eF7;
            case GLFW_KEY_F8:            return Key::eF8;
            case GLFW_KEY_F9:            return Key::eF9;
            case GLFW_KEY_F10:           return Key::eF10;
            case GLFW_KEY_F11:           return Key::eF11;
            case GLFW_KEY_F12:           return Key::eF12;
            default:                     return Key::eNone;
        }
    }

    MouseButton TranslateMouseButton(I32 glfwMouseButton)
    {
        switch (glfwMouseButton)
        {
            case GLFW_MOUSE_BUTTON_LEFT:   return MouseButton::eLeft;
            case GLFW_MOUSE_BUTTON_MIDDLE: return MouseButton::eMiddle;
            case GLFW_MOUSE_BUTTON_RIGHT:  return MouseButton::eRight;
            default:                       return MouseButton::eNone;
        }
    }
}
