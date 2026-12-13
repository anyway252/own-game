#pragma once

#include <string>
#include <expected>
namespace Engine 
{


    enum class ErrorCode
    {
        UnKnown,
        InvalidArgument,
        FileNotFound,
        FileReadFailed,
        FileWriteFailed,
        ResourceLoadFailed,
        PlatformError
    };

    struct Error
    {
        ErrorCode code{ErrorCode::UnKnown};
        std::string message;
    };

    template<typename T>
    using Result = std::expected<T,Error>;
}