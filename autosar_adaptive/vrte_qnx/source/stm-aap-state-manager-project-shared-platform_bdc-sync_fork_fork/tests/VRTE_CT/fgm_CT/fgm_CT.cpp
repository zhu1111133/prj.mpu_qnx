//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/fgm_CT/fgm_CT.cpp
/// @brief     Component tests for STM FGM functionality.
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Component test for the fgm functionality.</ts_dd>
#include <gtest/gtest.h>

#define private public
#define protected public
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"
#undef protected
#undef public

// stm_generic
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"

// stm_project
#ifdef CM_ACTIVATED
#include "bosch/vrte/stm/cm/componentmanagerpluginversion.hpp"
#include "bosch/vrte/stm/cm/componentmanagerproject.hpp"
#include "cm/fsmexamplecomponent/fsmexamplecomponentimpl.hpp"
#include "cm/lookupdefault/lookupdefaultimpl.hpp"
#endif

#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/processconfig.hpp"

// Mocks
#include "ara/core/initialization.h"
#include "ara/exec/mock_istateclient.hpp"
#include "ara/per/mock_persistency.hpp"
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "mockcommonextif.hpp"

#include <ara/core/future.h>
#include <ara/core/promise.h>

#include <cstdio>  // std::rename

// Includes for ::stat()
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>

#include <chrono>
#include <stack>
#include <thread>

using namespace bosch::vrte::stm;
using ::testing::_;
using ::testing::AnyNumber;
using ::testing::Invoke;
using ::testing::Mock;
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
class FGM_CT_Test : public StateManagementTest
{
protected:
    /// @brief FG configuration
    ///
    /// This struct contains the name of the plugin
    /// as well as the filenames of the FSM and ExtIf plugins.
    struct FGData
    {
        String                    fsmPluginName;
        ecucfg::FunctionGroupInfo config;
    };

    /// @brief Map plugin data to short plugin names used in test parameters.
    Map<String, FGData> m_fgMap;

public:
    FGM_CT_Test()
        : m_eventNames(g_eventNameMap)
    {
        m_fgMap = {{"DefaultFG",
                    {"DefaultFG",
                     {"DefaultFG", "/DefaultFG", "Off", {"Off", "On", "Calibrate", "Verify", "ErrorState"}, true}}},
                   {"MachineFG",
                    {"MachineFG",
                     {"MachineFG",
                      "/MachineFG",
                      "Startup",
                      {"Off", "Restart", "RestartOS", "Shutdown", "ShutdownOS", "Startup"},
                      true}}},
                   {"updatefg", {"UpdateFG", {"updatefg", "/updatefg", "Off", {"Off", "On"}, true}}},
                   {"PlatformFG",
                    {"PlatformFG", {"PlatformFG", "/PlatformFG", "Off", {"Off", "On", "Verify", "ErrorState"}, true}}}};
    }

    void createSubComponents()
    {
        // ECUcfg mock returns configuration for all currently installed plugins.
        // (Those that do not have "deleted-" in their filename.)
        EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getFGDataInfoList()).WillRepeatedly(Invoke([this]() {
            Vector<ecucfg::FunctionGroupInfo> ret;

            for (const auto& fg : m_fgMap)
            {
                ret.push_back(fg.second.config);
            }

            return ret;
        }));

        m_plugins = std::make_shared<pluginmanager::CPluginManager>();
#ifdef CM_ACTIVATED
        // Component FSM Plugins
        m_plugins->loadPluginStatic(std::make_shared<cm::CFsmExampleComponent>());
        m_plugins->loadPluginStatic(std::make_shared<cm::CLookUpDefaultImpl>());
#endif

        const char* envPluginsPath = ::getenv("LOAD_STM_PLUGINS_PATH");
        EXPECT_TRUE(envPluginsPath);
        if (envPluginsPath)
        {
            m_pluginsDir = envPluginsPath;
            m_plugins->load(m_pluginsDir);
        }

        m_commonExtIf = std::make_shared<MockCommonExternalInterface>();
        m_plugins->loadPluginStatic(m_commonExtIf);

