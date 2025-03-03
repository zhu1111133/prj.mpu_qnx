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
/// @file      tests/VRTE_CT/sota_CT/sota_CT.cpp
/// @brief     Component tests for STM SOTA functionality.
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#include <gtest/gtest.h>

// Mocks
#include "ara/core/mock_future.hpp"
#include "ara/core/mock_promise.hpp"
#include "bosch/vrte/stm/ecucfg/mock_iconfigmanager.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "bosch/vrte/stm/pluginmanager/mock_ipluginmanager.hpp"

#define Promise Mock_PromiseDelegate
#define Future Mock_FutureDelegate
#define private public
#include "updateallowedinterfaceimpl.cpp"
#include "updaterequestinterfaceimpl.cpp"
#undef private
#undef Future
#undef Promise

// Tested units
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/eventhandlerproject.hpp"
#include "bosch/vrte/stm/eh/eventnames.hpp"
#include "bosch/vrte/stm/eventnamesgenerated.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

#define protected public
#include "bosch/vrte/stm/smm/statemachinemanagerproject.hpp"
#undef protected

#include "bosch/vrte/stm/stringutils.hpp"

#include <chrono>
#include <condition_variable>
#include <mutex>
#include <thread>

// SMM Configuration for the CT
#include "smm_configuration.hpp"

using namespace bosch::vrte::stm;

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::DoAll;
using ::testing::HasSubstr;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::SetArgReferee;

namespace ara
{
namespace core
{
CREATE_MOCK_INSTANCE_T(Mock_Promise,
                       Mock_PromiseDelegate,
                       sm::update_request::OutputRequestUpdateSession,
                       Mock_Promise_OutputRequestUpdateSession_t);
CREATE_MOCK_INSTANCE_T(Mock_Promise,
                       Mock_PromiseDelegate,
                       sm::update_request::OutputPrepareUpdate,
                       Mock_Promise_OutputPrepareUpdate_t);
CREATE_MOCK_INSTANCE_T(Mock_Promise,
                       Mock_PromiseDelegate,
                       sm::update_request::OutputVerifyUpdate,
                       Mock_Promise_OutputVerifyUpdate_t);
CREATE_MOCK_INSTANCE_T(Mock_Promise,
                       Mock_PromiseDelegate,
                       sm::update_request::OutputStopUpdateSession,
                       Mock_Promise_OutputStopUpdateSession_t);
CREATE_MOCK_INSTANCE_T(Mock_Promise,
                       Mock_PromiseDelegate,
                       sm::update_request::OutputResetMachine,
                       Mock_Promise_OutputResetMachine_t);
CREATE_MOCK_INSTANCE_T(Mock_Promise,
                       Mock_PromiseDelegate,
                       sm::update_request::OutputPrepareRollback,
                       Mock_Promise_OutputPrepareRollback_t);
CREATE_MOCK_INSTANCE_T(Mock_Promise, Mock_PromiseDelegate, ara::sm::UpdateAllowedType, Mock_Promise_UpdateAllowed_t);
}  // namespace core
}  // namespace ara

namespace ara
{
namespace sm
{
namespace skeleton
{
// Initialization of set-handler hook
UpdateAllowedSetHandler_t UpdateAllowedServiceSkeletonMock::m_updateAllowedGenericSetHandler{nullptr};
struct UpdateAllowedServiceSkeletonMock::UpdateReturn       UpdateAllowedServiceSkeletonMock::updateReturn;
struct UpdateAllowedServiceSkeletonMock::OfferServiceReturn UpdateAllowedServiceSkeletonMock::offerServiceReturn;

}  // namespace skeleton
}  // namespace sm
}  // namespace ara

/// @brief Dummy for CFunctionGroupManager
class CFunctionGroupManagerDummy : public fgm::CIFunctionGroupManager
{
public:
    CFunctionGroupManagerDummy(eh::CIEventHandler& f_eh)
        : m_eh(f_eh)
    {
    }

