#include <cstdarg>
#include <cstdio>

#include "log/Log.hpp"

// logapi lib
#include "logger/log.h" 

namespace prd
{

void PRD_Log(const Severity severity, const char* format, ...)
{
    (void)severity;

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

} // namespace prd