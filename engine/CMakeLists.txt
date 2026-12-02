add_library(Engine STATIC 
    core/engine.cpp
    core/log.cpp)

target_link_libraries(Engine PUBLIC spdlog::spdlog)
target_include_directories(Engine PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_compile_features(Engine PUBLIC 
    cxx_std_20)

