#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "diag_reset_request_plugin.hpp"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(stm::eh::CDiagResetRequestPlugin) /*PRQA S 2642 ++*/
#endif

namespace stm
{
namespace eh
{

CDiagResetRequestPlugin::CDiagResetRequestPlugin()
    : CIPlugin()
    , CIPluginExternalInterfaceBase()
    , CPlugin(
          1, "DiagResetRequest", pluginmanager::EPluginType::externalInterfaceDefault, pluginmanager::EServerPlugin::eh)
    , m_impl(nullptr)
{
}

void CDiagResetRequestPlugin::createExternalInterfaces(ecucfg::CIConfigManager&           f_ecucfg,
                                                      persistency::CIPersistencyHandler& f_persistency)
{
    if (m_impl == nullptr)
    {
        // Instantiate EcuResetRequestImpl class and provide them with event config
        m_impl = std::make_unique<CDiagResetRequestImpl>(f_ecucfg, f_persistency);
    }
}

void CDiagResetRequestPlugin::destroyExternalInterfaces()
{
    m_impl->Stop();
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm

