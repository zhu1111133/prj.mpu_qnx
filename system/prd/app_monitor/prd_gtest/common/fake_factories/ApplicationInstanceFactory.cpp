#include "apl/ApplicationInstanceFactory.hpp"
#include "apl/ApplicationInstance.hpp"
#include "apl/IAppInstanceLauncher.hpp"
#include "utils/ITimeoutNotificator.hpp"
#include "apl/Operation.hpp"


namespace prd
{

namespace testing
{
bool g_app_inst_factory_app_inst_flag = false;
bool g_app_inst_factory_op_flag = false;
}

namespace apl
{

ApplicationInstance* ApplicationInstanceFactory::CreateAppInst(
        AppInstId app_id,
        IAppInstanceLauncher &apl,
        utils::ITimeoutNotificator &timeout_notificator,
        const node_parser::Node &node)
{
    if (testing::g_app_inst_factory_app_inst_flag == true) {
        return nullptr;
    } else {
        return new ApplicationInstance(app_id, apl, timeout_notificator, node);
    }
}

Operation* ApplicationInstanceFactory::CreateOp(IAppInstanceLauncherNotificator &notificator)
{
    if (testing::g_app_inst_factory_op_flag == true) {
        return nullptr;
    } else {
        return new Operation(notificator);
    }    
}

}
}