    void acceptEvent(const uint64_t f_event, const String& f_data) override
    {
        switch (f_event)
        {
        case EV_EH_SET_FG_STATE:
        {
            Vector<String> parts{SplitString(f_data, SEMICOLON_DELIMITER)};
            Vector<String> fgs{SplitString(parts[0], FUNCTION_GROUP_LIST_DELIMITER)};
            for (const auto& fg : fgs)
            {
                if (std::find(m_fgsToReject.begin(), m_fgsToReject.end(), fg) != m_fgsToReject.end())
                {
                    m_eh.acceptEvent(EV_FGM_SET_FG_STATE_FAIL,
                                     JoinStrings({fg, parts[1]}, FUNCTION_GROUP_STATE_ADD_DELIMITER));
                }
                else
                {
                    m_eh.acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS,
                                     JoinStrings({fg, parts[1]}, FUNCTION_GROUP_STATE_ADD_DELIMITER));
                }
            }
        }
        break;

        case EV_SM_GET_INITIAL_MACHINESTATE_TRANSITION_RESULT:
        {
            m_eh.acceptEvent(EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS);
            m_eh.acceptEvent(EV_FGM_SET_FG_STATE_SUCCESS,
                             JoinStrings({"MachineFG", "Startup"}, FUNCTION_GROUP_STATE_ADD_DELIMITER));
        }
        break;

        default:
            break;  // noop
        }
    }

    // List of function groups for which state changes shall be rejected.
    Vector<String> m_fgsToReject;

private:
    eh::CIEventHandler& m_eh;
};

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
            Vector<String> parts{SplitString(f_data, SEMICOLON_DELIMITER)};
            if (std::find(m_agentsToReject.begin(), m_agentsToReject.end(), parts[0]) != m_agentsToReject.end())
            {
                m_eh.acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_FAILED, f_data);
            }
            else
            {
                m_eh.acceptEvent(EV_EH_SET_SM_SERVICE_INSTANCE_SUCCESS, f_data);
            }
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

    // List of agents for which interface setup shall be rejected.
    Vector<String> m_agentsToReject;

    bool m_updateActive = false;

private:
    eh::CIEventHandler& m_eh;
};

/// @brief SOTA Test class
class Sota_Test : public StateManagementTest
{
public:
    Sota_Test()
        : m_eventNames(g_eventNameMap)
    {
    }

    void SetUp() override
    {
        EXPECT_CALL(*pluginmanager::g_mockCIPluginManager, getAll(_, _)).Times(AnyNumber());

        // Create EH
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getDuration(String(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME), _))
            .WillRepeatedly(Return(ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE));

        m_eh = std::make_shared<eh::CEventHandlerProject>(m_pluginsMock, m_configMock, m_eventNames, m_persistencyMock);

        // Create UpdateRequestIf
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager,
                    getDuration(String(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME), _))
            .WillOnce(Return(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_DEFAULT_VALUE));
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getDuration(String(ecucfg::STARTUP_TIMEOUT_PARAMETER_NAME), _))
            .WillOnce(Return(ecucfg::STARTUP_TIMEOUT_DEFAULT_VALUE));
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager,
                    getStmConfigParameter(_, String(ecucfg::REJECT_UPDATE_FG_LIST_PARAMETER_NAME),
                                          String(ecucfg::SHORTNAME_MACHINE),
                                          String(ecucfg::SHORTNAME_STM_MODULE_INSTANTIATION)))
            .WillOnce(Invoke([](String& rejectedFgs, const String&, const String&, const String&) {
                rejectedFgs = String("PlatformFG");
                return true;
            }));
        EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, isInitializedSuccess()).WillRepeatedly(Return(true));
        EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, readFromFile(_, _))
                                        .WillOnce(DoAll(SetArgReferee<1>("false"), Return(true)));  // persistency works, update_session = false

        m_updateRequestIf = std::make_shared<eh::CUpdateRequestSkeletonImpl>(*m_eh, m_configMock, m_persistencyMock);

        // Create UpdateAllowedIf
        m_updateAllowedIf = std::make_shared<eh::CUpdateAllowedSkeletonImpl>(*m_eh);

        // Create FGM
        m_fgmDummy = std::make_shared<CFunctionGroupManagerDummy>(*m_eh);

        // Create SMS
        m_stateMachineServiceIfDummy = std::make_shared<CStateMachineServiceDummy>(*m_eh);
    }

    void TearDown() override
    {
        m_eh->stop();
        m_eh->destroyExternalInterfaces();

        m_stateMachineServiceIfDummy.reset();
        m_fgmDummy.reset();
        m_smm.reset();
        m_updateAllowedIf.reset();
        m_updateRequestIf.reset();
        m_eh.reset();

        StateManagementTest::TearDown();
    }

