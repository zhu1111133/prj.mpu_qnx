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
/// @file      tests/VRTE_UT/ecuresetrequestimpl_UT/ecuresetrequestimpl_UT.cpp
/// @brief     Unit test of CEcuResetRequestImpl
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

/// <ts_dt>Description</ts_dt><ts_dd>Unit test for the CEcuResetRequestImpl class.</ts_dd>
#include "ara/diag/cancellation_handler.h"
#include "ara/diag/diag_error_domain.h"
#include "ara/diag/meta_info.h"
#include "ara/diag/mock_ecureset.h"
#define private public
#define protected public
#include "external_interfaces/ecureset_request/ecuresetrequestimpl.hpp"
#undef protected
#undef private
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/processconfig.hpp"
#include "mocks/bosch/vrte/stm/ecucfg/mock_configmanager.h"
#include "mocks/bosch/vrte/stm/eh/mock_eventhandler.h"
#include "mocks/bosch/vrte/stm/persistency/mock_ipersistencyhandler.h"

#define LOG_INFO                                                                                                       \
    ::bosch::vrte::stm::CLogger(::bosch::vrte::stm::CLogger::LogLevel::Info,                                           \
                                ::bosch::vrte::stm::CLogger::Context::STM_LOG_CONTEXT, __FILE__, __LINE__, __func__)   \
        .getStream

#define LOG_FATAL LOG_INFO
#define LOG_ERROR LOG_INFO
#define LOG_WARN LOG_INFO
#define LOG_DEBUG LOG_INFO
#define LOG_VERBOSE LOG_INFO

#include "bosch/vrte/stm/mock_cthread.h"
#define CThread MockCThread
#include "extras/plugins/external_interfaces/ecureset_request/ecuresetrequestimpl.cpp"
#undef CThread

#include <ara/core/string.h>

#include <chrono>
#include <condition_variable>
#include <future>
#include <gtest/gtest.h>
#include <mutex>
#include <thread>

using ::testing::_;
using ::testing::AnyNumber;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SetArgReferee;

bool startThreadReturn = true;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
namespace test
{

// Sub class to make protected variables from CEcuResetRequestImpl accessible
class CEcuResetRequestImplPublic : public CEcuResetRequestImpl
{
public:
    CEcuResetRequestImplPublic(CIEventHandler&                    f_eh,
                               const ecucfg::CIConfigManager&     f_ecucfg,
                               const std::string                  f_port,
                               persistency::CIPersistencyHandler& f_persistency)
        : CEcuResetRequestImpl(f_eh, f_ecucfg, f_port, f_persistency)
    {
    }

    // set a new value for m_ResetRequestTimeout
    void setResetRequestTimeout(std::chrono::milliseconds f_timeout)
    {
        m_ecuresetResponseTimeout = f_timeout;
    }
};

class CEcuResetRequestImpl_UT : public ::testing::Test
{

protected:
    void SetUp() override
    {
        EXPECT_CALL(m_persistency, flush()).Times(AnyNumber());
    }

    /// @brief Create an interface object.
    std::shared_ptr<CEcuResetRequestImplPublic> create()
    {
        // The constructor will always register at EH and call Offer
        EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
        EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
        EXPECT_CALL(m_diagMock, Offer).Times(1);
        EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECUERS_REQUEST, _)).Times(1);
        EXPECT_CALL((m_mockConfigManager), getStmConfigParameter(_, _, _, _)).Times(1).WillOnce(Return(true));

        return std::make_shared<CEcuResetRequestImplPublic>(m_eh, m_mockConfigManager, m_dummyPort, m_persistency);
    }

    ara::diag::MockCAraDiagEcuReset                m_diagMock;
    ara::diag::MetaInfo                            m_metaInfoDummy{};
    ara::core::Optional<std::uint8_t>              m_id;
    ara::diag::CancellationHandler                 m_cancelHandlerDummy;
    eh::testing::CMockEventHandler                 m_eh;
    const std::string                              m_dummyPort{"Dummy"};
    persistency::testing::CMockIPersistencyHandler m_persistency;
    ecucfg::testing::CMockConfigManager            m_mockConfigManager;
};

/// <dt>Description</dt><dd>Create EcuReset request instance</dd>
/// <dt>Expected result</dt><dd> EcuResetRequest instance is created and offered </dd>
TEST_F(CEcuResetRequestImpl_UT, createEcuResetInstance)
{
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));
    auto testObj = create();
}

/// <dt>Description</dt><dd>Create EcuReset request instance when rapid shutdown is disabled</dd>
/// <dt>Expected result</dt><dd> EcuResetRequest instance is created</dd>
TEST_F(CEcuResetRequestImpl_UT, createEcuResetInstance_rapidShutdownIsDisabled)
{
    EXPECT_CALL(m_eh, intRegisterAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL(m_diagMock, Offer).Times(1);
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECUERS_REQUEST, "0")).Times(1);
    EXPECT_CALL((m_mockConfigManager), getStmConfigParameter(_, _, _, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>(PER_VALUE_RAPID_SHUTDOWN_DISABLED), Return(true)));

    auto testObj = std::make_shared<CEcuResetRequestImplPublic>(m_eh, m_mockConfigManager, m_dummyPort, m_persistency);
}

/// <dt>Description</dt><dd>Failed to register at EH</dd>
/// <dt>Expected result</dt><dd> Eh Registration failed </dd>
TEST_F(CEcuResetRequestImpl_UT, ehRegistrationFailed)
{
    eh::testing::CMockEventHandler                 eh;
    ecucfg::testing::CMockConfigManager            configManager;
    persistency::testing::CMockIPersistencyHandler persistency;
    EXPECT_CALL(eh, intRegisterAtEventHandler).Times(1).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL((configManager), getStmConfigParameter(_, _, _, _)).Times(1).WillOnce(Return(true));
    EXPECT_CALL(m_diagMock, Offer).Times(1);

    auto testObj = std::make_shared<CEcuResetRequestImpl>(eh, configManager, "Port", persistency);
}

/// <dt>Description</dt><dd>Read response timeout duration from config</dd>
/// <dt>Expected result</dt><dd> Eh Registration failed </dd>
TEST_F(CEcuResetRequestImpl_UT, readResponseTimeoutDurationFromConfigSuccessfully)
{
    eh::testing::CMockEventHandler                 eh;
    ecucfg::testing::CMockConfigManager            configManager;
    persistency::testing::CMockIPersistencyHandler persistency;
    EXPECT_CALL(eh, intRegisterAtEventHandler).Times(1).WillOnce(Return(EStdReturnType::NOT_OK));
    EXPECT_CALL(eh, intRemoveClientAtEventHandler(_, _, _)).Times(1).WillOnce(Return(EStdReturnType::OK));
    EXPECT_CALL((configManager),
                getStmConfigParameter(_, ecucfg::ECURESET_RESPONSE_TIMEOUT_DURATION_PARAMETER_NAME, _, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<0>("1234"), Return(true)));
    EXPECT_CALL(m_diagMock, Offer).Times(1);

    auto testObj = std::make_shared<CEcuResetRequestImpl>(eh, configManager, "Port", persistency);

    EXPECT_EQ(testObj->m_ecuresetResponseTimeout, static_cast<std::chrono::milliseconds>(1234000U));
}

/// <dt>Description</dt><dd>Accept event from EH</dd>
/// <dt>Expected result</dt><dd> Event accepted </dd>
TEST_F(CEcuResetRequestImpl_UT, acceptEventFromEh)
{
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));

    auto testObj = create();
    // non specific event
    testObj->acceptEventFromEh(0xFFFFFFFFFFFFFFFF, "");
    // Wait sometime so the event can be processed
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
}

/// <dt>Description</dt><dd>Execute Reset</dd>
/// <dt>Expected result</dt><dd> EV_EH_ECURR_EXEC_RESET is sent to EH </dd>
TEST_F(CEcuResetRequestImpl_UT, executeReset)
{
    auto& metaInfo = m_metaInfoDummy;

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_EXEC_RESET, ""));
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));

    auto testObj = create();
    testObj->ExecuteReset(metaInfo);
}

/// <dt>Description</dt><dd>Request rejected due timeout</dd>
/// <dt>Expected result</dt><dd> Timeout is reached, kRejected  is sent to clients</dd>
TEST_F(CEcuResetRequestImpl_UT, timoutreached)
{
    auto  resetType = ResetRequestType::kSoftReset;
    auto& metaInfo  = m_metaInfoDummy;

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_REQUEST, "0"));
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));

    auto testObj = create();

    // set the timeout to a smaller value in the UT
    testObj->setResetRequestTimeout(std::chrono::milliseconds(10));

    auto future = testObj->RequestReset(resetType, m_id, metaInfo, m_cancelHandlerDummy);
    auto error  = future.GetResult();
}
/// <dt>Description</dt><dd>Request ResetRequestType::kSoftReset</dd>
/// <dt>Expected result</dt><dd> Request is accepted by stm and notified to the client </dd>
TEST_F(CEcuResetRequestImpl_UT, softResetAccepted)
{
    auto  resetType = ResetRequestType::kSoftReset;
    auto& metaInfo  = m_metaInfoDummy;

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_REQUEST, "0"));
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));
    auto testObj = create();

    // Trigger request in a separate thread
    auto performFuture =
        std::async(std::launch::async, &CEcuResetRequestImpl::RequestReset, testObj, std::ref(resetType),
                   std::ref(m_id), std::ref(metaInfo), std::ref(m_cancelHandlerDummy));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    // Trigger response in a separate thread
    std::thread notify_event(&CEcuResetRequestImpl::handleEvent, testObj, EV_EH_ECURR_ACCEPTED, "");
    notify_event.join();
}

