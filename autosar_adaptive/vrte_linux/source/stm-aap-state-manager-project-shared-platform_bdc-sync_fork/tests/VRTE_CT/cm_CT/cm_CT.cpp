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
/// @file      tests/VRTE_CT/cm_CT/cm_CT.cpp
/// @brief     Component tests for STM CM functionality.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Component test for the cm functionality.</ts_dd>
#include <gtest/gtest.h>

#define STM_LOG_CONTEXT CM
#include "bosch/vrte/stm/logging.hpp"

// stm_generic
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"

// stm_project
#include "bosch/vrte/stm/cm/componentmanager.hpp"
#include "bosch/vrte/stm/cm/componentmanagerpluginversion.hpp"
#include "bosch/vrte/stm/cm/componentmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/processconfig.hpp"

// FSMs
#include "cm/fsmexamplecomponent/fsmexamplecomponentimpl.hpp"
#include "cm/lookupdefault/lookupdefaultimpl.hpp"

// Mocks
#include "ara/per/mock_persistency.h"
#include "mockcmextif.hpp"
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

/// @brief cm Test class
class CM_CT_Test : public ::testing::Test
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
          {"updatefg", "Off", {"Off", "On"}, {}, true}}}};

public:
    CM_CT_Test()
        : m_eventNames(g_eventNameMap)
    {
    }

    void SetUp() override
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

        // Component FSM Plugins
        m_plugins.loadPluginStatic(std::make_shared<cm::CFsmExampleComponent>());
        m_plugins.loadPluginStatic(std::make_shared<cm::CLookUpDefaultImpl>());

        const char* envPluginsPath = ::getenv("LOAD_STM_PLUGINS_PATH");
        EXPECT_TRUE(envPluginsPath);
        if (envPluginsPath)
        {
            m_pluginsDir = envPluginsPath;
            m_plugins.load(m_pluginsDir);
        }

        m_cmExtIf = std::make_shared<MockCmExternalInterface>();
        m_plugins.loadPluginStatic(m_cmExtIf);

        EXPECT_CALL(m_config, getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, _))
            .WillRepeatedly(Return(ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE));

        m_eh = std::make_shared<eh::CEventHandlerProject>(m_plugins, m_config, m_eventNames, m_persistency);
        m_cmExtIf->registerAtEH(m_eh, "COMMON_EXT_IF", false);

        EXPECT_CALL((m_config), getStmConfigParameter(_, ecucfg::CM_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME, _, _))
            .WillRepeatedly(Return(true));
        m_cm = std::make_shared<cm::CComponentManagerProject>(*m_eh, m_plugins, m_config, "CM");

        m_eh->registerClient(m_cm.get(), m_cm->getSubsystemName(), false);

        m_eh->run();
        m_eh->runExternalInterfaces();
        m_cm->run();
    }

    void TearDown() override
    {
        m_eh->stop();
        m_eh->destroyExternalInterfaces();

        m_cm.reset();
        m_eh.reset();
        m_cmExtIf.reset();
    }

protected:
    /// Plugin file library dir.
    std::string m_pluginsDir;

    std::set<std::string> m_addToEcuConfig;

    pluginmanager::CPluginManager                  m_plugins;
    eh::CEventNames                                m_eventNames;
    ecucfg::testing::CMockConfigManager            m_config;
    persistency::testing::CMockIPersistencyHandler m_persistency;
    std::shared_ptr<MockCmExternalInterface>       m_cmExtIf;

    std::shared_ptr<eh::CEventHandlerProject>     m_eh;
    std::shared_ptr<cm::CComponentManagerProject> m_cm;
};

// Parameters: Request event ID, Request Event data, Response event ID, Response Event data
typedef std::tuple<uint64_t, std::string, uint64_t, std::string> request_statechange_success;

/// @brief : Class to test state change with multi parameters
class CM_CT_Test_Parameterized : public CM_CT_Test, public ::testing::WithParamInterface<request_statechange_success>
{
public:
};