protected:
    void startup(const SMMConfiguration& f_config)
    {
        // Create SMM
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineInfoList())
            .WillRepeatedly(Return(f_config.stateMachines));
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStateMachineActionItemList())
            .WillRepeatedly(Return(f_config.actionItemLists));
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getNmConfig()).WillRepeatedly(Return(nullptr));
        m_smm = std::make_shared<smm::CStateMachineManagerProject>(*m_eh, m_configMock, m_persistencyMock, String("SMM"));

        m_eh->registerClient(m_smm.get(), m_smm->getSubsystemName(), false);
        m_eh->registerClient(m_fgmDummy.get(), "FGM", false);

        EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, readFromFile(String(PER_KEY_UPDATE_SESSION), _))
            .WillRepeatedly(DoAll(SetArgReferee<1>(String(PER_VALUE_UPDATE_SESSION_INACTIVE)), Return(true)));

        static_cast<void>(m_eh->run());  // run() will fail, because not all subcomponents are registered. This is not
                                         // important for this test.
        m_smm->run();

        // Wait up to 60 seconds for startup to finish.
        for (int i = 0; i < 600; ++i)
        {
            if (m_updateRequestIf->m_state == eh::CUpdateRequestSkeletonImpl::State::StartupFinished)
            {
                break;
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        ASSERT_EQ(m_updateRequestIf->m_state, eh::CUpdateRequestSkeletonImpl::State::StartupFinished);
    }

    void startUpdateSession()
    {
        bool                    resultReceived = false;
        std::mutex              mutex;
        std::condition_variable condition;
        m_updateAllowedIf->m_updateAllowed = ara::sm::UpdateAllowedType::kUpdateAllowed;

        EXPECT_CALL(*ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputRequestUpdateSession>::mock,
                    set_value(ara::sm::update_request::OutputRequestUpdateSession{
                        eh::CUpdateRequestSkeletonImpl::STATUS_SUCCESS}))
            .WillOnce(Invoke([&]() {
                std::unique_lock<std::mutex> guard(mutex);
                resultReceived = true;
                condition.notify_one();
            }));
        EXPECT_CALL(*persistency::g_mockCIPersistencyHandler,
                    writeToFile(String(PER_KEY_UPDATE_SESSION), String(PER_VALUE_UPDATE_SESSION_ACTIVE)))
            .WillOnce(Return(true));
        EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, flush());

        static_cast<void>(m_updateRequestIf->RequestUpdateSession());

        std::unique_lock<std::mutex> guard(mutex);
        EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));
    }

    /// Mocks
    pluginmanager::CIPluginManagerMockDelegate    m_pluginsMock;
    ecucfg::CIConfigManagerMockDelegate           m_configMock;

    persistency::CIPersistencyHandlerMockDelegate m_persistencyMock;

    // Tested units
    eh::CEventNames                                   m_eventNames;
    std::shared_ptr<eh::CEventHandlerProject>         m_eh;
    std::shared_ptr<eh::CUpdateRequestSkeletonImpl>   m_updateRequestIf;
    std::shared_ptr<eh::CUpdateAllowedSkeletonImpl>   m_updateAllowedIf;
    std::shared_ptr<smm::CStateMachineManagerProject> m_smm;

    // Dummies
    std::shared_ptr<CFunctionGroupManagerDummy> m_fgmDummy;
    std::shared_ptr<CStateMachineServiceDummy>  m_stateMachineServiceIfDummy;
};

