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
/// @file      tests/VRTE_UT/updaterequestinterfaceimpl_UT/updaterequestinterfaceimpl_UT.cpp
/// @brief     Unit test of CUpdateRequestSkeletonImpl class
/// @copyright DENSO Corporation 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================
#include "ara/exec/mock_istateclient.hpp"
#include "ara/core/mock_abort.hpp"
#include "ara/exec/function_group.h"
#include "ara/per/per_error_domain.h"
#include "ara/sm/impl_type_functiongroupstatetype.h"
#include "bosch/vrte/stm/ecucfg/mock_iconfigmanager.hpp"
#include "bosch/vrte/stm/eh/mock_eventnames.hpp"
#include "bosch/vrte/stm/eh/mock_ieventhandler.hpp"
#include "bosch/vrte/stm/mock_eventloop.hpp"
#include "bosch/vrte/stm/mock_logging.hpp"
#include "bosch/vrte/stm/mock_stringutils.hpp"
#include "bosch/vrte/stm/mock_timeout.hpp"
#include "bosch/vrte/stm/mock_timeouttypes.hpp"
#include "bosch/vrte/stm/persistency/mock_ipersistencyhandler.hpp"
#include "extras/plugins/external_interfaces/update_request/mock_updatepersistency.hpp"
#include "std/mock_mutex.hpp"

#define private public
#define protected public
#define mutex Mock_mutexDelegate
#include "extras/plugins/external_interfaces/update_request/updaterequestinterfaceimpl.cpp"
#undef mutex
#undef private
#undef protected

bosch::vrte::stm::ecucfg::CConfigManager::CConfigManager() {}

namespace bosch
{
namespace vrte
{
namespace stm
{

const ara::sm::stmStateManagementErrorType eh::CUpdateRequestSkeletonImpl::STATUS_NOT_ALLOWED_MULTIPLE_UPDATE_SESSIONS;
const ara::sm::stmStateManagementErrorType eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED;
const ara::sm::stmStateManagementErrorType eh::CUpdateRequestSkeletonImpl::STATUS_SUCCESS;
const ara::sm::stmStateManagementErrorType eh::CUpdateRequestSkeletonImpl::STATUS_PREPARE_UPDATE_FAILED;
const ara::sm::stmStateManagementErrorType eh::CUpdateRequestSkeletonImpl::STATUS_VERIFY_UPDATE_FAILED;
const ara::sm::stmStateManagementErrorType eh::CUpdateRequestSkeletonImpl::STATUS_RESET_MACHINE_FAILED;
const ara::sm::stmStateManagementErrorType eh::CUpdateRequestSkeletonImpl::STATUS_PREPARE_ROLLBACK_FAILED;

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::HasSubstr;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::StrEq;

/// @defgroup CUpdateRequestInterfaceImpl_Test CUpdateRequestInterfaceImpl unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CUpdateRequestInterfaceImplTest
///     :id: TS_UNIT_CUpdateRequestInterfaceImplTest
///     :tags: test_interface, test_boundary
///
///     Tests implementation of UpdateRequestInterface methods
///
/// @endverbatim
class CUpdateRequestInterfaceImplTest : public StateManagementTest
{
public:
    void SetUp() override
    {
        EXPECT_CALL(*std::g_mockmutex, try_lock()).WillRepeatedly(Return(true));
        EXPECT_CALL(*std::g_mockmutex, lock()).Times(AnyNumber());
        EXPECT_CALL(*std::g_mockmutex, unlock()).Times(AnyNumber());
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getDuration(_, _))
            .WillRepeatedly(Return(std::chrono::milliseconds(0U)));
        EXPECT_CALL((*ecucfg::g_mockCIConfigManager), getStmConfigParameter(_, _, _, _)).WillRepeatedly(Return(false));
        EXPECT_CALL(*g_mockCLogger, trace(_, _, _)).Times(AnyNumber());
        EXPECT_CALL(*g_mockCEventLoop, start()).Times(AnyNumber());
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getStmConfigParameter(_, _, _, _)).WillRepeatedly(Return(true));
        EXPECT_CALL(*ecucfg::g_mockCIConfigManager, getDuration(_, _))
            .WillRepeatedly(Return(std::chrono::milliseconds(1U)));
        EXPECT_CALL(*eh::g_mockCIEventHandler, getEventInfo(_, _)).Times(AnyNumber()).WillRepeatedly(Return("result"));
    }
    void TearDown() override
    {
        m_cImpl.reset();
        StateManagementTest::TearDown();
    }
    void setupCImpl()
    {
        EXPECT_CALL(*eh::g_Mock_CUpdatePersistencyPtr, isInitPerSuccess()).WillOnce(Return(true));
        EXPECT_CALL(*ara::sm::update_request::skeleton::g_mockUpdateRequestSkeletonPtr, OfferService())
            .WillOnce(Return(ara::core::Result<void>::FromValue()));
        EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
        EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
            .WillOnce(Return(EStdReturnType::OK));
        m_cImpl = std::make_shared<eh::CUpdateRequestSkeletonImpl>(m_eh, m_ecucfg, m_persistency);
    }
    static std::map<uint64_t, const std::string>    m_eventMap;
    static bosch::vrte::stm::eh::CEventNames        m_eventNames;
    eh::CIEventHandlerMockDelegate                  m_eh;
    std::shared_ptr<eh::CUpdateRequestSkeletonImpl> m_cImpl;
    ecucfg::CIConfigManagerMockDelegate             m_ecucfg;
    persistency::CIPersistencyHandlerMockDelegate   m_persistency;
};

std::map<uint64_t, const std::string> CUpdateRequestInterfaceImplTest::m_eventMap;
eh::CEventNames                       CUpdateRequestInterfaceImplTest::m_eventNames(m_eventMap);

TEST_F(CUpdateRequestInterfaceImplTest, ConstructorDestructor_Success)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_Mock_CUpdatePersistencyPtr, isInitPerSuccess()).WillOnce(Return(true));
    EXPECT_CALL(*ara::sm::update_request::skeleton::g_mockUpdateRequestSkeletonPtr, OfferService())
        .WillOnce(Return(ara::core::Result<void>::FromValue()));
    EXPECT_NO_THROW(eh::CUpdateRequestSkeletonImpl impl(m_eh, m_ecucfg, m_persistency));
    // call EventLoop callback once
    g_mockCEventLoop->m_callback(0U, "");
}

TEST_F(CUpdateRequestInterfaceImplTest, ConstructorDestructor_Fails)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(*eh::g_Mock_CUpdatePersistencyPtr, isInitPerSuccess()).WillOnce(Return(false));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _))
        .WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_NO_THROW(eh::CUpdateRequestSkeletonImpl impl(m_eh, m_ecucfg, m_persistency));
}

TEST_F(CUpdateRequestInterfaceImplTest, ConstructorDestructor_SuccessButOfferserviceFails)
{
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRegisterAtEventHandler).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_mockCIEventHandler, intRemoveClientAtEventHandler(_, _, _)).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(*eh::g_Mock_CUpdatePersistencyPtr, isInitPerSuccess()).WillOnce(Return(true));
    EXPECT_CALL(*ara::sm::update_request::skeleton::g_mockUpdateRequestSkeletonPtr, OfferService())
        .WillOnce(Return(
            ara::core::Result<void>::FromError(ara::per::MakeErrorCode(ara::per::PerErrc::kIntegrityCorrupted, 0))));
    EXPECT_CALL(*eh::g_Mock_CUpdatePersistencyPtr, clear(false)).WillOnce(Return(true));
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_STOP_UPDATE, _));
    EXPECT_NO_THROW(eh::CUpdateRequestSkeletonImpl impl(m_eh, m_ecucfg, m_persistency));
}

