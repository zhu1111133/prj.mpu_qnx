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
/// @file      extras/plugins/phm/phmsupervision/phmreporterplugin.hpp
/// @brief     Header for CPhmReporterPlugin class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef PHMREPORTERPLUGIN_HPP_INCLUDED
#define PHMREPORTERPLUGIN_HPP_INCLUDED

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

class CIExternalInterface;

///@brief Plugin for CPhmReporter class
/* RULECHECKER_comment(2, 1, check_multiple_non_interface_bases,
"CIPluginExternalInterfaceBase is an interface class. Analysed with PWI #34953", false);*/
class CPhmReporterPlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    /// @brief     Constructor
    CPhmReporterPlugin();

    /// @brief     Destructor
    ~CPhmReporterPlugin() override = default;

    // Deleted copy and move constructors and assignment operators
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CPhmReporterPlugin);

    /// @brief see CIPluginExternalInterfaceBase for documentation
    void createExternalInterfaces(CIEventHandler&                    f_eh,
                                  ecucfg::CIConfigManager&           f_ecucfg,
                                  persistency::CIPersistencyHandler& f_persistency) override;

    /// @brief see CIPluginExternalInterfaceBase for documentation
    void destroyExternalInterfaces() override;

private:
    // External interface instance
    std::shared_ptr<CIExternalInterface> m_impl{};
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // PHMREPORTERPLUGIN_HPP_INCLUDED
