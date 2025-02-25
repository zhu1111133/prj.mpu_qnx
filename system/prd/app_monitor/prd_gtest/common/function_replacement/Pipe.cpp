#include <unistd.h>

#include "Pipe.hpp"
#include "FunctionReplacement.hpp"

namespace prd
{

namespace testing
{

extern "C"
{
FunctionReplacement pipe_data;
int pipe(
    int fds[2])
{
    if (auto fn = pipe_data.GetFn<decltype(pipe)>("pipe"))
    {
        return fn(fds);
    }
    return -1;
}
}

void FailPipeIn(int callCount)
{
    pipe_data.FailsIn(callCount);
}

}  // namespace testing

}  // namespace prd

