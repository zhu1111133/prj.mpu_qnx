#include <glob.h>
#include <unistd.h>
#include "Glob.hpp"
#include "FunctionReplacement.hpp"

namespace prd
{
namespace testing
{

extern "C"
{
    FunctionReplacement glob_data;
    static std::atomic_long glob_ret_val;
    int glob(const char *pattern, int flags, int (*errfunc) (const char *epath, int eerrno), glob_t *pglob)
    {
        if (auto fn = glob_data.GetFn<decltype(glob)>("glob"))
        {
            return fn(pattern, flags, errfunc, pglob);
        }
        return glob_ret_val.load();
    }

}

void FailGlobIn(int callCount, long int returnValue)
{
    glob_ret_val.store(returnValue);
    glob_data.FailsIn(callCount);
}

} // namespace testing
} // namespace prd
