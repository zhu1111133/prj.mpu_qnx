#ifndef COMMON_FUNCTION_REPLACEMENT_THREAD_HPP_
#define COMMON_FUNCTION_REPLACEMENT_THREAD_HPP_

namespace stm
{
namespace testing
{

void FailThreadCreateIn(int callCount);
void ReplaceThreadCreateArgWithNullptrIn(int callCount);
void FailThreadJoinIn(int callCount);
void FailThreadCancelIn(int callCount);
void FailThreadAttrInitIn(int callCount);
void FailThreadSetSchedParam(int callCount);
void FailThreadSetSchedPolicy(int callCount);
void FailThreadSetStackSize(int callCount);
void FailThreadSetInheritSched(int callCount);
void FailThreadCtl_rIn(int callCount);
void FailThreadGetSchedParam(int callCount, int priority = -1);

} // namespace testing
} // namespace stm
#endif