TEST_F(CUpdateRequestInterfaceImplTest, acceptEventFromEh)
{
    setupCImpl();
    EXPECT_CALL(*g_mockCEventLoop, push(0U, String("test")));
    EXPECT_NO_THROW(m_cImpl->acceptEventFromEh(0U, "test"));
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEvent)
{
    setupCImpl();
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, String("PLUGIN_UPDATE_REQUEST")));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SH_ALIVE_TOKEN, ""));
    // no call to "g_mockCIEventHandler" now
    m_cImpl->m_stopAliveResponse = true;
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SH_ALIVE_TOKEN, ""));
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventAbortEarly)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::StartupFinished;
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_UPDATE_TIMEOUT, _));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_UPDATE_TIMEOUT_INTERNAL, ""));
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::UpdateRunning;
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_UPDATE_TIMEOUT, _));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_UPDATE_TIMEOUT_INTERNAL, ""));
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventEV_EH_UPDATE_TIMEOUT_INTERNAL)
{
    setupCImpl();
    EXPECT_CALL(*g_mockCLogger, trace(_, _, StrEq("Update session timed out."))).Times(AnyNumber());
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_UPDATE_TIMEOUT, _));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_UPDATE_TIMEOUT_INTERNAL, ""));

    auto futureOutputRequestUpdateSession  = m_cImpl->m_requestUpdateSessionPromise.get_future();
    auto futureOutputPrepareUpdate         = m_cImpl->m_prepareUpdatePromise.get_future();
    auto futureOutputVerifyUpdate          = m_cImpl->m_verifyUpdatePromise.get_future();
    auto futureOutputStopUpdateSession     = m_cImpl->m_stopUpdatePromise.get_future();
    auto futureOutputOutputResetMachine    = m_cImpl->m_resetMachinePromise.get_future();
    auto futureOutputOutputPrepareRollback = m_cImpl->m_prepareRollbackPromise.get_future();

    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::RequestUpdate;
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_UPDATE_TIMEOUT, _));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_UPDATE_TIMEOUT_INTERNAL, ""));
    auto status = futureOutputRequestUpdateSession.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(futureOutputRequestUpdateSession.GetResult().Value().stmerror,
              eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);

    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::PrepareUpdate;
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_UPDATE_TIMEOUT, _));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_UPDATE_TIMEOUT_INTERNAL, ""));
    status = futureOutputPrepareUpdate.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(futureOutputPrepareUpdate.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);

    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::VerifyUpdate;
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_UPDATE_TIMEOUT, _));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_UPDATE_TIMEOUT_INTERNAL, ""));
    status = futureOutputVerifyUpdate.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(futureOutputVerifyUpdate.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);

    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::StopUpdate;
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_UPDATE_TIMEOUT, _));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_UPDATE_TIMEOUT_INTERNAL, ""));
    status = futureOutputStopUpdateSession.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(futureOutputStopUpdateSession.GetResult().Value().stmerror,
              eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);

    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::ResetMachine;
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_UPDATE_TIMEOUT, _));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_UPDATE_TIMEOUT_INTERNAL, ""));
    status = futureOutputOutputResetMachine.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(futureOutputOutputResetMachine.GetResult().Value().stmerror,
              eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);

    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::PrepareRollback;
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_UPDATE_TIMEOUT, _));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_UPDATE_TIMEOUT_INTERNAL, ""));
    status = futureOutputOutputPrepareRollback.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(futureOutputOutputPrepareRollback.GetResult().Value().stmerror,
              eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateStartup)
{
    setupCImpl();
    // called two times, first without activate and second with active update session
    EXPECT_CALL(*eh::g_Mock_CUpdatePersistencyPtr, isUpdateSessionActive())
        .WillOnce(Return(false))
        .WillOnce(Return(true));
    
    // No update session, therefore normal startup
    // m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::Startup;
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SMM_SM_STARTUP_FINISHED, ""));
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::StartupFinished);
    
    // now that the m_state is StartupFinished, any further event should not be handled
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SMM_SM_STARTUP_FINISHED, ""));
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::StartupFinished);
    
    // // wrong event
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_UPDATE_TIMEOUT, _));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_UPDATE_TIMEOUT_INTERNAL, ""));

    // Active update session, therefore update-session startup mode
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::Startup;
    // EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_START_UPDATE, _));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SMM_SM_STARTUP_FINISHED, ""));
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);

    // now that the m_state is UpdateRunning, any further event should not be handled
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SMM_SM_STARTUP_FINISHED, ""));
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
}

///////

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateWrongState)
{
    setupCImpl();
    m_cImpl->m_state = static_cast<eh::CUpdateRequestSkeletonImpl::State>(0xff);
    /* unhandled event */
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SMM_SM_STARTUP_FINISHED, ""));
}

