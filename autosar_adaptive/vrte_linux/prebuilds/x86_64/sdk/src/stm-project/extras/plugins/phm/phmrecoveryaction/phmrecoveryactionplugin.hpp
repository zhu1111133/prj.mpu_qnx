//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#ifndef PHMRECOVERYACTIONPLUGIN_HPP_INCLUDED
#define PHMRECOVERYACTIONPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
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

///@brief Plugin for CPhmRecoveryAction class
class CPhmRecoveryActionPlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    /// @brief     Constructor
    CPhmRecoveryActionPlugin();
    ~CPhmRecoveryActionPlugin() override = default;

    // Deleted copy and move constructors and assignment operators
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CPhmRecoveryActionPlugin);

    /// @brief     Overridden method to create external interface instance(s)
    void createExternalInterfaces(CIEventHandler&                    f_eh,
                                  ecucfg::CIConfigManager&           f_ecucfg,
                                  persistency::CIPersistencyHandler& f_persistency) override;

    /// @brief     Overridden method to destroy external interfaces
    void destroyExternalInterfaces() override;

private:
    // External interface instance
    std::unique_ptr<CIExternalInterface> m_impl;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // PHMRECOVERYACTIONPLUGIN_HPP_INCLUDED
