#include "apl/ApplicationInstanceFactory.hpp"
#include "apl/ApplicationInstance.hpp"
#include "apl/IAppInstanceLauncher.hpp"
#include "utils/ITimeoutNotificator.hpp"
#include "apl/Operation.hpp"


namespace prd
{
namespace apl
{

ApplicationInstance* ApplicationInstanceFactory::CreateAppInst(
        AppInstId app_id,
        IAppInstanceLauncher &apl,
        utils::ITimeoutNotificator &timeout_notificator,
        const node_parser::Node &node)
{
    return new ApplicationInstance(app_id, apl, timeout_notificator, node);
}

Operation* ApplicationInstanceFactory::CreateOp(IAppInstanceLauncherNotificator &notificator)
{
    return new Operation(notificator);
}

}
}
