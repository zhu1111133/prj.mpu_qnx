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
/// @file      tests/VRTE_UT/osm/operationalstatemanager_UT.cpp
/// @brief     Unittest of OperationalStateManager Class of State Manager
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#include "bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "bosch/vrte/stm/eh/mock_eventhandler.h"
#include "bosch/vrte/stm/osm/mock_fsmmanagerosm.h"
#include "bosch/vrte/stm/pluginmanager/mock_iplugin.h"
#include "bosch/vrte/stm/pluginmanager/mock_ipluginmanager.h"

#include "bosch/vrte/stm/osm/operationalstatemanager.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "bosch/vrte/stm/types.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <condition_variable>
#include <mutex>
#include <string>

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

class COperationalStateManagerImpl : public COperationalStateManager
{
public:
    explicit COperationalStateManagerImpl(eh::CIEventHandler&             f_eh,
                                          pluginmanager::CIPluginManager& f_pluginManager,
                                          const ecucfg::CIConfigManager&  f_ecucfg,
                                          const std::string&              f_subsystemName)
        : COperationalStateManager(f_eh, f_pluginManager, f_ecucfg, f_subsystemName)
    {
    }

    void handleEvent(const uint64_t /*f_event*/, const std::string& /*f_data*/) override {}
};

class OperationalStateManager_Test : public ::testing::Test
{
protected:
    void SetUp()
    {
        m_plugin = std::make_shared<CMockFsmManagerOSM>();
        m_pluginList.push_back(m_plugin);
        EXPECT_CALL(m_pluginManager, getAll(::testing::_, ::testing::_)).WillOnce(::testing::Return(m_pluginList));
        EXPECT_CALL(*m_plugin, create(::testing::_, ::testing::_, ::testing::_));
    }

    std::vector<std::weak_ptr<pluginmanager::CIPlugin>> m_pluginList;
    std::shared_ptr<CMockFsmManagerOSM>                 m_plugin;
    eh::testing::CMockEventHandler                      m_eh;
    ecucfg::testing::CMockConfigManager                 m_ecucfg;
    pluginmanager::testing::CMockIPluginManager         m_pluginManager;
};

/// <dt>Description</dt><dd>Run OSM</dd>
/// <dt>Expected result</dt><dd>Run success</dd>
TEST_F(OperationalStateManager_Test, Run_OK)
{
    auto osm = std::make_unique<COperationalStateManagerImpl>(m_eh, m_pluginManager, m_ecucfg, "OSM");
    osm->run();
}

/// <dt>Description</dt><dd>Test COperationalStateManager Constructor in nagative cases</dd>
/// <dt>Expected result</dt><dd>Throw error message when plugin not found and exit when getting wrong plugin</dd>
TEST_F(OperationalStateManager_Test, COperationalStateManagerConstructor)
{
    auto mock_plugin = std::make_shared<pluginmanager::testing::CMockIPlugin>();

    m_pluginList.clear();
    m_pluginList.push_back(std::weak_ptr<pluginmanager::CIPlugin>());  // like nullptr
    m_pluginList.push_back(mock_plugin);

    auto osm = std::make_unique<COperationalStateManagerImpl>(m_eh, m_pluginManager, m_ecucfg, "OSM");
}

TEST_F(OperationalStateManager_Test, getSubsystemName_nameIsEqualToTheOnePassedViaConstructor)
{
    auto osm = std::make_unique<COperationalStateManagerImpl>(m_eh, m_pluginManager, m_ecucfg, "OSM");
    EXPECT_STREQ("OSM", osm->getSubsystemName().c_str());
}

TEST_F(OperationalStateManager_Test, acceptEvent_calledHandleEvent)
{
    class COperationalStateManagerImplNotify : public COperationalStateManager
    {
    public:
        explicit COperationalStateManagerImplNotify(eh::CIEventHandler&             f_eh,
                                                    pluginmanager::CIPluginManager& f_pluginManager,
                                                    const ecucfg::CIConfigManager&  f_ecucfg,
                                                    const std::string&              f_subsystemName)
            : COperationalStateManager(f_eh, f_pluginManager, f_ecucfg, f_subsystemName)
        {
        }

        void handleEvent(const uint64_t f_event, const std::string& f_data) override
        {
            if (f_event == 1234 && f_data == "some-data")
            {
                {
                    std::unique_lock<std::mutex> lock(m_mutex);
                    m_received = true;
                }
                m_condition.notify_one();
            }
        }

        std::mutex              m_mutex;
        std::condition_variable m_condition;
        bool                    m_received = false;
    };

    auto osm = std::make_unique<COperationalStateManagerImplNotify>(m_eh, m_pluginManager, m_ecucfg, "OSM");
    osm->run();

    std::unique_lock<std::mutex> lock(osm->m_mutex);
    osm->acceptEvent(1234, "some-data");
    EXPECT_TRUE(osm->m_condition.wait_for(lock, std::chrono::seconds(5), [&osm] { return osm->m_received; }));
}

}  // namespace testing
}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
