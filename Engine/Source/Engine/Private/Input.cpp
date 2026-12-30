#include "Engine/Input.h"

namespace Sapphire
{
    void Input::BeginFrame()
    {
        m_KeysPressed.fill(false);
        m_MouseButtonsPressed.fill(false);

        m_PrevMouseX = m_MouseX;
        m_PrevMouseY = m_MouseY;

        m_ScrollX = 0;
        m_ScrollY = 0;
    }

    void Input::OnEvent(const Event& e)
    {
        if (const auto* pressed = std::get_if<KeyPressedEvent>(&e))
        {
            m_KeysDown[static_cast<U32>(pressed->key)] = true;
            m_KeysPressed[static_cast<U32>(pressed->key)] = true;
        }
        else if (const auto* released = std::get_if<KeyReleasedEvent>(&e))
        {
            m_KeysDown[static_cast<U32>(released->key)] = false;
        }

        if (const auto* pressed = std::get_if<MouseButtonPressedEvent>(&e))
        {
            m_MouseButtonsDown[static_cast<U32>(pressed->button)] = true;
            m_MouseButtonsPressed[static_cast<U32>(pressed->button)] = true;
        }
        else if (const auto* released = std::get_if<MouseButtonReleasedEvent>(&e))
        {
            m_MouseButtonsDown[static_cast<U32>(released->button)] = false;
        }

        if (const auto* pos = std::get_if<MouseMovedEvent>(&e))
        {
            if (m_FirstMouseMove)
            {
                m_PrevMouseX = pos->xPos;
                m_PrevMouseY = pos->yPos;
                m_FirstMouseMove = false;
            }

            m_MouseX = pos->xPos;
            m_MouseY = pos->yPos;
        }

        if (std::holds_alternative<MouseEnteredEvent>(e))
        {
            m_FirstMouseMove = true;
        }

        if (const auto* scroll = std::get_if<MouseScrolledEvent>(&e))
        {
            m_ScrollX += scroll->xOffset;
            m_ScrollY += scroll->yOffset;
        }
    }

    bool Input::IsJustPressed(Key k) const
    {
        return m_KeysPressed[static_cast<U32>(k)];
    }

    bool Input::IsPressed(Key k) const
    {
        return m_KeysDown[static_cast<U32>(k)];
    }

    bool Input::IsJustPressed(MouseButton b) const
    {
        return m_MouseButtonsPressed[static_cast<U32>(b)];
    }

    bool Input::IsPressed(MouseButton b) const
    {
        return m_MouseButtonsDown[static_cast<U32>(b)];
    }

    F64 Input::GetMouseX() const
    {
        return m_MouseX;
    }

    F64 Input::GetMouseY() const
    {
        return m_MouseY;
    }

    F64 Input::GetMouseDX() const
    {
        return m_MouseX - m_PrevMouseX;
    }

    F64 Input::GetMouseDY() const
    {
        return m_MouseY - m_PrevMouseY;
    }

    F64 Input::GetMouseWheelDX() const
    {
        return m_ScrollX;
    }

    F64 Input::GetMouseWheelDY() const
    {
        return m_ScrollY;
    }
}
