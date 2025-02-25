#define STM_LOG_CONTEXT ALL
#include "triggerinout_hlappfgplugin.hpp"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// ASTREE_suppress(1,1,check_definition_duplicate)
STM_PLUGIN(stm::eh::CHlAppFgPlugin) /*PRQA S 2642 ++*/
#endif

namespace stm
{
namespace eh
{

template class CTriggerInOutWrapper<ara::sm::hlapp_fg::skeleton::TriggerInOut_StateHlAppFGSkeleton,
                                    ara::sm::FunctionGroupStateResultType,
                                    ara::sm::FunctionGroupStateType>;

CHlAppFgPlugin ::CHlAppFgPlugin()
    : CIPlugin()
    , CIPluginExternalInterfaceBase()
    , CPlugin(1,
              "librb-sm-plugin-if-fg-hlappfg.so",
              pluginmanager::EPluginType::externalInterfaceConfig,
              pluginmanager::EServerPlugin::eh)
    , m_impl(nullptr)
{
}

/// @brief   Create the instances ara::com service interface implemnetation classes
/// @details This function creates factory of all the ara::com inetrfaces configured within this plugin
void CHlAppFgPlugin ::createExternalInterfaces( ecucfg::CIConfigManager&           f_ecucfg,
                                                persistency::CIPersistencyHandler& f_persistency)
{
    std::ignore = f_persistency;

    if (m_impl == nullptr)
    {
        const std::string fgName = "HLAppFG";

        auto skeleton = std::make_unique<ara::sm::hlapp_fg::skeleton::TriggerInOut_StateHlAppFGSkeleton>(
            "1", ara::com::MethodCallProcessingMode::kEventSingleThread);
        auto triggerinout = std::make_unique<CTriggerInOutWrapper_HlAppFG>(
            EventId::EventTriggerInOutHlAppFg,
            f_ecucfg,
            fgName,
            std::move(skeleton));

        bool found = false;
        for (const auto& fgInfo : f_ecucfg.getFGDataInfoList())
        {
            if (fgInfo.m_fgName == fgName)
            {
                triggerinout->configureFGDataInfo(fgInfo);
                found = true;
                break;
            }
        }

        if (!found)
        {
            LOG_ERROR << "Not found the information of " << fgName << " in the ecucfg";
        }

        m_impl = std::move(triggerinout);
    }
    else
    {
        LOG_WARN << "External interface has already been created for " << quote(m_name);
    }
}

void CHlAppFgPlugin::destroyExternalInterfaces()
{
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm

