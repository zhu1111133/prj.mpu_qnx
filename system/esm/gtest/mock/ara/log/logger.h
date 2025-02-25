#ifndef _LOGGER_H_
#define _LOGGER_H_

#include "ara/core/string_view.h"
#include <iostream>
#include <string>
#include <type_traits>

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
public:
    LogStream& operator<<(const char* t){
        // std::cout << t << "   ";
        return *this;
    };

    // LogStream& operator<<(unsigned char t){
    //     // std::cout << t << "   ";
    //     return *this;
    // };

    LogStream& operator<<(std::string t){
        // std::cout << t << "   ";
        return *this;
    };

    // template<typename T, typename std::enable_if<std::is_integral<std::decay_t<T>>::value, T>::type>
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

Logger& CreateLogger(ara::core::StringView process, ara::core::StringView file, LogLevel level);

int32_t HexFormat(int32_t id);
}   // log
}   // ara
#endif // _LOGGER_H_
