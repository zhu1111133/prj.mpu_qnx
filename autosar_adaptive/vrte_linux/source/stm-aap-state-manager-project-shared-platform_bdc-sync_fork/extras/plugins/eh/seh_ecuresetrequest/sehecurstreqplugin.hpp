//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/eh/seh_ecuresetrequest/sehecurstreqplugin.hpp
/// @brief     CSehEcuRstReq plugin header
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef SEHECURSTREQPLUGIN_HPP_INCLUDED
#define SEHECURSTREQPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginexternalinterface.hpp"

#include <memory>
#include <vector>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
static constexpr const uint32_t SEH_ECURESETREQUEST_VERSION = 1;

class CIExternalInterface;

class CSehEcuRstReqPlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    /// @brief     Constructor
    CSehEcuRstReqPlugin();

    /// @brief Default destructor
    ~CSehEcuRstReqPlugin() override = default;

    /// @brief Overridden method to create external interface instance(s)
    void createExternalInterfaces(CIEventHandler&                    f_eh,
                                  ecucfg::CIConfigManager&           f_ecucfg,
                                  persistency::CIPersistencyHandler& f_persistency) override;

    /// @brief Overridden method to destroy external interfaces
    void destroyExternalInterfaces() override;

private:
    // External interface instances
    std::unique_ptr<CIExternalInterface> m_impl;
};
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // SEHECURSTREQPLUGIN_HPP_INCLUDED
