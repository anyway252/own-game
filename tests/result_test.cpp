#include "Engine/engine.hpp"
#include <gtest/gtest.h>
#include <Engine/error.hpp>

TEST(ResultTest, Success)
{
    Engine::Result<int> result{42};

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result.value(), 42);
}
TEST(ResultTest, Failure)
{
    Engine::Result<int> result =
        std::unexpected(
            Engine::Error{
                Engine::ErrorCode::FileNotFound,
                "File not found"
            }
        );

    ASSERT_FALSE(result.has_value());

    EXPECT_EQ(
        result.error().code,
        Engine::ErrorCode::FileNotFound
    );

    EXPECT_EQ(
        result.error().message,
        "File not found"
    );
}
TEST(ResultTest, VoidSuccess)
{
    Engine::Result<void> result{};

    EXPECT_TRUE(result.has_value());
}

TEST(ResultTest, VoidFailure)
{
    Engine::Result<void> result =
        std::unexpected(
            Engine::Error{
                Engine::ErrorCode::PlatformError,
                "Platform initialization failed"
            }
        );

    ASSERT_FALSE(result.has_value());

    EXPECT_EQ(
        result.error().code,
        Engine::ErrorCode::PlatformError
    );
}

namespace {
    Engine::Result<int> ReadConfig(bool fileExists)
    {
        if(!fileExists)
        {
            return std::unexpected(
                Engine::Error
                {
                    Engine::ErrorCode::FileNotFound,
                    "config file not found"
                }
            );
        }
        
        return 1280;
    }

    Engine::Result<void> InitializeEngine(bool fileExists)
    {
        auto config = ReadConfig(fileExists);

        if(!config)
        {
            return std::unexpected(config.error());
        }

        const int width = config.value();
        (void)width;

        return {};
    }
    Engine::Result<int> ReadConfigForChain(
        bool fileExists, int width)
    {
        if (!fileExists)
        {
            return std::unexpected(
                Engine::Error{
                    Engine::ErrorCode::FileNotFound,
                    "Config file not found"
                }
            );
        }

        return width;
    }

    Engine::Result<int> ValidateWidth(int width)
    {
        if (width <= 0)
        {
            return std::unexpected(
                Engine::Error{
                    Engine::ErrorCode::InvalidArgument,
                    "Invalid window width"
                }
            );
        }

        return width;
    }

    Engine::Result<void> CreateWindow(int width)
    {
        // Simulate window creation.
        (void)width;

        return {};
    }


}

TEST(ResultTest,ErrorPropagation)
{
    auto result = InitializeEngine(false);

    ASSERT_FALSE(result.has_value());

    EXPECT_EQ(
        result.error().code,
        Engine::ErrorCode::FileNotFound
    );

    EXPECT_EQ(
        result.error().message,
        "config file not found"
    );
}

TEST(ResultTest, PropagationSuccess)
{
    auto result = InitializeEngine(true);

    EXPECT_TRUE(result.has_value());
}

TEST(ResultTest, AndThenSuccess)
{
    auto result = ReadConfigForChain(true, 1280)
        .and_then(ValidateWidth)
        .and_then(CreateWindow);

    EXPECT_TRUE(result.has_value());
}
TEST(ResultTest, AndThenPropagatesReadError)
{
    auto result = ReadConfigForChain(false, 1280)
        .and_then(ValidateWidth)
        .and_then(CreateWindow);

    ASSERT_FALSE(result.has_value());

    EXPECT_EQ(
        result.error().code,
        Engine::ErrorCode::FileNotFound
    );
}

TEST(ResultTest, AndThenPropagatesValidationError)
{
    auto result = ReadConfigForChain(true, 0)
        .and_then(ValidateWidth)
        .and_then(CreateWindow);

    ASSERT_FALSE(result.has_value());

    EXPECT_EQ(
        result.error().code,
        Engine::ErrorCode::InvalidArgument
    );
}