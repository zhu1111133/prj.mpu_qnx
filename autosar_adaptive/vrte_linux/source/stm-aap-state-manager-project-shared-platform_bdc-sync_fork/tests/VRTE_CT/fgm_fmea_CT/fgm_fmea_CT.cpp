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
/// @file      tests/VRTE_CT/fgm_fmea_CT/fgm_fmea_CT.cpp
/// @brief     Component tests for STM FGM functionality.
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Component test for the fgm functionality.</ts_dd>
#include <gtest/gtest.h>

// stm_generic
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"

// stm_project
#include "bosch/vrte/stm/cm/componentmanagerpluginversion.hpp"
#include "bosch/vrte/stm/cm/componentmanagerproject.hpp"
#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"
#include "bosch/vrte/stm/nm/networkmanagerproject.hpp"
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
#include "mockcommonextif.hpp"
#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"

#include <ara/core/future.h>
#include <ara/core/promise.h>

#include <cstdio>  // std::rename

// Includes for ::stat()
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <stack>

using namespace bosch::vrte::stm;
using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

auto setStateClientSuccess()
{
    ara::core::Promise<void> p;
    ara::core::Future<void>  future = p.get_future();
    p.set_value();
    return future;
}

auto setStateClientFail()
{
    ara::core::Promise<void> p;
    ara::core::Future<void>  future = p.get_future();
    p.SetError(ara::exec::ExecErrc::kFailed);
    return future;
}

/// @brief FGM FMEA Test class
class FGM_FMEA_CT_Test : public ::testing::Test
{
protected:
    class MockCConfigManagerProject : public ecucfg::CConfigManagerProject
    {
    public:
        MOCK_CONST_METHOD0(getNmConfig, std::shared_ptr<ecucfg::CNMConfig>());
        MOCK_CONST_METHOD0(getFGDataInfoList, const std::vector<ecucfg::FunctionGroupInfo>());
        MOCK_METHOD0(reloadEcuCfg, bool());
        MOCK_METHOD0(loadDataFromEcuCfg, bool());
    };

    /// @brief FG configuration
    ///
    /// This struct contains the name of the plugin
    /// as well as the filenames of the FSM and ExtIf plugins.
    struct FGData
    {
        std::string               fsmPluginFile;
        ecucfg::FunctionGroupInfo config;
    };

    /// @brief Map plugin data to short plugin names used in test parameters.
    std::map<std::string, FGData> m_fgMap = {
        {"DefaultFG",
         {"librb-sm-plugin-fgm-defaultfg.so",
          {"DefaultFG", "Off", {"Off", "On", "Calibrate", "Verify", "ErrorState"}, {}, true}}},
        {"MachineFG",
         {"librb-sm-plugin-fgm-machinefg.so",
          {"MachineFG", "Startup", {"Off", "Restart", "RestartOS", "Shutdown", "ShutdownOS", "Startup"}, {}, true}}},
        {"updatefg", {"librb-sm-plugin-fgm-updatefg.so", {"updatefg", "Off", {"Off", "On"}, {}, true}}},
        {"PlatformFG",
         {"librb-sm-plugin-fgm-platformfg.so",
          {"PlatformFG", "Off", {"Off", "On", "Verify", "ErrorState"}, {}, true}}}};

public:
    FGM_FMEA_CT_Test()
        : m_eventNames(g_eventNameMap)
    {
    }

