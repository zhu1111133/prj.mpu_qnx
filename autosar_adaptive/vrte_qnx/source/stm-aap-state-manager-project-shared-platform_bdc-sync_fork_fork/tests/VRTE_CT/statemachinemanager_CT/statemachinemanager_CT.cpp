//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      tests/VRTE_CT/statemachinemanager_CT/statemachinemanager_CT.cpp
/// @brief     Component tests for CStateMachineManagerProject class
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#include <gtest/gtest.h>

#include "ara/core/instance_specifier.h"
ara::core::StringView psp_portInstancePath("rb_stm/RootSwComponentPrototype_stm/SwComponentPrototype_stm_phm/pSP_Port");
ara::core::InstanceSpecifier psp_portInstance = ara::core::InstanceSpecifier::Create(psp_portInstancePath).Value();

#define protected public
#include "bosch/vrte/stm/smm/statemachinemanagerproject.hpp"
#undef protected
#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/fgm/functiongroupmanagerproject.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginmanager.hpp"
#include "bosch/vrte/stm/timeoutmain.hpp"
#include "phm/phmrecoveryaction/phmrecoveryaction.cpp"

// Mocks
#include "ara/core/initialization.h"
#include "ara/core/promise.h"
#include "ara/exec/mock_istateclient.hpp"
#include "ara/phm/MockRecoveryAction.hpp"
#include "bosch/vrte/stm/ecucfg/mock_ciconfigmanager.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "mockcommonextif.hpp"
#include <thread>

using namespace bosch::vrte::stm;

using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::InvokeWithoutArgs;
using ::testing::Return;
using ::testing::SetArgReferee;

auto setStateClientSuccess()
{
    ara::core::Promise<void> p;
    ara::core::Future<void>  future = p.get_future();
    p.set_value();
    return future;
}

/// @brief Dummy for SMS (StateMachineService) interface plugin.
/// It will always respond to EV_EH_SET_SM_SERVICE_INSTANCE with EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS
class CStateMachineServiceDummy : public eh::CIExternalInterface
{
public:
    CStateMachineServiceDummy(eh::CIEventHandler& f_eh)
        : m_eh(f_eh)
    {
        m_eh.intRegisterAtEventHandler(*this, "SMS", false);
    }

    ~CStateMachineServiceDummy()
    {
        m_eh.intRemoveClientAtEventHandler(*this, "SMS", false);
    }

    void acceptEventFromEh(const uint64_t f_event, const String& f_data) override
    {
        switch (f_event)
        {
        case EV_EH_SET_SM_SERVICE_INSTANCE:
        {
            // @todo: Test a negative response
            m_eh.acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS, f_data);
        }
        break;

        case EV_SMM_UPDATE_SESSION_ACTIVE:
        {
            m_eh.acceptEvent(EV_EH_UPDATE_SESSION_ACTIVE_OK, f_data);
        }
        break;

        default:
            break;  // noop
        }
    }

private:
    eh::CIEventHandler& m_eh;
};

/// @brief Dummy for NetworkState plugin.
/// It will automatically respond to EV_NM_SET_NMH_STATE with EV_NM_SET_NMH_STATE_SUCCESS or EV_NM_SET_NMH_STATE_FAILED
class NetworkStateProxyImplDummy : public eh::CIExternalInterface
{
public:
    NetworkStateProxyImplDummy(eh::CIEventHandler& f_eh)
        : m_eh(f_eh)
    {
        m_eh.intRegisterAtEventHandler(*this, "SMS", false);
    }

    ~NetworkStateProxyImplDummy()
    {
        m_eh.intRemoveClientAtEventHandler(*this, "SMS", false);
    }

    void acceptEventFromEh(const uint64_t f_event, const String& f_data) override
    {
        switch (f_event)
        {
        case EV_NM_SET_NMH_STATE:
        {
            if( m_answerSuccessful )
            {
                m_eh.acceptEvent(EV_NM_SET_NMH_STATE_SUCCESS, f_data);
            }
            else 
            {
                m_eh.acceptEvent(EV_NM_SET_NMH_STATE_FAILED, f_data);
            }
        }
        break;

        default:
            break;  // noop
        }
    }

