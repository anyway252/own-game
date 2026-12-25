#include <Engine/event.hpp>
#include <array>
#include <cstddef>

namespace Engine
{
    class Input
    {
        public:
            void Reset();
            void BeginFrame();

            bool IsKeyDown(KeyCode key)const;
            bool IsKeyPressed(KeyCode key)const;
            bool IsKeyReleased(KeyCode key)const;
            void OnEvent(const Event& event);

            void ResetMouseTracking();

            double GetMouseX()const{return m_mouseX;}
            double GetMouseY()const{return m_mouseY;}
            double GetMouseDeltaX()const{return m_mouseDeltaX;}
            double GetMouseDeltaY()const{return m_mouseDeltaY;}
        
            bool IsMouseButtonDown(MouseButton button) const;
            bool IsMouseButtonPressed(MouseButton button) const;
            bool IsMouseButtonReleased(MouseButton button) const;

            double GetScrollX() const;
            double GetScrollY() const;

            bool HasFocus() const;

        private:
            std::array<bool, static_cast<std::size_t>(KeyCode::count)> m_keys{};
            std::array<bool, static_cast<size_t>(KeyCode::count)> m_pressed{};
            std::array<bool, static_cast<size_t>(KeyCode::count)> m_released{};

            double m_mouseX{0.0};
            double m_mouseY{0.0};

            double m_mouseDeltaX{0.0};
            double m_mouseDeltaY{0.0};

            bool m_mouseInitialized{false};

            static constexpr std::size_t MouseButtonCount =
            static_cast<std::size_t>(MouseButton::count);

            std::array<bool, MouseButtonCount> m_mouseButtons{};
            std::array<bool, MouseButtonCount> m_mousePressed{};
            std::array<bool, MouseButtonCount> m_mouseReleased{};

            double m_scrollX{0.0};
            double m_scrollY{0.0};

            bool m_focused{true};
    };
}