TEST_F(Sota_Test, RequestUpdateSession_StartupNotFinished_Rejected)
{
    EXPECT_CALL(*ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputRequestUpdateSession>::mock,
                set_value(ara::sm::update_request::OutputRequestUpdateSession{
                    eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED}));

    static_cast<void>(m_updateRequestIf->RequestUpdateSession());
}

TEST_F(Sota_Test, RequestUpdateSession_UpdateAllowedIfRejects_Rejected)
{
    startup(SMMConfiguration::Default());

    // Let UpdateAllowedIf deny any request.
    m_updateAllowedIf->m_updateAllowed = ara::sm::UpdateAllowedType::kUpdateNotAllowed;

    bool                    resultReceived = false;
    std::mutex              mutex;
    std::condition_variable condition;

    EXPECT_CALL(
        *ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputRequestUpdateSession>::mock,
        set_value(ara::sm::update_request::OutputRequestUpdateSession{eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED}))
        .WillOnce(Invoke([&]() {
            std::unique_lock<std::mutex> guard(mutex);
            resultReceived = true;
            condition.notify_one();
        }));

    static_cast<void>(m_updateRequestIf->RequestUpdateSession());

    std::unique_lock<std::mutex> guard(mutex);
    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));
}

TEST_F(Sota_Test, RequestUpdateSession_StartupFinished_Success)
{
    startup(SMMConfiguration::Default());
    startUpdateSession();
}

// ----------------------------------------------------------------------------
// PrepareUpdate

TEST_F(Sota_Test, PrepareUpdate_UpdateNotActive_Rejected)
{
    startup(SMMConfiguration::Default());

    EXPECT_CALL(
        *ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputPrepareUpdate>::mock,
        set_value(ara::sm::update_request::OutputPrepareUpdate{eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED}));

    static_cast<void>(m_updateRequestIf->PrepareUpdate({"FG1", "FG2"}));
}

TEST_F(Sota_Test, PrepareUpdate_OneFgDoesNotExist_Rejected)
{
    startup(SMMConfiguration::Default());

    startUpdateSession();

    bool                    resultReceived = false;
    std::mutex              mutex;
    std::condition_variable condition;

    EXPECT_CALL(*ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputPrepareUpdate>::mock,
                set_value(ara::sm::update_request::OutputPrepareUpdate{
                    eh::CUpdateRequestSkeletonImpl::STATUS_PREPARE_UPDATE_FAILED}))
        .WillOnce(Invoke([&]() {
            std::unique_lock<std::mutex> guard(mutex);
            resultReceived = true;
            condition.notify_one();
        }));

    static_cast<void>(m_updateRequestIf->PrepareUpdate({"FG1", "FG2", "this-fg-does-not-exist"}));

    std::unique_lock<std::mutex> guard(mutex);
    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));
}

TEST_F(Sota_Test, PrepareUpdate_SomeFGsOfAgent02_Success)
{
    startup(SMMConfiguration::Default());

    startUpdateSession();

    bool                    resultReceived = false;
    std::mutex              mutex;
    std::condition_variable condition;

    EXPECT_CALL(*ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputPrepareUpdate>::mock,
                set_value(ara::sm::update_request::OutputPrepareUpdate{eh::CUpdateRequestSkeletonImpl::STATUS_SUCCESS}))
        .WillOnce(Invoke([&]() {
            std::unique_lock<std::mutex> guard(mutex);
            resultReceived = true;
            condition.notify_one();
        }));

    static_cast<void>(m_updateRequestIf->PrepareUpdate({"FG1", "FG2"}));

    std::unique_lock<std::mutex> guard(mutex);
    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));
}

