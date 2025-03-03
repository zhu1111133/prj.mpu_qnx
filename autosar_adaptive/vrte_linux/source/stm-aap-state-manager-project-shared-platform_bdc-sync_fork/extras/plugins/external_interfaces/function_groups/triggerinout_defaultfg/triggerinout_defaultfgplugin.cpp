//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file extras/plugins/external_interfaces/function_groups/triggerinout_defaultfg/triggerinout_defaultfgplugin.cpp
/// @brief     Implementation of eh::CDefaultFgPlugin
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH

#include "triggerinout_defaultfgplugin.hpp"
#include "ara/sm/default_fg/triggerinout_statedefaultfg_skeleton.h"
#include "bosch/vrte/stm/eh/aracominstanceidentifier.hpp"
#include "triggerinoutwrapper.hpp"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::eh::CDefaultFgPlugin)
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

// Instantiate the triggerinout template
using CTriggerInOutWrapper_DefaultFG =
    CTriggerInOutWrapper<ara::sm::default_fg::skeleton::TriggerInOut_StateDefaultFGSkeleton,
                         ara::sm::FunctionGroupStateResultType,
                         ara::sm::FunctionGroupStateType>;

template class CTriggerInOutWrapper<ara::sm::default_fg::skeleton::TriggerInOut_StateDefaultFGSkeleton,
                                    ara::sm::FunctionGroupStateResultType,
                                    ara::sm::FunctionGroupStateType>;

CDefaultFgPlugin::CDefaultFgPlugin()
    : CPlugin(1,
              "librb-sm-plugin-if-fg-defaultfg.so",
              pluginmanager::EPluginType::externalInterfaceConfig,
              pluginmanager::EServerPlugin::eh)
{
}

/// @brief   Create the instances ara::com service interface implemnetation classes
/// @details This function creates factory of all the ara::com inetrfaces configured within this plugin
void CDefaultFgPlugin::createExternalInterfaces(CIEventHandler&                    f_eh,
                                                ecucfg::CIConfigManager&           f_ecucfg,
                                                persistency::CIPersistencyHandler& f_persistency)
{
    static_cast<void>(f_persistency);

    if (!m_impl)
    {
        static const std::string fgName = "DefaultFG";

        auto skeleton = std::make_unique<ara::sm::default_fg::skeleton::TriggerInOut_StateDefaultFGSkeleton>(
            ARACOM_INSTANCEID_TRIGGERINOUT_STATEDEFAULTFG, ara::com::MethodCallProcessingMode::kEventSingleThread);
        auto triggerinout = std::make_unique<CTriggerInOutWrapper_DefaultFG>(
            f_eh, f_ecucfg, fgName, std::move(skeleton), "PLUGIN_TRIGGER_INOUT_WRAPPER_DEFAULT_FG");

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
            LOG_ERROR() << "Not found the information of " << fgName << " in the ecucfg";
        }

        m_impl = std::move(triggerinout);
    }
    else
    {
        LOG_WARN() << "External interface has already been created for " << quote(m_name);
    }
}

void CDefaultFgPlugin::destroyExternalInterfaces()
{
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
