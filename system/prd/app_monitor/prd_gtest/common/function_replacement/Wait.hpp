#ifndef COMMON_FUNCTION_REPLACEMENT_WAIT_HPP_
#define COMMON_FUNCTION_REPLACEMENT_WAIT_HPP_

#include <sys/wait.h>

namespace prd
{
namespace testing
{

void SetSigInfo(siginfo_t __siginfo_ret);
void FailWaitIdIn(int callCount);

} // namespace testing
} // namespace prd
#endif