    /// @brief if true then automatic answer is EV_NM_SET_NMH_STATE_SUCCESS otherwise EV_NM_SET_NMH_STATE_FAILED
    bool m_answerSuccessful = true; 

private:
    eh::CIEventHandler& m_eh;
};

class CStateMachineManagerProject_Test : public StateManagementTest
{
public:
    CStateMachineManagerProject_Test()
        : m_eventNames(g_eventNameMap)
    {
    }

    void SetUp() override
    {
        auto res = ara::core::Initialize();
        bosch::vrte::stm::CTimeoutMain::init("main", "timeoutThreadMain");

        // -------- Create components ------------
        // Mock the state client and recovery action.
        ara::exec::mockStateClient = new ara::exec::MockIStateClient();
        m_ecucfg.reloadEcuCfg();
        m_commonExtIf = std::make_shared<MockCommonExternalInterface>();
        m_plugins.loadPluginStatic(m_commonExtIf);
        m_eh = std::make_shared<eh::CEventHandlerProject>(m_plugins, m_ecucfg, m_eventNames, m_persistency);
        // Create Dummy SMS
        m_stateMachineServiceIfDummy = std::make_shared<CStateMachineServiceDummy>(*m_eh);
        m_networkStateProxyImplDummy = std::make_shared<NetworkStateProxyImplDummy>(*m_eh);
        m_fgm                        = std::make_shared<fgm::CFunctionGroupManagerProject>(*m_eh, m_ecucfg, "FGM");
        m_smm                        = std::make_shared<smm::CStateMachineManagerProject>(*m_eh, m_ecucfg, m_persistency, "SMM");

        // -------- Register components ------------
        m_commonExtIf->registerAtEH(m_eh, "COMMON_EXT_IF", false);
        m_eh->registerClient(m_fgm.get(), m_fgm->getSubsystemName(), false);
        m_eh->registerClient(m_smm.get(), m_smm->getSubsystemName(), false);

        // next step has to be selected by each test: either normal startup or update_session startup
    }

    void TearDown() override
    {
        m_eh->stop();
        m_eh->intRemoveClientAtEventHandler(*m_commonExtIf, "COMMON_EXT_IF", false);
        m_stateMachineServiceIfDummy.reset();
        m_networkStateProxyImplDummy.reset();
        m_commonExtIf.reset();
        m_fgm.reset();
        m_smm.reset();

        if (ara::exec::mockStateClient)
        {
            delete ara::exec::mockStateClient;
            ara::exec::mockStateClient = nullptr;
        }
        bosch::vrte::stm::CTimeoutMain::finish();
    }

