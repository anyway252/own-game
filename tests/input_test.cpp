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
TEST(InputTest, FrameState)
{
    Engine::Input input;
    using Engine::KeyCode;

    input.OnEvent(Engine::KeyPressEvent{KeyCode::W});

    EXPECT_TRUE(input.IsKeyDown(KeyCode::W));
    EXPECT_TRUE(input.IsKeyPressed(KeyCode::W));

    input.BeginFrame();

    EXPECT_TRUE(input.IsKeyDown(KeyCode::W));
    EXPECT_FALSE(input.IsKeyPressed(KeyCode::W));

    input.OnEvent(Engine::KeyReleaseEvent{KeyCode::W});

    EXPECT_FALSE(input.IsKeyDown(KeyCode::W));
    EXPECT_TRUE(input.IsKeyReleased(KeyCode::W));

    input.BeginFrame();

    EXPECT_FALSE(input.IsKeyReleased(KeyCode::W));
}
TEST(InputTest, KeyRepeat)
{
    Engine::Input input;
    using Engine::KeyCode;

    input.OnEvent(Engine::KeyPressEvent{KeyCode::W});
    input.BeginFrame();

    input.OnEvent(Engine::KeyRepeatedEvent{KeyCode::W});

    EXPECT_TRUE(input.IsKeyDown(KeyCode::W));
    EXPECT_FALSE(input.IsKeyPressed(KeyCode::W));
    EXPECT_FALSE(input.IsKeyReleased(KeyCode::W));
}
TEST(InputTest, PressAndReleaseInSameFrame)
{
    Engine::Input input;
    using Engine::KeyCode;

    input.OnEvent(Engine::KeyPressEvent{KeyCode::W});
    input.OnEvent(Engine::KeyReleaseEvent{KeyCode::W});

    EXPECT_FALSE(input.IsKeyDown(KeyCode::W));
    EXPECT_TRUE(input.IsKeyPressed(KeyCode::W));
    EXPECT_TRUE(input.IsKeyReleased(KeyCode::W));
}
TEST(InputTest, Reset)
{
    Engine::Input input;
    using Engine::KeyCode;

    input.OnEvent(Engine::KeyPressEvent{KeyCode::W});
    input.OnEvent(Engine::KeyPressEvent{KeyCode::A});
    input.OnEvent(Engine::KeyReleaseEvent{KeyCode::A});

    input.Reset();

    EXPECT_FALSE(input.IsKeyDown(KeyCode::W));
    EXPECT_FALSE(input.IsKeyPressed(KeyCode::W));
    EXPECT_FALSE(input.IsKeyPressed(KeyCode::A));
    EXPECT_FALSE(input.IsKeyReleased(KeyCode::A));
}