        EXPECT_CALL(*ecucfg::mockCIConfigManagerPtr, getDuration(String(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME), _))
            .WillRepeatedly(Return(ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE));
        m_eh = std::make_shared<eh::CEventHandlerProject>(*m_plugins, m_config, m_eventNames, m_persistency);
        m_commonExtIf->registerAtEH(m_eh, "COMMON_EXT_IF", false);

#ifdef CM_ACTIVATED
        m_cm = std::make_shared<cm::CComponentManagerProject>(*m_eh, *m_plugins, m_config, "CM");
#endif
        m_fgm = std::make_shared<fgm::CFunctionGroupManagerProject>(*m_eh, m_config, "FGM");

#ifdef CM_ACTIVATED
        m_eh->registerClient(m_cm.get(), m_cm->getSubsystemName(), false);
#endif
        m_eh->registerClient(m_fgm.get(), m_fgm->getSubsystemName(), false);
    }

    void runSubComponents()
    {
        m_eh->run();
        m_eh->runExternalInterfaces();
#ifdef CM_ACTIVATED
        m_cm->run();
#endif
        m_fgm->run();
    }

    void TearDown() override
    {
        m_eh->stop();
        m_eh->destroyExternalInterfaces();
        m_fgm.reset();
#ifdef CM_ACTIVATED
        m_cm.reset();
#endif
        m_commonExtIf.reset();
        m_plugins.reset();
        m_eh.reset();

        if (ara::exec::mockStateClient)
        {
            Mock::VerifyAndClearExpectations(ara::exec::mockStateClient);
            delete ara::exec::mockStateClient;
            ara::exec::mockStateClient = nullptr;
        }

        StateManagementTest::TearDown();
    }

    void runCustomStartupScenario()
    {
        m_commonExtIf->setExpectedEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS);
        EXPECT_TRUE(m_commonExtIf->waitForResponse(
            [this] { m_eh->acceptEvent(EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT); }));

        m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "PlatformFG;On");
        EXPECT_TRUE(m_commonExtIf->waitForResponse([this] { m_eh->acceptEvent(EV_EH_SET_FG_STATE, "PlatformFG;On"); }));

        m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;On");
        EXPECT_TRUE(m_commonExtIf->waitForResponse([this] { m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;On"); }));
    }

protected:
    /// Plugin file library dir.
    String m_pluginsDir;

    std::set<String> m_addToEcuConfig;

    std::shared_ptr<pluginmanager::CPluginManager> m_plugins;
    eh::CEventNames                                m_eventNames;
    ecucfg::CIConfigManagerMockDelegate            m_config;
    persistency::CIPersistencyHandlerMockDelegate  m_persistency;
    std::shared_ptr<MockCommonExternalInterface>   m_commonExtIf;

    std::shared_ptr<eh::CEventHandlerProject> m_eh;
#ifdef CM_ACTIVATED
    std::shared_ptr<cm::CComponentManagerProject> m_cm;
#endif
    std::shared_ptr<fgm::CFunctionGroupManagerProject> m_fgm;
};

// Case : Verify the successful state transition of DefaultFG from On->Off->On
// Result: The EV_FGM_SET_FG_STATE_SUCCESS event and corresponding data are returned accordingly
TEST_F(FGM_CT_Test, Verify_Successful_TwoStateTransitions)
{
    ara::exec::mockStateClient = new ara::exec::MockIStateClient();
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
        .WillRepeatedly(::testing::InvokeWithoutArgs(setStateClientSuccess));
    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
        .WillRepeatedly(Invoke(setStateClientSuccess));

    createSubComponents();
    runSubComponents();
    runCustomStartupScenario();

    // Sleep to make sure current state is set to ON
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Off");
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] { m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;Off"); }));

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;On");
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] { m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;On"); }));
}

/// <dt>Description</dt><dd>Verify that new requests coming to FGM from SMM are processed by FGM.</dd>
/// <dt>Expected result</dt><dd>If the SetState operation is successful, a success response is correctly returned to the other components in STM, 
///                             indicating that the FG has changed its state.</dd>
TEST_F(FGM_CT_Test, Verify_StateTransition)
{
    ara::exec::mockStateClient = new ara::exec::MockIStateClient();
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
        .WillRepeatedly(::testing::InvokeWithoutArgs(setStateClientSuccess));
    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
        .WillRepeatedly(Invoke(setStateClientSuccess));

    createSubComponents();
    runSubComponents();
    runCustomStartupScenario();

    auto result = ara::core::Initialize();
    // Sleep to make sure current state is set to ON
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "MachineFG;Restart");
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] { m_eh->acceptEvent(EV_EH_SET_FG_STATE, "MachineFG;Restart"); }));

    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "DefaultFG;Off");
    EXPECT_TRUE(
        m_commonExtIf->waitForResponse([this] { m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;Off"); }));
}

/// <dt>Description</dt><dd>Verify the failed state transition of DefaultFG from On -> Off</dd>
/// <dt>Expected result</dt><dd>The EV_FGM_SET_FG_STATE_FAIL event and corresponding data are returned accordingly.
///                             calling "stateClientCallback" is not done because the error occurs during state transition, so that the GetExecutionError indicates an error
///                             </dd>
TEST_F(FGM_CT_Test, Verify_DefaultFG_Failed_StateTransition)
{
    Sequence seq;
    // First time : Expect SetState (DefaultFg, Off) fails
    ara::exec::mockStateClient = new ara::exec::MockIStateClient();
    EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
        .InSequence(seq)
        .WillOnce(::testing::InvokeWithoutArgs(setStateClientSuccess))
        .WillOnce(::testing::InvokeWithoutArgs(setStateClientSuccess))
        .WillOnce(::testing::InvokeWithoutArgs(setStateClientFail));

    EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
        .WillRepeatedly(Invoke(setStateClientSuccess));
    EXPECT_CALL(*ara::exec::mockStateClient, GetExecutionErrorWorks()).WillOnce(Return(true));

    createSubComponents();
    runSubComponents();
    runCustomStartupScenario();

    // Sleep to make sure current state is set to ON
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    // Default ExecutionError = 1
    m_commonExtIf->setExpectedEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT, "DefaultFG;1");
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_FAIL, "DefaultFG;Off");

    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {
        // Send trigger event DefaultFG from On to Off
        m_eh->acceptEvent(EV_EH_SET_FG_STATE, "DefaultFG;Off");
    }));
}
