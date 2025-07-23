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
/// @file      extras/plugins/external_interfaces/diagnostic_conversation/diagnosticconversationplugin.cpp
/// @brief     Diagnostic Conversation plugin implementation
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "diagnosticconversationplugin.hpp"
#include "diagnosticconversationproxyimpl.hpp"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::eh::CDiagnosticConversationPlugin)
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CDiagnosticConversationPlugin ::CDiagnosticConversationPlugin()
    : CPlugin(1,
              "librb-sm-plugin-if-diagconversation",
              pluginmanager::EPluginType::externalInterfaceDefault,
              pluginmanager::EServerPlugin::eh)
{
}

void CDiagnosticConversationPlugin::createExternalInterfaces(CIEventHandler&                    f_eh,
                                                             ecucfg::CIConfigManager&           f_ecucfg,
                                                             persistency::CIPersistencyHandler& f_persistency)
{
    static_cast<void>(f_ecucfg);
    static_cast<void>(f_persistency);

    if (!m_impl)
    {
        m_impl = std::make_unique<CDiagnosticConversationProxyImpl>(f_eh);
    }
}

void CDiagnosticConversationPlugin::destroyExternalInterfaces()
{
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
