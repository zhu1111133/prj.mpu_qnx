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
/// @file      extras/plugins/eh/seh_ecuresetrequest/sehecurstreqplugin.hpp
/// @brief     CSehEcuRstReq plugin header
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================
#ifndef SEHECURSTREQPLUGIN_HPP_INCLUDED
#define SEHECURSTREQPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginexternalinterface.hpp"
#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
// coverity[autosar_cpp14_m3_4_1_violation] used for searching plugin
static constexpr const uint32_t SEH_ECURESETREQUEST_VERSION{1U};

class CIExternalInterface;

/* RULECHECKER_comment(2, 1, check_multiple_non_interface_bases,
"CIPluginExternalInterfaceBase is an interface class. Analysed with PWI #34953", false);*/
class CSehEcuRstReqPlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    /// @brief     Constructor
    CSehEcuRstReqPlugin();

    /// @brief Default destructor
    ~CSehEcuRstReqPlugin() override = default;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CSehEcuRstReqPlugin);

    /// @brief Overridden method to create external interface instance(s)
    void createExternalInterfaces(CIEventHandler&                    f_eh,
                                  ecucfg::CIConfigManager&           f_ecucfg,
                                  persistency::CIPersistencyHandler& f_persistency) override;

    /// @brief Overridden method to destroy external interfaces
    void destroyExternalInterfaces() override;

private:
    // External interface instances
    std::shared_ptr<CIExternalInterface> m_impl{};
};
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
#endif  // SEHECURSTREQPLUGIN_HPP_INCLUDED