    void normalStartUp()
    {
        // -------- Run components ------------
        m_eh->run();
        m_eh->runExternalInterfaces();
        
        // ensuring that any SetState is successful
        EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
            .WillRepeatedly(::testing::InvokeWithoutArgs(setStateClientSuccess));
        // ensuring MachineFG::Startup is reached
        EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
            .WillRepeatedly(Invoke(setStateClientSuccess));
        m_fgm->run();

        EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, isInitializedSuccess()).WillOnce(Return(true));
        EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, readFromFile(_, _))
                                        .WillOnce(DoAll(SetArgReferee<1>("false"), Return(true)));  // persistency works, update_session = false
                
        // adding important events during startup
        m_commonExtIf->setExpectedEvent(EV_EH_SM_STATE_NOTIFICATION, "Controller;kInTransition");
        m_commonExtIf->setExpectedEvent(EV_EH_SM_STATE_NOTIFICATION, "Agent_01;S_On");
        m_commonExtIf->setExpectedEvent(EV_EH_SM_STATE_NOTIFICATION, "Agent_02;S_On");
        m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_SUCCESS, "60000;kFullCom");
        m_commonExtIf->setExpectedEvent(EV_SMM_SM_STARTUP_FINISHED);
        m_smm->run();

        
        EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {}));

        // Check that Controller is in Startup state
        auto stateMachine_it = m_smm->m_stateMachines.find("Controller");
        EXPECT_TRUE(stateMachine_it != m_smm->m_stateMachines.end());
        auto stateMachine = stateMachine_it->second.first;
        EXPECT_TRUE(stateMachine->m_currentState == "S_Startup");
        EXPECT_TRUE(stateMachine->m_controllerInitialized);
    }

    void updatesessionStartUp()
    {
        // -------- Run components ------------
        m_eh->run();
        m_eh->runExternalInterfaces();

        // ensuring MachineFG::Startup is reached
        EXPECT_CALL(*ara::exec::mockStateClient, GetInitialMachineStateTransitionResult())
            .WillRepeatedly(Invoke(setStateClientSuccess));

        m_fgm->run();

        EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, isInitializedSuccess()).WillOnce(Return(true));
        EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, readFromFile(_, _))
                                        .WillOnce(DoAll(SetArgReferee<1>("true"), Return(true)));  // persistency works, update_session = true
        
        // ensuring that any SetState is successful
        EXPECT_CALL(*ara::exec::mockStateClient, SetState(_))
            .WillRepeatedly(::testing::InvokeWithoutArgs(setStateClientSuccess));
        m_commonExtIf->setExpectedEvent(EV_EH_SM_STATE_NOTIFICATION, "Controller;kInTransition");
        m_commonExtIf->setExpectedEvent(EV_EH_SM_STATE_NOTIFICATION, "Agent_01;S_On");
        m_commonExtIf->setExpectedEvent(EV_EH_SM_STATE_NOTIFICATION, "Agent_02;S_On");
        m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE, "60000;kFullCom");
        m_commonExtIf->setExpectedEvent(EV_SMM_SM_STARTUP_FINISHED);
        m_smm->run();
        EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {}));

        // Check that Controller is in Startup state, since referenced by ContinueUpdate
        auto stateMachine_it = m_smm->m_stateMachines.find("Controller");
        EXPECT_TRUE(stateMachine_it != m_smm->m_stateMachines.end());
        auto stateMachine = stateMachine_it->second.first;
        EXPECT_TRUE(stateMachine->m_currentState == "S_Startup");
        EXPECT_TRUE(stateMachine->m_controllerInitialized);

        // Check that upateActive is true
        EXPECT_TRUE(m_smm->m_updateActive);
    }

protected:
    std::shared_ptr<eh::CEventHandlerProject>          m_eh;
    std::shared_ptr<MockCommonExternalInterface>       m_commonExtIf;
    ecucfg::CConfigManagerProject                      m_ecucfg;
    pluginmanager::CPluginManager                      m_plugins;
    eh::CEventNames                                    m_eventNames;
    persistency::CIPersistencyHandlerMockDelegate      m_persistency;
    std::shared_ptr<smm::CStateMachineManagerProject>  m_smm;
    std::shared_ptr<fgm::CFunctionGroupManagerProject> m_fgm;
    std::shared_ptr<CStateMachineServiceDummy>         m_stateMachineServiceIfDummy;
    std::shared_ptr<NetworkStateProxyImplDummy>        m_networkStateProxyImplDummy;
};

/// <dt>Description</dt><dd> Find the Controller state machine and verify if it was initialized successfully</dd>
/// <dt>Expected result</dt><dd> Controller current state is set to S_Startup</dd>
TEST_F(CStateMachineManagerProject_Test, stateMachineManagerStartup)
{
    normalStartUp();

    // Check that Controller was initialized successfuly
    auto stateMachine_it = m_smm->m_stateMachines.find("Controller");
    EXPECT_TRUE(stateMachine_it != m_smm->m_stateMachines.end());
    auto stateMachine = stateMachine_it->second.first;
    EXPECT_TRUE(stateMachine->m_currentState == "S_Startup");
    EXPECT_TRUE(stateMachine->m_controllerInitialized);
}

/// <dt>Description</dt><dd> Verify negative scenarios of state machine manager</dd>
/// <dt>Expected result</dt><dd>Appropriate error code events are sent</dd>
TEST_F(CStateMachineManagerProject_Test, stateMachineManagerErrorCodes)
{
    normalStartUp();

    m_commonExtIf->setExpectedEvent(EV_EH_SET_SM_STATE_INVALID_VALUE, "InvalidMachine;101");
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] { m_smm->setSmState("InvalidMachine", "101"); }));

    m_commonExtIf->setExpectedEvent(EV_EH_SET_SM_STATE_INVALID_VALUE, "Controller;999");
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] { m_smm->setSmState("Controller", "999"); }));

    m_commonExtIf->setExpectedEvent(EV_EH_SET_SM_STATE_TRANSITION_NOT_ALLOWED, "Controller;103");
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] { m_smm->setSmState("Controller", "103"); }));

    // force failed response from dummy NetworkState
    m_networkStateProxyImplDummy->m_answerSuccessful = false;

    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE, "60000;kNoCom");
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_FAILED, "60000;kNoCom");
    m_commonExtIf->setExpectedEvent(EV_EH_SET_SM_STATE_TRANSITION_FAILED, "Controller;100");
    m_smm->setSmState("Controller", "100");
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {}));
}

/// <dt>Description</dt><dd>Verify transition canceled scenario</dd>
/// <dt>Expected result</dt><dd>Transition gets canceled and the second request is processed successfuly</dd>
TEST_F(CStateMachineManagerProject_Test, stateMachineManagerTransitionCanceled)
{
    normalStartUp();

    m_commonExtIf->setExpectedEvent(EV_EH_SET_SM_STATE_CANCELED, "Controller;100");
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "MachineFG;Startup");
    // after cancel happens, the transition to S_Agents_Off should happen
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_SUCCESS, "60000;kNoCom");
    m_commonExtIf->setExpectedEvent(EV_EH_SM_STATE_NOTIFICATION, "Controller;S_Agents_Off");

    m_smm->setSmState("Controller", "100");
    m_smm->setSmState("Controller", "100");

    auto stateMachine_it = m_smm->m_stateMachines.find("Controller");
    EXPECT_TRUE(stateMachine_it != m_smm->m_stateMachines.end());
    auto stateMachine = stateMachine_it->second.first;
    EXPECT_TRUE(stateMachine->m_currentState == "S_Startup");


    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {}));

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    // Check that Controller was changed state successfully
    EXPECT_TRUE(stateMachine->m_currentState == "S_Agents_Off");
}

/// <dt>Description</dt><dd>Verify transition error recovery scenario</dd>
/// <dt>Expected result</dt><dd>Error recovery succeeds upon getting the event for error recovery for a FG that is
/// configured within a state machine.</dd>
TEST_F(CStateMachineManagerProject_Test, stateMachineErrorRecovery)
{
    normalStartUp();

    m_commonExtIf->setExpectedEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT_SUCCESS, "DefaultFG;1");
    EXPECT_TRUE(
        m_commonExtIf->waitForResponse([this] { m_eh->acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT, "DefaultFG;1"); }));

    // Check that Controller was changed state successfuly
    auto stateMachine_it = m_smm->m_stateMachines.find("Agent_01");
    EXPECT_TRUE(stateMachine_it != m_smm->m_stateMachines.end());
    auto stateMachine = stateMachine_it->second.first;
    EXPECT_TRUE(stateMachine->m_currentState == "S_Off");
}