///////

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateRequestUpdateWrongEvent)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::RequestUpdate;
    /* unhandled event */
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SMM_SM_STARTUP_FINISHED, ""));
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateRequestUpdateEV_EH_START_UPDATE_NOK)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::RequestUpdate;
    EXPECT_CALL(*g_mockCTimeout, abort());
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_START_UPDATE_NOK, "test"));
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::StartupFinished);
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateRequestUpdateEV_EH_NOTIFY_UPDATE_SESSION_GRANTED)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::RequestUpdate;
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_NOTIFY_UPDATE_SESSION_GRANTED, _));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_START_UPDATE_OK, "test"));
}

TEST_F(CUpdateRequestInterfaceImplTest,
       handleEventStateRequestUpdateEV_SMM_NOTIFY_UPDATE_SESSION_GRANTED_OK_clearNotWorks)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::RequestUpdate;
    EXPECT_CALL(*eh::g_Mock_CUpdatePersistencyPtr, clear(true)).WillOnce(Return(false));
    EXPECT_CALL(*g_mockCTimeout, abort());
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SMM_NOTIFY_UPDATE_SESSION_GRANTED_OK, "test"));
    auto future = m_cImpl->m_requestUpdateSessionPromise.get_future();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::StartupFinished);
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateRequestUpdateEV_SMM_NOTIFY_UPDATE_SESSION_GRANTED_OK_clearWorks)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::RequestUpdate;
    EXPECT_CALL(*eh::g_Mock_CUpdatePersistencyPtr, clear(true)).WillOnce(Return(true));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SMM_NOTIFY_UPDATE_SESSION_GRANTED_OK, "test"));
    auto future = m_cImpl->m_requestUpdateSessionPromise.get_future();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_SUCCESS);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
}

///////

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateRequestRequestUpdateAfterResetWrongEvent)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::RequestUpdateAfterReset;
    /* unhandled event */
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_START_UPDATE, "test"));
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateRequestRequestUpdateAfterResetEV_EH_START_UPDATE_NOK)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::RequestUpdateAfterReset;
    EXPECT_CALL(*eh::g_Mock_CUpdatePersistencyPtr, clear(false)).WillOnce(Return(true));
    EXPECT_CALL(*g_mockCTimeout, abort());
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_START_UPDATE_NOK, "test"));
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::StartupFinished);
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateRequestRequestUpdateAfterResetEV_EH_START_UPDATE_OK)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::RequestUpdateAfterReset;
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_START_UPDATE_OK, "test"));
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateRequestRequestUpdateAfterResetEV_SMM_SM_STARTUP_FINISHED)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::RequestUpdateAfterReset;
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SMM_SM_STARTUP_FINISHED, "test"));
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
}

///////

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStatePrepareUpdateWrongEvent)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::PrepareUpdate;
    /* unhandled event */
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SMM_SM_STARTUP_FINISHED, "test"));
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStatePrepareUpdateEV_EH_PREPARE_UPDATE_FAILURE)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::PrepareUpdate;
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_PREPARE_UPDATE_FAILURE, "test"));
    auto future = m_cImpl->m_prepareUpdatePromise.get_future();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_PREPARE_UPDATE_FAILED);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStatePrepareUpdateEV_EH_PREPARE_UPDATE_SUCCESS)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::PrepareUpdate;
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_PREPARE_UPDATE_SUCCESS, "test"));
    auto future = m_cImpl->m_prepareUpdatePromise.get_future();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_SUCCESS);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
}

///////

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateVerifyUpdateWrongEvent)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::VerifyUpdate;
    /* unhandled event */
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SMM_SM_STARTUP_FINISHED, "test"));
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateVerifyUpdateEV_EH_VERIFY_UPDATE_FAILURE)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::VerifyUpdate;
    /* unhandled event */
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_VERIFY_UPDATE_FAILURE, "test"));
    auto future = m_cImpl->m_verifyUpdatePromise.get_future();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_VERIFY_UPDATE_FAILED);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateVerifyUpdateEV_EH_VERIFY_UPDATE_SUCCESS)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::VerifyUpdate;
    /* unhandled event */
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_VERIFY_UPDATE_SUCCESS, "test"));
    auto future = m_cImpl->m_verifyUpdatePromise.get_future();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_SUCCESS);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
}