    void createSubComponents()
    {
        // ECUcfg mock returns configuration for all currently installed plugins.
        // (Those that do not have "deleted-" in their filename.)
        EXPECT_CALL(m_config, getFGDataInfoList()).WillRepeatedly(Invoke([this]() {
            std::vector<ecucfg::FunctionGroupInfo> ret;

            for (const auto& fg : m_fgMap)
            {
                const auto& fgData = fg.second;

                // Only add currently installed fgm plugins to the config.
                struct stat buffer;
                std::string path = m_pluginsDir + "/" + fgData.fsmPluginFile;
                if (::stat(path.c_str(), &buffer) == 0 || m_addToEcuConfig.count(fgData.config.m_fgName))
                {
                    ret.push_back(fgData.config);
                }
            }

            return ret;
        }));

        m_nmConfig = std::make_shared<ecucfg::CNMConfig>();
        m_nmConfig->addNetworkHandleToFunctionGroupStateMapping("DefaultFG_NetworkHandle", "DefaultFG;On");
        m_nmConfig->addNetworkHandleToFunctionGroupStateMapping("DefaultFG_NetworkHandle", "DefaultFG;Off");
        m_nmConfig->addNetworkHandleToInstanceIdMapping("DefaultFG_NetworkHandle", 60000);
        m_nmConfig->addNetworkHandleToFunctionGroupStateMapping("updatefg_NetworkHandle", "updatefg;On");
        m_nmConfig->addNetworkHandleToFunctionGroupStateMapping("updatefg_NetworkHandle", "updatefg;Off");
        m_nmConfig->addNetworkHandleToInstanceIdMapping("updatefg_NetworkHandle", 60001);
        EXPECT_CALL(m_configProject, getNmConfig()).WillRepeatedly(Return(m_nmConfig));

        // Component FSM Plugins
        m_plugins = std::make_shared<pluginmanager::CPluginManager>();
        m_plugins->loadPluginStatic(std::make_shared<cm::CFsmExampleComponent>());
        m_plugins->loadPluginStatic(std::make_shared<cm::CLookUpDefaultImpl>());

        // OSM FSM Plugin
        m_plugins->loadPluginStatic(std::make_shared<osm::CFsmManagerOsmPlugin>());

        const char* envPluginsPath = ::getenv("LOAD_STM_PLUGINS_PATH");
        EXPECT_TRUE(envPluginsPath);
        if (envPluginsPath)
        {
            m_pluginsDir = envPluginsPath;
            m_plugins->load(m_pluginsDir);
        }

        m_commonExtIf = std::make_shared<MockCommonExternalInterface>();
        m_plugins->loadPluginStatic(m_commonExtIf);

        EXPECT_CALL(m_persistency, readFromFile(PER_KEY_UPDATE_SESSION, _)).WillOnce(Return(true));
        EXPECT_CALL(m_config, getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, _))
            .WillRepeatedly(Return(ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE));

        m_eh = std::make_shared<eh::CEventHandlerProject>(*m_plugins, m_config, m_eventNames, m_persistency);
        m_commonExtIf->registerAtEH(m_eh, "COMMON_EXT_IF", false);

        EXPECT_CALL(m_config, getDuration(ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_PARAMETER_NAME, _))
            .WillRepeatedly(Return(ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_DEFAULT_VALUE));
        EXPECT_CALL(m_config, getDuration(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME, _))
            .WillRepeatedly(Return(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_DEFAULT_VALUE));
        EXPECT_CALL(m_config, getDuration(ecucfg::AFTERRUN_TIMER_PARAMETER_NAME, _))
            .WillRepeatedly(Return(ecucfg::AFTERRUN_TIMEOUT_DEFAULT_VALUE));
        EXPECT_CALL((m_config), getStmConfigParameter(_, ecucfg::CM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME, _, _))
            .WillRepeatedly(Return(true));

        m_sm  = std::make_shared<sm::CStartupManagerProject>(*m_eh, m_persistency, "SM");
        m_osm = std::make_shared<osm::COperationalStateManagerProject>(*m_eh, *m_plugins, m_config, "OSM");
        m_cm  = std::make_shared<cm::CComponentManagerProject>(*m_eh, *m_plugins, m_config, "CM");
        m_fgm = std::make_shared<fgm::CFunctionGroupManagerProject>(*m_eh, *m_plugins, m_config, "FGM");
        m_nm  = std::make_shared<nm::CNetworkManagerProject>(*m_eh, m_configProject, "NM");

        m_eh->registerClient(m_sm.get(), m_sm->getSubsystemName(), false);
        m_eh->registerClient(m_osm.get(), m_osm->getSubsystemName(), false);
        m_eh->registerClient(m_cm.get(), m_cm->getSubsystemName(), false);
        m_eh->registerClient(m_fgm.get(), m_fgm->getSubsystemName(), false);
        m_eh->registerClient(m_nm.get(), m_nm->getSubsystemName(), false);
    }

    void runSubComponents()
    {
        m_eh->run();
        m_eh->runExternalInterfaces();
        m_cm->run();
        m_fgm->run();
        m_sm->run();
        m_osm->run();
        m_nm->run();
    }

    void TearDown() override
    {
        m_eh->stop();
        m_eh->destroyExternalInterfaces();

        m_nm.reset();
        m_fgm.reset();
        m_cm.reset();
        m_osm.reset();
        m_sm.reset();
        m_commonExtIf.reset();
        m_plugins.reset();
        m_eh.reset();

        if (ara::exec::mockStateClient)
        {
            Mock::VerifyAndClearExpectations(ara::exec::mockStateClient);
            delete ara::exec::mockStateClient;
            ara::exec::mockStateClient = nullptr;
        }
    }

protected:
    /// Plugin file library dir.
    std::string m_pluginsDir;

    std::set<std::string> m_addToEcuConfig;

    std::shared_ptr<pluginmanager::CPluginManager> m_plugins;
    eh::CEventNames                                m_eventNames;
    ecucfg::testing::CMockConfigManager            m_config;
    MockCConfigManagerProject                      m_configProject;
    persistency::testing::CMockIPersistencyHandler m_persistency;
    std::shared_ptr<MockCommonExternalInterface>   m_commonExtIf;
    std::shared_ptr<ecucfg::CNMConfig>             m_nmConfig;

    std::shared_ptr<eh::CEventHandlerProject>             m_eh;
    std::shared_ptr<sm::CStartupManagerProject>           m_sm;
    std::shared_ptr<osm::COperationalStateManagerProject> m_osm;
    std::shared_ptr<cm::CComponentManagerProject>         m_cm;
    std::shared_ptr<fgm::CFunctionGroupManagerProject>    m_fgm;
    std::shared_ptr<nm::CNetworkManagerProject>           m_nm;
};

/// <dt>Description</dt><dd>Verify that FGM blocks FG state change requests if initial machine state is not reached</dd>
/// <dt>Expected result</dt><dd>Fg state change request is rejected</dd>
TEST_F(FGM_FMEA_CT_Test, Verify_FgStateChangeRequestIsRejected_whenInitialMachineStateNotReached)
{
    ara::exec::mockStateClient = new ara::exec::MockIStateClient();
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).Times(0);
    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
        .WillRepeatedly(Invoke(setStateClientFail));

    createSubComponents();
    runSubComponents();

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_FAIL, "DefaultFG;On");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;On");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());
}

/// <dt>Description</dt><dd>Verify that FGM does not blocks FG state change requests if initial machine state has been
/// reached</dd> <dt>Expected result</dt><dd>Fg state change request is not rejected</dd>
TEST_F(FGM_FMEA_CT_Test, Verify_FgStateChangeRequestNotBlocked_whenInitialMachineStateReached)
{
    ara::exec::mockStateClient = new ara::exec::MockIStateClient();
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
        .WillRepeatedly(::testing::InvokeWithoutArgs(setStateClientSuccess));
    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
        .WillRepeatedly(Invoke(setStateClientSuccess));

    createSubComponents();
    // SM starts DefaultFG
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;On");
    m_commonExtIf->setExpectedEvent(SM_STARTUP_FINISHED);
    runSubComponents();
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Off");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;Off");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());
}

