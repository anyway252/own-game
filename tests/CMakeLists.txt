include(FetchContent)

#download GoogleTest
FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(googletest)

#create test executable
add_executable(EngineTests 
    engineTest.cpp
    log_test.cpp
    result_test.cpp
    application_test.cpp
    event_test.cpp
    input_test.cpp
    timer_test.cpp)

target_link_libraries(EngineTests
    PRIVATE 
    Engine
    GTest::gtest_main )


include(GoogleTest)
gtest_discover_tests(EngineTests
    DISCOVERY_TIMEOUT 30)
