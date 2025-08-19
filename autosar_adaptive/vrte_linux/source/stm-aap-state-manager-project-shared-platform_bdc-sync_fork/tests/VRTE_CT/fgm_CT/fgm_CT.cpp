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
/// @file      tests/VRTE_CT/fgm_CT/fgm_CT.cpp
/// @brief     Component tests for STM FGM functionality.
/// @copyright Robert Bosch GmbH 2018-2022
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
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::Sequence;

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

/// @brief fgm Test class
class FGM_CT_Test : public ::testing::Test
{
protected:
    /// @brief FG configuration
    ///
    /// This struct contains the name of the plugin
    /// as well as the filenames of the FSM and ExtIf plugins.
    struct FGData
    {
        std::string               fsmPluginName;
        std::string               fsmPluginFile;
        std::string               extIfPluginName;
        std::string               extIfPluginFile;
        ecucfg::FunctionGroupInfo config;
    };

    /// @brief Map plugin data to short plugin names used in test parameters.
    std::map<std::string, FGData> m_fgMap = {
        {"DefaultFG",
         {"librb-sm-plugin-fgm-defaultfg.so",
          "librb-sm-plugin-fgm-defaultfg.so",
          "librb-sm-plugin-if-fg-defaultfg.so",
          "librb-sm-plugin-if-fg-defaultfg.so",
          {"DefaultFG", "Off", {"Off", "On", "Calibrate", "Verify", "ErrorState"}, {}, true}}},
        {"MachineFG",
         {"MachineFG",
          "librb-sm-plugin-fgm-machinefg.so",
          "librb-sm-plugin-if-fg-machinefg.so",
          "librb-sm-plugin-if-fg-machinefg.so",
          {"MachineFG", "Startup", {"Off", "Restart", "RestartOS", "Shutdown", "ShutdownOS", "Startup"}, {}, true}}},
        {"updatefg",
         {"UpdateFG",
          "librb-sm-plugin-fgm-updatefg.so",
          "librb-sm-plugin-if-fg-updatefg.so",
          "librb-sm-plugin-if-fg-updatefg.so",
          {"updatefg", "Off", {"Off", "On"}, {}, true}}},
        {"PlatformFG",
         {"PlatformFG",
          "librb-sm-plugin-fgm-platformfg.so",
          "librb-sm-plugin-if-fg-platformfg.so",
          "librb-sm-plugin-if-fg-platformfg.so",
          {"PlatformFG", "Off", {"Off", "On", "Verify", "ErrorState"}, {}, true}}}};

public:
    FGM_CT_Test()
        : m_eventNames(g_eventNameMap)
    {
    }

