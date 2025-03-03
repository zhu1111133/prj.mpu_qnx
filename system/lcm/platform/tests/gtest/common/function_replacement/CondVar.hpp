#ifndef COMMON_FUNCTION_REPLACEMENT_CONDVAR_HPP_
#define COMMON_FUNCTION_REPLACEMENT_CONDVAR_HPP_

namespace stm
{
namespace testing
{

void FailCondAttrInitIn(int callCount);
void FailCondAttrDeInitIn(int callCount);
void FailCondAttrSetClockIn(int callCount);
void FailCondAttrSetPSharedIn(int callCount);
void FailCondInitIn(int callCount);
void FailCondBroadcastIn(int callCount);
void FailCondSignalIn(int callCount);
void FailCondTimedWaitIn(int callCount, int32_t returnValue = -1);
void FailCondWaitIn(int callCount, int return_value = -1);

} // namespace testing
} // namespace stm
#endif
