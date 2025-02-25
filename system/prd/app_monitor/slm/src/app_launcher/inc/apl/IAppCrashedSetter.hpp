#ifndef SRC_APP_LAUNCHER_INC_APL_IAPP_CRASHED_SETTER_HPP_
#define SRC_APP_LAUNCHER_INC_APL_IAPP_CRASHED_SETTER_HPP_

#include "apl/IAppInstanceLauncherNotificator.hpp"
#include "utils/AppInstId.hpp"

namespace prd
{

class IAppCrashedSetter
{
public:
    virtual ~IAppCrashedSetter() noexcept = default;

    /// @brief remove deps for app_id
    /// @param app_id 
    virtual bool set_app_crashed_notificator(AppInstId app_id, IAppInstanceLauncherNotificator *app_crashed_notificator) = 0;
};
}

#endif /* _SRC_APP_LAUNCHER_INC_APL_IAPP_CRASHED_SETTER_HPP_ */
