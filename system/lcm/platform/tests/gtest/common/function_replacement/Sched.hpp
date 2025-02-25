#ifndef COMMON_FUNCTION_REPLACEMENT_SCHED_HPP_
#define COMMON_FUNCTION_REPLACEMENT_SCHED_HPP_

namespace stm
{
namespace testing
{

void SetInvalidScheduler (void);
void ClearScheduler(void);
void FailSetSchedulerIn(int callCount);
void FailGetSchedulerIn(int callCount);
void FailGetParamIn(int callCount);

} // namespace testing
} // namespace stm
#endif /* COMMON_FUNCTION_REPLACEMENT_SCHED_HPP_ */
