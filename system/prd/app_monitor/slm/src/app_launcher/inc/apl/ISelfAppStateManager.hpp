#ifndef SRC_APP_LAUNCHER_INC_APL_ISELF_APP_STATE_MANAGER_HPP_
#define SRC_APP_LAUNCHER_INC_APL_ISELF_APP_STATE_MANAGER_HPP_

#include "utils/AppInstId.hpp"
#include <sys/types.h>
#include <unistd.h>

namespace prd
{

class ISelfAppStateManager
{
public:
    virtual ~ISelfAppStateManager() noexcept = default;

    /// @brief when self app found in system, match the app_id with its pid
    /// @param app_id 
    /// @param pid 
    virtual void set_pid_2_execinfo(AppInstId app_id, pid_t pid) = 0;

    /// @brief used to resolve dependencies for apps which depend on OTHERS
    /// @param app_id 
    virtual void report_self_running(AppInstId app_id, pid_t pid) = 0;
};
}

#endif /* _SRC_APP_LAUNCHER_INC_APL_ISELF_APP_STATE_MANAGER_HPP_ */
