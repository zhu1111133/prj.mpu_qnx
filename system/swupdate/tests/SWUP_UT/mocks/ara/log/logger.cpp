#include "logger.h"

namespace ara{
namespace log{


Logger& CreateLogger(ara::core::StringView process, ara::core::StringView file)
{
    static Logger sInstance;
    return sInstance;
}

Logger& CreateLogger(ara::core::StringView process, ara::core::StringView file, LogLevel level)
{
    static Logger sInstance;
    return sInstance;
}

int32_t HexFormat(int32_t id)
{
    return id;
}

}   // log
}   // ara