#include <Engine/log.hpp>
#include <gtest/gtest.h>

#include <spdlog/spdlog.h>
#include <spdlog/sinks/ostream_sink.h>

#include <string>
#include <sstream>
#include <memory>

class LogTest : public testing::Test
{
    protected:
        std::ostringstream _output;
        
        std::shared_ptr<spdlog::logger> original_logger;
        std::shared_ptr<spdlog::logger> test_logger;
        std::shared_ptr<spdlog::sinks::ostream_sink_mt> sink;

        void SetUp() override
        {
            original_logger = spdlog::default_logger();

            sink = std::make_shared<spdlog::sinks::ostream_sink_mt>(_output);

            test_logger = std::make_shared<spdlog::logger>("EngineTestLooger",sink);

            test_logger->set_pattern("%v");
            spdlog::set_default_logger(test_logger);
        }

        void TearDown() override
        {
            test_logger->flush();

            spdlog::set_default_logger(original_logger);
        }
};

TEST_F(LogTest,infoFormatting)
{
    ENGINE_INFO("player hp {}",100);
    
    test_logger->flush();

    EXPECT_NE(_output.str().find("player hp 100"),std::string::npos);
}

TEST_F(LogTest,WarnOutput)
{
    ENGINE_WARN("something unusual happened");

    test_logger->flush();

    EXPECT_NE(_output.str().find("something unusual happened"),std::string::npos);
}

TEST_F(LogTest,ErrorOutput)
{
    ENGINE_ERROR("engine initialize failed");

    test_logger->flush();

    EXPECT_NE(_output.str().find("engine initialize failed"),std::string::npos);
}

