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
/// @file      tests/VRTE_UT/common_pluginmanager/fsmmanagerosm.hpp
/// @brief     Dummy plugin for testing
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef FSMMANAGEROSM_HPP_INCLUDED
#define FSMMANAGEROSM_HPP_INCLUDED

#include "bosch/vrte/stm/osm/ioperationalstateplugin.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{

class CFsmManagerOSM : public osm::CIOperationalStatePlugin, pluginmanager::CPlugin
{
public:
    CFsmManagerOSM();

    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;
    void
         create(eh::CIEventHandler& f_eh, osm::CIOperationalStateManager& f_osm, const ecucfg::CIConfigManager& f_ecucfg) override;
    void destroy() override;

private:
    osm::CIOperationalStateManager* m_osm = nullptr;
};

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // FSMMANAGEROSM_HPP_INCLUDED
