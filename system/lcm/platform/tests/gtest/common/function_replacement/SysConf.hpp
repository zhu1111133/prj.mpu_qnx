#ifndef COMMON_FUNCTION_REPLACEMENT_SYSCONF_HPP_
#define COMMON_FUNCTION_REPLACEMENT_SYSCONF_HPP_

namespace stm
{
namespace testing
{

void FailSysConfIn(int callCount, long int returnValue);

} // namespace testing
} // namespace stm
#endif
