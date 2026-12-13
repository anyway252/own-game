#pragma once

#include <cassert>

#include <Engine/log.hpp>

#ifndef NDEBUG

#define ENGINE_ASSERT(condition,message)    \
    do                                      \
    {                                       \
        if(!(condition))                      \
        {                                   \
            ENGINE_ERROR("Assertion failed");\
            ENGINE_ERROR("Condition:{}",#condition);\
            ENGINE_ERROR("Message:{}",message);\
            ENGINE_ERROR("File : {}",__FILE__);\
            ENGINE_ERROR("Line:{}",__LINE__);\
            assert(false && "assertion failed");\
        }                                      \
    }while(0)                                       


#else
    #define ENGINE_ASSERT(condition,message) (void(0))
#endif