///////

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateStopUpdateWrongEvent)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::StopUpdate;
    /* unhandled event */
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SMM_SM_STARTUP_FINISHED, "test"));
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateStopUpdateEV_EH_STOP_UPDATE_FAILURE)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::StopUpdate;
    /* unhandled event */
    EXPECT_CALL(*g_mockCTimeout, abort());
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_STOP_UPDATE_FAILURE, "test"));
    auto future = m_cImpl->m_stopUpdatePromise.get_future();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::StartupFinished);
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateStopUpdateEV_EH_STOP_UPDATE_SUCCESS)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::StopUpdate;
    /* unhandled event */
    EXPECT_CALL(*g_mockCTimeout, abort());
    EXPECT_CALL(*eh::g_Mock_CUpdatePersistencyPtr, clear(false)).WillOnce(Return(false));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_STOP_UPDATE_SUCCESS, "test"));
    auto future = m_cImpl->m_stopUpdatePromise.get_future();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_SUCCESS);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::StartupFinished);
}

///////

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateResetMachineWrongEvent)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::ResetMachine;
    /* unhandled event */
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SMM_SM_STARTUP_FINISHED, "test"));
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateResetMachineEV_FGM_SET_FG_STATE_FAIL)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::ResetMachine;
    /* wrong data of event */
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_FGM_SET_FG_STATE_FAIL, "test"));
    EXPECT_FALSE(m_cImpl->m_stopAliveResponse);
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_FGM_SET_FG_STATE_FAIL, "MachineFG;RestartOS"));
    auto future = m_cImpl->m_resetMachinePromise.get_future();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_RESET_MACHINE_FAILED);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
    EXPECT_TRUE(m_cImpl->m_stopAliveResponse);
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateResetMachineEV_FGM_SET_FG_STATE_INVALID)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::ResetMachine;
    EXPECT_FALSE(m_cImpl->m_stopAliveResponse);
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_FGM_SET_FG_STATE_INVALID, "test"));
    auto future = m_cImpl->m_resetMachinePromise.get_future();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_RESET_MACHINE_FAILED);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
    EXPECT_TRUE(m_cImpl->m_stopAliveResponse);
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStateResetMachineEV_FGM_SET_FG_STATE_SUCCESS)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::ResetMachine;
    /* wrong data of event */
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "test"));
    EXPECT_FALSE(m_cImpl->m_stopAliveResponse);
    EXPECT_CALL(*eh::g_Mock_CUpdatePersistencyPtr, clear(false)).WillOnce(Return(true));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_FGM_SET_FG_STATE_SUCCESS, "MachineFG;RestartOS"));
    auto future = m_cImpl->m_resetMachinePromise.get_future();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_SUCCESS);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
    EXPECT_FALSE(m_cImpl->m_stopAliveResponse);
}

///////

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStatePrepareRollbackWrongEvent)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::PrepareRollback;
    /* unhandled event */
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_SMM_SM_STARTUP_FINISHED, "test"));
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStatePrepareRollbackEV_EH_PREPARE_ROLLBACK_FAILURE)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::PrepareRollback;
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_PREPARE_ROLLBACK_FAILURE, "test"));
    auto future = m_cImpl->m_prepareRollbackPromise.get_future();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_PREPARE_ROLLBACK_FAILED);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
}

TEST_F(CUpdateRequestInterfaceImplTest, handleEventStatePrepareRollbackEV_EH_PREPARE_ROLLBACK_SUCCESS)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::PrepareRollback;
    EXPECT_CALL(*eh::g_Mock_CUpdatePersistencyPtr, clear(true)).WillOnce(Return(false));
    EXPECT_NO_THROW(m_cImpl->handleEvent(EV_EH_PREPARE_ROLLBACK_SUCCESS, "test"));
    auto future = m_cImpl->m_prepareRollbackPromise.get_future();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_SUCCESS);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
}

///////

