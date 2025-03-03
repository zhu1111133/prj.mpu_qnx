#include <unistd.h>
#include "Access.hpp"
#include "FunctionReplacement.hpp"

namespace stm
{
namespace testing
{

extern "C"
{
    FunctionReplacement access_data;
    static std::atomic_long ret_val;
    int access(const char *pathname, int mode)
    {
        if (auto fn = access_data.GetFn<decltype(access)>("access"))
        {
            return fn(pathname, mode);
        }
        return ret_val.load();
    }

}

void FailAccessIn(int callCount, long int returnValue)
{
    ret_val.store(returnValue);
    access_data.FailsIn(callCount);
}

} // namespace testing
} // namespace stm
