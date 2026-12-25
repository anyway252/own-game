#include "Engine/error.hpp"
#include "Engine/event.hpp"
#include <Engine/window.hpp>
#include <cstddef>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

namespace 
{
    bool g_windowActive{false};

    Engine::KeyCode ToKeyCode(int key)
    {
        using Engine::KeyCode;

        switch (key) {

            case GLFW_KEY_W : return KeyCode::W;
            case GLFW_KEY_A : return KeyCode::A;
            case GLFW_KEY_S : return KeyCode::S;
            case GLFW_KEY_D : return KeyCode::D;
            case GLFW_KEY_SPACE : return KeyCode::Space;
            case GLFW_KEY_ESCAPE : return KeyCode::Escape;
            case GLFW_KEY_LEFT_SHIFT : return KeyCode::LeftShift;
            case GLFW_KEY_LEFT_CONTROL : return KeyCode::LeftControl;

            default: return KeyCode::Unknown;
        }
    }

    Engine::MouseButton ToMouseButton(int button)
    {
        using Engine::MouseButton;
    
        switch (button)
        {
            case GLFW_MOUSE_BUTTON_LEFT:
                return MouseButton::Left;
    
            case GLFW_MOUSE_BUTTON_RIGHT:
                return MouseButton::Right;
    
            case GLFW_MOUSE_BUTTON_MIDDLE:
                return MouseButton::Middle;
    
            case GLFW_MOUSE_BUTTON_4:
                return MouseButton::Button4;
    
            case GLFW_MOUSE_BUTTON_5:
                return MouseButton::Button5;
    
            default:
                return MouseButton::Unknown;
        }
    }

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

        glfwSetKeyCallback(m_window, [](GLFWwindow* window,
        int key,
        int scancode,
        int action,
    int mods)noexcept{

        auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));

        if(!self)
            return ;

        KeyCode code = ToKeyCode(key);

        if(code == KeyCode::Unknown)
            return ;

        if(action == GLFW_PRESS)
        {
            self->m_eventQueue.push(KeyPressEvent{code});
        }
        else if(action == GLFW_RELEASE)
        {
            self->m_eventQueue.push(KeyReleaseEvent{code});
        }
        else if(action == GLFW_REPEAT)
        {
            self->m_eventQueue.push(KeyRepeatedEvent{code});
        }
    });

        glfwSetCursorPosCallback(m_window, [](GLFWwindow* window,double x ,double y){
            auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
            if(self)
                self->m_eventQueue.push(MouseMoveEvent{x,y});
        });

        glfwSetMouseButtonCallback(
            m_window,
            [](GLFWwindow* window,
               int button,
               int action,
               int mods)
            {
                auto* self = static_cast<Window*>(
                    glfwGetWindowUserPointer(window)
                );
        
                if (!self)
                    return;
        
                auto code = ToMouseButton(button);
        
                if (code == MouseButton::Unknown)
                    return;
        
                if (action == GLFW_PRESS)
                {
                    self->m_eventQueue.push(
                        MouseButtonPressEvent{code}
                    );
                }
                else if (action == GLFW_RELEASE)
                {
                    self->m_eventQueue.push(
                        MouseButtonReleaseEvent{code}
                    );
                }
            }
        );

        glfwSetScrollCallback(
            m_window,
            [](GLFWwindow* window,
               double xOffset,
               double yOffset)
            {
                auto* self = static_cast<Window*>(
                    glfwGetWindowUserPointer(window)
                );
        
                if (self)
                {
                    self->m_eventQueue.push(
                        MouseScrollEvent{xOffset, yOffset}
                    );
                }
            }
        );

        glfwSetWindowFocusCallback(m_window, [](GLFWwindow* window,int focused){
            auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));

            if(self)
                self->m_eventQueue.push(WindowFocusEvent{focused == GLFW_TRUE});
        });

        m_eventQueue.push(WindowFocusEvent{glfwGetWindowAttrib(m_window, GLFW_FOCUSED)
        == GLFW_TRUE});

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

    Result<void> Window::SetCursorMode(CursorMode mode)
    {
        if(!m_window)
        {
            return std::unexpected(Error(
                ErrorCode::InvalidArgument,
                "window is not initialized"
            ));
        }
        switch (mode) {
            case CursorMode::Normal:
                glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
                break;
            
            case CursorMode::Captured:
                glfwSetInputMode(m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
                break;
            
            default:
                return std::unexpected(Error(
                    ErrorCode::InvalidArgument,
                    "invalid cursor mode"
                ));
        }

        return {};
    }
}