TEST_F(CStateMachineManagerProject_Test, stateMachineErrorRecoveryWrongFG)
{
    normalStartUp();

    // Alive supervision is working since there is no problem yet
    EXPECT_TRUE(m_smm->m_sendAliveTokenResponse);

    // Expect that if a wrong fg will ever come, it is handled
    m_commonExtIf->setExpectedEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED, "WrongFG;1");
    EXPECT_TRUE(
        m_commonExtIf->waitForResponse([this] { m_eh->acceptEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT, "WrongFG;1"); }));

    // Check that alive supervision stopped due to a wrong fg being sent by PHM
    EXPECT_FALSE(m_smm->m_sendAliveTokenResponse);
}

TEST_F(CStateMachineManagerProject_Test, stateMachineErrorRecoveryWrongFGExpectPhmToGetResponse)
{
    normalStartUp();

    std::shared_ptr<ara::phm::MockRecoveryAction> m_recoveryAction =
        std::make_shared<ara::phm::MockRecoveryAction>(psp_portInstance);
    eh::CPhmRecoveryAction phmRecoveryAction(psp_portInstance, *m_eh, m_ecucfg);

    auto                           fg      = ara::exec::FunctionGroup::Create("TestFG");
    ara::exec::ExecutionError      errCode = 1U;
    ara::exec::ExecutionErrorEvent errEvent{errCode, std::move(fg).Value()};

    m_commonExtIf->setExpectedEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT, "WrongFG;1");
    m_commonExtIf->setExpectedEvent(EV_EH_SET_SM_EXEC_ERROR_EVENT_FAILED, "WrongFG;1");
    auto resultFuture = phmRecoveryAction.RecoveryHandlerAsync(errEvent, ara::phm::TypeOfSupervision::AliveSupervision);
}

/// <dt>Description</dt><dd>Verify NM network state change</dd>
/// <dt>Expected result</dt><dd> SMM is able to trigger a network state change</dd>
TEST_F(CStateMachineManagerProject_Test, stateMachineManagerNetworkStateChange)
{
    normalStartUp();

    // Check that Controller was initialized successfuly
    auto stateMachine_it = m_smm->m_stateMachines.find("Controller");
    EXPECT_TRUE(stateMachine_it != m_smm->m_stateMachines.end());
    auto stateMachine = stateMachine_it->second.first;
    EXPECT_TRUE(stateMachine->m_currentState == "S_Startup");
    EXPECT_TRUE(stateMachine->m_controllerInitialized);

    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE, "60000;kNoCom");
    m_commonExtIf->setExpectedEvent(EV_EH_SM_STATE_NOTIFICATION, "Controller;S_Agents_Off");
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_SUCCESS, "60000;kNoCom");
    m_smm->setSmState("Controller", "100");
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {}));
    EXPECT_TRUE(stateMachine->m_currentState == "S_Agents_Off");

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE, "60000;kFullCom");
    m_commonExtIf->setExpectedEvent(EV_EH_SM_STATE_NOTIFICATION, "Controller;S_Full");
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_SUCCESS, "60000;kFullCom");
    m_smm->setSmState("Controller", "101");
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {}));

    EXPECT_TRUE(stateMachine->m_currentState == "S_Full");
}

/// <dt>Description</dt><dd>SMS error codes when NM event is handled</dd>
/// <dt>Expected result</dt><dd> SMM is not broadcasting SMS error codes when we handle an NM notification</dd>
TEST_F(CStateMachineManagerProject_Test, stateMachineManagerNetworkStateChangeErrorCodes)
{
    normalStartUp();

    // Check that Controller was initialized successfuly
    auto stateMachine_it = m_smm->m_stateMachines.find("Controller");
    EXPECT_TRUE(stateMachine_it != m_smm->m_stateMachines.end());
    auto stateMachine = stateMachine_it->second.first;
    EXPECT_TRUE(stateMachine->m_currentState == "S_Startup");
    m_smm->setSmState("Agent_02", "NM_NetworkHandle_PN1/noCom");
    EXPECT_TRUE(stateMachine->m_currentState == "S_Startup");
    m_smm->setSmState("Controller", "NM_NetworkHandle_PN1/fullCom");
    EXPECT_TRUE(stateMachine->m_currentState == "S_Startup");
}

