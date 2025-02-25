#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "triggeroutosmstateskeletonimpl.hpp"
#include "triggeroutosmstateskeletonplugin.hpp"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(stm::eh::CTriggerOutOsmStatePlugin) /*PRQA S 2642 ++*/
#endif

namespace stm
{
namespace eh
{

CTriggerOutOsmStatePlugin::CTriggerOutOsmStatePlugin()
    : CIPlugin()
    , CIPluginExternalInterfaceBase()
    , CPlugin(1,
              "TriggerOutPowerState",
              pluginmanager::EPluginType::externalInterfaceDefault,
              pluginmanager::EServerPlugin::eh)
    , m_impl(nullptr)
{
}

void CTriggerOutOsmStatePlugin::createExternalInterfaces(ecucfg::CIConfigManager&           f_ecucfg,
                                                         persistency::CIPersistencyHandler& f_persistency)
{
    std::ignore = f_ecucfg;
    std::ignore = f_persistency;
    if (m_impl == nullptr)
    {
        m_impl = std::make_unique<CTriggerOutPowerStateImpl>(EventId::EventOsmState);
    }
}

void CTriggerOutOsmStatePlugin::destroyExternalInterfaces()
{
    m_impl->Stop();
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm

