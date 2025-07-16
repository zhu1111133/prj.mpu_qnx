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
/// @file      extras/plugins/fgm/fsmdefaultfg/fsmdefaultfgplugin.hpp
/// @brief     DefaultFG plugin header
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef FSMDEFAULTFGPLUGIN_HPP_INCLUDED
#define FSMDEFAULTFGPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/fgm/ifunctiongroupplugin.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "fsmdefaultfgimpl.hpp"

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

/// @brief Information of DefaultFunctionGroup Function Group
struct FunctionGroupDefaultFunctionGroup
{
    static constexpr const char* STM_DEFAULTFUNCTIONGROUP_FUNCTIONGROUP = "DefaultFG";
};

/// @brief DefaultFunctionGroup Function Group States
struct FuncGroupDefaultFunctionGroup
{
    static constexpr const char* STM_DEFAULTFUNCTIONGROUP_ON =
        "On";  ///< DefaultFG On while system reaches MachineFG::Startup.
    // ADAPTIVE AUTOSAR 19-11 specification defines following default Function Group States
    static constexpr const char* STM_DEFAULTFUNCTIONGROUP_OFF = "Off";  ///< No app is running.
    static constexpr const char* STM_DEFAULTFUNCTIONGROUP_RUNNING =
        "kRunning";  ///< FG is Running.In VRTE it is the state once FG is started by EXM
    static constexpr const char* STM_DEFAULTFUNCTIONGROUP_UPDATE = "kUpdate";  ///< FG is being updated by UCM
    static constexpr const char* STM_DEFAULTFUNCTIONGROUP_VERIFY =
        "Verify";  ///< FG is being verified by UCM after update
    static constexpr const char* STM_DEFAULTFUNCTIONGROUP_CALIBRATE = "Calibrate";  ///< FG is in state calibrate
};

static constexpr const char* FGM_FG_DEFAULTFUNCTIONGROUP_FSM_LIB_NAME =
    "librb-sm-plugin-fgm-defaultfg.so";  // @todo: rename to DefaultFG
static constexpr const uint32_t FGM_FG_DEFAULTFUNCTIONGROUP_FSM_VERSION = 1;

class CFsmDefaultFgPlugin : public pluginmanager::CPlugin, public CIFunctionGroupPlugin
{
public:
    CFsmDefaultFgPlugin();

    // See documentation in CIFunctionGroupPlugin
    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;
    void create(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg) override;
    void destroy() override;

private:
    std::unique_ptr<CFsmDefaultFgImpl> m_impl;
};

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // FSMDEFAULTFGPLUGIN_HPP_INCLUDED
