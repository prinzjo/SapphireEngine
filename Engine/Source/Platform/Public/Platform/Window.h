#pragma once

#include <string>

#include "Core/Types.h"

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
        explicit Window(WindowDesc  desc);
        virtual ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        static void PollEvents();
        bool IsOpen() const;

    private:
        WindowDesc m_Desc;
        void* m_Handle = nullptr;
    };
}
