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
/// extras/plugins/external_interfaces/function_groups/triggerinout_machinestate/triggerinout_machinestatefgplugin.hpp
/// @brief     eh::CMachineStateFgPlugin
/// @copyright Robert Bosch GmbH 2018-2021
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef TRIGGERINOUT_MACHINESTATEFGPLUGIN_HPP_INCLUDED
#define TRIGGERINOUT_MACHINESTATEFGPLUGIN_HPP_INCLUDED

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

class CIExternalInterface;

class CMachineStateFgPlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    /// @brief     Constructor
    CMachineStateFgPlugin();

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CMachineStateFgPlugin);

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

#endif  // TRIGGERINOUT_MACHINESTATEFGPLUGIN_HPP_INCLUDED