TEST_F(CUpdateRequestInterfaceImplTest, RequestUpdateSessionNotValidState)
{
    setupCImpl();
    auto future = m_cImpl->RequestUpdateSession();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);
}

TEST_F(CUpdateRequestInterfaceImplTest, RequestUpdateSessionStateUpdateRunning)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::UpdateRunning;
    auto future      = m_cImpl->RequestUpdateSession();
    auto status      = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror,
              eh::CUpdateRequestSkeletonImpl::STATUS_NOT_ALLOWED_MULTIPLE_UPDATE_SESSIONS);
}

TEST_F(CUpdateRequestInterfaceImplTest, RequestUpdateSessionStateStartupFinished)
{
    setupCImpl();
    EXPECT_CALL(*g_mockCTimeout, start(_, _)).WillOnce(Return(true));
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_START_UPDATE, _));

    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::StartupFinished;
    auto future      = m_cImpl->RequestUpdateSession();

    EXPECT_CALL(*g_mockCEventLoop, push(EV_EH_UPDATE_TIMEOUT_INTERNAL, String()));
    g_mockCTimeout->expire();
}

///////

TEST_F(CUpdateRequestInterfaceImplTest, PrepareUpdateEmptyList)
{
    setupCImpl();
    ara::sm::FunctionGroupList fgl;
    auto                       future = m_cImpl->PrepareUpdate(fgl);
    auto                       status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);
}

TEST_F(CUpdateRequestInterfaceImplTest, PrepareUpdateWrongState)
{
    setupCImpl();
    ara::sm::FunctionGroupList fgl;
    fgl.push_back("group1");
    auto future = m_cImpl->PrepareUpdate(fgl);
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);
}

TEST_F(CUpdateRequestInterfaceImplTest, PrepareUpdateContainsRejectedFgs)
{
    setupCImpl();
    ara::sm::FunctionGroupList fgl;
    fgl.push_back("group1");
    m_cImpl->m_rejectUpdateFGList.push_back("group1");
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::UpdateRunning;
    auto future      = m_cImpl->PrepareUpdate(fgl);
    auto status      = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_PREPARE_UPDATE_FAILED);
}

TEST_F(CUpdateRequestInterfaceImplTest, PrepareUpdateContainsSuccess)
{
    setupCImpl();
    ara::sm::FunctionGroupList fgl;
    fgl.push_back("group1");
    fgl.push_back("group2");
    m_cImpl->m_rejectUpdateFGList.push_back("wrong");
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::UpdateRunning;

    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_PREPARE_UPDATE, String("group1,group2")));

    auto future = m_cImpl->PrepareUpdate(fgl);
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_NE(status, ara::core::future_status::kReady);
}

///////

TEST_F(CUpdateRequestInterfaceImplTest, VerifyUpdateEmtyGroupList)
{
    setupCImpl();
    ara::sm::FunctionGroupList fgl;
    auto                       future = m_cImpl->VerifyUpdate(fgl);
    auto                       status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);
}

TEST_F(CUpdateRequestInterfaceImplTest, VerifyUpdateWrongState)
{
    setupCImpl();
    ara::sm::FunctionGroupList fgl;
    fgl.push_back("group1");
    auto future = m_cImpl->VerifyUpdate(fgl);
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);
}

TEST_F(CUpdateRequestInterfaceImplTest, VerifyUpdateContainsRejectedFgs)
{
    setupCImpl();
    ara::sm::FunctionGroupList fgl;
    fgl.push_back("group1");
    m_cImpl->m_rejectUpdateFGList.push_back("group1");
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::UpdateRunning;
    auto future      = m_cImpl->VerifyUpdate(fgl);
    auto status      = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_VERIFY_UPDATE_FAILED);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
}

TEST_F(CUpdateRequestInterfaceImplTest, VerifyUpdateContainsReloadEcuCfgNotRequired)
{
    setupCImpl();
    ara::sm::FunctionGroupList fgl;
    fgl.push_back("group1");
    fgl.push_back("group2");
    m_cImpl->m_state                = eh::CUpdateRequestSkeletonImpl::State::UpdateRunning;
    m_cImpl->m_reloadEcuCfgRequired = false;
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_VERIFY_UPDATE, String("group1,group2")));
    auto future = m_cImpl->VerifyUpdate(fgl);
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_NE(status, ara::core::future_status::kReady);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::VerifyUpdate);
}

