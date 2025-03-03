#include <cstdarg>
#include <cstdio>

#include "log/Log.hpp"

namespace prd
{
void PRD_Log(const Severity severity, const char* format, ...)
{
    if (severity <= Severity::DEBUG) {
        return;
    }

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