/// <dt>Description</dt><dd>Request ResetRequestType::kHardReset</dd>
/// <dt>Expected result</dt><dd> Request is accepted by stm and notified to the client </dd>
TEST_F(CEcuResetRequestImpl_UT, hardResetAccepted)
{
    auto  resetType = ResetRequestType::kHardReset;
    auto& metaInfo  = m_metaInfoDummy;

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_REQUEST, "1"));
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));

    auto testObj = create();
    // Trigger request in a separate thread
    auto performFuture =
        std::async(std::launch::async, &CEcuResetRequestImpl::RequestReset, testObj, std::ref(resetType),
                   std::ref(m_id), std::ref(metaInfo), std::ref(m_cancelHandlerDummy));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    // Trigger response in a separate thread
    std::thread notify_event(&CEcuResetRequestImpl::handleEvent, testObj, EV_EH_ECURR_ACCEPTED, "");
    notify_event.join();
}
/// <dt>Description</dt><dd>Request ResetRequestType::kKeyOffOnReset</dd>
/// <dt>Expected result</dt><dd> Request is accepted by stm and notified to the client </dd>
TEST_F(CEcuResetRequestImpl_UT, KeyOffOnResetAccepted)
{
    auto  resetType = ResetRequestType::kKeyOffOnReset;
    auto& metaInfo  = m_metaInfoDummy;

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_REQUEST, "2"));
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));
    auto testObj = create();

    // Trigger request in a separate thread
    auto performFuture =
        std::async(std::launch::async, &CEcuResetRequestImpl::RequestReset, testObj, std::ref(resetType),
                   std::ref(m_id), std::ref(metaInfo), std::ref(m_cancelHandlerDummy));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    // Trigger response in a separate thread
    std::thread notify_event(&CEcuResetRequestImpl::handleEvent, testObj, EV_EH_ECURR_ACCEPTED, "");
    notify_event.join();
}

/// <dt>Description</dt><dd>Request ResetRequestType::kCustomReset</dd>
/// <dt>Expected result</dt><dd> Request is accepted by stm and notified to the client </dd>
TEST_F(CEcuResetRequestImpl_UT, CustomResetAccepted)
{
    auto  resetType = ResetRequestType::kCustomReset;
    auto& metaInfo  = m_metaInfoDummy;

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_REQUEST, "3"));
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));

    auto testObj = create();
    // Trigger request in a separate thread
    auto performFuture =
        std::async(std::launch::async, &CEcuResetRequestImpl::RequestReset, testObj, std::ref(resetType),
                   std::ref(m_id), std::ref(metaInfo), std::ref(m_cancelHandlerDummy));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    // Trigger response in a separate thread
    std::thread notify_event(&CEcuResetRequestImpl::handleEvent, testObj, EV_EH_ECURR_ACCEPTED, "");
    notify_event.join();
}

/// <dt>Description</dt><dd>Request any type of reset and get a non valid answer from STM </dd>
/// <dt>Expected result</dt><dd> Request is rejected due to the lack of a proper answer (timeout) by stm </dd>
TEST_F(CEcuResetRequestImpl_UT, UnkownResponseFromStm)
{
    auto  resetType = ResetRequestType::kHardReset;
    auto& metaInfo  = m_metaInfoDummy;

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_REQUEST, "1"));
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));

    auto testObj = create();

    // set the timeout to a smaller value in the UT
    testObj->setResetRequestTimeout(std::chrono::milliseconds(10));
    // Trigger request in a separate thread
    auto performFuture =
        std::async(std::launch::async, &CEcuResetRequestImpl::RequestReset, testObj, std::ref(resetType),
                   std::ref(m_id), std::ref(metaInfo), std::ref(m_cancelHandlerDummy));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    // Trigger response in a separate thread
    std::thread notify_event(&CEcuResetRequestImpl::handleEvent, testObj, 0xFFFFFFFFFFFFFFFF, "");
    notify_event.join();
}

