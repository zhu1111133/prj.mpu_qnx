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
/// @file      extras/plugins/fgm/fsmplatformfg/fsmplatformfgplugin.hpp
/// @brief     PlatformFG plugin header
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef FSMPLATFORMFGPLUGIN_HPP_INCLUDED
#define FSMPLATFORMFGPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/fgm/ifunctiongroupplugin.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "fsmplatformfgimpl.hpp"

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

/// @brief Information of PlatformFunctionGroup Function Group
struct FuncGroupPlatformFunctionGroup
{
    static constexpr const char* STM_PLATFORMFUNCTIONGROUP_FUNCTIONGROUP = "PlatformFG";
};

/// @brief PlatformFg Function Group States
struct FunctionGroupPlatformState
{
    // Only way that EXM understand the States.
    static constexpr const char* STM_PLATFORMFUNCTIONGROUP_OFF    = "Off";
    static constexpr const char* STM_PLATFORMFUNCTIONGROUP_ON     = "On";
    static constexpr const char* STM_PLATFORMFUNCTIONGROUP_VERIFY = "Verify";
};

static constexpr const char*    FGM_FG_PLATFORMFUNCTIONGROUP_FSM_LIB_NAME = "librb-sm-plugin-fgm-platformfg.so";
static constexpr const uint32_t FGM_FG_PLATFORMFUNCTIONGROUP_FSM_VERSION  = 1;

class CFsmPlatformFgPlugin : public pluginmanager::CPlugin, public CIFunctionGroupPlugin
{
public:
    CFsmPlatformFgPlugin();

    // See documentation in CIFunctionGroupPlugin
    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;
    void create(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg) override;
    void destroy() override;

private:
    std::unique_ptr<CFsmPlatformFgImpl> m_impl;
};

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // FSMPLATFORMFGPLUGIN_HPP_INCLUDED
