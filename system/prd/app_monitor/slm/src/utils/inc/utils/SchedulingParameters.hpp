#ifndef UTILS_SCHEDULINGPARAMETERS_HPP_INCLUDED
#define UTILS_SCHEDULINGPARAMETERS_HPP_INCLUDED

#include <pthread.h>
#include <sched.h>

#include "log/Log.hpp"

namespace prd
{
namespace utils
{
class SchedulingParameters
{
public:
    SchedulingParameters()
        : sch_policy_(-1)
        , sch_param_()
        , sch_configured_(false)
    {
        sch_param_.sched_priority = -1;
    }

    ~SchedulingParameters() = default;

    SchedulingParameters(const SchedulingParameters&) = delete;
    SchedulingParameters(SchedulingParameters&&) = delete;
    SchedulingParameters& operator=(SchedulingParameters&&) = delete;
    
    SchedulingParameters& operator=(const SchedulingParameters &other)
    {
        if (this != &other)
        {
            this->sch_policy_ = other.sch_policy_;
            this->sch_param_ = other.sch_param_;
            this->sch_configured_ = other.sch_configured_;
        }

        return *this;
    }

    bool set_scheduling_parameters(int32_t const policy, int32_t const priority)
    {
        if ((policy != SCHED_FIFO) 
            && (policy != SCHED_RR)
            && (policy != SCHED_OTHER)) {
            PRD_Log(Severity::WARN, "invalid scheduling policy");
            return false;
        }
        if ((priority < get_priority_min(policy))
            || (priority > get_priority_max(policy))) {
            PRD_Log(Severity::WARN, "invalid scheduling priority");
            return false;
        }

        sch_policy_ = policy;
        sch_param_.sched_priority = priority;
        sch_configured_ = true;

        return true;
    }

    bool set_default()
    {
        struct sched_param default_param;
        int32_t default_policy = -1;
        default_param.sched_priority = -1;
        const int32_t ret = pthread_getschedparam(pthread_self(), &default_policy, &default_param);
        if (0 != ret) {
            return false;
        }

        return set_scheduling_parameters(default_policy, default_param.sched_priority);
    }

    int32_t get_scheduling_policy() const { return sch_policy_; }
    const sched_param* get_scheduling_priority() const { return &sch_param_; }
    bool is_scheduling_configured() const { return sch_configured_; }
    static int32_t get_priority_min(int32_t const policy)
    {
        int32_t retval = -1;

        switch (policy)
        {
            case SCHED_FIFO:
                retval = SCHED_FIFO_MIN;
                break;
            case SCHED_RR:
                retval = SCHED_RR_MIN;
                break;
            case SCHED_OTHER:
                retval = SCHED_OTHER_MIN;
                break;
            default:
                break;
        }

        return retval;
    }

    static int32_t get_priority_max(int32_t const policy)
    {
        int32_t retval = -1;

        switch (policy)
        {
            case SCHED_FIFO:
                retval = SCHED_FIFO_MAX;
                break;
            case SCHED_RR:
                retval = SCHED_RR_MAX;
                break;
            case SCHED_OTHER:
                retval = SCHED_OTHER_MAX;
                break;
            default:
                break;
        }

        return retval;
    }

private:
    int32_t sch_policy_{0};
    sched_param sch_param_{};
    bool sch_configured_{false};

    static const int32_t SCHED_FIFO_MIN;
    static const int32_t SCHED_RR_MIN;
    static const int32_t SCHED_OTHER_MIN;

    static const int32_t SCHED_FIFO_MAX;
    static const int32_t SCHED_RR_MAX;
    static const int32_t SCHED_OTHER_MAX;

};

} // namespace utils
} // namespace prd

#endif // UTILS_SCHEDULINGPARAMETERS_HPP_INCLUDED
