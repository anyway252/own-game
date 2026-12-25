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

TEST(InputTest, MouseInitialization)
{
    Engine::Input input;

    input.OnEvent(Engine::MouseMoveEvent{100.0, 200.0});

    EXPECT_DOUBLE_EQ(input.GetMouseX(), 100.0);
    EXPECT_DOUBLE_EQ(input.GetMouseY(), 200.0);

    EXPECT_DOUBLE_EQ(input.GetMouseDeltaX(), 0.0);
    EXPECT_DOUBLE_EQ(input.GetMouseDeltaY(), 0.0);
}

TEST(InputTest, MouseDeltaAccumulation)
{
    Engine::Input input;

    input.OnEvent(Engine::MouseMoveEvent{100.0, 100.0});
    input.OnEvent(Engine::MouseMoveEvent{120.0, 130.0});
    input.OnEvent(Engine::MouseMoveEvent{150.0, 110.0});

    EXPECT_DOUBLE_EQ(input.GetMouseX(), 150.0);
    EXPECT_DOUBLE_EQ(input.GetMouseY(), 110.0);

    EXPECT_DOUBLE_EQ(input.GetMouseDeltaX(), 50.0);
    EXPECT_DOUBLE_EQ(input.GetMouseDeltaY(), 10.0);
}

TEST(InputTest, MouseFrameState)
{
    Engine::Input input;

    input.OnEvent(Engine::MouseMoveEvent{100.0, 100.0});
    input.OnEvent(Engine::MouseMoveEvent{120.0, 130.0});

    input.BeginFrame();

    EXPECT_DOUBLE_EQ(input.GetMouseX(), 120.0);
    EXPECT_DOUBLE_EQ(input.GetMouseY(), 130.0);

    EXPECT_DOUBLE_EQ(input.GetMouseDeltaX(), 0.0);
    EXPECT_DOUBLE_EQ(input.GetMouseDeltaY(), 0.0);

    input.OnEvent(Engine::MouseMoveEvent{130.0, 150.0});

    EXPECT_DOUBLE_EQ(input.GetMouseDeltaX(), 10.0);
    EXPECT_DOUBLE_EQ(input.GetMouseDeltaY(), 20.0);
}

TEST(InputTest, MouseReset)
{
    Engine::Input input;

    input.OnEvent(Engine::MouseMoveEvent{100.0, 100.0});
    input.OnEvent(Engine::MouseMoveEvent{150.0, 150.0});

    input.Reset();

    EXPECT_DOUBLE_EQ(input.GetMouseX(), 0.0);
    EXPECT_DOUBLE_EQ(input.GetMouseY(), 0.0);
    EXPECT_DOUBLE_EQ(input.GetMouseDeltaX(), 0.0);
    EXPECT_DOUBLE_EQ(input.GetMouseDeltaY(), 0.0);

    input.OnEvent(Engine::MouseMoveEvent{300.0, 300.0});

    EXPECT_DOUBLE_EQ(input.GetMouseDeltaX(), 0.0);
    EXPECT_DOUBLE_EQ(input.GetMouseDeltaY(), 0.0);
}

TEST(InputTest, MouseButtonState)
{
    Engine::Input input;
    using Engine::MouseButton;

    input.OnEvent(
        Engine::MouseButtonPressEvent{MouseButton::Left}
    );

    EXPECT_TRUE(input.IsMouseButtonDown(MouseButton::Left));
    EXPECT_TRUE(input.IsMouseButtonPressed(MouseButton::Left));

    input.BeginFrame();

    EXPECT_TRUE(input.IsMouseButtonDown(MouseButton::Left));
    EXPECT_FALSE(input.IsMouseButtonPressed(MouseButton::Left));

    input.OnEvent(
        Engine::MouseButtonReleaseEvent{MouseButton::Left}
    );

    EXPECT_FALSE(input.IsMouseButtonDown(MouseButton::Left));
    EXPECT_TRUE(input.IsMouseButtonReleased(MouseButton::Left));
}
TEST(InputTest, ScrollAccumulation)
{
    Engine::Input input;

    input.OnEvent(Engine::MouseScrollEvent{0.0, 1.0});
    input.OnEvent(Engine::MouseScrollEvent{0.0, 2.0});

    EXPECT_DOUBLE_EQ(input.GetScrollY(), 3.0);

    input.BeginFrame();

    EXPECT_DOUBLE_EQ(input.GetScrollY(), 0.0);
}

TEST(InputTest, WindowFocus)
{
    Engine::Input input;
    using Engine::KeyCode;

    input.OnEvent(Engine::KeyPressEvent{KeyCode::W});

    input.OnEvent(Engine::WindowFocusEvent{false});

    EXPECT_FALSE(input.HasFocus());
    EXPECT_FALSE(input.IsKeyDown(KeyCode::W));

    // 无焦点时忽略输入
    input.OnEvent(Engine::KeyPressEvent{KeyCode::A});

    EXPECT_FALSE(input.IsKeyDown(KeyCode::A));

    // 恢复焦点
    input.OnEvent(Engine::WindowFocusEvent{true});

    EXPECT_TRUE(input.HasFocus());

    input.OnEvent(Engine::KeyPressEvent{KeyCode::W});

    EXPECT_TRUE(input.IsKeyDown(KeyCode::W));
}

TEST(InputTest, ResetMouseTracking)
{
    Engine::Input input;

    input.OnEvent(Engine::MouseMoveEvent{100.0, 100.0});
    input.OnEvent(Engine::MouseMoveEvent{120.0, 130.0});

    input.ResetMouseTracking();

    input.OnEvent(Engine::MouseMoveEvent{500.0, 500.0});

    EXPECT_DOUBLE_EQ(input.GetMouseDeltaX(), 0.0);
    EXPECT_DOUBLE_EQ(input.GetMouseDeltaY(), 0.0);
}