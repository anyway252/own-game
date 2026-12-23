#include "Engine/event.hpp"
#include <Engine/input.hpp>
#include <cstddef>
#include <variant>

namespace Engine
{
    void Input::OnEvent(const Event& event)
    {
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
    }   

    void Input::BeginFrame()
    {
        m_pressed.fill(false);
        m_released.fill(false);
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

    void Input::Reset()
    {
        m_keys.fill(false);
        m_pressed.fill(false);
        m_released.fill(false);
    }
}