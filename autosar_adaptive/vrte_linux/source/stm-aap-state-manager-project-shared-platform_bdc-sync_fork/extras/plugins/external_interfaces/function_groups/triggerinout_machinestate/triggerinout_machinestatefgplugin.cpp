//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file
/// extras/plugins/external_interfaces/function_groups/triggerinout_machinestate/triggerinout_machinestatefgplugin.cpp
/// @brief     Implementation of eh::CMachineStateFgPlugin
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH

#include "triggerinout_machinestatefgplugin.hpp"
#include "ara/sm/machine_state/triggerinout_statemachinestate_skeleton.h"
#include "bosch/vrte/stm/eh/aracominstanceidentifier.hpp"
#include "triggerinoutwrapper.hpp"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::eh::CMachineStateFgPlugin)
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
using CTriggerInOutWrapper_MachineStateFG =
    CTriggerInOutWrapper<ara::sm::machine_state::skeleton::TriggerInOut_StateMachineStateSkeleton,
                         ara::sm::FunctionGroupStateResultType,
                         ara::sm::FunctionGroupStateType>;

template class CTriggerInOutWrapper<ara::sm::machine_state::skeleton::TriggerInOut_StateMachineStateSkeleton,
                                    ara::sm::FunctionGroupStateResultType,
                                    ara::sm::FunctionGroupStateType>;

CMachineStateFgPlugin::CMachineStateFgPlugin()
    : CPlugin(1,
              "librb-sm-plugin-if-fg-machinefg.so",
              pluginmanager::EPluginType::externalInterfaceConfig,
              pluginmanager::EServerPlugin::eh)
{
}

void CMachineStateFgPlugin::createExternalInterfaces(CIEventHandler&                    f_eh,
                                                      ecucfg::CIConfigManager&           f_ecucfg,
                                                      persistency::CIPersistencyHandler& f_persistency)
{
    static_cast<void>(f_persistency);

    if (!m_impl)
    {
        static const std::string fgName = "MachineFG";

        auto skeleton = std::make_unique<ara::sm::machine_state::skeleton::TriggerInOut_StateMachineStateSkeleton>(
            ARACOM_INSTANCEID_TRIGGERINOUT_STATEMACHINESTATE, ara::com::MethodCallProcessingMode::kEventSingleThread);
        auto triggerinout = std::make_unique<CTriggerInOutWrapper_MachineStateFG>(
            f_eh, f_ecucfg, fgName, std::move(skeleton), "PLUGIN_TRIGGER_INOUT_WRAPPER_MACHINE_STATE_FG");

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
            LOG_ERROR() << "Not found the information of " << quote(fgName) << " in the ecucfg";
        }

        m_impl = std::move(triggerinout);
    }
    else
    {
        LOG_WARN() << "External interfaces have already been created for " << quote(m_name);
    }
}

void CMachineStateFgPlugin::destroyExternalInterfaces()
{
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