TEST_F(Sota_Test, PrepareUpdate_SomeFGsOfAgent02_StateChangeForFG1fails_Failure)
{
    startup(SMMConfiguration::Default());

    startUpdateSession();

    m_fgmDummy->m_fgsToReject.push_back("FG1");

    bool                    resultReceived = false;
    std::mutex              mutex;
    std::condition_variable condition;

    EXPECT_CALL(*ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputPrepareUpdate>::mock,
                set_value(ara::sm::update_request::OutputPrepareUpdate{
                    eh::CUpdateRequestSkeletonImpl::STATUS_PREPARE_UPDATE_FAILED}))
        .WillOnce(Invoke([&]() {
            std::unique_lock<std::mutex> guard(mutex);
            resultReceived = true;
            condition.notify_one();
        }));

    static_cast<void>(m_updateRequestIf->PrepareUpdate({"FG1", "FG2"}));

    std::unique_lock<std::mutex> guard(mutex);
    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));

    // Check that Agent_02 is still running and error recovery is skipped.
    EXPECT_FALSE(m_smm->m_stateMachines["Agent_02"].first->isErrorRecoveryOngoing());
    EXPECT_TRUE(m_smm->m_stateMachines["Agent_02"].first->isRunning());
}

TEST_F(Sota_Test, PrepareUpdate_SomeFGsOfAgent02_Agent02IsOffInitially_Success)
{
    startup(SMMConfiguration::Agent02Off());

    startUpdateSession();

    bool                    resultReceived = false;
    std::mutex              mutex;
    std::condition_variable condition;

    EXPECT_CALL(*ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputPrepareUpdate>::mock,
                set_value(ara::sm::update_request::OutputPrepareUpdate{eh::CUpdateRequestSkeletonImpl::STATUS_SUCCESS}))
        .WillOnce(Invoke([&]() {
            std::unique_lock<std::mutex> guard(mutex);
            resultReceived = true;
            condition.notify_one();
        }));

    static_cast<void>(m_updateRequestIf->PrepareUpdate({"FG1", "FG2"}));

    std::unique_lock<std::mutex> guard(mutex);
    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));
}

// ----------------------------------------------------------------------------
// PrepareRollback

TEST_F(Sota_Test, PrepareRollback_UpdateNotActive_Rejected)
{
    startup(SMMConfiguration::Default());

    EXPECT_CALL(
        *ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputPrepareRollback>::mock,
        set_value(ara::sm::update_request::OutputPrepareRollback{eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED}));

    static_cast<void>(m_updateRequestIf->PrepareRollback({"FG1", "FG2"}));
}

TEST_F(Sota_Test, PrepareRollback_OneFgDoesNotExist_Rejected)
{
    startup(SMMConfiguration::Default());

    startUpdateSession();

    bool                    resultReceived = false;
    std::mutex              mutex;
    std::condition_variable condition;

    EXPECT_CALL(*ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputPrepareRollback>::mock,
                set_value(ara::sm::update_request::OutputPrepareRollback{
                    eh::CUpdateRequestSkeletonImpl::STATUS_PREPARE_ROLLBACK_FAILED}))
        .WillOnce(Invoke([&]() {
            std::unique_lock<std::mutex> guard(mutex);
            resultReceived = true;
            condition.notify_one();
        }));

    static_cast<void>(m_updateRequestIf->PrepareRollback({"FG1", "FG2", "this-fg-does-not-exist"}));

    std::unique_lock<std::mutex> guard(mutex);
    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));
}

