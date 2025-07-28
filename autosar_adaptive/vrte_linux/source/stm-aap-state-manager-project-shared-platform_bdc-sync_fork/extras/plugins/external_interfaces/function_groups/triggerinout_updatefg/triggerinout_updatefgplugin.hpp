//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2021 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/function_groups/triggerinout_updatefg/triggerinout_updatefgplugin.hpp
/// @brief     eh::CUpdateFgPlugin
/// @copyright DENSO Corporation 2018-2021
/// @author    VRTE PiNTeam StM Team
//
//=============================================================================

#ifndef TRIGGERINOUT_UPDATEFGPLUGIN_HPP_INCLUDED
#define TRIGGERINOUT_UPDATEFGPLUGIN_HPP_INCLUDED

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

class CUpdateFgPlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    /// @brief     Constructor
    CUpdateFgPlugin();

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CUpdateFgPlugin);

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

#endif  // TRIGGERINOUT_UPDATEFGPLUGIN_HPP_INCLUDED
