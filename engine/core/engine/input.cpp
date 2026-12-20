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
                m_keys[index] = true;
        }

        else if(auto* released = std::get_if<KeyReleaseEvent>(&event))
        {
            auto index = static_cast<size_t>(released->key);

            if(index > 0 && index < m_keys.size())
                m_keys[index] = false;
        }
    }   

    bool Input::IsKeyDown(KeyCode key)const
    {
        auto index = static_cast<size_t>(key);

        return index > 0 && index < m_keys.size() && m_keys[index];
    }

    void Input::Reset()
    {
        m_keys.fill(false);
    }
}