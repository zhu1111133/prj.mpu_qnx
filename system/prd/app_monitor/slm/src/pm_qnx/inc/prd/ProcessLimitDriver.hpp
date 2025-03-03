#ifndef PROCESSLIMITDRIVER_HPP_INCLUDED
#define PROCESSLIMITDRIVER_HPP_INCLUDED

#include "utils/ProcessLimits.hpp"

namespace prd
{
namespace pm
{

/// @brief posix rlimits for QNX
class ProcessLimitDriver
{
public :
    ProcessLimitDriver() = default;
    virtual ~ProcessLimitDriver() = default;

    static bool set_process_limits(const utils::ProcessLimits &plimits);
    static bool get_process_limits(utils::ProcessLimits &plimits);

private:
    static bool to_rlimit_type(utils::ProcessLimit::LimitType type, int32_t& rlimit_type);

    static bool set_rlimit(const utils::ProcessLimits &plimits, utils::ProcessLimit::LimitType type);
    static bool get_rlimit(utils::ProcessLimits &plimits, utils::ProcessLimit::LimitType type);
    
    
};

} // namespace pm 
} // namespace prd 

#endif
