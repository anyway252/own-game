#include "Engine/event.hpp"
#include <Engine/input.hpp>
#include <cstddef>
#include <variant>

namespace Engine
{
    void Input::OnEvent(const Event& event)
    {
        if (auto* focus = std::get_if<WindowFocusEvent>(&event))
        {
            m_focused = focus->focused;
            Reset();
            return;
        }

        if (!m_focused)
        return;

        if(auto* pressed = std::get_if<KeyPressEvent>(&event))
        {
            auto index = static_cast<size_t>(pressed->key);

            if(index > 0 && index < m_keys.size())
            {
                if(!m_keys[index])
                    m_pressed[index] = true;
            
                m_keys[index] = true;
            }
        }

        else if(auto* released = std::get_if<KeyReleaseEvent>(&event))
        {
            auto index = static_cast<size_t>(released->key);

            if(index > 0 && index < m_keys.size())
            {
                if(m_keys[index])
                    m_released[index] = true;
             
                m_keys[index] = false;
            }
        }
        else if(auto* moved = std::get_if<MouseMoveEvent>(&event))
        {
            if(m_mouseInitialized)
            {
                m_mouseDeltaX += moved->x - m_mouseX;
                m_mouseDeltaY += moved->y - m_mouseY;
            }

            m_mouseX = moved->x;
            m_mouseY = moved->y;

            m_mouseInitialized = true;
        }
        else if (auto* pressed =
            std::get_if<MouseButtonPressEvent>(&event))
        {
            auto index = static_cast<std::size_t>(pressed->button);
        
            if (index > 0 && index < m_mouseButtons.size())
            {
                if (!m_mouseButtons[index])
                    m_mousePressed[index] = true;
        
                m_mouseButtons[index] = true;
            }
        }
        else if (auto* released =
            std::get_if<MouseButtonReleaseEvent>(&event))
        {
            auto index = static_cast<std::size_t>(released->button);
        
            if (index > 0 && index < m_mouseButtons.size())
            {
                if (m_mouseButtons[index])
                    m_mouseReleased[index] = true;
        
                m_mouseButtons[index] = false;
            }
        }
        else if (auto* scroll = std::get_if<MouseScrollEvent>(&event))
        {
            m_scrollX += scroll->xOffset;
            m_scrollY += scroll->yOffset;
        }
    }   
    bool Input::HasFocus() const
    {
        return m_focused;
    }

    void Input::BeginFrame()
    {
        m_pressed.fill(false);
        m_released.fill(false);

        m_mouseDeltaX = 0.0;
        m_mouseDeltaY = 0.0;

        m_mousePressed.fill(false);
        m_mouseReleased.fill(false);

        m_scrollX = 0.0;
        m_scrollY = 0.0;
    }

    bool Input::IsKeyDown(KeyCode key)const
    {
        auto index = static_cast<size_t>(key);

        return index > 0 && index < m_keys.size() && m_keys[index];
    }

    bool Input::IsKeyPressed(KeyCode key)const
    {
        auto index = static_cast<size_t>(key);

        return index > 0 && index < m_keys.size() && m_pressed[index];
    }

    bool Input::IsKeyReleased(KeyCode key)const
    {
        auto index = static_cast<size_t>(key);

        return index > 0 && index < m_keys.size() && m_released[index];
    }


    bool Input::IsMouseButtonDown(MouseButton button) const
    {
        auto index = static_cast<std::size_t>(button);

        return index > 0 &&
            index < m_mouseButtons.size() &&
            m_mouseButtons[index];
    }

    bool Input::IsMouseButtonPressed(MouseButton button) const
    {
        auto index = static_cast<std::size_t>(button);

        return index > 0 &&
            index < m_mousePressed.size() &&
            m_mousePressed[index];
    }

    bool Input::IsMouseButtonReleased(MouseButton button) const
    {
        auto index = static_cast<std::size_t>(button);

        return index > 0 &&
            index < m_mouseReleased.size() &&
            m_mouseReleased[index];
    }
    double Input::GetScrollX() const
    {
        return m_scrollX;
    }

    double Input::GetScrollY() const
    {
        return m_scrollY;
    }
    void Input::Reset()
    {
        m_keys.fill(false);
        m_pressed.fill(false);
        m_released.fill(false);

        m_mouseDeltaX = 0.0;
        m_mouseDeltaY = 0.0;
        m_mouseX = 0.0;
        m_mouseY = 0.0;

        m_mouseInitialized = false;

        m_mouseButtons.fill(false);
        m_mousePressed.fill(false);
        m_mouseReleased.fill(false);

        m_scrollX = 0.0;
        m_scrollY = 0.0;
    }

    void Input::ResetMouseTracking()
    {
        m_mouseDeltaX = 0.0;
        m_mouseDeltaY = 0.0;
        m_mouseInitialized = false;
    }
}