TEST_F(CUpdateRequestInterfaceImplTest, VerifyUpdateContainsReloadEcuCfgRequiredButFails)
{
    setupCImpl();
    ara::sm::FunctionGroupList fgl;
    fgl.push_back("group1");
    fgl.push_back("group2");
    m_cImpl->m_state                = eh::CUpdateRequestSkeletonImpl::State::UpdateRunning;
    m_cImpl->m_reloadEcuCfgRequired = true;
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, reloadEcuCfg()).WillOnce(Return(false));
    auto future = m_cImpl->VerifyUpdate(fgl);
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_VERIFY_UPDATE_FAILED);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
}

TEST_F(CUpdateRequestInterfaceImplTest, VerifyUpdateContainsReloadEcuCfgRequiredSuccess)
{
    setupCImpl();
    ara::sm::FunctionGroupList fgl;
    fgl.push_back("group1");
    m_cImpl->m_state                = eh::CUpdateRequestSkeletonImpl::State::UpdateRunning;
    m_cImpl->m_reloadEcuCfgRequired = true;
    EXPECT_CALL(*ecucfg::g_mockCIConfigManager, reloadEcuCfg()).WillOnce(Return(true));
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_VERIFY_UPDATE, String("group1")));
    auto future = m_cImpl->VerifyUpdate(fgl);
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_NE(status, ara::core::future_status::kReady);
}

///////

TEST_F(CUpdateRequestInterfaceImplTest, StopUpdateSessionWrongState)
{
    setupCImpl();
    auto future = m_cImpl->StopUpdateSession();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);
    EXPECT_NE(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
}

TEST_F(CUpdateRequestInterfaceImplTest, StopUpdateSession)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::UpdateRunning;
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_STOP_UPDATE, _));
    auto future = m_cImpl->StopUpdateSession();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_NE(status, ara::core::future_status::kReady);
}

///////

TEST_F(CUpdateRequestInterfaceImplTest, ResetMachineWrongState)
{
    setupCImpl();
    auto future = m_cImpl->ResetMachine();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);
}

TEST_F(CUpdateRequestInterfaceImplTest, ResetMachine)
{
    setupCImpl();
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::UpdateRunning;
    EXPECT_CALL(*eh::g_mockCIEventHandler,
                acceptEvent(EV_EH_RESET_MACHINE, _));
    auto future = m_cImpl->ResetMachine();
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_NE(status, ara::core::future_status::kReady);
}

///////

TEST_F(CUpdateRequestInterfaceImplTest, PrepareRollbackEmtyGroupList)
{
    setupCImpl();
    ara::sm::FunctionGroupList fgl;
    auto                       future = m_cImpl->PrepareRollback(fgl);
    auto                       status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);
}

TEST_F(CUpdateRequestInterfaceImplTest, PrepareRollbackWrongState)
{
    setupCImpl();
    ara::sm::FunctionGroupList fgl;
    fgl.push_back("group1");
    auto future = m_cImpl->PrepareRollback(fgl);
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_REJECTED);
}

TEST_F(CUpdateRequestInterfaceImplTest, PrepareRollbackContainsRejectedFgs)
{
    setupCImpl();
    ara::sm::FunctionGroupList fgl;
    fgl.push_back("group1");
    m_cImpl->m_rejectUpdateFGList.push_back("group1");
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::UpdateRunning;
    auto future      = m_cImpl->PrepareRollback(fgl);
    auto status      = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_EQ(status, ara::core::future_status::kReady);
    EXPECT_EQ(future.GetResult().Value().stmerror, eh::CUpdateRequestSkeletonImpl::STATUS_PREPARE_ROLLBACK_FAILED);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::UpdateRunning);
}

