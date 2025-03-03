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
/// @file      extras/plugins/fgm/fsmupdatefg/fsmupdatefgplugin.hpp
/// @brief     UpdateFG plugin header
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef FSMUPDATEFGPLUGIN_HPP_INCLUDED
#define FSMUPDATEFGPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/fgm/ifunctiongroupplugin.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"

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

static constexpr const char*    FGM_FG_UPDATEFG_FSM_LIB_NAME = "librb-sm-plugin-fgm-updatefg.so";
static constexpr const uint32_t FGM_FG_UPDATEFG_FSM_VERSION  = 1;

class CFsmUpdateFgImpl;

class CFsmUpdateFgPlugin : public pluginmanager::CPlugin, public CIFunctionGroupPlugin
{
public:
    CFsmUpdateFgPlugin();

    // See documentation in CIFunctionGroupPlugin
    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;
    void create(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg) override;
    void destroy() override;

private:
    std::unique_ptr<CFsmUpdateFgImpl> m_impl;
};

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // FSMUPDATEFGPLUGIN_HPP_INCLUDED
