//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/diagnostic_monitor/diagnosticmonitorplugin.cpp
/// @brief     Diagnostic Monitor plugin implementation
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH

#include "ara/exec/exec_error_domain.h"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/logging.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#include "diagnosticmonitorimpl.hpp"
#include "diagnosticmonitorplugin.hpp"

#include <tuple>

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::eh::CDiagnosticMonitorPlugin)
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CDiagnosticMonitorPlugin ::CDiagnosticMonitorPlugin()
    : CIPlugin()
    , CIPluginExternalInterfaceBase()
    , CPlugin(1,
              "DiagnosticMonitor",
              pluginmanager::EPluginType::externalInterfaceDefault,
              pluginmanager::EServerPlugin::eh)
{
    g_diagnostic_startup_sync_semaphore.acquire();
}

void CDiagnosticMonitorPlugin::createExternalInterfaces(CIEventHandler&                    f_eh,
                                                        ecucfg::CIConfigManager&           f_ecucfg,
                                                        persistency::CIPersistencyHandler& f_persistency)
{
    static_cast<void>(f_persistency);

    if (!m_impl)
    {
        // Instantiate CDiagnosticMonitorImpl class and provide them with event config
        auto monitor{stm_make_unique<CDiagnosticMonitorImpl>(f_eh, f_ecucfg)};
#ifdef CM_ACTIVATED
        /* RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion,
        "False positive: vector initialization list, see PWI #39591", false);*/
        auto instanceSpecifierPreamble = JoinStrings(
            {STM_EXECUTABLE_SHORT_NAME, ROOT_SW_COMPONENT_PROTOTYPE_SHORT_NAME, SW_COMPONENT_PROTOTYPE_DIAG_SHORT_NAME},
            '/');

        CDiagnosticMonitorImpl::MonitorConfig componentstate;
        componentstate.name = instanceSpecifierPreamble + "/RP_DiagnosticMonitor_CM";
        componentstate.failed.push_back({EV_CM_ERROR_COMPONENT_STATE_CHANGE_FAILED, String()});

        Vector<eh::CDiagnosticMonitorImpl::MonitorConfig> temp{componentstate};
#else
        Vector<eh::CDiagnosticMonitorImpl::MonitorConfig> temp{};
#endif
        monitor->init(std::move(temp));
        m_impl = std::move(monitor);
    }
}

void CDiagnosticMonitorPlugin::destroyExternalInterfaces()
{
    m_impl.reset();
}
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
