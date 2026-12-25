add_library(Engine STATIC 
    core/engine/engine.cpp
    core/engine/log.cpp
    core/engine/application.cpp
    core/engine/window.cpp
    core/engine/input.cpp
    core/engine/timer.cpp)

target_link_libraries(Engine PUBLIC spdlog::spdlog PRIVATE glfw)
target_include_directories(Engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(Engine PUBLIC 
    cxx_std_23)

