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
/// @file      tests/VRTE_UT/common_pluginmanager/fsmmanagerosm.cpp
/// @brief     Dummy plugin for testing (implementation)
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT PLG
#include "bosch/vrte/stm/logging.hpp"

#include "bosch/vrte/stm/osm/ioperationalstatemanager.hpp"

#include "fsmmanagerosm.hpp"

STM_PLUGIN(bosch::vrte::stm::testing::CFsmManagerOSM)

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace testing
{

CFsmManagerOSM::CFsmManagerOSM()
    : CPlugin(1,
              "librb-sm-plugin-osm-dummy.so",
              pluginmanager::EPluginType::stateMachine,
              pluginmanager::EServerPlugin::osm)
{
}

void CFsmManagerOSM::acceptEvent(const uint64_t f_event, const std::string& /*f_data*/)
{
    if (1234 == f_event)
    {
        if (m_osm)
        {
            m_osm->acceptEvent(42, "42");
        }
    }
}

void CFsmManagerOSM::create(eh::CIEventHandler& /*f_eh*/,
                            osm::CIOperationalStateManager& f_osm,
                            const ecucfg::CIConfigManager& /*f_ecucfg*/)
{
    m_osm = &f_osm;
}

void CFsmManagerOSM::destroy() {}

}  // namespace testing
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