/// <dt>Description</dt><dd>Verify that FGM blocks FG state change requests if FG is under update</dd>
/// <dt>Expected result</dt><dd>Fg state change request is rejected only for FGs under update</dd>
TEST_F(FGM_FMEA_CT_Test, Verify_FgStateChangeRequestIsRejected_whenFgIsUnderUpdate)
{
    ara::exec::mockStateClient = new ara::exec::MockIStateClient();
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
        .WillRepeatedly(::testing::InvokeWithoutArgs(setStateClientSuccess));
    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
        .WillRepeatedly(Invoke(setStateClientSuccess));

    createSubComponents();
    // SM starts DefaultFG
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;On");
    m_commonExtIf->setExpectedEvent(SM_STARTUP_FINISHED);
    runSubComponents();
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // Update "DefaultFG" and observe that requests only for DefaultFG is blocked
    // Requests for updateFG is not blocked

    // start an update procedure for DefaultFG
    m_commonExtIf->setExpectedEvent(EV_OSM_START_UPDATE_OK);
    m_eh->acceptEvent(EV_EH_START_UPDATE, "");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_EH_PREPARE_UPDATE_SUCCESS);
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Off");
    m_eh->acceptEvent(EV_EH_PREPARE_UPDATE, "DefaultFG");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_EH_VERIFY_UPDATE_SUCCESS);
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Verify");
    m_eh->acceptEvent(EV_EH_VERIFY_UPDATE, "DefaultFG");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // state change request is rejected for DefaultFG as Fg is under update
    Mock::VerifyAndClearExpectations(ara::exec::mockStateClient);
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).Times(0);

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_FAIL, "DefaultFG;On");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;On");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_FAIL, "DefaultFG;Off");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;Off");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // state change request is not rejected for updatefg which is not under update
    Mock::VerifyAndClearExpectations(ara::exec::mockStateClient);
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
        .WillRepeatedly(::testing::InvokeWithoutArgs(setStateClientSuccess));

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "updatefg;On");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "updatefg;On");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // finish update session
    m_commonExtIf->setExpectedEvent(EV_OSM_UPDATE_EXIT);
    m_eh->acceptEvent(EV_EH_STOP_UPDATE, "");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // now state change is allowed for DefaultFG as well
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Off");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;Off");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "updatefg;Off");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "updatefg;Off");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // Now update "updateFG" and observe that requests only for updateFG is blocked
    // Requests for DefaultFG is not more blocked

    // start an update procedure for updatefg
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "updatefg;On");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "updatefg;On");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_OSM_START_UPDATE_OK);
    m_eh->acceptEvent(EV_EH_START_UPDATE, "");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_EH_PREPARE_UPDATE_SUCCESS);
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "updatefg;Off");
    m_eh->acceptEvent(EV_EH_PREPARE_UPDATE, "updatefg");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_EH_VERIFY_UPDATE_SUCCESS);
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "updatefg;Verify");
    m_eh->acceptEvent(EV_EH_VERIFY_UPDATE, "updatefg");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // state change request is rejected for updatefg as Fg is under update
    Mock::VerifyAndClearExpectations(ara::exec::mockStateClient);
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).Times(0);

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_FAIL, "updatefg;On");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "updatefg;On");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_FAIL, "updatefg;Off");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "updatefg;Off");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // state change request is not rejected for DefaultFG which is not under update
    Mock::VerifyAndClearExpectations(ara::exec::mockStateClient);
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
        .WillRepeatedly(::testing::InvokeWithoutArgs(setStateClientSuccess));

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;On");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;On");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // finish update session
    m_commonExtIf->setExpectedEvent(EV_OSM_UPDATE_EXIT);
    m_eh->acceptEvent(EV_EH_STOP_UPDATE, "");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // now state change is allowed for updatefg as well
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "updatefg;Off");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "updatefg;Off");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Off");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;Off");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());
}

/// <dt>Description</dt><dd>Verify that FGM blocks FG state change requests from Network Manager if initial machine
/// state is not reached</dd> <dt>Expected result</dt><dd>Fg state change request is rejected</dd>
TEST_F(FGM_FMEA_CT_Test, Verify_FgStateChangeRequestFromNetworkManagerIsRejected_whenInitialMachineStateNotReached)
{
    ara::exec::mockStateClient = new ara::exec::MockIStateClient();
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).Times(0);
    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
        .WillRepeatedly(Invoke(setStateClientFail));

    createSubComponents();
    runSubComponents();

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_FAIL, "DefaultFG;On");
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE, "60000;kNoCom");
    m_eh->acceptEvent(EV_NM_NOTIFY_NMH_STATE, "DefaultFG;On");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());
}

/// <dt>Description</dt><dd>Verify that FGM blocks FG state change requests from Network Manager if FG is under
/// update</dd> <dt>Expected result</dt><dd>Fg state change request is rejected only for FGs under update</dd>
TEST_F(FGM_FMEA_CT_Test, Verify_FgStateChangeRequestFromNetworkManagerIsRejected_whenFgIsUnderUpdate)
{
    ara::exec::mockStateClient = new ara::exec::MockIStateClient();
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
        .WillRepeatedly(::testing::InvokeWithoutArgs(setStateClientSuccess));
    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
        .WillRepeatedly(Invoke(setStateClientSuccess));

    createSubComponents();
    // SM starts DefaultFG
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;On");
    m_commonExtIf->setExpectedEvent(SM_STARTUP_FINISHED);
    runSubComponents();
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // Update "DefaultFG" and observe that requests only for DefaultFG is blocked
    // Requests for updateFG is not blocked

    // start an update procedure for DefaultFG
    m_commonExtIf->setExpectedEvent(EV_OSM_START_UPDATE_OK);
    m_eh->acceptEvent(EV_EH_START_UPDATE, "");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_EH_PREPARE_UPDATE_SUCCESS);
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Off");
    m_eh->acceptEvent(EV_EH_PREPARE_UPDATE, "DefaultFG");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_EH_VERIFY_UPDATE_SUCCESS);
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Verify");
    m_eh->acceptEvent(EV_EH_VERIFY_UPDATE, "DefaultFG");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // state change request is not rejected for updatefg which is not under update
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "updatefg;On");
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE, "60001;kFullCom");
    m_eh->acceptEvent(EV_NM_NOTIFY_NMH_STATE, "updatefg;On");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // state change request is rejected for DefaultFG as Fg is under update
    Mock::VerifyAndClearExpectations(ara::exec::mockStateClient);
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).Times(0);

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_FAIL, "DefaultFG;On");
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE, "60000;kNoCom");
    m_eh->acceptEvent(EV_NM_NOTIFY_NMH_STATE, "DefaultFG;On");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // finish update session
    Mock::VerifyAndClearExpectations(ara::exec::mockStateClient);
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
        .WillRepeatedly(::testing::InvokeWithoutArgs(setStateClientSuccess));

    m_commonExtIf->setExpectedEvent(EV_OSM_UPDATE_EXIT);
    m_eh->acceptEvent(EV_EH_STOP_UPDATE, "");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "updatefg;Off");
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE, "60001;kFullCom");
    m_eh->acceptEvent(EV_NM_NOTIFY_NMH_STATE, "updatefg;Off");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;On");
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE, "60000;kFullCom");
    m_eh->acceptEvent(EV_NM_NOTIFY_NMH_STATE, "DefaultFG;On");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());
}

/// <dt>Description</dt><dd>Verify that FGM blocks FG state change requests if FG is among persisted verify update Fgs
/// in last power cycle</dd> <dt>Expected result</dt><dd>Fg state change request is rejected</dd>
TEST_F(FGM_FMEA_CT_Test, Verify_FgStateChangeRequestIsRejected_whenFgIsPersistedAsVerifiedUpdateFgBeforeMachineReset)
{
    ara::exec::mockStateClient = new ara::exec::MockIStateClient();
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
        .WillRepeatedly(::testing::InvokeWithoutArgs(setStateClientSuccess));
    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
        .WillRepeatedly(Invoke(setStateClientSuccess));

    createSubComponents();
    // SM starts DefaultFG
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;On");
    m_commonExtIf->setExpectedEvent(SM_STARTUP_FINISHED);
    runSubComponents();
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // start an update procedure for DefaultFG
    m_commonExtIf->setExpectedEvent(EV_OSM_START_UPDATE_OK);
    m_eh->acceptEvent(EV_EH_START_UPDATE, "");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // notify fgm of persisted verify update fgs which DefaultFG is part of
    // state change request is rejected for DefaultFG as Fg is under update
    Mock::VerifyAndClearExpectations(ara::exec::mockStateClient);
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_)).Times(0);

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_FAIL, "DefaultFG;On");
    m_eh->acceptEvent(EV_EH_PERSISTED_VERIFY_UPDATE_FGS, "DefaultFG");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;On");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_FAIL, "DefaultFG;Off");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;Off");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // state change request is not rejected for updatefg which is not under update
    Mock::VerifyAndClearExpectations(ara::exec::mockStateClient);
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
        .WillRepeatedly(::testing::InvokeWithoutArgs(setStateClientSuccess));

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "updatefg;On");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "updatefg;On");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // finish update session
    m_commonExtIf->setExpectedEvent(EV_OSM_UPDATE_EXIT);
    m_eh->acceptEvent(EV_EH_STOP_UPDATE, "");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    // now state change is allowed for DefaultFG as well
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Off");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;Off");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "updatefg;Off");
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "updatefg;Off");
    EXPECT_TRUE(m_commonExtIf->waitForResponse());
}
