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
/// @file      tests/VRTE_CT/startupmanager_CT/startupmanager_CT.cpp
/// @brief     Component tests for STM Startup Manager functionality.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#include <gtest/gtest.h>

// stm_generic
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"

// stm_project
#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"
#include "bosch/vrte/stm/osm/operationalstatemanagerproject.hpp"
#include "bosch/vrte/stm/processconfig.hpp"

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
using ::testing::Invoke;
using ::testing::Return;

#define protected public
#include "bosch/vrte/stm/sm/startupmanagerproject.hpp"
#undef private

/// @brief Startup Manager Test class
class StartupManager_Test : public ::testing::Test
{
protected:
    std::vector<ecucfg::FunctionGroupInfo> m_fgList = {
        {"DefaultFG", "Off", {"Off", "On"}, {}, true},
        {"PlatformFG", "Off", {"Off", "On", "Verify", "ErrorState"}, {}, true}};

public:
    StartupManager_Test()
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

        m_commonExtIf = std::make_shared<MockCommonExternalInterface>();

        // Update Request Interface Plugin
        m_plugins.loadPluginStatic(m_commonExtIf);

        // Component FSM Plugins
        m_plugins.loadPluginStatic(std::make_shared<cm::CFsmExampleComponent>());
        m_plugins.loadPluginStatic(std::make_shared<cm::CLookUpDefaultImpl>());

        // OSM FSM Plugin
        m_fsm = std::make_shared<osm::CFsmManagerOsmPlugin>();
        m_plugins.loadPluginStatic(m_fsm);

        const char* envPluginsPath = ::getenv("LOAD_STM_PLUGINS_PATH");
        EXPECT_TRUE(envPluginsPath);
        if (envPluginsPath)
        {
            m_pluginsDir = envPluginsPath;
            m_plugins.load(m_pluginsDir);
        }

        m_eh = std::make_shared<eh::CEventHandlerProject>(m_plugins, m_config, m_eventNames, m_persistency);
        m_commonExtIf->registerAtEH(m_eh, "COMMON_EXT_IF", false);

        EXPECT_CALL(m_persistency, readFromFile(PER_KEY_UPDATE_SESSION, _)).WillOnce(Return(true));
        m_sm  = std::make_shared<sm::CStartupManagerProject>(*m_eh, m_persistency, "SM");
        m_osm = std::make_shared<osm::COperationalStateManagerProject>(*m_eh, m_plugins, m_config, "OSM");
        m_fgm = std::make_shared<fgm::CFunctionGroupManagerProject>(*m_eh, m_plugins, m_config, "FGM");

        m_eh->registerClient(m_sm.get(), m_sm->getSubsystemName(), false);
        m_eh->registerClient(m_osm.get(), m_osm->getSubsystemName(), false);
        m_eh->registerClient(m_fgm.get(), m_fgm->getSubsystemName(), false);

        m_eh->run();

        m_eh->runExternalInterfaces();
        m_fgm->run();
        m_osm->run();
    }

    void TearDown() override
    {

        m_eh->stop();
        m_eh->destroyExternalInterfaces();

        m_fgm.reset();
        m_osm.reset();
        m_sm.reset();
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

    pluginmanager::CPluginManager                  m_plugins;
    std::shared_ptr<MockCommonExternalInterface>   m_commonExtIf;
    eh::CEventNames                                m_eventNames;
    ecucfg::testing::CMockConfigManager            m_config;
    persistency::testing::CMockIPersistencyHandler m_persistency;

    std::shared_ptr<eh::CEventHandlerProject>             m_eh;
    std::shared_ptr<sm::CStartupManagerProject>           m_sm;
    std::shared_ptr<fgm::CFunctionGroupManagerProject>    m_fgm;
    std::shared_ptr<osm::CFsmManagerOsmPlugin>            m_fsm;
    std::shared_ptr<osm::COperationalStateManagerProject> m_osm;
};

TEST_F(StartupManager_Test, Verify_SyncPointIsClearedWhenSettingPlatformFGStateSuccess)
{
    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult()).WillRepeatedly(Invoke([]() {
        ara::core::Promise<void> p;
        ara::core::Future<void>  future = p.get_future();
        p.set_value();
        return future;
    }));

    m_commonExtIf->setExpectedEvent(EV_EH_SET_FG_STATE, "PlatformFG;On", true);
    m_commonExtIf->setExpectedEvent(EV_EH_SET_FG_STATE, "DefaultFG;On", true);
    m_commonExtIf->setExpectedEvent(EV_OSM_RUN_REACHED);
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "PlatformFG;On");
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;On");
    m_sm->run();

    EXPECT_TRUE(m_commonExtIf->waitForResponse());
    EXPECT_STREQ(m_fsm->getCurrentState().c_str(), "RUN");

    bool foundSyncPoint = false;
    for (auto& it : m_sm->m_setUnresolvedFGSyncPoints)
    {
        if (it.fgName == "PlatformFG" && it.syncType == sm::FGSyncPoint::SyncPointType::kFGActivated)
        {
            foundSyncPoint = true;
        }
    }

    EXPECT_FALSE(foundSyncPoint);
}

TEST_F(StartupManager_Test, Verify_SyncPointIsUnClearedWhenNotReceivedSetFGState)
{
    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult()).WillRepeatedly(Invoke([]() {
        ara::core::Promise<void> p;
        ara::core::Future<void>  future = p.get_future();
        return future;
    }));

    m_commonExtIf->setExpectedEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_FAIL);

    m_sm->run();

    EXPECT_STREQ(m_fsm->getCurrentState().c_str(), "INIT");
    bool foundSyncPoint = false;
    for (auto& it : m_sm->m_setUnresolvedFGSyncPoints)
    {
        if (it.fgName == "PlatformFG" && it.syncType == sm::FGSyncPoint::SyncPointType::kFGActivated)
        {
            foundSyncPoint = true;
        }
    }

    EXPECT_TRUE(foundSyncPoint);
}
