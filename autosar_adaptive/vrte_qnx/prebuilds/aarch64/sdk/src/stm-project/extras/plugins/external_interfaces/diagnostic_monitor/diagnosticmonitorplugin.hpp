//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2025 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/diagnostic_monitor/diagnosticmonitorplugin.hpp
/// @brief     Diagnostic Monitor plugin header
/// @copyright Robert Bosch GmbH 2018-2025
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef DIAGNOSTICMONITORPLUGIN_HPP_INCLUDED
#define DIAGNOSTICMONITORPLUGIN_HPP_INCLUDED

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

///@brief Plugin for CDiagnosticMonitorImpl class
// RULECHECKER_comment(1, 1, check_multiple_non_interface_bases, "Analysed with PWI #34953", false);
class CDiagnosticMonitorPlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    /// @brief     Constructor
    CDiagnosticMonitorPlugin();

    /// @brief     Destructor
    ~CDiagnosticMonitorPlugin() override = default;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CDiagnosticMonitorPlugin);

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

#endif  // DIAGNOSTICMONITORPLUGIN_HPP_INCLUDED
