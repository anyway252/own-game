#pragma once
#include <Engine/error.hpp>
#include <string>

struct GLFWwindow;

namespace Engine
{
    struct WindowConfig
    {
        int width{1280};
        int height{720};
        std::string title{"first game engine"};
    };

    class Window
    {
        public:
            Window() = default;
            ~Window();

            Window(const Window&) = delete;
            Window& operator=(const Window&) = delete;

            Result<void> Initialize(const WindowConfig& config);
            void Shutdown();

            bool ShouldClose()const;
            void PollEvent();

        private:
            GLFWwindow* m_window{nullptr};
    };

}