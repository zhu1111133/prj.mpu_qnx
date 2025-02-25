#ifndef SRC_APP_LAUNCHER_INC_APL_APPLICATION_INSTANCE_FACTORY_HPP_
#define SRC_APP_LAUNCHER_INC_APL_APPLICATION_INSTANCE_FACTORY_HPP_

#include "utils/AppInstId.hpp"
#include "node_parser/node.hpp"

namespace prd
{
class IAppInstanceLauncher;
class IAppInstanceLauncherNotificator;

namespace utils
{
class ITimeoutNotificator;
}

namespace apl
{
class ApplicationInstance;
class Operation;

class ApplicationInstanceFactory
{
public:
    ApplicationInstanceFactory() = delete;
    static ApplicationInstance* CreateAppInst(
        AppInstId app_id,
        IAppInstanceLauncher &apl,
        utils::ITimeoutNotificator &timeout_notificator,
        const node_parser::Node &node);
    
    static Operation* CreateOp(IAppInstanceLauncherNotificator &notificator);
};
}
}

#endif /* SRC_APP_LAUNCHER_INC_APL_APPLICATION_INSTANCE_FACTORY_HPP_ */
