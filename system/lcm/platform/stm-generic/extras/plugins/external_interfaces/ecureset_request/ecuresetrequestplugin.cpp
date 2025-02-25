#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "processconfig.hpp"
#include "ecuresetrequestplugin.hpp"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(stm::eh::CEcuResetRequestPlugin) /*PRQA S 2642 ++*/
#endif

namespace stm
{
namespace eh
{

CEcuResetRequestPlugin::CEcuResetRequestPlugin()
    : CIPlugin()
    , CIPluginExternalInterfaceBase()
    , CPlugin(
          1, "EcuResetRequest", pluginmanager::EPluginType::externalInterfaceDefault, pluginmanager::EServerPlugin::eh)
    , m_impl(nullptr)
{
}

void CEcuResetRequestPlugin::createExternalInterfaces(ecucfg::CIConfigManager&           f_ecucfg,
                                                      persistency::CIPersistencyHandler& f_persistency)
{
    if (m_impl == nullptr)
    {
        const auto instanceSpecifierPreamble = STM_EXECUTABLE_SHORT_NAME + "/" + ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME +
                                         "/" + SW_COMPONENT_PROTOTYPE_ECURESET_SHORT_NAME;
        auto instanceSpecificer = instanceSpecifierPreamble + "/PP_EcuResetRequest";
        // Instantiate EcuResetRequestImpl class and provide them with event config
        m_impl = std::make_unique<CEcuResetRequestImpl>(f_ecucfg, instanceSpecificer, f_persistency);
    }
}

void CEcuResetRequestPlugin::destroyExternalInterfaces()
{
    m_impl->Stop();
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm

