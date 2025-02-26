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
/// @file      tests/VRTE_CT/configmanager_CT/configmanager_CT.cpp
/// @brief     Component tests for STM Persistency functionality.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <gtest/gtest.h>

// stm_generic
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

// stm_project
#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#define protected public
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"
#undef protected
#include "bosch/vrte/stm/cm/componentmanagerpluginversion.hpp"
#include "bosch/vrte/stm/cm/componentmanagerproject.hpp"
#include "bosch/vrte/stm/osm/operationalstatemanagerproject.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/sm/startupmanagerproject.hpp"
// FSMs
#include "cm/fsmexamplecomponent/fsmexamplecomponentimpl.hpp"
#include "cm/lookupdefault/lookupdefaultimpl.hpp"
#include "osm/fsmmanagerosm/fsmmanagerosmimpl.hpp"
#include "osm/fsmmanagerosm/fsmmanagerosmplugin.hpp"

// Mocks
#include "ara/exec/mock_istateclient.h"
#include "ara/per/mock_persistency.h"
#include "mock_base.h"
#include "mockcommonextif.hpp"
#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"

#include <ara/core/future.h>
#include <ara/core/promise.h>

using namespace bosch::vrte::stm;
using ::testing::_;
using ::testing::AnyNumber;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::SetArgReferee;

/// @brief Persistency Test class
class ConfigManager_Test : public ::testing::Test
{
protected:
    std::vector<ecucfg::FunctionGroupInfo> m_fgList = {
        {"DefaultFG", "Off", {"Off", "On"}, {}, true},
        {"PlatformFG", "Off", {"Off", "On", "Verify", "ErrorState"}, {}, true}};

public:
    ConfigManager_Test()
        : m_eventNames(g_eventNameMap)
    {
    }

    void SetUp() override
    {
        // Mock the state client and recovery action.
        ara::exec::mockStateClient = new ara::exec::MockIStateClient();
        EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult()).WillRepeatedly(Invoke([]() {
            ara::core::Promise<void> p;
            ara::core::Future<void>  future = p.get_future();
            p.set_value();
            return future;
        }));
        EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).WillRepeatedly(::testing::InvokeWithoutArgs([]() {
            ara::core::Promise<void> p;
            ara::core::Future<void>  future = p.get_future();
            p.set_value();
            return future;
        }));

        EXPECT_CALL(m_config, getFGDataInfoList()).WillRepeatedly(Invoke([this]() { return m_fgList; }));
        EXPECT_CALL(m_config, getDuration(ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_PARAMETER_NAME, _))
            .WillRepeatedly(Return(ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_DEFAULT_VALUE));
        EXPECT_CALL(m_config, getDuration(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME, _))
            .WillRepeatedly(Return(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_DEFAULT_VALUE));
        EXPECT_CALL(m_config, getDuration(ecucfg::AFTERRUN_TIMER_PARAMETER_NAME, _))
            .WillRepeatedly(Return(ecucfg::AFTERRUN_TIMEOUT_DEFAULT_VALUE));

        // Component FSM Plugins
        m_plugins.loadPluginStatic(std::make_shared<cm::CFsmExampleComponent>());
        m_plugins.loadPluginStatic(std::make_shared<cm::CLookUpDefaultImpl>());

        // OSM FSM Plugin
        m_plugins.loadPluginStatic(std::make_shared<osm::CFsmManagerOsmPlugin>());

        const char* envPluginsPath = ::getenv("LOAD_STM_PLUGINS_PATH");
        EXPECT_TRUE(envPluginsPath);
        if (envPluginsPath)
        {
            m_pluginsDir = envPluginsPath;
            m_plugins.load(m_pluginsDir);
        }

        m_commonExtIf = std::make_shared<MockCommonExternalInterface>();
        m_plugins.loadPluginStatic(m_commonExtIf);

        EXPECT_CALL(m_config, getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, _))
            .WillRepeatedly(Return(ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE));

        EXPECT_CALL(m_config, getStmConfigParameter(_, ecucfg::CM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME, _, _))
            .Times(1)
            .WillOnce(DoAll(SetArgReferee<0>("1234"), Return(true)));

        m_eh = std::make_shared<eh::CEventHandlerProject>(m_plugins, m_config, m_eventNames, m_persistency);
        m_commonExtIf->registerAtEH(m_eh, "COMMON_EXT_IF", false);
        EXPECT_CALL(m_persistency, readFromFile(PER_KEY_UPDATE_SESSION, _)).WillOnce(Return(false));
        m_sm  = std::make_shared<sm::CStartupManagerProject>(*m_eh, m_persistency, "SM");
        m_osm = std::make_shared<osm::COperationalStateManagerProject>(*m_eh, m_plugins, m_config, "OSM");
        m_cm  = std::make_shared<cm::CComponentManagerProject>(*m_eh, m_plugins, m_config, "CM");

        m_eh->run();
        m_eh->runExternalInterfaces();

        m_cm->run();
        m_sm->run();
        m_osm->run();
    }

    void TearDown() override
    {
        m_eh->stop();
        m_eh->destroyExternalInterfaces();
        m_fgm.reset();
        m_cm.reset();
        m_osm.reset();
        m_sm.reset();
        m_eh.reset();
        m_commonExtIf.reset();

        if (ara::exec::mockStateClient)
        {
            delete ara::exec::mockStateClient;
            ara::exec::mockStateClient = nullptr;
        }
    }

protected:
    /// Plugin file library dir.
    std::string m_pluginsDir;

    pluginmanager::CPluginManager                         m_plugins;
    std::shared_ptr<MockCommonExternalInterface>          m_commonExtIf;
    eh::CEventNames                                       m_eventNames;
    ecucfg::testing::CMockConfigManager                   m_config;
    persistency::testing::CMockIPersistencyHandler        m_persistency;
    std::shared_ptr<eh::CEventHandlerProject>             m_eh;
    std::shared_ptr<sm::CStartupManagerProject>           m_sm;
    std::shared_ptr<fgm::CFunctionGroupManagerProject>    m_fgm;
    std::shared_ptr<osm::COperationalStateManagerProject> m_osm;
    std::shared_ptr<cm::CComponentManagerProject>         m_cm;
};

// Case: There is no function group configured.
// Result: List function group is empty
TEST_F(ConfigManager_Test, FGM_FunctionGroupList_isEmpty)
{
    std::vector<ecucfg::FunctionGroupInfo> fgInfo = {};
    EXPECT_CALL(m_config, getFGDataInfoList()).WillRepeatedly(::testing::Return(fgInfo));

    m_fgm = std::make_shared<fgm::CFunctionGroupManagerProject>(*m_eh, m_plugins, m_config, "FGM");

    EXPECT_EQ(m_fgm->m_functionGroups.size(), 0);
}

// Case: There are function groups configured.
// Result: List function group is not empty, configured function group names are verified.
TEST_F(ConfigManager_Test, FGM_FunctionGroupList_isNotEmpty)
{
    std::vector<ecucfg::FunctionGroupInfo> fgInfo = m_fgList;

    EXPECT_CALL(m_config, getFGDataInfoList()).WillRepeatedly(::testing::Return(fgInfo));

    m_fgm = std::make_shared<fgm::CFunctionGroupManagerProject>(*m_eh, m_plugins, m_config, "FGM");
    m_fgm->run();

    EXPECT_EQ(m_fgm->m_functionGroups.size(), 2);
    EXPECT_EQ(m_fgm->m_functionGroups.at(0)->getName(), "DefaultFG");
    EXPECT_EQ(m_fgm->m_functionGroups.at(1)->getName(), "PlatformFG");
}

// Case: There is no function groups configured in SOTA VerifyUpdate
// Result: List function group is empty, event EV_EH_VERIFY_UPDATE_FAILURE is received.
TEST_F(ConfigManager_Test, SOTA_VerifyUpdate_ConfigFGList_isEmpty)
{
    std::vector<ecucfg::FunctionGroupInfo> fgInfo = {};
    std::vector<std::string>               fgs    = {"DefaultFG"};

    EXPECT_CALL(m_config, getFGDataInfoList()).WillRepeatedly(::testing::Return(fgInfo));

    m_fgm = std::make_shared<fgm::CFunctionGroupManagerProject>(*m_eh, m_plugins, m_config, "FGM");

    m_eh->registerClient(m_fgm.get(), m_fgm->getSubsystemName(), false);
    m_commonExtIf->setExpectedEvent(EV_EH_VERIFY_UPDATE_FAILURE, "", true);
    m_fgm->run();

    EXPECT_EQ(m_fgm->m_functionGroups.size(), 0);

    m_eh->acceptEvent(EV_EH_VERIFY_UPDATE, "DefaultFG");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());
}

// Case: There are function groups configured in SOTA VerifyUpdate, unconfigured function group is requested
// Result: List function group is not empty, event EV_EH_VERIFY_UPDATE_FAILURE is received.
TEST_F(ConfigManager_Test, SOTA_VerifyUpdate_ConfigFGList_isNotEmpty_Invalid_RequestFGList)
{
    std::vector<ecucfg::FunctionGroupInfo> fgInfo = m_fgList;

    std::vector<std::string> fgs = {"UnconfigFG"};

    EXPECT_CALL(m_config, getFGDataInfoList()).WillRepeatedly(::testing::Return(fgInfo));

    m_fgm = std::make_shared<fgm::CFunctionGroupManagerProject>(*m_eh, m_plugins, m_config, "FGM");

    m_eh->registerClient(m_fgm.get(), m_fgm->getSubsystemName(), false);
    m_commonExtIf->setExpectedEvent(EV_EH_VERIFY_UPDATE_FAILURE, "", true);
    m_fgm->run();

    EXPECT_EQ(m_fgm->m_functionGroups.size(), 2);

    m_eh->acceptEvent(EV_EH_VERIFY_UPDATE, "UnconfigFG");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());
}

// Case: There are function groups configured in SOTA VerifyUpdate, configured function group is requested
// Result: List function group is not empty, event EV_EH_VERIFY_UPDATE_SUCCESS is received, PlatformFG is removed.
TEST_F(ConfigManager_Test, SOTA_VerifyUpdate_ConfigFGList_isNotEmpty_Valid_RequestFGList)
{
    std::vector<ecucfg::FunctionGroupInfo> fgInfo         = m_fgList;
    std::vector<ecucfg::FunctionGroupInfo> reloadedFGInfo = {{"DefaultFG", "Off", {"Off", "On"}, {}, false}};

    EXPECT_CALL(m_config, getFGDataInfoList())
        .WillOnce(::testing::Return(fgInfo))
        .WillOnce(::testing::Return(reloadedFGInfo))
        .WillOnce(::testing::Return(reloadedFGInfo));

    EXPECT_CALL(m_config, getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, _))
        .WillRepeatedly(Return(ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE));

    m_fgm = std::make_shared<fgm::CFunctionGroupManagerProject>(*m_eh, m_plugins, m_config, "FGM");

    m_eh->registerClient(m_fgm.get(), m_fgm->getSubsystemName(), false);
    m_commonExtIf->setExpectedEvent(EV_EH_VERIFY_UPDATE_SUCCESS, "", true);
    m_fgm->run();

    m_fgm->m_events.stop();
    EXPECT_EQ(m_fgm->m_functionGroups.size(), 2);
    EXPECT_EQ(m_fgm->m_functionGroups.at(0)->getName(), "DefaultFG");
    EXPECT_EQ(m_fgm->m_functionGroups.at(1)->getName(), "PlatformFG");

    // Remove all function groups instead of sending PrepareUpdate request
    m_fgm->m_functionGroups.clear();
    EXPECT_EQ(m_fgm->m_functionGroups.size(), 0);
    m_fgm->m_events.start();

    // Send VerifyUpdate request
    m_eh->acceptEvent(EV_EH_VERIFY_UPDATE, "DefaultFG");

    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_fgm->m_events.stop();
    EXPECT_EQ(m_fgm->m_functionGroups.size(), 1);
    EXPECT_EQ(m_fgm->m_functionGroups.at(0)->getName(), "DefaultFG");
}
