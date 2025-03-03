#ifndef ILAUNCHER_HPP_INCLUDED
#define ILAUNCHER_HPP_INCLUDED

#include <stdint.h>
#include <vector>
#include <map>

#include "utils/AppInstId.hpp"

namespace prd
{

class ILauncher
{
public:
    virtual ~ILauncher() noexcept = default;

    virtual void restart_apps(AppInstId app_id) = 0;

    /// @brief used in shutdown phase
    ///        1. stop any pending start operation (like running state never reported)
    ///        2. according to specific project, customized apps which are managed by prd 
    ///           to be killed in shutdown phase.
    virtual void cancel_pending_apps(const AppInstIds &extra_appids) = 0;

    /// @brief app_id no reset policy set, configured in process chain, crashed.
    ///        in this scenario, tell launcher that when process chain restart process
    ///        started, this crashed app should treat as attempts exhaustion
    /// @param app_id 
    virtual void remove_from_launcher(AppInstId app_id) = 0;

};

}

#endif
