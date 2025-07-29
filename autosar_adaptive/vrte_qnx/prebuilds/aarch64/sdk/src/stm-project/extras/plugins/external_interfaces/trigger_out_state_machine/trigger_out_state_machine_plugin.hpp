//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2025 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/trigger_out_state_machine/trigger_out_state_machine_plugin.hpp
/// @brief     TriggerOut interface plugin header
/// @copyright DENSO Corporation 2018-2025
/// @author    PiNTeam
//
//=============================================================================

#ifndef TRIGGER_OUT_STATE_MACHINE_PLUGIN_HPP_INCLUDED
#define TRIGGER_OUT_STATE_MACHINE_PLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginexternalinterface.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
/* RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "CIPluginExternalInterfaceBase is an interface class. Analysed with PWI #34953", false);*/
class CTriggerOutStateMachinePlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    /// @brief     Constructor
    CTriggerOutStateMachinePlugin();

    /// @brief     Destructor
    ~CTriggerOutStateMachinePlugin() override = default;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CTriggerOutStateMachinePlugin);

    /// @brief see CIPluginExternalInterfaceBase for documentation
    void createExternalInterfaces(CIEventHandler&                    f_eh,
                                  ecucfg::CIConfigManager&           f_ecucfg,
                                  persistency::CIPersistencyHandler& f_persistency) override;

    /// @brief see CIPluginExternalInterfaceBase for documentation
    void destroyExternalInterfaces() override;

    /// @brief see CIPluginExternalInterfaceBase for documentation
    ara::core::Vector<ara::core::String> getDependencyVersion() const override;

private:
    // External interface implementation instance
    std::shared_ptr<CIExternalInterface> m_impl{};
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // TRIGGER_OUT_STATE_MACHINE_PLUGIN_HPP_INCLUDED
