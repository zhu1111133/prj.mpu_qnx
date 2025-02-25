#include "utils/ProcessLimits.hpp"
#include "utils/Try.hpp"

namespace prd
{
namespace utils
{

bool ProcessLimits::push_limit(const utils::ProcessLimit &plimit)
{
    if (plimit.is_same_type(ProcessLimit::LimitType::INVALID)) {
        PRD_Log(Severity::WARN, "ProcessLimits::push_limit() - Limit type is invalid");
        return false;
    }

    if (is_already_set(plimit.get_limit_type())) {
        PRD_Log(Severity::WARN, "ProcessLimits::push_limit() - Limit is already set");
        return false;
    }

    limits_.push_back(plimit);

    return true;
}

bool ProcessLimits::get_value_by(ProcessLimit::LimitType type, ProcessLimit::LimitValue &value) const
{
    for(auto& limit : limits_) {
        if(limit.is_same_type(type)) {
            value = limit.get_limit_value();
            return true;
        }
    }

    return false;
}

bool ProcessLimits::is_already_set(ProcessLimit::LimitType type) const
{
    for(auto& limit: limits_) {
        if(limit.is_same_type(type)) {
            return true;
        }
    }

    return false;
}

}
}
