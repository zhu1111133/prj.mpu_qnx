#include "utils/SchedulingParameters.hpp"

namespace prd 
{
namespace utils
{
    
const int32_t SchedulingParameters::SCHED_FIFO_MIN = sched_get_priority_min(SCHED_FIFO);
const int32_t SchedulingParameters::SCHED_RR_MIN = sched_get_priority_min(SCHED_RR);
const int32_t SchedulingParameters::SCHED_OTHER_MIN = sched_get_priority_min(SCHED_OTHER);

const int32_t SchedulingParameters::SCHED_FIFO_MAX = sched_get_priority_max(SCHED_FIFO);
const int32_t SchedulingParameters::SCHED_RR_MAX = sched_get_priority_max(SCHED_RR);
const int32_t SchedulingParameters::SCHED_OTHER_MAX = sched_get_priority_max(SCHED_OTHER);

} // namespace utils
} // namespace prd