    void SetUp() override
    {
        // Mock the state client and recovery action.
        ara::exec::mockStateClient = new ara::exec::MockIStateClient();
        EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
            .WillRepeatedly(::testing::InvokeWithoutArgs(setStateClientSuccess));
        EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
            .WillRepeatedly(Invoke(setStateClientSuccess));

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

        EXPECT_CALL(m_persistency, readFromFile(PER_KEY_UPDATE_SESSION, _)).WillOnce(Return(true));
        m_eh = std::make_shared<eh::CEventHandlerProject>(m_plugins, m_config, m_eventNames, m_persistency);
        m_commonExtIf->registerAtEH(m_eh, "COMMON_EXT_IF", false);

        m_sm  = std::make_shared<sm::CStartupManagerProject>(*m_eh, m_persistency, "SM");
        m_osm = std::make_shared<osm::COperationalStateManagerProject>(*m_eh, m_plugins, m_config, "OSM");
        m_cm  = std::make_shared<cm::CComponentManagerProject>(*m_eh, m_plugins, m_config, "CM");
        m_fgm = std::make_shared<fgm::CFunctionGroupManagerProject>(*m_eh, m_plugins, m_config, "FGM");

        m_eh->registerClient(m_sm.get(), m_sm->getSubsystemName(), false);
        m_eh->registerClient(m_osm.get(), m_osm->getSubsystemName(), false);
        m_eh->registerClient(m_cm.get(), m_cm->getSubsystemName(), false);
        m_eh->registerClient(m_fgm.get(), m_fgm->getSubsystemName(), false);

        m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;On");
        m_eh->run();
        m_eh->runExternalInterfaces();
        m_cm->run();
        m_fgm->run();
        m_sm->run();
        m_osm->run();

        EXPECT_TRUE(m_commonExtIf->waitForResponse());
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

    std::set<std::string> m_addToEcuConfig;

    pluginmanager::CPluginManager                  m_plugins;
    eh::CEventNames                                m_eventNames;
    ecucfg::testing::CMockConfigManager            m_config;
    persistency::testing::CMockIPersistencyHandler m_persistency;
    std::shared_ptr<MockCommonExternalInterface>   m_commonExtIf;

    std::shared_ptr<eh::CEventHandlerProject>             m_eh;
    std::shared_ptr<sm::CStartupManagerProject>           m_sm;
    std::shared_ptr<osm::COperationalStateManagerProject> m_osm;
    std::shared_ptr<cm::CComponentManagerProject>         m_cm;
    std::shared_ptr<fgm::CFunctionGroupManagerProject>    m_fgm;
};

typedef std::tuple<int, std::vector<std::string>, uint64_t, int, std::vector<std::string>> request_setstate_fg;
/// @brief : Class to test persistency with multi parameters
class FGM_CT_Test_Parameterized : public FGM_CT_Test, public ::testing::WithParamInterface<request_setstate_fg>
{
public:
};

TEST_P(FGM_CT_Test_Parameterized, Verify_Successful_StateTransition)
{
    const auto&              params                = GetParam();
    int                      numberOfRequestEvent  = std::get<0>(params);
    std::vector<std::string> dataRequestEventList  = std::get<1>(params);
    uint64_t                 event                 = std::get<2>(params);
    int                      numberOfResponseEvent = std::get<3>(params);
    std::vector<std::string> dataResponseEventList = std::get<4>(params);

    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
        .WillRepeatedly(::testing::InvokeWithoutArgs(setStateClientSuccess));

    for (int i = 0; i < numberOfRequestEvent; i++)
    {
        if (numberOfResponseEvent > 1)
        {
            for (int j = 0; j < numberOfResponseEvent; j++)
            {
                m_commonExtIf->setExpectedEvent(event, dataResponseEventList[j]);
            }
        }
        else
        {
            m_commonExtIf->setExpectedEvent(event, dataResponseEventList[i]);
        }
    }

    for (int i = 0; i < numberOfRequestEvent; i++)
    {
        m_eh->acceptEvent(EV_EH_SET_FG_STATE, dataRequestEventList[i]);
    }

    EXPECT_TRUE(m_commonExtIf->waitForResponse());
}

static const request_setstate_fg g_values[] = {
    // Case : Verify the successful state transition of DefaultFG from On->Off->On
    // Result: The EV_FGM_SET_FG_STATE_SUCCESS event and corresponding data are returned accordingly
    {2, {"DefaultFG;Off", "DefaultFG;On"}, EV_FGM_SET_FG_STATE_SUCCESS, 1, {"DefaultFG;Off", "DefaultFG;On"}},
    // Case : Verify the successful state transition of DefaultFG from On->Standby
    // Result: The EV_FGM_SET_FG_STATE_INVALID event and corresponding data are returned accordingly
    {1, {"DefaultFG;Standby"}, EV_FGM_SET_FG_STATE_INVALID, 1, {"DefaultFG;Standby"}},
    // Case : Verify the successful state transition of MachineFG from Startup -> Restart
    // Result: The EV_FGM_SET_FG_STATE_SUCCESS event and corresponding data are returned accordingly
    {1, {"MachineFG;Restart"}, EV_FGM_SET_FG_STATE_SUCCESS, 2, {"MachineFG;Restart", "MachineFG;RestartOS"}},
    // Case : Verify the successful state transition of MachineFG from Startup -> Shutdown
    // Result: The EV_FGM_SET_FG_STATE_SUCCESS event and corresponding data are returned accordingly
    {1, {"MachineFG;Shutdown"}, EV_FGM_SET_FG_STATE_SUCCESS, 2, {"MachineFG;Shutdown", "MachineFG;ShutdownOS"}}};
INSTANTIATE_TEST_SUITE_P(test_parameter, FGM_CT_Test_Parameterized, ::testing::ValuesIn(g_values));

/// <dt>Description</dt><dd>Verify the failed state transition of DefaultFG from On -> Off</dd>
/// <dt>Expected result</dt><dd>The EV_FGM_SET_FG_STATE_FAIL event and corresponding data are returned accordingly.
///                             calling "stateClientCallback" is not done because of GetExecutionError does not work
///                             </dd>
TEST_F(FGM_CT_Test, Verify_DefaultFG_Failed_StateTransition_GetExecutionError_does_not_work)
{
    Sequence seq;
    // First time : Expect SetState (DefaultFg, Off) fails
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
        .InSequence(seq)
        .WillOnce(::testing::InvokeWithoutArgs(setStateClientFail));
    EXPECT_CALL(*ara::exec::mockStateClient, GetExecutionErrorWorks()).WillOnce(Return(false));

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_FAIL, "DefaultFG;Off");

    // Send trigger event DefaultFG from On to Off
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;Off");

    EXPECT_TRUE(m_commonExtIf->waitForResponse());
}

/// <dt>Description</dt><dd>Verify the failed state transition of DefaultFG from On -> Off</dd>
/// <dt>Expected result</dt><dd>The EV_FGM_SET_FG_STATE_FAIL event and corresponding data are returned accordingly.
///                             calling "stateClientCallback" is done because of GetExecutionError works </dd>
TEST_F(FGM_CT_Test, Verify_DefaultFG_Failed_StateTransition_GetExecutionError_works)
{
    Sequence seq;
    // First time : Expect SetState (DefaultFg, Off) fails
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
        .InSequence(seq)
        .WillOnce(::testing::InvokeWithoutArgs(setStateClientFail))
        .WillOnce(::testing::InvokeWithoutArgs(setStateClientSuccess));  // second call done via "stateClientCallback"
    EXPECT_CALL(*ara::exec::mockStateClient, GetExecutionErrorWorks()).WillOnce(Return(true));
    // the following call indicates
    EXPECT_CALL(m_config, getFGRecoveryAction(_, _, _)).WillOnce(Return(false));

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_FAIL, "DefaultFG;Off");

    // Send trigger event DefaultFG from On to Off
    m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;Off");

    EXPECT_TRUE(m_commonExtIf->waitForResponse());
}
