#ifndef _LOG_LOG_H_
#define _LOG_LOG_H_
#include <cstdarg>
#include <stdint.h>
#include <cstdio>
#include <string>
#include <iostream>
#include "utils/AppInstId.hpp"

namespace prd
{
/// @brief    Representation of error severity
enum class Severity : uint8_t
{
    DEBUG = 0,     ///<  Debug information
    INFO,          ///<  Generic information
    WARN,          ///<  Debug warning
    ERROR          ///<  Error information
};

#if 1
#define PRD_Log(...)
#else
inline void PRD_Log(const Severity severity, const char* format, ...)
{
    if (nullptr == format)
    {
        return;
    }
    va_list argp;
    va_start(argp, format);
    vprintf(format, argp);
    va_end(argp);

    printf("\n");
}
#endif

#define PRD_AppLog(...)

} // namespace prd

#endif
