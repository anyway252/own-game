#include <Engine/event.hpp>
#include <array>
#include <cstddef>

namespace Engine
{
    class Input
    {
        public:
            void Reset();
            bool IsKeyDown(KeyCode key)const;
            void OnEvent(const Event& event);
        

        private:
            std::array<bool, static_cast<std::size_t>(KeyCode::count)> m_keys{};
    };
}