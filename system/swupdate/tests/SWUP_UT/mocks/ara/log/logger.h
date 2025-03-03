#ifndef _LOGGER_H_
#define _LOGGER_H_

#include "ara/core/string_view.h"
#include <iostream>
#include <string>

namespace ara{
namespace log{
enum LogLevel
{
    kVerbose = 0,
    kDebug,
    kInfo,
    kWarn,
    kError
};

class LogStream
{
    LogStream& operator<<(const char* t){
        // std::cout << t << "   ";
        return *this;
    };

    LogStream& operator<<(std::string t){
        // std::cout << t << "   ";
        return *this;
    };
    template<typename T>
    LogStream& operator<<(T t){
        // std::cout << static_cast<int32_t>(t) << "   ";
        return *this;
    };
};
class Logger
{
public:
    LogStream& LogVerbose(){ return mLogStream;};
    LogStream& LogDebug(){ return mLogStream;};
    LogStream& LogInfo(){ return mLogStream;};
    LogStream& LogWarn(){ return mLogStream;};
    LogStream& LogError(){ return mLogStream;};

    LogStream mLogStream;
};

Logger& CreateLogger(ara::core::StringView process, ara::core::StringView file);

Logger& CreateLogger(ara::core::StringView process, ara::core::StringView file, LogLevel level);

int32_t HexFormat(int32_t id);
}   // log
}   // ara
#endif // _LOGGER_H_