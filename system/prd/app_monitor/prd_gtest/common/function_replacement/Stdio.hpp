#ifndef COMMON_FUNCTION_REPLACEMENT_STDIO_HPP_
#define COMMON_FUNCTION_REPLACEMENT_STDIO_HPP_

#include <unistd.h>

namespace prd
{
namespace testing
{

void FailWriteIn(int callCount, ssize_t returnValue);
void FailReadIn(int callCount, ssize_t returnValue, int errnoValue = 0);

} // namespace testing
} // namespace prd
#endif
