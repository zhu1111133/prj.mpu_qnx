#include "prd/ProcessLimitDriver.hpp"
#include "utils/Try.hpp"

#include <cerrno>
#include <sys/resource.h>

namespace prd
{
namespace pm
{

// static
bool ProcessLimitDriver::set_process_limits(const utils::ProcessLimits &plimits)
{
    TRY_MSG(set_rlimit(plimits, utils::ProcessLimit::LimitType::STACK),
        "set_process_limits() - Failed to set process limit STACK");

    TRY_MSG(set_rlimit(plimits, utils::ProcessLimit::LimitType::CPU),
        "set_process_limits() - Failed to set process limit CPU");

    TRY_MSG(set_rlimit(plimits, utils::ProcessLimit::LimitType::ADDRESSSPACE),
        "set_process_limits() - Failed to set process limit ADDRESSSPACE");

    TRY_MSG(set_rlimit(plimits, utils::ProcessLimit::LimitType::HEAP),
        "set_process_limits() - Failed to set process limit HEAP");

    return true;
}

// static
bool ProcessLimitDriver::set_rlimit(const utils::ProcessLimits &plimits, utils::ProcessLimit::LimitType type)
{
    utils::ProcessLimit::LimitValue value = 0U ;

    bool rv = plimits.get_value_by(type, value);

    if (rv == true) {
        rlimit limits;
        limits.rlim_max = value;
        int32_t rlimit_type = 0;

        limits.rlim_cur = limits.rlim_max;

        TRY_MSG(to_rlimit_type(type,rlimit_type), "set_rlimit() - Unsupported process limit type");

        if (setrlimit(rlimit_type, &limits) != 0) {
            PRD_Log(Severity::ERROR, "set_rlimit() - Failed to set rlimit errno: %d", errno); /*PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224*/
            return false;
        }
    }

    return true;
}

// static
bool ProcessLimitDriver::get_process_limits(utils::ProcessLimits &plimits)
{
    TRY_MSG(get_rlimit(plimits, utils::ProcessLimit::LimitType::CPU),
        "get_process_limits() - Failed to get process limit CPU");

    TRY_MSG(get_rlimit(plimits, utils::ProcessLimit::LimitType::ADDRESSSPACE),
        "get_process_limits() - Failed to get process limit ADDRESSSPACE");

    TRY_MSG(get_rlimit(plimits, utils::ProcessLimit::LimitType::HEAP),
        "get_process_limits() - Failed to get process limit HEAP");

    return true;
}

// static
bool ProcessLimitDriver::get_rlimit(utils::ProcessLimits &plimits, utils::ProcessLimit::LimitType type)
{
    rlimit limits;

    int32_t rlimit_type = 0;

    TRY_MSG(to_rlimit_type(type, rlimit_type), "get_rlimit() - Unsupported rlimit type");

    if (getrlimit(rlimit_type, &limits) != 0) {
        PRD_Log(Severity::ERROR, "get_rlimit() - Failed to get rlimit errno: %d", errno); /*PRQA S 3224 ++ #RB_DEVIATION_PJ-W3_qacpp_3224*/

        return false;
    }

    utils::ProcessLimit limit(type, limits.rlim_max);

    TRY_MSG(plimits.push_limit(limit), "get_rlimit() - Failed to push limit");

    return true;
}

bool ProcessLimitDriver::to_rlimit_type(utils::ProcessLimit::LimitType type, int32_t &rlimit_type)
{
    bool ret = true;

    switch (type)
    {
        case utils::ProcessLimit::LimitType::ADDRESSSPACE:
        {
            rlimit_type = RLIMIT_AS;
            break;
        }
        case utils::ProcessLimit::LimitType::CPU:
        {
            rlimit_type = RLIMIT_CPU;
            break;
        }
        case utils::ProcessLimit::LimitType::STACK:
        {
            PRD_Log(Severity::ERROR, "ProcessLimitDriver: Stack process limits not supported for QNX");
            ret = false;
            break;
        }
        case utils::ProcessLimit::LimitType::HEAP:
        {
            rlimit_type = RLIMIT_DATA;
            break;
        }
        default:
        {
            ret = false;
            break;
        }
    }

    return ret;
}

} // namespace pm
} // namespace prd