TEST_F(Sota_Test, PrepareRollback_SomeFGsOfAgent02_Success)
{
    startup(SMMConfiguration::Default());

    startUpdateSession();

    bool                    resultReceived = false;
    std::mutex              mutex;
    std::condition_variable condition;

    EXPECT_CALL(
        *ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputPrepareRollback>::mock,
        set_value(ara::sm::update_request::OutputPrepareRollback{eh::CUpdateRequestSkeletonImpl::STATUS_SUCCESS}))
        .WillOnce(Invoke([&]() {
            std::unique_lock<std::mutex> guard(mutex);
            resultReceived = true;
            condition.notify_one();
        }));

    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler,
                writeToFile(String(PER_KEY_UPDATE_SESSION), String(PER_VALUE_UPDATE_SESSION_ACTIVE)))
        .WillOnce(Return(true));
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, flush());

    static_cast<void>(m_updateRequestIf->PrepareRollback({"FG1", "FG2"}));

    std::unique_lock<std::mutex> guard(mutex);
    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));
}

TEST_F(Sota_Test, PrepareRollback_SomeFGsOfAgent02_StateChangeForFG1fails_Failure)
{
    startup(SMMConfiguration::Default());

    startUpdateSession();

    m_fgmDummy->m_fgsToReject.push_back("FG1");

    bool                    resultReceived = false;
    std::mutex              mutex;
    std::condition_variable condition;

    EXPECT_CALL(*ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputPrepareRollback>::mock,
                set_value(ara::sm::update_request::OutputPrepareRollback{
                    eh::CUpdateRequestSkeletonImpl::STATUS_PREPARE_ROLLBACK_FAILED}))
        .WillOnce(Invoke([&]() {
            std::unique_lock<std::mutex> guard(mutex);
            resultReceived = true;
            condition.notify_one();
        }));

    static_cast<void>(m_updateRequestIf->PrepareRollback({"FG1", "FG2"}));

    std::unique_lock<std::mutex> guard(mutex);

    // Check that Agent_02 error recovery is skipped.
    EXPECT_FALSE(m_smm->m_stateMachines["Agent_02"].first->isErrorRecoveryOngoing());

    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));
}

TEST_F(Sota_Test, PrepareRollback_SomeFGsOfAgent02_Agent02IsOffInitially_Success)
{
    startup(SMMConfiguration::Agent02Off());

    startUpdateSession();

    bool                    resultReceived = false;
    std::mutex              mutex;
    std::condition_variable condition;

    EXPECT_CALL(
        *ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputPrepareRollback>::mock,
        set_value(ara::sm::update_request::OutputPrepareRollback{eh::CUpdateRequestSkeletonImpl::STATUS_SUCCESS}))
        .WillOnce(Invoke([&]() {
            std::unique_lock<std::mutex> guard(mutex);
            resultReceived = true;
            condition.notify_one();
        }));

    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler,
                writeToFile(String(PER_KEY_UPDATE_SESSION), String(PER_VALUE_UPDATE_SESSION_ACTIVE)))
        .WillOnce(Return(true));
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, flush());

    static_cast<void>(m_updateRequestIf->PrepareRollback({"FG1", "FG2"}));

    std::unique_lock<std::mutex> guard(mutex);
    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));
}

// ----------------------------------------------------------------------------
// VerifyUpdate

TEST_F(Sota_Test, VerifyUpdate_UpdateNotActive_Rejected)
{
    startup(SMMConfiguration::Default());

    EXPECT_CALL(
        *ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputVerifyUpdate>::mock,
        set_value(ara::sm::update_request::OutputVerifyUpdate{eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED}));

    static_cast<void>(m_updateRequestIf->VerifyUpdate({"FG1", "FG2"}));
}

TEST_F(Sota_Test, VerifyUpdate_OneFgIsInRejectedList_Rejected)
{
    startup(SMMConfiguration::Default());

    startUpdateSession();

    EXPECT_CALL(
        *ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputVerifyUpdate>::mock,
        set_value(ara::sm::update_request::OutputVerifyUpdate{eh::CUpdateRequestSkeletonImpl::STATUS_VERIFY_UPDATE_FAILED}));

    static_cast<void>(m_updateRequestIf->VerifyUpdate({"FG1", "MachineFG"}));
}

