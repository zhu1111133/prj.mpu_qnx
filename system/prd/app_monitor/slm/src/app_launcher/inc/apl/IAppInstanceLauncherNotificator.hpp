#ifndef IAPPINSTLAUNCHERNOTIFICATOR_HPP_INCLUDED
#define IAPPINSTLAUNCHERNOTIFICATOR_HPP_INCLUDED

#include "utils/AppInstId.hpp"
#include "utils/AppInstStatus.hpp"
#include <stdint.h>

namespace prd
{

class IAppInstanceLauncherNotificator
{
public:
    /// Destructor
    virtual ~IAppInstanceLauncherNotificator() noexcept = default;

    virtual void app_status_changed(AppInstId app_id, AppInstStatus app_status) = 0;
};

}

#endif
