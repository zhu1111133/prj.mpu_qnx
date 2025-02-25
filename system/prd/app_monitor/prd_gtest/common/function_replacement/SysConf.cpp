#include <unistd.h>
#include "SysConf.hpp"
#include "FunctionReplacement.hpp"

namespace prd
{
namespace testing
{

extern "C"
{
    FunctionReplacement sysconf_data;
    static std::atomic_long sysconf_ret_val;

    long int sysconf(int name)
    {
        if (auto fn = sysconf_data.GetFn<decltype(sysconf)>("sysconf"))
        {
            return fn(name);
        }
        return sysconf_ret_val.load();
    }

}

void FailSysConfIn(int callCount, long int returnValue)
{
    sysconf_ret_val.store(returnValue);
    sysconf_data.FailsIn(callCount);
}

} // namespace testing
} // namespace prd
