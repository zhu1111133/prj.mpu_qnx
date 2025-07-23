//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/osm/fsmmanagerosm/fsmmanagerosmplugin.hpp
/// @brief     Plugin file for OSM plugin (header)
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef FSMMANAGEROSMPLUGIN_HPP_INCLUDED
#define FSMMANAGEROSMPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/osm/ioperationalstateplugin.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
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
class CIEventNames;
class CIEventHandler;
}  // namespace eh

namespace osm
{

constexpr uint32_t OSM_FSM_VERSION  = 1;
const std::string  OSM_FSM_LIB_NAME = "librb-sm-plugin-osm-fsm.so";

class CFsmManagerOsmImpl;

class CFsmManagerOsmPlugin : public pluginmanager::CPlugin, public CIOperationalStatePlugin
{
public:
    CFsmManagerOsmPlugin();

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CFsmManagerOsmPlugin);

    // See documentation in CIOperationalStatePlugin
    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;
    void create(eh::CIEventHandler&            f_eh,
                CIOperationalStateManager&     f_osm,
                const ecucfg::CIConfigManager& f_ecucfg) override;
    void destroy() override;

    /// @brief Get current state of internal state machine.
    ///
    /// @return         state name
    std::string getCurrentState() const;

private:
    std::unique_ptr<CFsmManagerOsmImpl> m_impl;
};

}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // FSMMANAGEROSMPLUGIN_HPP_INCLUDED