/// <dt>Description</dt><dd> STM rejects a reset request</dd>
/// <dt>Expected result</dt><dd> Request is rejected by stm and notified to the client </dd>
TEST_F(CEcuResetRequestImpl_UT, rejectReset)
{
    auto  resetType = ResetRequestType::kHardReset;
    auto& metaInfo  = m_metaInfoDummy;

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_REQUEST, "1"));
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));

    auto testObj = create();

    // Trigger request in a separate thread
    auto performFuture =
        std::async(std::launch::async, &CEcuResetRequestImpl::RequestReset, testObj, std::ref(resetType),
                   std::ref(m_id), std::ref(metaInfo), std::ref(m_cancelHandlerDummy));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    // Trigger response in a separate thread
    std::thread notify_event(&CEcuResetRequestImpl::handleEvent, testObj, EV_EH_ECURR_REJECTED, "");
    notify_event.join();
}

/// <dt>Description</dt><dd> OSM rejects a reset request</dd>
/// <dt>Expected result</dt><dd> Request is rejected by OSM and notified to the client </dd>
TEST_F(CEcuResetRequestImpl_UT, osmRejectReset)
{
    auto  resetType = ResetRequestType::kHardReset;
    auto& metaInfo  = m_metaInfoDummy;

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_REQUEST, "1"));
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));

    auto testObj = create();

    // Trigger request in a separate thread
    auto performFuture =
        std::async(std::launch::async, &CEcuResetRequestImpl::RequestReset, testObj, std::ref(resetType),
                   std::ref(m_id), std::ref(metaInfo), std::ref(m_cancelHandlerDummy));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    // Trigger response in a separate thread
    std::thread notify_event(&CEcuResetRequestImpl::handleEvent, testObj, EV_OSM_ECUERS_REJECTED, "");
    notify_event.join();
}

/// <dt>Description</dt><dd> STM rejects (ResetTypeNotSupported) a reset request </dd>
/// <dt>Expected result</dt><dd> Request is rejected by stm and notified to the client </dd>
TEST_F(CEcuResetRequestImpl_UT, rejectResetTypeNotSupported)
{
    auto  resetType = ResetRequestType::kHardReset;
    auto& metaInfo  = m_metaInfoDummy;

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_REQUEST, "1"));
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));

    auto testObj = create();

    // Trigger request in a separate thread
    auto performFuture =
        std::async(std::launch::async, &CEcuResetRequestImpl::RequestReset, testObj, std::ref(resetType),
                   std::ref(m_id), std::ref(metaInfo), std::ref(m_cancelHandlerDummy));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    // Trigger response in a separate thread
    std::thread notify_event(&CEcuResetRequestImpl::handleEvent, testObj, EV_EH_ECURR_REJECTED,
                             "ResetTypeNotSupported");
    notify_event.join();
}

/// <dt>Description</dt><dd> STM rejects (CustomResetTypeNotSupported) a reset request </dd>
/// <dt>Expected result</dt><dd> Request is rejected by stm and notified to the client </dd>
TEST_F(CEcuResetRequestImpl_UT, rejectCustomResetTypeNotSupported)
{
    auto  resetType = ResetRequestType::kHardReset;
    auto& metaInfo  = m_metaInfoDummy;

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECURR_REQUEST, "1"));
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));

    auto testObj = create();

    // Trigger request in a separate thread
    auto performFuture =
        std::async(std::launch::async, &CEcuResetRequestImpl::RequestReset, testObj, std::ref(resetType),
                   std::ref(m_id), std::ref(metaInfo), std::ref(m_cancelHandlerDummy));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    // Trigger response in a separate thread
    std::thread notify_event(&CEcuResetRequestImpl::handleEvent, testObj, EV_EH_ECURR_REJECTED,
                             "CustomResetTypeNotSupported");
    notify_event.join();
}

/// <dt>Description</dt><dd>EnableRapidShutdown with enable set on true</dd>
/// <dt>Expected result</dt><dd> Request is accepted by stm and notified to the client </dd>
TEST_F(CEcuResetRequestImpl_UT, enableRapidShutdownTrueSuccess)
{
    bool  enable   = true;
    auto& metaInfo = m_metaInfoDummy;

    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));

    auto testObj = create();
    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECUERS_REQUEST, _));
    // Trigger request in a separate thread
    auto performFuture = std::async(std::launch::async, &CEcuResetRequestImpl::EnableRapidShutdown, testObj,
                                    std::ref(enable), std::ref(metaInfo), std::ref(m_cancelHandlerDummy));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    // Trigger response in a separate thread
    std::thread notify_event(&CEcuResetRequestImpl::handleEvent, testObj, EV_OSM_ECUERS_ACCEPTED, "1");
    notify_event.join();
}

/// <dt>Description</dt><dd>EnableRapidShutdown with enable set on false</dd>
/// <dt>Expected result</dt><dd> Request is accepted by stm and notified to the client </dd>
TEST_F(CEcuResetRequestImpl_UT, enableRapidShutdownFalseSuccess)
{
    bool  enable   = false;
    auto& metaInfo = m_metaInfoDummy;

    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _))
        .Times(1)
        .WillOnce(DoAll(SetArgReferee<1>("true"), Return(true)));

    auto testObj = create();

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECUERS_REQUEST, _));
    // Trigger request in a separate thread
    auto performFuture = std::async(std::launch::async, &CEcuResetRequestImpl::EnableRapidShutdown, testObj,
                                    std::ref(enable), std::ref(metaInfo), std::ref(m_cancelHandlerDummy));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    // Trigger response in a separate thread
    std::thread notify_event(&CEcuResetRequestImpl::handleEvent, testObj, EV_OSM_ECUERS_ACCEPTED, "0");
    notify_event.join();
}

/// <dt>Description</dt><dd> STM rejects EnableRapidShutdown via ResetTypeNotSupported</dd>
/// <dt>Expected result</dt><dd> Request is rejected by stm and notified to the client </dd>
TEST_F(CEcuResetRequestImpl_UT, enableRapidShutdownFail)
{
    bool  enable   = true;
    auto& metaInfo = m_metaInfoDummy;

    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));

    auto testObj = create();

    EXPECT_CALL(m_eh, acceptEvent(EV_EH_ECUERS_REQUEST, _));

    // Trigger request in a separate thread
    auto performFuture = std::async(std::launch::async, &CEcuResetRequestImpl::EnableRapidShutdown, testObj,
                                    std::ref(enable), std::ref(metaInfo), std::ref(m_cancelHandlerDummy));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));

    // Trigger response in a separate thread
    std::thread notify_event(&CEcuResetRequestImpl::handleEvent, testObj, EV_EH_ECURR_REJECTED,
                             "ResetTypeNotSupported");
    notify_event.join();
}

/// <dt>Description</dt><dd>Receive SH Alive Token event from EH</dd>
/// <dt>Expected result</dt><dd>Send Alive Token Response to EH</dd>
TEST_F(CEcuResetRequestImpl_UT, acceptEventFromEh_respondToShAliveToken)
{
    EXPECT_CALL(m_persistency, readFromFile(PER_KEY_RAPID_SHUTDOWN_REQUEST_SESSION, _)).Times(1).WillOnce(Return(true));

    auto testObj = create();

    EXPECT_CALL(m_eh, acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, "PLUGIN_ECU_RESET_REQUEST")).Times(1);

    testObj->acceptEventFromEh(EV_SH_ALIVE_TOKEN, "");
}

/// <dt>Description</dt><dd> EnableRapidShutdown return error because of thread start failing</dd>
/// <dt>Expected result</dt><dd> EnableRapidShutdown return kFailed </dd>
TEST_F(CEcuResetRequestImpl_UT, enableRapidShutdownFailBecauseThreadStartFailed)
{
    bool  enable   = true;
    auto& metaInfo = m_metaInfoDummy;

    startThreadReturn = false;

    // Trigger request in a separate thread
    auto testObj = create();
    auto future  = testObj->EnableRapidShutdown(enable, metaInfo, m_cancelHandlerDummy);

    auto result = future.GetResult();
    EXPECT_EQ(result.Error(), ara::diag::DiagErrc::kFailed);

    startThreadReturn = true;
}

/// <dt>Description</dt><dd> RequestReset return error because of thread start failing</dd>
/// <dt>Expected result</dt><dd> RequestReset return kFailed </dd>
TEST_F(CEcuResetRequestImpl_UT, enableRequestResetFailBecauseThreadStartFailed)
{
    auto  resetType = ResetRequestType::kSoftReset;
    auto& metaInfo  = m_metaInfoDummy;

    startThreadReturn = false;

    // Trigger request in a separate thread
    auto testObj = create();
    auto future  = testObj->RequestReset(resetType, m_id, metaInfo, m_cancelHandlerDummy);
    auto error   = future.GetResult();

    EXPECT_EQ(error.Error(), ara::diag::DiagErrc::kFailed);

    startThreadReturn = true;
}

}  // namespace test
}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
