#pragma once
#include <variant>
#include <queue>
#include <optional>
#include <utility>

namespace Engine
{
    enum class KeyCode{
        Unknown,
        W,
        A,
        S,
        D,
        Space,
        Escape,
        LeftShift,
        LeftControl,
        count
    };

    struct WindowCloseEvent{};
    struct FramebufferResizeEvent{
        int width;
        int height;
    };
    struct KeyPressEvent{
        KeyCode key;
    };

    struct KeyReleaseEvent{
        KeyCode key;
    };

    struct KeyRepeatedEvent{
        KeyCode key;
    };    
    using Event = std::variant<WindowCloseEvent,FramebufferResizeEvent,
    KeyPressEvent,KeyReleaseEvent,KeyRepeatedEvent>;


    class EventQueue
    {
        public:
            void push(Event event)
            {
                m_events.push(std::move(event));
            }

            std::optional<Event> tryPop()
            {
                if(m_events.empty())
                {
                    return std::nullopt;
                }

                Event event = std::move(m_events.front());
                m_events.pop();

                return event;
            }

            bool empty()const
            {
                return m_events.empty();
            }

        private:
            std::queue<Event> m_events;

    };
}