//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/function_groups/triggerinout_updatefg/triggerinout_updatefgplugin.cpp
/// @brief     Implementation of eh::CUpdateFgPlugin
/// @copyright DENSO Corporation 2018-2022
/// @author    VRTE PiNTeam StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH

#include "triggerinout_updatefgplugin.hpp"
#include "ara/sm/updatefg/triggerinout_stateupdatefg_skeleton.h"
#include "bosch/vrte/stm/eh/aracominstanceidentifier.hpp"
#include "triggerinoutwrapper.hpp"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::eh::CUpdateFgPlugin)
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
using CTriggerInOutWrapper_UpdateFG =
    CTriggerInOutWrapper<ara::sm::updatefg::skeleton::TriggerInOut_StateUpdateFgSkeleton,
                         ara::sm::FunctionGroupStateResultType,
                         ara::sm::FunctionGroupStateType>;

template class CTriggerInOutWrapper<ara::sm::updatefg::skeleton::TriggerInOut_StateUpdateFgSkeleton,
                                    ara::sm::FunctionGroupStateResultType,
                                    ara::sm::FunctionGroupStateType>;

CUpdateFgPlugin::CUpdateFgPlugin()
    : CPlugin(1,
              "librb-sm-plugin-if-fg-updatefg.so",
              pluginmanager::EPluginType::externalInterfaceConfig,
              pluginmanager::EServerPlugin::eh)
{
}

void CUpdateFgPlugin::createExternalInterfaces(CIEventHandler&                    f_eh,
                                               ecucfg::CIConfigManager&           f_ecucfg,
                                               persistency::CIPersistencyHandler& f_persistency)
{
    static_cast<void>(f_persistency);

    if (!m_impl)
    {
        static const std::string fgName = "UpdateFG";

        auto skeleton = std::make_unique<ara::sm::updatefg::skeleton::TriggerInOut_StateUpdateFgSkeleton>(
            ARACOM_INSTANCEID_TRIGGERINOUT_STATEUPDATETFG, ara::com::MethodCallProcessingMode::kEventSingleThread);
        auto triggerinout = std::make_unique<CTriggerInOutWrapper_UpdateFG>(f_eh, f_ecucfg, fgName, std::move(skeleton),
                                                                            "PLUGIN_TRIGGER_INOUT_WRAPPER_UPDATE_FG");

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
        LOG_WARN() << "External interfaces have already been created for " << quote(m_name);
    }
}

void CUpdateFgPlugin::destroyExternalInterfaces()
{
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
