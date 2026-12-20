#include <gtest/gtest.h>
#include <Engine/input.hpp>

TEST(InputTest, KeyState)
{
    Engine::Input input;

    EXPECT_FALSE(input.IsKeyDown(Engine::KeyCode::W));

    input.OnEvent(
        Engine::KeyPressEvent{Engine::KeyCode::W}
    );

    EXPECT_TRUE(input.IsKeyDown(Engine::KeyCode::W));

    input.OnEvent(
        Engine::KeyReleaseEvent{Engine::KeyCode::W}
    );

    EXPECT_FALSE(input.IsKeyDown(Engine::KeyCode::W));
}