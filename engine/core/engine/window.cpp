#include "Engine/error.hpp"
#include "Engine/event.hpp"
#include <Engine/window.hpp>
#include <cstddef>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

namespace 
{
    bool g_windowActive{false};
}

namespace Engine
{
    Window::~Window()
    {
        Shutdown();
    }

    Result<void> Window::Initialize(const WindowConfig& config)
    {
        if(g_windowActive)
            return std::unexpected(
                Error(
                    ErrorCode::InvalidArgument,
                    "a window is already exsited"
                )
            );

        if(config.height <= 0 || config.width <= 0 )
            return std::unexpected(Error(
                ErrorCode::InvalidArgument,
                "invalid window size"
            ));

        if(!glfwInit())
        {
            return std::unexpected(Error(
                ErrorCode::PlatformError,
                "failed to initialize GLFW"
            ));
        }

        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

        m_window = glfwCreateWindow(config.width,
        config.height, 
        config.title.c_str(),
        nullptr,
        nullptr);

        if(!m_window)
        {
            glfwTerminate();

            return std::unexpected(Error(
                ErrorCode::PlatformError,
                "failed to create window"
            ));
        }

        g_windowActive = true;
        
        glfwSetWindowUserPointer(m_window, this);

        glfwSetWindowCloseCallback(
            m_window,
            [](GLFWwindow* window) noexcept
            {
                auto* self = static_cast<Window*>(
                    glfwGetWindowUserPointer(window)
                );
        
                if (self)
                    self->m_eventQueue.push(WindowCloseEvent{});
            }
        );
        
        glfwSetFramebufferSizeCallback(
            m_window,
            [](GLFWwindow* window, int width, int height) noexcept
            {
                auto* self = static_cast<Window*>(
                    glfwGetWindowUserPointer(window)
                );
        
                if (self)
                {
                    self->m_eventQueue.push(
                        FramebufferResizeEvent{width, height}
                    );
                }
            }
        );


        return {};
    }

    std::optional<Event> Window::TryPopEvent()
    {
        return m_eventQueue.tryPop();
    }

    void Window::Clear()
    {
        while (!m_eventQueue.empty())
            m_eventQueue.tryPop();
    }
    void Window::Shutdown()
    {
        if(!m_window)
            return ;

        glfwDestroyWindow(m_window);
        m_window = nullptr;
        glfwTerminate();
        g_windowActive = false;
    }
    

    bool Window::ShouldClose()const
    {
        return !m_window || glfwWindowShouldClose(m_window);
    }

    void Window::PollEvent()
    {
        if(m_window)
            glfwPollEvents();
    }
}