TEST_F(Sota_Test, VerifyUpdate_OneFgDoesNotExist_Rejected)
{
    startup(SMMConfiguration::Default());

    startUpdateSession();

    bool                    resultReceived = false;
    std::mutex              mutex;
    std::condition_variable condition;

    EXPECT_CALL(*ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputVerifyUpdate>::mock,
                set_value(ara::sm::update_request::OutputVerifyUpdate{
                    eh::CUpdateRequestSkeletonImpl::STATUS_VERIFY_UPDATE_FAILED}))
        .WillOnce(Invoke([&]() {
            std::unique_lock<std::mutex> guard(mutex);
            resultReceived = true;
            condition.notify_one();
        }));
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, reloadEcuCfg()).WillOnce(Return(true));

    static_cast<void>(m_updateRequestIf->VerifyUpdate({"FG1", "FG2", "this-fg-does-not-exist"}));

    std::unique_lock<std::mutex> guard(mutex);
    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));
}

TEST_F(Sota_Test, VerifyUpdate_ReloadEcuCfgFails_Failure)
{
    startup(SMMConfiguration::Default());

    startUpdateSession();

    bool                    resultReceived = false;
    std::mutex              mutex;
    std::condition_variable condition;

    EXPECT_CALL(*ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputVerifyUpdate>::mock,
                set_value(ara::sm::update_request::OutputVerifyUpdate{
                    eh::CUpdateRequestSkeletonImpl::STATUS_VERIFY_UPDATE_FAILED}))
        .WillOnce(Invoke([&]() {
            std::unique_lock<std::mutex> guard(mutex);
            resultReceived = true;
            condition.notify_one();
        }));
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, reloadEcuCfg()).WillOnce(Return(false));

    static_cast<void>(m_updateRequestIf->VerifyUpdate({"FG1", "FG2"}));

    std::unique_lock<std::mutex> guard(mutex);
    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));
}

TEST_F(Sota_Test, VerifyUpdate_SomeFGsOfAgent02_StateChangeForFG1fails_Failure)
{
    startup(SMMConfiguration::Default());

    startUpdateSession();

    m_fgmDummy->m_fgsToReject.push_back("FG1");

    bool                    resultReceived = false;
    std::mutex              mutex;
    std::condition_variable condition;

    EXPECT_CALL(*ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputVerifyUpdate>::mock,
                set_value(ara::sm::update_request::OutputVerifyUpdate{
                    eh::CUpdateRequestSkeletonImpl::STATUS_VERIFY_UPDATE_FAILED}))
        .WillOnce(Invoke([&]() {
            std::unique_lock<std::mutex> guard(mutex);
            resultReceived = true;
            condition.notify_one();
        }));
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, reloadEcuCfg()).WillOnce(Return(true));

    static_cast<void>(m_updateRequestIf->VerifyUpdate({"FG1", "FG2"}));

    // Check that Agent_02 error recovery is skipped.
    EXPECT_FALSE(m_smm->m_stateMachines["Agent_02"].first->isErrorRecoveryOngoing());

    std::unique_lock<std::mutex> guard(mutex);
    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));
}

TEST_F(Sota_Test, VerifyUpdate_SomeFGsOfAgent02_StartInterfaceForAgent02Fails_Failure)
{
    startup(SMMConfiguration::Default());

    startUpdateSession();

    m_stateMachineServiceIfDummy->m_agentsToReject.push_back("Agent_02");

    bool                    resultReceived = false;
    std::mutex              mutex;
    std::condition_variable condition;

    EXPECT_CALL(*ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputVerifyUpdate>::mock,
                set_value(ara::sm::update_request::OutputVerifyUpdate{
                    eh::CUpdateRequestSkeletonImpl::STATUS_VERIFY_UPDATE_FAILED}))
        .WillOnce(Invoke([&]() {
            std::unique_lock<std::mutex> guard(mutex);
            resultReceived = true;
            condition.notify_one();
        }));
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, reloadEcuCfg()).WillOnce(Return(true));

    static_cast<void>(m_updateRequestIf->VerifyUpdate({"FG1", "FG2"}));

    std::unique_lock<std::mutex> guard(mutex);
    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));
}