// ------ UpdateRequest tests
// NOTE: the rest of the tests are located in tests/VRTE_CT/sota_CT/sota_CT.cpp


/// <dt>Description</dt><dd> Find the Controller state machine and verify if it was initialized successfully in update session mode</dd>
/// <dt>Expected result</dt><dd> Controller current state is set to S_ContinueUpdate</dd>
TEST_F(CStateMachineManagerProject_Test, stateMachineManagerContinueUpdate)
{
    updatesessionStartUp();

    // Check that Controller was initialized successfuly. ContinueUpdate attribute points to S_Startup
    auto stateMachine_it = m_smm->m_stateMachines.find("Controller");
    EXPECT_TRUE(stateMachine_it != m_smm->m_stateMachines.end());
    auto stateMachine = stateMachine_it->second.first;
    EXPECT_TRUE(stateMachine->m_currentState == "S_Startup");
    EXPECT_TRUE(stateMachine->m_controllerInitialized);
}


/// <dt>Description</dt><dd> SMM receives PrepareUpdate call from UpdateRequest plugin</dd>
/// <dt>Expected result</dt><dd> SMM transits all impactedByUpdate StateMachines to state marked as PrepareUpdate</dd>
TEST_F(CStateMachineManagerProject_Test, stateMachineManagerPrepareUpdate)
{
    updatesessionStartUp();

    // Check that Agent_01 is in state S_On (marked via InitialMode)
    auto stateMachine_it = m_smm->m_stateMachines.find("Agent_01");
    EXPECT_TRUE(stateMachine_it != m_smm->m_stateMachines.end());
    auto stateMachine = stateMachine_it->second.first;
    EXPECT_TRUE(stateMachine->m_currentState == "S_On");
    
    // Testing only "update of Agent01" and not from complete SwCluster, since the configuration has only 1 SwCluster.
    String fgNames{"DefaultFG,PlatformFG"}; 
    m_eh->acceptEvent(EV_EH_PREPARE_UPDATE, fgNames);

    m_commonExtIf->setExpectedEvent(EV_EH_PREPARE_UPDATE_SUCCESS);
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }));

    // Check that Agent_01 is in state S_Off (marked via PrepareUpdate)
    EXPECT_TRUE(stateMachine->m_currentState == "S_Off");
}

/// <dt>Description</dt><dd> SMM receives VerifyUpdate call from UpdateRequest plugin</dd>
/// <dt>Expected result</dt><dd> SMM transits all impactedByUpdate StateMachines to state marked as VerifyUpdate</dd>
TEST_F(CStateMachineManagerProject_Test, stateMachineManagerVerifyUpdate)
{
    updatesessionStartUp();

    // Check that Agent_01 is in state S_On (marked via InitialMode)
    auto stateMachine_it = m_smm->m_stateMachines.find("Agent_01");
    EXPECT_TRUE(stateMachine_it != m_smm->m_stateMachines.end());
    auto stateMachine = stateMachine_it->second.first;
    EXPECT_TRUE(stateMachine->m_currentState == "S_On");
    
    // Testing only "update of Agent01" and not from complete SwCluster, since the configuration has only 1 SwCluster.
    String fgNames{"DefaultFG,PlatformFG"};
    m_eh->acceptEvent(EV_EH_VERIFY_UPDATE, fgNames);

    m_commonExtIf->setExpectedEvent(EV_EH_VERIFY_UPDATE_SUCCESS);
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }));

    // Check that Agent_01 is in state S_On (marked via VerifyUpdate)
    EXPECT_TRUE(stateMachine->m_currentState == "S_On");
}

