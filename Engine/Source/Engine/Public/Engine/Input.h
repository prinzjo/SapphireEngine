#pragma once

#include <array>
#include <utility>
#include <Platform/KeyCodes.h>

#include "Platform/Event.h"

namespace Sapphire
{
    class Input
    {
    public:
        void BeginFrame();
        void OnEvent(const Event& e);

        [[nodiscard]] bool IsPressed(Key k) const;
        [[nodiscard]] bool IsJustPressed(Key k) const;

        [[nodiscard]] bool IsPressed(MouseButton b) const;
        [[nodiscard]] bool IsJustPressed(MouseButton b) const;

        [[nodiscard]] F64 GetMouseX() const;
        [[nodiscard]] F64 GetMouseY() const;

        [[nodiscard]] F64 GetMouseDX() const;
        [[nodiscard]] F64 GetMouseDY() const;

        [[nodiscard]] F64 GetMouseWheelDX() const;
        [[nodiscard]] F64 GetMouseWheelDY() const;

    private:
        std::array<bool, std::to_underlying(Key::eLast)> m_KeysDown = {};
        std::array<bool, std::to_underlying(Key::eLast)> m_KeysPressed = {};

        std::array<bool, std::to_underlying(MouseButton::eLast)> m_MouseButtonsDown = {};
        std::array<bool, std::to_underlying(MouseButton::eLast)> m_MouseButtonsPressed = {};

        F64 m_MouseX{}, m_MouseY{};
        F64 m_PrevMouseX{}, m_PrevMouseY{};

        F64 m_ScrollX{}, m_ScrollY{};

        bool m_FirstMouseMove = true;
    };
}
