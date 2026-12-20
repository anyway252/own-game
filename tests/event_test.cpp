#include <gtest/gtest.h>
#include <Engine/event.hpp>

TEST(EventQueueTest, EmptyQueue)
{
    Engine::EventQueue queue;

    EXPECT_TRUE(queue.empty());
    EXPECT_FALSE(queue.tryPop().has_value());
}

TEST(EventQueueTest, FIFO)
{
    Engine::EventQueue queue;

    queue.push(Engine::FramebufferResizeEvent{1920, 1080});
    queue.push(Engine::WindowCloseEvent{});

    auto first = queue.tryPop();

    ASSERT_TRUE(first.has_value());

    auto* resize =
        std::get_if<Engine::FramebufferResizeEvent>(&*first);

    ASSERT_NE(resize, nullptr);

    EXPECT_EQ(resize->width, 1920);
    EXPECT_EQ(resize->height, 1080);

    auto second = queue.tryPop();

    ASSERT_TRUE(second.has_value());

    EXPECT_TRUE(
        std::holds_alternative<Engine::WindowCloseEvent>(*second)
    );

    EXPECT_TRUE(queue.empty());
}

TEST(EventQueueTest, KeyboardEvent)
{
    Engine::EventQueue queue;

    queue.push(
        Engine::KeyPressEvent{Engine::KeyCode::W}
    );

    auto event = queue.tryPop();

    ASSERT_TRUE(event.has_value());

    auto* keyEvent =
        std::get_if<Engine::KeyPressEvent>(&*event);

    ASSERT_NE(keyEvent, nullptr);

    EXPECT_EQ(keyEvent->key, Engine::KeyCode::W);
}