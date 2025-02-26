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
/// @file      tests/VRTE_UT/mocks/include/bosch/vrte/stm/osm/mock_fsmmanagerosm.h
/// @brief     Fsm Manager Mock class of OSM header file
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_OSM_MOCK_FSMMANAGEROSM_H_INCLUDED
#define BOSCH_VRTE_STM_OSM_MOCK_FSMMANAGEROSM_H_INCLUDED

#include "bosch/vrte/stm/osm/ioperationalstateplugin.hpp"

#include "gmock/gmock.h"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace osm
{
namespace testing
{

class CMockFsmManagerOSM : public CIOperationalStatePlugin
{
public:
    MOCK_CONST_METHOD0(getVersion, uint32_t());
    MOCK_CONST_METHOD0(getName, const std::string&());
    MOCK_CONST_METHOD0(getType, pluginmanager::EPluginType());
    MOCK_CONST_METHOD0(getServer, pluginmanager::EServerPlugin());

    MOCK_METHOD2(acceptEvent, void(uint64_t f_event, const std::string& f_data));

    MOCK_METHOD3(create,
                 void(eh::CIEventHandler& f_eh, CIOperationalStateManager& f_osm, const ecucfg::CIConfigManager& f_ecucfg));
    MOCK_METHOD0(destroy, void());
};

}  // namespace testing
}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_OSM_MOCK_FSMMANAGEROSM_H_INCLUDED
