#ifndef _LOG_LOG_H_
#define _LOG_LOG_H_

#include <stdint.h>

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

void PRD_Log(const Severity severity, const char* format, ...);
} // namespace prd

#endif
