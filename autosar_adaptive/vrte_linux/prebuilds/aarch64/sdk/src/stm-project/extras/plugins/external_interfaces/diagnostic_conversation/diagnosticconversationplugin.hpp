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
/// @file      extras/plugins/external_interfaces/diagnostic_conversation/diagnosticconversationplugin.hpp
/// @brief     Diagnostic Conversation plugin header
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef DIAGNOSTICCONVERSATIONPLUGIN_HPP_INCLUDED
#define DIAGNOSTICCONVERSATIONPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginexternalinterface.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

#include <memory>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

///@brief Plugin for CDiagnosticConversationPlugin class
class CDiagnosticConversationPlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    /// @brief     Constructor
    CDiagnosticConversationPlugin();

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CDiagnosticConversationPlugin);

    /// @brief see CIPluginExternalInterfaceBase for documentation
    void createExternalInterfaces(CIEventHandler&                    f_eh,
                                  ecucfg::CIConfigManager&           f_ecucfg,
                                  persistency::CIPersistencyHandler& f_persistency) override;

    /// @brief see CIPluginExternalInterfaceBase for documentation
    void destroyExternalInterfaces() override;

private:
    // External interface implementation instance
    std::unique_ptr<CIExternalInterface> m_impl;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // DIAGNOSTICCONVERSATIONPLUGIN_HPP_INCLUDED
