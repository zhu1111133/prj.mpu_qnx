#include "FunctionReplacement.hpp"
#include <fcntl.h>
#include <cstdarg>
namespace prd
{
namespace testing
{

extern "C"
{
FunctionReplacement fcntl_data;
int fcntl(
        int fildes, int cmd, ...)
{

    if (auto fn = fcntl_data.GetFn<decltype(fcntl)>("fcntl"))
    {
        switch(cmd) {
        case F_GETFD:
            return fn(fildes, cmd);
        case F_SETFD: {
            va_list args;
            va_start(args, cmd);
            int res = fn(fildes, cmd, va_arg(args, int));
            va_end(args);
            return res;
        }
        case F_GETFL:
            return fn(fildes, cmd);
        case F_SETFL: {
            va_list args;
            va_start(args, cmd);
            int res = fn(fildes, cmd, va_arg(args, int));
            va_end(args);
            return res;
        }
        default:
            return -1;
        }
    }
    return -1;
}
}

void FailFcntlIn(int callCount)
{
    fcntl_data.FailsIn(callCount);
}

}  // namespace testing

}  // namespace prd
