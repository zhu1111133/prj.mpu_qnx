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
/// @file      extras/plugins/fgm/fsmmachinefg/fsmmachinefgplugin.hpp
/// @brief     MachineFG plugin header
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef FSMMACHINEFGPLUGIN_HPP_INCLUDED
#define FSMMACHINEFGPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/fgm/ifunctiongroupplugin.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "fsmmachinefgimpl.hpp"

#include <memory>

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace eh
{
class CIEventNames;
class CIEventHandler;
}  // namespace eh

namespace fgm
{

/// @brief System MachineFG Function Group
struct FunctionGroupMachineFG
{
    static constexpr const char* STM_MACHINEFG_FUNCTIONGROUP = "MachineFG";
};
/// @brief MachineFG Function Group States
struct FunctionGroupMachineFGState
{
    static constexpr const char* STARTUP    = "Startup";     ///< MachineFG by startup of the system.
    static constexpr const char* SHUTDOWN   = "Shutdown";    ///< MachineFG by shutdown of the system.
    static constexpr const char* RESTART    = "Restart";     ///< MachineFG by restart of the system.
    static constexpr const char* SHUTDOWNOS = "ShutdownOS";  ///< MachineFG by shutdown OS of the system.
    static constexpr const char* RESTARTOS  = "RestartOS";   ///< MachineFG by restart OS of the system.
};

static constexpr const char*    FGM_FG_MACHINESTATE_FSM_LIB_NAME = "librb-sm-plugin-fgm-machinefg.so";
static constexpr const uint32_t FGM_FG_MACHINESTATE_FSM_VERSION  = 1;

class CFsmMachineFgPlugin : public pluginmanager::CPlugin, public CIFunctionGroupPlugin
{
public:
    CFsmMachineFgPlugin();

    // See documentation in CIFunctionGroupPlugin
    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;
    void create(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg) override;
    void destroy() override;

private:
    std::unique_ptr<CFsmMachineFgImpl> m_impl;
};

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // FSMMACHINEFGPLUGIN_HPP_INCLUDED
