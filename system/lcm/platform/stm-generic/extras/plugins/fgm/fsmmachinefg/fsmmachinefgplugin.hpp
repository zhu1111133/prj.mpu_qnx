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

#include "fgm/ifunctiongroupplugin.hpp"
#include "pluginmanager/plugin.hpp"
#include "fsmmachinefgimpl.hpp"

#include <memory>

namespace stm
{

namespace eh
{

}  // namespace eh

namespace fgm
{



static constexpr const char*    FGM_FG_MACHINESTATE_FSM_LIB_NAME = "librb-sm-plugin-fgm-machinefg.so";
static constexpr const uint32_t FGM_FG_MACHINESTATE_FSM_VERSION  = 1;

class CFsmMachineFgPlugin : public pluginmanager::CPlugin, public CIFunctionGroupPlugin  
{
public:
    CFsmMachineFgPlugin();
    ~CFsmMachineFgPlugin() noexcept override = default;

    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;
    void create(msg_loop::EventHelper &event_helper, CIFunctionGroup& f_fg) override;
    void destroy() override;

private:
    std::unique_ptr<CFsmMachineFgImpl> m_impl;
};

}  // namespace fgm
}  // namespace stm


#endif  // FSMMACHINEFGPLUGIN_HPP_INCLUDED
