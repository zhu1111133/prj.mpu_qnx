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
/// @file      extras/plugins/phm/phmrecoveryaction/phmrecoveryactionplugin.hpp
/// @brief     Header for CPhmRecoveryActionPlugin class
/// @copyright Robert Bosch GmbH 2018-2025
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef PHMRECOVERYACTIONPLUGIN_HPP_INCLUDED
#define PHMRECOVERYACTIONPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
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

///@brief Plugin for CPhmRecoveryAction class
/* RULECHECKER_comment(2, 1, check_multiple_non_interface_bases,
"CIPluginExternalInterfaceBase is an interface class. Analysed with PWI #34953", false);*/
class CPhmRecoveryActionPlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    /// @brief     Constructor
    CPhmRecoveryActionPlugin();

    /// @brief     Destructor
    ~CPhmRecoveryActionPlugin() override = default;

    // Deleted copy and move constructors and assignment operators
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CPhmRecoveryActionPlugin);

    /// @brief     Overridden method to create external interface instance(s)
    void createExternalInterfaces(CIEventHandler&                    f_eh,
                                  ecucfg::CIConfigManager&           f_ecucfg,
                                  persistency::CIPersistencyHandler& f_persistency) override;

    /// @brief     Overridden method to destroy external interfaces
    void destroyExternalInterfaces() override;

    /// @brief see CIPluginExternalInterfaceBase for documentation
    ara::core::Vector<ara::core::String> getDependencyVersion() const override;

private:
    // External interface instance
    std::shared_ptr<CIExternalInterface> m_impl{};
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // PHMRECOVERYACTIONPLUGIN_HPP_INCLUDED
