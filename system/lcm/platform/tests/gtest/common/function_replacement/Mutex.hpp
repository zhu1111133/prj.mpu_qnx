#ifndef COMMON_FUNCTION_REPLACEMENT_MUTEX_HPP_
#define COMMON_FUNCTION_REPLACEMENT_MUTEX_HPP_

namespace stm
{
namespace testing
{

void FailLockingIn(int callCount);
void FailTryLockIn(int callCount, int returnValue = -1);
void FailLockingInThreadLocal(int callCount);
void FailUnlockingIn(int callCount);
void FailUnlockingInThreadLocal(int callCount);
void FailMutexInitIn(int callCount);
void FailMutexAttrInitIn(int callCount);
void FailMutexAttrSetTypeIn(int callCount);

} // namespace testing
} // namespace stm
#endif