TEST_P(CM_CT_Test_Parameterized, Verify_Successful_StateTransition)
{
    const auto& params            = GetParam();
    uint64_t    requestEvent      = std::get<0>(params);
    std::string requestEventData  = std::get<1>(params);
    uint64_t    responseEvent     = std::get<2>(params);
    std::string responseEventData = std::get<3>(params);

    m_cmExtIf->setExpectedEvent(responseEvent, responseEventData);

    // Registered a component(ExampleComponent) to this plugin.
    m_eh->acceptEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, "ExampleComponent;kInit;1");

    // Requesting state change (state: kOff/kOn/kUpdate/kMemory_Test)
    m_eh->acceptEvent(requestEvent, requestEventData);

    EXPECT_TRUE(m_cmExtIf->waitForResponse());

    // Wait for CM to change state after mock triggering this event EV_EH_REQUEST_COMPONENT_STATE_SUCCESS
    sleep(1);

    // Check CM has changed ExampleComponent state or not
    auto infos = m_cm->getComponentDebugInfos();

    EXPECT_EQ(infos.size(), 1);
    EXPECT_STREQ(infos[0].name.c_str(), "ExampleComponent");
    EXPECT_STREQ(infos[0].state.c_str(), requestEventData.c_str());
}

static const request_statechange_success g_values[] = {
    // Case : Verify the successful state transition of ExampleComponent to kOff
    // Result: The EV_EH_REQUEST_COMPONENT_STATE_SUCCESS event and corresponding data are returned accordingly
    {EV_EH_EXAMPLE_COMPONENT_REQUEST_OFF, "kOff", EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, "ExampleComponent;kOff;1"},
    // Case : Verify the successful state transition of ExampleComponent to kOn
    // Result: The EV_EH_REQUEST_COMPONENT_STATE_SUCCESS event and corresponding data are returned accordingly
    {EV_EH_EXAMPLE_COMPONENT_REQUEST_ON, "kOn", EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, "ExampleComponent;kOn;1"},
    // Case : Verify the successful state transition of ExampleComponent to kUpdate
    // Result: The EV_EH_REQUEST_COMPONENT_STATE_SUCCESS event and corresponding data are returned accordingly
    {EV_EH_EXAMPLE_COMPONENT_REQUEST_UPDATE, "kUpdate", EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
     "ExampleComponent;kUpdate;1"},
    // Case : Verify the successful state transition of ExampleComponent to kMemory_Test
    // Result: The EV_EH_REQUEST_COMPONENT_STATE_SUCCESS event and corresponding data are returned accordingly
    {EV_EH_EXAMPLE_COMPONENT_REQUEST_MEMORY_TEST, "kMemory_Test", EV_EH_REQUEST_COMPONENT_STATE_SUCCESS,
     "ExampleComponent;kMemory_Test;1"}};

INSTANTIATE_TEST_SUITE_P(test_parameter, CM_CT_Test_Parameterized, ::testing::ValuesIn(g_values));

// Parameters: Request event ID
typedef std::tuple<uint64_t> request_setstate_fail;

/// @brief : Class to test state change fail with multi parameters
class CM_CT_Test_StateFail_Parameterized : public CM_CT_Test,
                                           public ::testing::WithParamInterface<request_setstate_fail>
{
public:
};

TEST_P(CM_CT_Test_StateFail_Parameterized, Verify_CM_State_Failed)
{
    const auto& params       = GetParam();
    uint64_t    requestEvent = std::get<0>(params);

    // Registered a component(ExampleComponent) to this plugin.
    m_cmExtIf->setExpectedEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, "ExampleComponent;kInit;1");
    m_eh->acceptEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, "ExampleComponent;kInit;1");

    m_cmExtIf->setExpectedEvent(EV_EH_REQUEST_COMPONENT_STATE_SUCCESS, "ExampleComponent;kOn;1");
    m_eh->acceptEvent(EV_EH_EXAMPLE_COMPONENT_REQUEST_ON, "kOn");

    m_cmExtIf->setExpectedEvent(EV_CM_ERROR_COMPONENT_STATE_CHANGE_FAILED, "");
    m_eh->acceptEvent(requestEvent, "ExampleComponent;kOn;1");

    EXPECT_TRUE(m_cmExtIf->waitForResponse());
}

static const request_setstate_fail g_fail_values[] = {EV_EH_REQUEST_COMPONENT_STATE_REJECTED,
                                                      EV_EH_REQUEST_COMPONENT_STATE_GENERAL_ERROR,
                                                      EV_EH_REQUEST_COMPONENT_STATE_INVALID};

INSTANTIATE_TEST_SUITE_P(test_parameter, CM_CT_Test_StateFail_Parameterized, ::testing::ValuesIn(g_fail_values));