/// <dt>Description</dt><dd> SMM receives PrepareRollback call from UpdateRequest plugin</dd>
/// <dt>Expected result</dt><dd> SMM transits all impactedByUpdate StateMachines to state marked as PrepareRollback</dd>
TEST_F(CStateMachineManagerProject_Test, stateMachineManagerPrepareRollback)
{
    updatesessionStartUp();

    // Check that Agent_01 is in state S_On (marked via InitialMode)
    auto stateMachine_it = m_smm->m_stateMachines.find("Agent_01");
    EXPECT_TRUE(stateMachine_it != m_smm->m_stateMachines.end());
    auto stateMachine = stateMachine_it->second.first;
    EXPECT_TRUE(stateMachine->m_currentState == "S_On");
    
    // Testing only "update of Agent01" and not from complete SwCluster, since the configuration has only 1 SwCluster.
    String fgNames{"DefaultFG,PlatformFG"};
    m_eh->acceptEvent(EV_EH_PREPARE_ROLLBACK, fgNames);

    m_commonExtIf->setExpectedEvent(EV_EH_PREPARE_ROLLBACK_SUCCESS);
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }));

    // Check that Agent_01 is in state S_Off (marked via PrepareRollback)
    EXPECT_TRUE(stateMachine->m_currentState == "S_Off");
}

/// <dt>Description</dt><dd> SMM receives ResetMachine call from UpdateRequest plugin</dd>
/// <dt>Expected result</dt><dd> SMM transits the Controller to state marked as RestartState</dd>
TEST_F(CStateMachineManagerProject_Test, stateMachineManagerResetMachine)
{
    updatesessionStartUp();

    // Check that Agent_01 is in state S_On (marked via InitialMode)
    auto stateMachine_it_agent1 = m_smm->m_stateMachines.find("Agent_01");
    EXPECT_TRUE(stateMachine_it_agent1 != m_smm->m_stateMachines.end());
    auto stateMachine_agent1 = stateMachine_it_agent1->second.first;
    EXPECT_TRUE(stateMachine_agent1->m_currentState == "S_On");
    
    // UCM requesting ResetMachine. The Controller should go to S_Restart (marked as RestartState)
    m_eh->acceptEvent(EV_EH_RESET_MACHINE);

    // all Agents and PNs should be shutdown
    m_commonExtIf->setExpectedEvent(EV_EH_SM_STATE_NOTIFICATION, "Agent_01;S_Off");
    m_commonExtIf->setExpectedEvent(EV_EH_SM_STATE_NOTIFICATION, "Agent_02;S_Off");
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_SUCCESS, "60000;kNoCom");
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {}));

    // MachineFG::Restart should be reached
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "MachineFG;Restart");
    // MachineFG::RestartOS should be reached
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "MachineFG;RestartOS");
    m_commonExtIf->setExpectedEvent(EV_EH_SM_STATE_NOTIFICATION, "Controller;S_Restart");
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {}));


    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    // Check that Agent_01 is in state S_Off (marked via FinalMode)
    EXPECT_TRUE(stateMachine_agent1->m_currentState == "S_Off");

    // Check that Controller is in state S_Restart (marked via RestartState)
    auto stateMachine_it_controller = m_smm->m_stateMachines.find("Controller");
    EXPECT_TRUE(stateMachine_it_controller != m_smm->m_stateMachines.end());
    auto stateMachine_controller = stateMachine_it_controller->second.first;
    EXPECT_TRUE(stateMachine_controller->m_currentState == "S_Restart");
}

