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
/// @file      tests/VRTE_UT/operationalstatemanager_UT/operationalstatemanager_UT.cpp
/// @brief     Unit test of COperationalStateManagerProject
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <sstream>

#define private public
#include "bosch/vrte/stm/osm/operationalstatemanagerproject.hpp"
#undef private

#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/mock_logging.h"
#include "mocks/bosch/vrte/stm/osm/mock_fsmmanagerosm.h"
#include "mocks/bosch/vrte/stm/pluginmanager/mock_ipluginmanager.h"

#include <gtest/gtest.h>

#include <memory>

using ::testing::_;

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

class OperationalStateManagerProject_Test : public ::testing::Test
{
public:
    void SetUp() override
    {
        m_pluginShared = std::make_shared<CMockFsmManagerOSM>();
        m_plugin       = m_pluginShared;
        m_pluginList.push_back(m_plugin);
        EXPECT_CALL(m_pluginManager, getAll(::testing::_, ::testing::_)).WillOnce(::testing::Return(m_pluginList));
    }

    eh::testing::CMockEventHandler                      m_eh;
    pluginmanager::testing::CMockIPluginManager         m_pluginManager;
    ecucfg::testing::CMockConfigManager                 m_ecucfg;
    std::shared_ptr<CMockFsmManagerOSM>                 m_pluginShared;
    std::weak_ptr<CMockFsmManagerOSM>                   m_plugin;
    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> m_pluginList;
};

TEST_F(OperationalStateManagerProject_Test, handleEvent_forwardedToPlugin)
{
    EXPECT_CALL(*m_pluginShared, create(_, _, _));
    osm::COperationalStateManagerProject osm(m_eh, m_pluginManager, m_ecucfg, "OSM");

    EXPECT_CALL(*m_pluginShared, acceptEvent(42, std::string("some-data")));
    osm.handleEvent(42, std::string("some-data"));
}

TEST_F(OperationalStateManagerProject_Test, handleEventAliveToken_ResponseEvent)
{
    EXPECT_CALL(*m_pluginShared, create(_, _, _));
    osm::COperationalStateManagerProject osm(m_eh, m_pluginManager, m_ecucfg, "OSM");

    EXPECT_CALL(m_eh, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, std::string("OSM")));
    osm.handleEvent(EV_SH_ALIVE_TOKEN, std::string());
}

TEST_F(OperationalStateManagerProject_Test, handleEvent_noPlugin_noAction)
{
    EXPECT_CALL(*m_pluginShared, create(_, _, _));
    osm::COperationalStateManagerProject osm(m_eh, m_pluginManager, m_ecucfg, "OSM");

    m_pluginShared.reset();
    EXPECT_CALL(m_eh, acceptEvent(42, std::string("some-data"))).Times(0);
    osm.handleEvent(42, std::string("some-data"));
}

}  // namespace testing
}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
