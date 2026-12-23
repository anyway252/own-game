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
        

        private:
            std::array<bool, static_cast<std::size_t>(KeyCode::count)> m_keys{};
            std::array<bool, static_cast<size_t>(KeyCode::count)> m_pressed{};
            std::array<bool, static_cast<size_t>(KeyCode::count)> m_released{};
    };
}