/// <dt>Description</dt><dd> SMM receives StopUpdateSession call from UpdateRequest plugin</dd>
/// <dt>Expected result</dt><dd> SMM transits the Controller to state marked as AfterUpdate</dd>
TEST_F(CStateMachineManagerProject_Test, stateMachineManagerStopUpdateSession)
{
    updatesessionStartUp();

    // Check that Agent_01 is in state S_On (marked via InitialMode)
    auto stateMachine_it_agent1 = m_smm->m_stateMachines.find("Agent_01");
    EXPECT_TRUE(stateMachine_it_agent1 != m_smm->m_stateMachines.end());
    auto stateMachine_agent1 = stateMachine_it_agent1->second.first;
    EXPECT_TRUE(stateMachine_agent1->m_currentState == "S_On");
    
    // UCM requesting StopUpdateSession. The Controller should go to S_Full (marked as AfterUpdate)
    m_eh->acceptEvent(EV_EH_STOP_UPDATE);

    // MachineFG::Startup should be reached 
    m_commonExtIf->setExpectedEvent(EV_EH_STOP_UPDATE_SUCCESS);
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "MachineFG;Startup");
    // all Agents and PNs should be started
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_SUCCESS, "60000;kFullCom");
    //Controller transition done
    m_commonExtIf->setExpectedEvent(EV_EH_SM_STATE_NOTIFICATION, "Controller;S_Full");
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {}));

    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    // Check that Agent_01 is in state S_On (marked via InitialMode)
    EXPECT_TRUE(stateMachine_agent1->m_currentState == "S_On");

    // Check that Controller is in state S_Full (marked via AfterUpdate)
    auto stateMachine_it_controller = m_smm->m_stateMachines.find("Controller");
    EXPECT_TRUE(stateMachine_it_controller != m_smm->m_stateMachines.end());
    auto stateMachine_controller = stateMachine_it_controller->second.first;
    EXPECT_TRUE(stateMachine_controller->m_currentState == "S_Full");

    // Check that upateActive is false
    EXPECT_FALSE(m_smm->m_updateActive);
}

/// <dt>Description</dt><dd> SMM receives RequestUpdateSession call from UpdateRequest plugin</dd>
/// <dt>Expected result</dt><dd> SMM enters in update session mode protecting Controller against shutdown</dd>
TEST_F(CStateMachineManagerProject_Test, stateMachineManagerRequestUpdateSession)
{
    normalStartUp();

    // UCM notifying that RequestUpdateSession was granted. 
    //      The Controller should remain in same state, but enter in an update mode
    m_eh->acceptEvent(EV_EH_NOTIFY_UPDATE_SESSION_GRANTED);

    // MachineFG::Startup should be reached 
    m_commonExtIf->setExpectedEvent(EV_SMM_NOTIFY_UPDATE_SESSION_GRANTED_OK);
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {}));

    // Check that Controller remains in S_Startup
    auto stateMachine_it_controller = m_smm->m_stateMachines.find("Controller");
    EXPECT_TRUE(stateMachine_it_controller != m_smm->m_stateMachines.end());
    auto stateMachine_controller = stateMachine_it_controller->second.first;
    EXPECT_TRUE(stateMachine_controller->m_currentState == "S_Startup");

    // Check that upateActive is true
    EXPECT_TRUE(m_smm->m_updateActive);

    // ---------- testing that request to shutdown is blocked
    m_commonExtIf->setExpectedEvent(EV_EH_SET_SM_UPDATE_IN_PROGRESS, "Controller;107");
    m_smm->setSmState("Controller", "107");
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {}));

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    EXPECT_TRUE(stateMachine_controller->m_currentState == "S_Startup");

    // ---------- testing that request to non-shutdown/non-restart states are possible
    // transition from S_Startup to S_Full
    m_smm->setSmState("Controller", "101");
    m_commonExtIf->setExpectedEvent(EV_FGM_SET_FG_STATE_SUCCESS, "MachineFG;Startup");
    // all Agents and PNs should be started
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE, "60000;kFullCom");
    m_commonExtIf->setExpectedEvent(EV_NM_SET_NMH_STATE_SUCCESS, "60000;kFullCom");
    m_commonExtIf->setExpectedEvent(EV_EH_SM_STATE_NOTIFICATION, "Controller;S_Full");
    EXPECT_TRUE(m_commonExtIf->waitForResponse([this] {
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }));

    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    EXPECT_TRUE(stateMachine_controller->m_currentState == "S_Full");

    // Check that upateActive is still true
    EXPECT_TRUE(m_smm->m_updateActive);
}