TEST_F(CUpdateRequestInterfaceImplTest, PrepareRollback)
{
    setupCImpl();
    ara::sm::FunctionGroupList fgl;
    fgl.push_back("group1");
    fgl.push_back("group2");
    m_cImpl->m_state = eh::CUpdateRequestSkeletonImpl::State::UpdateRunning;
    EXPECT_FALSE(m_cImpl->m_reloadEcuCfgRequired);
    EXPECT_CALL(*eh::g_mockCIEventHandler, acceptEvent(EV_EH_PREPARE_ROLLBACK, String("group1,group2")));
    auto future = m_cImpl->PrepareRollback(fgl);
    auto status = future.wait_for(std::chrono::milliseconds(0U));
    ASSERT_NE(status, ara::core::future_status::kReady);
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::PrepareRollback);
    EXPECT_TRUE(m_cImpl->m_reloadEcuCfgRequired);
}

///////

TEST_F(CUpdateRequestInterfaceImplTest, checkForOngoingUpdateSessionEmtyGroupList)
{
    setupCImpl();
    EXPECT_CALL(*eh::g_Mock_CUpdatePersistencyPtr, isUpdateSessionActive())
        .WillOnce(Return(true))
        .WillOnce(Return(false));
    // simulate ongoing update session
    EXPECT_NO_THROW(m_cImpl->checkForOngoingUpdateSession());
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::RequestUpdateAfterReset);

    // no update session
    EXPECT_NO_THROW(m_cImpl->checkForOngoingUpdateSession());
    EXPECT_EQ(m_cImpl->m_state, eh::CUpdateRequestSkeletonImpl::State::Startup);
}


///////

TEST_F(CUpdateRequestInterfaceImplTest, loadRejectedFgsListEmtyGroupList)
{
    setupCImpl();
    EXPECT_CALL((*ecucfg::g_mockCIConfigManager),
                getStmConfigParameter(_, String(ecucfg::REJECT_UPDATE_FG_LIST_PARAMETER_NAME),
                                      String(ecucfg::SHORTNAME_MACHINE),
                                      String(ecucfg::SHORTNAME_STM_MODULE_INSTANTIATION)))
        .WillOnce(Return(true));
    EXPECT_NO_THROW(m_cImpl->loadRejectedFgsList());
    EXPECT_EQ(1U, m_cImpl->m_rejectUpdateFGList.size());
    EXPECT_EQ(ecucfg::REJECT_UPDATE_FG_LIST_DEFAULT_VALUE, m_cImpl->m_rejectUpdateFGList[0]);
}

TEST_F(CUpdateRequestInterfaceImplTest, loadRejectedFgsList)
{
    setupCImpl();
    EXPECT_CALL((*ecucfg::g_mockCIConfigManager),
                getStmConfigParameter(_, String(ecucfg::REJECT_UPDATE_FG_LIST_PARAMETER_NAME),
                                      String(ecucfg::SHORTNAME_MACHINE),
                                      String(ecucfg::SHORTNAME_STM_MODULE_INSTANTIATION)))
        .WillOnce(Invoke([](String& f_parameterValue, const String&, const String&, const String&) {
            f_parameterValue = "group1,group2";
            return true;
        }));
    EXPECT_NO_THROW(m_cImpl->loadRejectedFgsList());
    EXPECT_EQ(2U, m_cImpl->m_rejectUpdateFGList.size());
    EXPECT_EQ(ecucfg::REJECT_UPDATE_FG_LIST_DEFAULT_VALUE, m_cImpl->m_rejectUpdateFGList[0]);
    EXPECT_EQ("group1,group2", m_cImpl->m_rejectUpdateFGList[1]);
}

TEST_F(CUpdateRequestInterfaceImplTest, loadRejectedFgsListReturnsFalse)
{
    setupCImpl();
    EXPECT_CALL((*ecucfg::g_mockCIConfigManager),
                getStmConfigParameter(_, String(ecucfg::REJECT_UPDATE_FG_LIST_PARAMETER_NAME),
                                      String(ecucfg::SHORTNAME_MACHINE),
                                      String(ecucfg::SHORTNAME_STM_MODULE_INSTANTIATION)))
        .WillOnce(Return(false));
    EXPECT_NO_THROW(m_cImpl->loadRejectedFgsList());
    EXPECT_EQ(0U, m_cImpl->m_rejectUpdateFGList.size());
}

}  // namespace stm
}  // namespace vrte
}  // namespace bosch