TEST_F(Sota_Test, VerifyUpdate_SomeFGsOfAgent02_Success)
{
    startup(SMMConfiguration::Default());

    startUpdateSession();

    bool                    resultReceived = false;
    std::mutex              mutex;
    std::condition_variable condition;

    EXPECT_CALL(*ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputVerifyUpdate>::mock,
                set_value(ara::sm::update_request::OutputVerifyUpdate{eh::CUpdateRequestSkeletonImpl::STATUS_SUCCESS}))
        .WillOnce(Invoke([&]() {
            std::unique_lock<std::mutex> guard(mutex);
            resultReceived = true;
            condition.notify_one();
        }));
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, reloadEcuCfg()).WillOnce(Return(true));

    static_cast<void>(m_updateRequestIf->VerifyUpdate({"FG1", "FG2"}));

    std::unique_lock<std::mutex> guard(mutex);
    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));
}

// ----------------------------------------------------------------------------
// StopUpdateSession

TEST_F(Sota_Test, StopUpdateSession_UpdateNotActive_Rejected)
{
    startup(SMMConfiguration::Default());

    EXPECT_CALL(
        *ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputStopUpdateSession>::mock,
        set_value(ara::sm::update_request::OutputStopUpdateSession{eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED}));

    static_cast<void>(m_updateRequestIf->StopUpdateSession());
}

TEST_F(Sota_Test, StopUpdateSession_UpdateActive_Success)
{
    startup(SMMConfiguration::Default());

    startUpdateSession();

    bool                    resultReceived = false;
    std::mutex              mutex;
    std::condition_variable condition;

    EXPECT_CALL(
        *ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputStopUpdateSession>::mock,
        set_value(ara::sm::update_request::OutputStopUpdateSession{eh::CUpdateRequestSkeletonImpl::STATUS_SUCCESS}))
        .WillOnce(Invoke([&]() {
            std::unique_lock<std::mutex> guard(mutex);
            resultReceived = true;
            condition.notify_one();
        }));

    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler,
                writeToFile(String(PER_KEY_UPDATE_SESSION), String(PER_VALUE_UPDATE_SESSION_INACTIVE)))
        .WillOnce(Return(true));
    EXPECT_CALL(*persistency::g_mockCIPersistencyHandler, flush());

    static_cast<void>(m_updateRequestIf->StopUpdateSession());

    std::unique_lock<std::mutex> guard(mutex);
    EXPECT_TRUE(condition.wait_for(guard, std::chrono::seconds(5), [&] { return resultReceived; }));
}


// ----------------------------------------------------------------------------
// ResetMachine

TEST_F(Sota_Test, ResetMachine_UpdateNotActive_Rejected)
{
    startup(SMMConfiguration::Default());

    EXPECT_CALL(
        *ara::core::Mock_PromiseDelegate<ara::sm::update_request::OutputResetMachine>::mock,
        set_value(ara::sm::update_request::OutputResetMachine{eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED}));

    static_cast<void>(m_updateRequestIf->ResetMachine());
}

TEST_F(Sota_Test, ResetMachine_UpdateActive_Success)
{
    startup(SMMConfiguration::Default());

    startUpdateSession();

    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getDuration(String(ecucfg::ACTION_LIST_TIMEOUT_PARAMETER_NAME), _))
            .WillRepeatedly(Return(ecucfg::ACTION_LIST_TIMEOUT_DURATION_DEFAULT_VALUE));

    static_cast<void>(m_updateRequestIf->ResetMachine());
}
