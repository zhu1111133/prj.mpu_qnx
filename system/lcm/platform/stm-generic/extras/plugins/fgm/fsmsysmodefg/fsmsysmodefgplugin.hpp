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
/// @file      extras/plugins/fgm/fsmsysmodefg/fsmsysmodefgplugin.hpp
/// @brief     SysmodeFG plugin header
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef FSMSYSMODEFGPLUGIN_HPP_INCLUDED
#define FSMSYSMODEFGPLUGIN_HPP_INCLUDED

#include "fgm/ifunctiongroupplugin.hpp"
#include "pluginmanager/plugin.hpp"

#include <memory>

namespace stm{

namespace fgm
{

static constexpr const char* FGM_FG_SYSMODEFUNCTIONGROUP_FSM_LIB_NAME =
    "librb-sm-plugin-fgm-sysmodefg.so";
static constexpr const uint32_t FGM_FG_SYSMODEFUNCTIONGROUP_FSM_VERSION = 1;

class CFsmSysModeFgImpl;

class CFsmSysModeFgPlugin : public pluginmanager::CPlugin, public CIFunctionGroupPlugin 
{
public:
    CFsmSysModeFgPlugin();
    ~CFsmSysModeFgPlugin() noexcept = default;  /*PRQA S 2135*/

    // See documentation in CIFunctionGroupPlugin
    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;
    void create(msg_loop::EventHelper &event_helper, CIFunctionGroup& f_fg) override;
    void destroy() override;

private:
    std::unique_ptr<CFsmSysModeFgImpl> m_impl;
};

}  // namespace fgm
}  // namespace stm

#endif  // FSMSYSMODEFGPLUGIN_HPP_INCLUDED
