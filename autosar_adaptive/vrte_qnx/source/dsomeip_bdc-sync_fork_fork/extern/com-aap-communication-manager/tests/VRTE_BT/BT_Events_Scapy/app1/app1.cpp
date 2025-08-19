//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2024 by DENSO CORPORATION and ETAS GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and ETAS GmbH.
// Any unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================

#include "ac3log/simplelogger.hpp"
#include "ara/com/types.h"
#include "ara/runtime.h"
#include "client_sock_utils.h"
#include "com/testing/bt/events_scapy/iappeventprofilecheckstatus_proxy.h"
#include "utils_new.h"

#include "gtest/gtest.h"

#define MQ_APP_NAME "/app1" // unique identifier

using namespace com::testing::bt::events_scapy::proxy;
using SMState = ara::com::e2e::SMState;

namespace tests
{
namespace binarytests
{
namespace bt_events_scapy
{
namespace
{
const uint32_t WindowSizeInvalid    = 7;
const uint32_t WindowSizeInit       = 8;
const uint32_t WindowSizeValid      = 9;
const uint32_t MinOkStateInvalid    = 4;
const uint32_t MinOkStateInit       = 3;
const uint32_t MinOkStateValid      = 2;
const uint32_t MaxErrorStateInvalid = 2;
const uint32_t MaxErrorStateInit    = 3;
const uint32_t MaxErrorStateValid   = 4;

enum RequestType : uint8_t
{
    OFFER_INSTANCE                       = 1,
    WAIT_FOR_EVENTS_SUBSCRIBE            = 2,
    SEND_PROFILE04_KOK_EVENTS            = 3,
    SEND_PROFILE04_KREPEATED_EVENTS      = 4,
    SEND_PROFILE04_KWRONGSEQUENCE_EVENTS = 5,
    SEND_PROFILE04_KERROR_EVENTS         = 6,
    SEND_PROFILE05_KOK_EVENTS            = 7,
    SEND_PROFILE05_KREPEATED_EVENTS      = 8,
    SEND_PROFILE05_KWRONGSEQUENCE_EVENTS = 9,
    SEND_PROFILE05_KERROR_EVENTS         = 10,
    SEND_PROFILE06_KOK_EVENTS            = 11,
    SEND_PROFILE06_KREPEATED_EVENTS      = 12,
    SEND_PROFILE06_KWRONGSEQUENCE_EVENTS = 13,
    SEND_PROFILE06_KERROR_EVENTS         = 14,
    SEND_PROFILE07_KOK_EVENTS            = 15,
    SEND_PROFILE07_KREPEATED_EVENTS      = 16,
    SEND_PROFILE07_KWRONGSEQUENCE_EVENTS = 17,
    SEND_PROFILE07_KERROR_EVENTS         = 18,
    SEND_PROFILE11_KOK_EVENTS            = 19,
    SEND_PROFILE11_KREPEATED_EVENTS      = 20,
    SEND_PROFILE11_KWRONGSEQUENCE_EVENTS = 21,
    SEND_PROFILE11_KERROR_EVENTS         = 22,
    SEND_PROFILE_DISABLED_EVENTS         = 23,
    RESET_COUNTER                        = 24,
    CHECK_SUBSCRIBESTATE_PENDING         = 25,
    CHECK_SUBSCRIBESTATE_SUBSCRIBED      = 26
};

std::unique_ptr<sock_utils::ClientSock> controlSocket;

} // namespace

/// @brief Binary tests for COM messages with E2E.
/// @page BT_Events_Scapy
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_Events_Scapy
///     :id: TS_BT_Events_Scapy
///     :status: accepted
///     :tests: SWS_CM_EXT_00316, SWS_CM_EXT_90404_1, SWS_CM_EXT_90413, SWS_CM_EXT_90421_1, SWS_CM_EXT_90422_1,
///             PRS_E2E_EXT_00318_00001, PRS_E2E_EXT_00320_00001, PRS_E2E_00668, PUB_COM_PROXY_SKELETON,
///             SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Scope**
///             1. Tests that ProfileCheckStatus is set correctly.
///             2. Tests that the E2E State Machines Config works correctly.
///             3. Tests that GetSubscriptionState() returns the correct value.
///
///         **Test Design**
///             The test setup consists on starting two machines. On one machine the adaptive test
///             application and daemons are started, and on the other scapy scripts are started. When
///             the test application is ready, it will notify the scapy machine to start sending message
///             which have E2E settings of each Profile.
///
///             1. The application receives message and check ProfileCheckStatus is set correctly.
///             2. The E2E State Machines Config works correctly.
///             3. The scapy scripts receives message and verifies E2E packet is set correctly, and sends the result to
///                application.
///             4. GetSubscriptionState() returns the correct value.
///
///         .. doxygenpage:: BT_Events_Scapy_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}

namespace fixture
{
class BT_Events_Scapy : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(MQ_APP_NAME);

        controlSocket.reset(new sock_utils::ClientSock("192.168.111.11", 5200));

        controlSocket->send_message(RequestType::OFFER_INSTANCE);
    }

    void SetUp() override
    {
        INFO_PRINTF("app1: IAppEventProfileCheckStatusProxy - GetProxy");
        proxy = GetProxy<IAppEventProfileCheckStatusProxy>(ara::com::InstanceIdentifier("SOMEIP:2004"));
        ASSERT_TRUE(proxy);
    }

    void TearDown() override
    {
        proxy.reset();
    }

    template<typename Event, typename EventType>
    void setEventHandler(Event& e,
                         std::queue<ara::com::SamplePtr<EventType const>>& samples,
                         pipc::utils::Semaphore& sem)
    {
        e.SetReceiveHandler([&]() {
            auto result = e.GetNewSamples([&](ara::com::SamplePtr<EventType const> sample) {
                samples.push(std::move(sample));
                sem.post();
            });
            if (!result.HasValue() && result.Error() == ara::com::ComErrc::kCommunicationStackError)
            {
                sem.post();
            }
        });
    }

    void checkStatus(std::queue<ara::com::SamplePtr<string const>>& samples,
                     pipc::utils::Semaphore& sem,
                     RequestType ctrl_msg,
                     ara::com::e2e::ProfileCheckStatus expected_status)
    {
        controlSocket->send_message(ctrl_msg);

        ASSERT_TRUE(sem.waitFor(1s));

        if ((expected_status == ara::com::e2e::ProfileCheckStatus::kOk)
            || (expected_status == ara::com::e2e::ProfileCheckStatus::kRepeated)
            || (expected_status == ara::com::e2e::ProfileCheckStatus::kWrongSequence)
            || (expected_status == ara::com::e2e::ProfileCheckStatus::kCheckDisabled))
        {
            auto& sample = samples.front();
            string expectedString("ABCD");
            ASSERT_EQ(*sample, expectedString);
            ASSERT_EQ(sample.GetProfileCheckStatus(), expected_status);
            samples.pop();
        }
        else if (expected_status == ara::com::e2e::ProfileCheckStatus::kError)
        {
            ASSERT_EQ(samples.size(), 0);
        }
    }

    template<typename Event>
    void changeStateNodataToInit(Event& e,
                                 std::queue<ara::com::SamplePtr<string const>>& samples,
                                 RequestType ctrl_msg,
                                 pipc::utils::Semaphore& sem)
    {
        EXPECT_EQ(e.GetE2EStateMachineState(), SMState::kNoData);
        checkStatus(samples, sem, ctrl_msg, ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(e.GetE2EStateMachineState(), SMState::kInit);
    }

    template<typename Event>
    void changeStateInitToValid(Event& e,
                                std::queue<ara::com::SamplePtr<string const>>& samples,
                                RequestType ctrl_msg,
                                pipc::utils::Semaphore& sem)
    {
        EXPECT_EQ(e.GetE2EStateMachineState(), SMState::kInit);
        for (uint32_t i = 0; i < MinOkStateInit - 1; i++)
        {
            checkStatus(samples, sem, ctrl_msg, ara::com::e2e::ProfileCheckStatus::kOk);
            EXPECT_EQ(e.GetE2EStateMachineState(), SMState::kInit);
        }
        checkStatus(samples, sem, ctrl_msg, ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(e.GetE2EStateMachineState(), SMState::kValid);
    }

    template<typename Event>
    void changeStateInitToInvalid(Event& e,
                                  std::queue<ara::com::SamplePtr<string const>>& samples,
                                  RequestType ctrl_msg,
                                  pipc::utils::Semaphore& sem)
    {
        EXPECT_EQ(e.GetE2EStateMachineState(), SMState::kInit);
        for (uint32_t i = 0; i < MaxErrorStateInit; i++)
        {
            checkStatus(samples, sem, ctrl_msg, ara::com::e2e::ProfileCheckStatus::kError);
            EXPECT_EQ(e.GetE2EStateMachineState(), SMState::kInit);
        }

        checkStatus(samples, sem, ctrl_msg, ara::com::e2e::ProfileCheckStatus::kError);
        EXPECT_EQ(e.GetE2EStateMachineState(), SMState::kInvalid);
    }

    std::unique_ptr<IAppEventProfileCheckStatusProxy> proxy{nullptr};
};
} // namespace fixture
using fixture::BT_Events_Scapy;

/// @page BT_Events_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: ProfileCheckStatus is set correctly**
///
/// **Test Steps**
///     1. Find service offered by scapy.
///     2. Subscribe to events.
///     3. Set Event Receive Handlers.
///     4. Notify scapy to start sending each events.
///     5. Check ProfileCheckStatus is as expected
///
/// **Expected Result:**
///     1. Number of samples is as expected.
///     2. In case of ProfileCheckStatus == kOk, kRepeated, kWrongSequence or kCheckDisabled,
///        samples contains the expected data.
///     3. ProfileCheckStatus is as expected.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90421_1, PRS_E2E_EXT_00320_00001, SWS_CM_EXT_90413, ]}
/// @}
TEST_F(BT_Events_Scapy, TestProfileCheckStatus)
{
    controlSocket->send_message(RequestType::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile04));
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile05));
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile06));
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile07));
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile11));
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_ProfileDisabled));

    std::queue<ara::com::SamplePtr<string const>> profile04Samples;
    std::queue<ara::com::SamplePtr<string const>> profile05Samples;
    std::queue<ara::com::SamplePtr<string const>> profile06Samples;
    std::queue<ara::com::SamplePtr<string const>> profile07Samples;
    std::queue<ara::com::SamplePtr<string const>> profile11Samples;
    std::queue<ara::com::SamplePtr<string const>> profileDisabledSamples;

    pipc::utils::Semaphore profile04Sem{0, false};
    pipc::utils::Semaphore profile05Sem{0, false};
    pipc::utils::Semaphore profile06Sem{0, false};
    pipc::utils::Semaphore profile07Sem{0, false};
    pipc::utils::Semaphore profile11Sem{0, false};
    pipc::utils::Semaphore profileDisabledSem{0, false};

    // Set Event Receive Handlers
    setEventHandler(proxy->DataApp_Profile04, profile04Samples, profile04Sem);
    setEventHandler(proxy->DataApp_Profile05, profile05Samples, profile05Sem);
    setEventHandler(proxy->DataApp_Profile06, profile06Samples, profile06Sem);
    setEventHandler(proxy->DataApp_Profile07, profile07Samples, profile07Sem);
    setEventHandler(proxy->DataApp_Profile11, profile11Samples, profile11Sem);
    setEventHandler(proxy->DataApp_ProfileDisabled, profileDisabledSamples, profileDisabledSem);

    // Check ProfileCheckStatus Profile04
    {
        checkStatus(profile04Samples,
                    profile04Sem,
                    RequestType::SEND_PROFILE04_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        checkStatus(profile04Samples,
                    profile04Sem,
                    RequestType::SEND_PROFILE04_KREPEATED_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kRepeated);
        checkStatus(profile04Samples,
                    profile04Sem,
                    RequestType::SEND_PROFILE04_KWRONGSEQUENCE_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kWrongSequence);
    }

    // Check ProfileCheckStatus Profile05
    {
        checkStatus(profile05Samples,
                    profile05Sem,
                    RequestType::SEND_PROFILE05_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        checkStatus(profile05Samples,
                    profile05Sem,
                    RequestType::SEND_PROFILE05_KREPEATED_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kRepeated);
        checkStatus(profile05Samples,
                    profile05Sem,
                    RequestType::SEND_PROFILE05_KWRONGSEQUENCE_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kWrongSequence);
    }

    // Check ProfileCheckStatus Profile06
    {
        checkStatus(profile06Samples,
                    profile06Sem,
                    RequestType::SEND_PROFILE06_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        checkStatus(profile06Samples,
                    profile06Sem,
                    RequestType::SEND_PROFILE06_KREPEATED_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kRepeated);
        checkStatus(profile06Samples,
                    profile06Sem,
                    RequestType::SEND_PROFILE06_KWRONGSEQUENCE_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kWrongSequence);
    }

    // Check ProfileCheckStatus Profile07
    {
        checkStatus(profile07Samples,
                    profile07Sem,
                    RequestType::SEND_PROFILE07_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        checkStatus(profile07Samples,
                    profile07Sem,
                    RequestType::SEND_PROFILE07_KREPEATED_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kRepeated);
        checkStatus(profile07Samples,
                    profile07Sem,
                    RequestType::SEND_PROFILE07_KWRONGSEQUENCE_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kWrongSequence);
    }

    // Check ProfileCheckStatus Profile11
    {
        checkStatus(profile11Samples,
                    profile11Sem,
                    RequestType::SEND_PROFILE11_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        checkStatus(profile11Samples,
                    profile11Sem,
                    RequestType::SEND_PROFILE11_KREPEATED_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kRepeated);
        checkStatus(profile11Samples,
                    profile11Sem,
                    RequestType::SEND_PROFILE11_KWRONGSEQUENCE_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kWrongSequence);
    }

    // Check ProfileCheckStatus Profile_Disabled
    {
        checkStatus(profileDisabledSamples,
                    profileDisabledSem,
                    RequestType::SEND_PROFILE_DISABLED_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kCheckDisabled);
    }
}

/// @page BT_Events_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test WindowSizeInit by checking the state by checking that OkCount and ErrorCount are derived from as
/// many events as WindowSizeInit.**
///
/// **Test Steps**
///     1. Change the SMState to kInit(OkCount = 0, ErrorCount = 0).
///     2. Receive the kOk event once.
///     3. Receive the kWrongSequence event (WindowSizeInit - MinOkStateInit + 1) times.
///     4. Receive the kOk event (MinOkStateInit - 2) times.
///     5. Receive the kOk event twice.
///
/// **Expected Result:**
///     1. In step 5, it would be kInit on the first kOk and kValid on the second kOk.
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Events_Scapy, ConfigWindowSizeInit)
{
    std::queue<ara::com::SamplePtr<string const>> profile04Samples;
    pipc::utils::Semaphore profile04Sem{0, false};

    controlSocket->send_message(RequestType::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile04));

    setEventHandler(proxy->DataApp_Profile04, profile04Samples, profile04Sem);

    controlSocket->send_message(RequestType::RESET_COUNTER);

    // Change the SMState to kInit(OkCount = 0, ErrorCount = 0).
    changeStateNodataToInit(proxy->DataApp_Profile04,
                            profile04Samples,
                            RequestType::SEND_PROFILE04_KOK_EVENTS,
                            profile04Sem);

    // To make WindowSizeInit = 1(kOk) + x(kWrongSequence) + (MinOkStateInit - 2)(kOk).
    {
        // Receive the kOk event once.
        checkStatus(profile04Samples,
                    profile04Sem,
                    RequestType::SEND_PROFILE04_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInit);

        // Receive the kWrongSequence event (WindowSizeInit - MinOkStateInit + 1) times.
        for (uint32_t i = 0; i < WindowSizeInit - MinOkStateInit + 1; i++)
        {
            checkStatus(profile04Samples,
                        profile04Sem,
                        RequestType::SEND_PROFILE04_KWRONGSEQUENCE_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kWrongSequence);
            EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInit);
        }

        // Receive the kOk event (MinOkStateInit - 2) times.
        for (uint32_t i = 0; i < MinOkStateInit - 2; i++)
        {
            checkStatus(profile04Samples,
                        profile04Sem,
                        RequestType::SEND_PROFILE04_KOK_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kOk);
            EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInit);
        }
    }

    // Receive the kOk event twice.
    // It would be kInit on the first kOk and kValid on the second kOk.
    checkStatus(profile04Samples,
                profile04Sem,
                RequestType::SEND_PROFILE04_KOK_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInit);
    checkStatus(profile04Samples,
                profile04Sem,
                RequestType::SEND_PROFILE04_KOK_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kValid);
}

/// @page BT_Events_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test MinOkStateInit by checking the state after receiving as many kOk event as MinOkStateInit on
/// kInit state.**
///
/// **Test Steps**
///     1. Change the SMState to kInit(OkCount = 0, ErrorCount = 0).
///     2. Receive the kOk event MinOkStateInit times.
///
/// **Expected Result:**
///     1. The SMState is expected to change to kValid.
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Events_Scapy, ConfigMinOkStateInit)
{
    std::queue<ara::com::SamplePtr<string const>> profile04Samples;
    pipc::utils::Semaphore profile04Sem{0, false};

    controlSocket->send_message(RequestType::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile04));

    setEventHandler(proxy->DataApp_Profile04, profile04Samples, profile04Sem);

    controlSocket->send_message(RequestType::RESET_COUNTER);

    // Change the SMState to kInit(OkCount = 0, ErrorCount = 0).
    changeStateNodataToInit(proxy->DataApp_Profile04,
                            profile04Samples,
                            RequestType::SEND_PROFILE04_KOK_EVENTS,
                            profile04Sem);

    // Receive the kOk event MinOkStateInit times, the SMState is expected to change to kValid.
    for (uint32_t i = 0; i < MinOkStateInit - 1; i++)
    {
        checkStatus(profile04Samples,
                    profile04Sem,
                    RequestType::SEND_PROFILE04_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInit);
    }
    checkStatus(profile04Samples,
                profile04Sem,
                RequestType::SEND_PROFILE04_KOK_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kValid);
}

/// @page BT_Events_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test MaxErrorStateInit by checking the state after receiving as many kError event as
/// MaxErrorStateInit on kInit state.**
///
/// **Test Steps**
///     1. Change the SMState to kInit(OkCount = 0, ErrorCount = 0).
///     2. Receive the kError event (MaxErrorStateInit + 1) times.
///
/// **Expected Result:**
///     1. The SMState is expected to change to kInvalid.
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Events_Scapy, ConfigMaxErrorStateInit)
{
    std::queue<ara::com::SamplePtr<string const>> profile04Samples;
    pipc::utils::Semaphore profile04Sem{0, false};

    controlSocket->send_message(RequestType::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile04));

    setEventHandler(proxy->DataApp_Profile04, profile04Samples, profile04Sem);

    controlSocket->send_message(RequestType::RESET_COUNTER);

    // Change the SMState to kInit(OkCount = 0, ErrorCount = 0).
    changeStateNodataToInit(proxy->DataApp_Profile04,
                            profile04Samples,
                            RequestType::SEND_PROFILE04_KOK_EVENTS,
                            profile04Sem);

    // Receive the kError event (MaxErrorStateInit + 1) times, the SMState is expected to change to kInvalid.
    for (uint32_t i = 0; i < MaxErrorStateInit; i++)
    {
        checkStatus(profile04Samples,
                    profile04Sem,
                    RequestType::SEND_PROFILE04_KERROR_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kError);
        EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInit);
    }
    checkStatus(profile04Samples,
                profile04Sem,
                RequestType::SEND_PROFILE04_KERROR_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kError);
    EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInvalid);
}

/// @page BT_Events_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test WindowSizeValid by checking the state by checking that OkCount and ErrorCount are derived from as
/// many events as WindowSizeValid.**
///
/// **Test Steps**
///     1. Change the SMState to kInit.
///     2. Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
///     3. Receive the kError event once(the first kError).
///     4. Receive the kOk event (WindowSizeValid - MaxErrorStateValid) times.
///     5. Receive the kError event (MaxErrorStateValid - 1) times.
///     6. Receive the kError event once.
///     7. Receive the kError event once.
///
/// **Expected Result:**
///     1. The first kError is outside the WindowSizeValid range, so SMState remains kValid in step 6.
///     2. When SMState is kValid and GetProfileCheckStatus is not an error, the last checked sample can be used.
///     3. The SMState change to kInvalid in step 7.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90422_1, PRS_E2E_00668]}
/// @}
TEST_F(BT_Events_Scapy, ConfigWindowSizeValid)
{
    std::queue<ara::com::SamplePtr<string const>> profile04Samples;
    pipc::utils::Semaphore profile04Sem{0, false};

    controlSocket->send_message(RequestType::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile04));

    setEventHandler(proxy->DataApp_Profile04, profile04Samples, profile04Sem);

    controlSocket->send_message(RequestType::RESET_COUNTER);

    // Change the SMState to kInit.
    changeStateNodataToInit(proxy->DataApp_Profile04,
                            profile04Samples,
                            RequestType::SEND_PROFILE04_KOK_EVENTS,
                            profile04Sem);

    // Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
    changeStateInitToValid(proxy->DataApp_Profile04,
                           profile04Samples,
                           RequestType::SEND_PROFILE04_KOK_EVENTS,
                           profile04Sem);

    // To make WindowSizeValid = 1(kError) + x(kOk) + (MaxErrorStateValid - 1)(kError)
    {
        // Receive the kError event once(the first kError).
        checkStatus(profile04Samples,
                    profile04Sem,
                    RequestType::SEND_PROFILE04_KERROR_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kError);
        EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kValid);

        // x = WindowSizeValid - 1 - (MaxErrorStateValid - 1) =  WindowSizeValid - MaxErrorStateValid
        // Receive the kOk event (WindowSizeValid - MaxErrorStateValid) times.
        for (uint32_t i = 0; i < WindowSizeValid - MaxErrorStateValid; i++)
        {
            checkStatus(profile04Samples,
                        profile04Sem,
                        RequestType::SEND_PROFILE04_KOK_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kOk);
            EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kValid);
        }

        // Receive the kError event (MaxErrorStateValid - 1) times.
        for (uint32_t i = 0; i < MaxErrorStateValid - 1; i++)
        {
            checkStatus(profile04Samples,
                        profile04Sem,
                        RequestType::SEND_PROFILE04_KERROR_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kError);
            EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kValid);
        }
    }

    // Receive the kError event once.
    // The first kError is outside the WindowSizeValid range, so SMState remains kValid.
    checkStatus(profile04Samples,
                profile04Sem,
                RequestType::SEND_PROFILE04_KERROR_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kError);
    EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kValid);

    // Receive the kError event once, SMState change to kInvalid.
    checkStatus(profile04Samples,
                profile04Sem,
                RequestType::SEND_PROFILE04_KERROR_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kError);
    EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInvalid);
}

/// @page BT_Events_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test MinOkStateValid by checking the state after OkCount decreases to
/// less than the number of MinOkStateValid.**
///
/// **Test Steps**
///     1. Change the SMState to kInit.
///     2. Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
///     3. Receive the kRepeated event (WindowSizeValid - MinOkStateValid + 1) times.
///
/// **Expected Result:**
///     1. The SMState change to kInvalid in step 3.
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Events_Scapy, ConfigMinOkStateValid)
{
    std::queue<ara::com::SamplePtr<string const>> profile04Samples;
    pipc::utils::Semaphore profile04Sem{0, false};

    controlSocket->send_message(RequestType::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile04));

    setEventHandler(proxy->DataApp_Profile04, profile04Samples, profile04Sem);

    controlSocket->send_message(RequestType::RESET_COUNTER);

    // Change the SMState to kInit.
    changeStateNodataToInit(proxy->DataApp_Profile04,
                            profile04Samples,
                            RequestType::SEND_PROFILE04_KOK_EVENTS,
                            profile04Sem);

    // Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
    changeStateInitToValid(proxy->DataApp_Profile04,
                           profile04Samples,
                           RequestType::SEND_PROFILE04_KOK_EVENTS,
                           profile04Sem);

    // Receive the kRepeated event (WindowSizeValid - MinOkStateValid + 1) times.
    // note: MinOkStateInit > MinOkStateValid
    // SMState change to kInvalid.
    for (uint32_t i = 0; i < WindowSizeValid - MinOkStateValid; i++)
    {
        checkStatus(profile04Samples,
                    profile04Sem,
                    RequestType::SEND_PROFILE04_KREPEATED_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kRepeated);
        EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kValid);
    }
    checkStatus(profile04Samples,
                profile04Sem,
                RequestType::SEND_PROFILE04_KREPEATED_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kRepeated);
    EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInvalid);
}

/// @page BT_Events_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test MaxErrorStateValid by checking the state after receiving as many kError event as
/// MaxErrorStateValid+1 on kValid state.**
///
/// **Test Steps**
///     1. Change the SMState to kInit.
///     2. Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
///     3. Receive the kError event until ErrorCount > MaxErrorStateValid.
///
/// **Expected Result:**
///     1. The SMState is expected to change to kInvalid.
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Events_Scapy, ConfigMaxErrorStateValid)
{
    std::queue<ara::com::SamplePtr<string const>> profile04Samples;
    pipc::utils::Semaphore profile04Sem{0, false};

    controlSocket->send_message(RequestType::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile04));

    setEventHandler(proxy->DataApp_Profile04, profile04Samples, profile04Sem);

    controlSocket->send_message(RequestType::RESET_COUNTER);

    // Change the SMState to kInit.
    changeStateNodataToInit(proxy->DataApp_Profile04,
                            profile04Samples,
                            RequestType::SEND_PROFILE04_KOK_EVENTS,
                            profile04Sem);

    // Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
    changeStateInitToValid(proxy->DataApp_Profile04,
                           profile04Samples,
                           RequestType::SEND_PROFILE04_KOK_EVENTS,
                           profile04Sem);

    // Receive the kError event until ErrorCount > MaxErrorStateValid.
    // The SMState is expected to change to kInvalid.
    for (uint32_t i = 0; i < MaxErrorStateValid; i++)
    {
        checkStatus(profile04Samples,
                    profile04Sem,
                    RequestType::SEND_PROFILE04_KERROR_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kError);
        EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kValid);
    }
    checkStatus(profile04Samples,
                profile04Sem,
                RequestType::SEND_PROFILE04_KERROR_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kError);
    EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInvalid);
}

/// @page BT_Events_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test WindowSizeInvalid by checking the state by checking that OkCount and ErrorCount are derived from
/// as many events as WindowSizeInvalid.**
///
/// **Test Steps**
///     1. Change the SMState to kInit.
///     2. Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
///     3. Receive the kError event (MaxErrorStateInvalid + 1) times.
///     4. Receive the kOk event (WindowSizeInvalid - MaxErrorStateInvalid - 1) times.
///     5. Receive the kOk event once.
///
/// **Expected Result:**
///     1. The SMState remains kInvalid step 4
///     2. Because the first kError is out of WindowSizeInvalid, the SMState change to Valid in step 5.
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Events_Scapy, ConfigWindowSizeInvalid)
{
    std::queue<ara::com::SamplePtr<string const>> profile04Samples;
    pipc::utils::Semaphore profile04Sem{0, false};

    controlSocket->send_message(RequestType::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile04));

    setEventHandler(proxy->DataApp_Profile04, profile04Samples, profile04Sem);

    controlSocket->send_message(RequestType::RESET_COUNTER);

    // Change the SMState to kInit.
    changeStateNodataToInit(proxy->DataApp_Profile04,
                            profile04Samples,
                            RequestType::SEND_PROFILE04_KOK_EVENTS,
                            profile04Sem);

    // Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
    changeStateInitToInvalid(proxy->DataApp_Profile04,
                             profile04Samples,
                             RequestType::SEND_PROFILE04_KERROR_EVENTS,
                             profile04Sem);

    // To make WindowSizeInvalid = (MaxErrorStateInvalid + 1)(kError) + (WindowSizeInvalid - MaxErrorStateInvalid - 1)(kOk)
    {
        // Receive the kError event (MaxErrorStateInvalid + 1) times.
        for (uint32_t i = 0; i < MaxErrorStateInvalid + 1; i++)
        {
            checkStatus(profile04Samples,
                        profile04Sem,
                        RequestType::SEND_PROFILE04_KERROR_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kError);
            EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInvalid);
        }

        // Receive the kOk event (WindowSizeInvalid - MaxErrorStateInvalid - 1) times.
        // The SMState remains kInvalid.
        for (uint32_t i = 0; i < WindowSizeInvalid - MaxErrorStateInvalid - 1; i++)
        {
            checkStatus(profile04Samples,
                        profile04Sem,
                        RequestType::SEND_PROFILE04_KOK_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kOk);
            EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInvalid);
        }
    }

    // Receive the kOk event once.
    // Because the first kError is out of WindowSizeInvalid, the SMState change to kValid.
    checkStatus(profile04Samples,
                profile04Sem,
                RequestType::SEND_PROFILE04_KOK_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kValid);
}

/// @page BT_Events_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test MinOkStateInvalid by checking the state after receiving as many kOk event as MinOkStateInvalid
/// on kInvalid state.**
///
/// **Test Steps**
///     1. Change the SMState to kInit.
///     2. Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
///     3. Receive the kOk event MinOkStateInvalid times.
///
/// **Expected Result:**
///     1. The SMState is expected change to kValid.
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Events_Scapy, ConfigMinOkStateInvalid)
{
    std::queue<ara::com::SamplePtr<string const>> profile04Samples;
    pipc::utils::Semaphore profile04Sem{0, false};

    controlSocket->send_message(RequestType::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile04));

    setEventHandler(proxy->DataApp_Profile04, profile04Samples, profile04Sem);

    controlSocket->send_message(RequestType::RESET_COUNTER);

    // Change the SMState to kInit.
    changeStateNodataToInit(proxy->DataApp_Profile04,
                            profile04Samples,
                            RequestType::SEND_PROFILE04_KOK_EVENTS,
                            profile04Sem);

    // Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
    changeStateInitToInvalid(proxy->DataApp_Profile04,
                             profile04Samples,
                             RequestType::SEND_PROFILE04_KERROR_EVENTS,
                             profile04Sem);

    // Receive the kOk event MinOkStateInvalid times.
    // The SMState is expected change to kValid.
    for (uint32_t i = 0; i < MinOkStateInvalid - 1; i++)
    {
        checkStatus(profile04Samples,
                    profile04Sem,
                    RequestType::SEND_PROFILE04_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInvalid);
    }
    checkStatus(profile04Samples,
                profile04Sem,
                RequestType::SEND_PROFILE04_KOK_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kValid);
}

/// @page BT_Events_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test MaxErrorStateInvalid by checking the state after ErrorCount decreases to the number of
/// MaxErrorStateInvalid.**
///
/// **Test Steps**
///     1. Change the SMState to kInit.
///     2. Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
///     3. Receive the kError event WindowSizeInvalid times.
///     4. Receive the kOk event until ErrorCount <= MaxErrorStateInvalid.
///
/// **Expected Result:**
///     1. The SMState is expected change to kValid.
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Events_Scapy, ConfigMaxErrorStateInvalid)
{
    std::queue<ara::com::SamplePtr<string const>> profile04Samples;
    pipc::utils::Semaphore profile04Sem{0, false};

    controlSocket->send_message(RequestType::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile04));

    setEventHandler(proxy->DataApp_Profile04, profile04Samples, profile04Sem);

    controlSocket->send_message(RequestType::RESET_COUNTER);

    // Change the SMState to kInit.
    changeStateNodataToInit(proxy->DataApp_Profile04,
                            profile04Samples,
                            RequestType::SEND_PROFILE04_KOK_EVENTS,
                            profile04Sem);

    // Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
    changeStateInitToInvalid(proxy->DataApp_Profile04,
                             profile04Samples,
                             RequestType::SEND_PROFILE04_KERROR_EVENTS,
                             profile04Sem);

    // Receive the kError event WindowSizeInvalid times.
    for (uint32_t i = 0; i < WindowSizeInvalid; i++)
    {
        checkStatus(profile04Samples,
                    profile04Sem,
                    RequestType::SEND_PROFILE04_KERROR_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kError);
        EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInvalid);
    }

    // Receive the kOk event until ErrorCount <= MaxErrorStateInvalid.
    for (uint32_t i = 0; i < WindowSizeInvalid - MaxErrorStateInvalid - 1; i++)
    {
        checkStatus(profile04Samples,
                    profile04Sem,
                    RequestType::SEND_PROFILE04_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInvalid);
    }
    checkStatus(profile04Samples,
                profile04Sem,
                RequestType::SEND_PROFILE04_KOK_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kValid);
}

/// @page BT_Events_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:Test ClearToInvalid by checking whether count is cleared when the state is
/// changed from kInit to kInvalid.**
///
/// **Test Steps**
///     1. Change the SMState of MethodE2EVoidRet to kInit.
///     2. Change the SMState of MethodE2EVoidRet to kInvalid(OkCount = 0, ErrorCount = MaxErrorStateInit + 1).
///     3. Receive the kOk event until OkCount of MethodE2EVoidRet is equal to MinOkStateInvalid.
///     4. Check the SMState of MethodE2EVoidRet.
///     5. Change the SMState of MethodE2E to kInit.
///     6. Change the SMState of MethodE2E to kInvalid(OkCount = 0, ErrorCount = 0).
///     7. Receive the kOk event until OkCount of MethodE2E is equal to MinOkStateInvalid.
///     8. Check the SMState of MethodE2E.
///
/// **Expected Result:**
///     1. The SMState of MethodE2EVoidRet remains kInvalid in step 4.
///     2. The SMState of MethodE2E is expected change to kValid in step 8.
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Events_Scapy, ConfigClearInitToInvalid)
{
    std::queue<ara::com::SamplePtr<string const>> profile04Samples;
    pipc::utils::Semaphore profile04Sem{0, false};

    std::queue<ara::com::SamplePtr<string const>> profile05Samples;
    pipc::utils::Semaphore profile05Sem{0, false};

    controlSocket->send_message(RequestType::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile05));

    setEventHandler(proxy->DataApp_Profile05, profile05Samples, profile05Sem);

    controlSocket->send_message(RequestType::RESET_COUNTER);

    // Test not clear.
    {
        // Change the SMState to kInit.
        changeStateNodataToInit(proxy->DataApp_Profile05,
                                profile05Samples,
                                RequestType::SEND_PROFILE05_KOK_EVENTS,
                                profile05Sem);

        // Change the SMState to kInvalid(OkCount = 0, ErrorCount = MaxErrorStateInit + 1).
        changeStateInitToInvalid(proxy->DataApp_Profile05,
                                 profile05Samples,
                                 RequestType::SEND_PROFILE05_KERROR_EVENTS,
                                 profile05Sem);

        // note: MaxErrorStateInit >= MaxErrorStateInvalid
        // Receive the kOk event until OkCount is equal to MinOkStateInvalid.
        // Because kErrors are not cleared in state kInvalid and ErrorCount should
        // be greater than MaxErrorStateInvalid, the SMState remains kInvalid.
        for (uint32_t i = 0; i < MinOkStateInvalid - 1; i++)
        {
            checkStatus(profile05Samples,
                        profile05Sem,
                        RequestType::SEND_PROFILE05_KOK_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kOk);
            EXPECT_EQ(proxy->DataApp_Profile05.GetE2EStateMachineState(), SMState::kInvalid);
        }

        checkStatus(profile05Samples,
                    profile05Sem,
                    RequestType::SEND_PROFILE05_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(proxy->DataApp_Profile05.GetE2EStateMachineState(), SMState::kInvalid);
    }

    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile04));

    setEventHandler(proxy->DataApp_Profile04, profile04Samples, profile04Sem);

    // Test clear.
    {
        // Change the SMState to kInit.
        changeStateNodataToInit(proxy->DataApp_Profile04,
                                profile04Samples,
                                RequestType::SEND_PROFILE04_KOK_EVENTS,
                                profile04Sem);

        // Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
        changeStateInitToInvalid(proxy->DataApp_Profile04,
                                 profile04Samples,
                                 RequestType::SEND_PROFILE04_KERROR_EVENTS,
                                 profile04Sem);

        // note: MaxErrorStateInit >= MaxErrorStateInvalid
        // Receive the kOk event until OkCount is equal to MinOkStateInvalid.
        // The SMState is expect to change to kValid.
        for (uint32_t i = 0; i < MinOkStateInvalid - 1; i++)
        {
            checkStatus(profile04Samples,
                        profile04Sem,
                        RequestType::SEND_PROFILE04_KOK_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kOk);
            EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInvalid);
        }
        checkStatus(profile04Samples,
                    profile04Sem,
                    RequestType::SEND_PROFILE04_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kValid);
    }
}

/// @page BT_Events_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test ClearToInvalid by checking whether count is cleared when the state is changed from kValid to
/// kInvalid.**
///
/// **Test Steps**
///     1. Change the SMState of MethodE2EVoidRet to kInit.
///     2. Change the SMState of MethodE2EVoidRet to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
///     3. Change the SMState of MethodE2EVoidRet to kInvalid
///        (OkCount = MinOkStateInit, ErrorCount = MaxErrorStateValid + 1).
///     4. Receive the kOk event until OkCount of MethodE2EVoidRet is equal to MinOkStateInvalid.
///     5. Check the SMState of MethodE2EVoidRet.
///     6. Change the SMState of MethodE2E to kInit.
///     7. Change the SMState of MethodE2E to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
///     8. Change the SMState of MethodE2E to kInvalid(OkCount = 0, ErrorCount = 0).
///     9. Receive the kOk event until OkCount of MethodE2E is equal to MinOkStateInvalid.
///     10. Check the SMState of MethodE2E.
///
/// **Expected Result:**
///     1. The SMState of MethodE2EVoidRet remains kInvalid in step 5.
///     2. The SMState of MethodE2E is expected change to kValid in step 10.
///
/// @endverbatim
/// @ID{[PRS_E2E_00668]}
/// @}
TEST_F(BT_Events_Scapy, ConfigClearValidToInvalid)
{
    std::queue<ara::com::SamplePtr<string const>> profile04Samples;
    pipc::utils::Semaphore profile04Sem{0, false};

    std::queue<ara::com::SamplePtr<string const>> profile05Samples;
    pipc::utils::Semaphore profile05Sem{0, false};

    controlSocket->send_message(RequestType::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile05));

    setEventHandler(proxy->DataApp_Profile05, profile05Samples, profile05Sem);

    controlSocket->send_message(RequestType::RESET_COUNTER);

    // Test not clear.
    {
        // Change the SMState to kInit.
        changeStateNodataToInit(proxy->DataApp_Profile05,
                                profile05Samples,
                                RequestType::SEND_PROFILE05_KOK_EVENTS,
                                profile05Sem);

        // Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
        changeStateInitToValid(proxy->DataApp_Profile05,
                               profile05Samples,
                               RequestType::SEND_PROFILE05_KOK_EVENTS,
                               profile05Sem);

        // Change the SMState to kInvalid(OkCount = MinOkStateInit, ErrorCount = MaxErrorStateValid + 1).
        // note: MinOkStateInit > MinOkStateValid
        for (uint32_t i = 0; i < MaxErrorStateValid; i++)
        {
            checkStatus(profile05Samples,
                        profile05Sem,
                        RequestType::SEND_PROFILE05_KERROR_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kError);
            EXPECT_EQ(proxy->DataApp_Profile05.GetE2EStateMachineState(), SMState::kValid);
        }
        checkStatus(profile05Samples,
                    profile05Sem,
                    RequestType::SEND_PROFILE05_KERROR_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kError);
        EXPECT_EQ(proxy->DataApp_Profile05.GetE2EStateMachineState(), SMState::kInvalid);

        // Receive the kOk event until OkCount is equal to MinOkStateInvalid.
        // Because kErrors are not cleared in state kInvalid and ErrorCount should
        // be greater than MaxErrorStateInvalid, the SMState remains kInvalid.
        for (uint32_t i = 0; i < MinOkStateInvalid - 1; i++)
        {
            checkStatus(profile05Samples,
                        profile05Sem,
                        RequestType::SEND_PROFILE05_KOK_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kOk);
            EXPECT_EQ(proxy->DataApp_Profile05.GetE2EStateMachineState(), SMState::kInvalid);
        }
        checkStatus(profile05Samples,
                    profile05Sem,
                    RequestType::SEND_PROFILE05_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(proxy->DataApp_Profile05.GetE2EStateMachineState(), SMState::kInvalid);
    }

    ASSERT_TRUE(SubscribeEvents(proxy->DataApp_Profile04));

    setEventHandler(proxy->DataApp_Profile04, profile04Samples, profile04Sem);

    // Test clear.
    {
        // Change the SMState to kInit.
        changeStateNodataToInit(proxy->DataApp_Profile04,
                                profile04Samples,
                                RequestType::SEND_PROFILE04_KOK_EVENTS,
                                profile04Sem);

        // Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
        changeStateInitToValid(proxy->DataApp_Profile04,
                               profile04Samples,
                               RequestType::SEND_PROFILE04_KOK_EVENTS,
                               profile04Sem);

        // Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
        // note: MinOkStateInit > MinOkStateValid
        for (uint32_t i = 0; i < MaxErrorStateValid; i++)
        {
            checkStatus(profile04Samples,
                        profile04Sem,
                        RequestType::SEND_PROFILE04_KERROR_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kError);
            EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kValid);
        }
        checkStatus(profile04Samples,
                    profile04Sem,
                    RequestType::SEND_PROFILE04_KERROR_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kError);
        EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInvalid);

        // Receive the kOk event until OkCount is equal to MinOkStateInvalid.
        // The SMState is expect to change to kValid.
        for (uint32_t i = 0; i < MinOkStateInvalid - 1; i++)
        {
            checkStatus(profile04Samples,
                        profile04Sem,
                        RequestType::SEND_PROFILE04_KOK_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kOk);
            EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kInvalid);
        }
        checkStatus(profile04Samples,
                    profile04Sem,
                    RequestType::SEND_PROFILE04_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(proxy->DataApp_Profile04.GetE2EStateMachineState(), SMState::kValid);
    }
}

/// @page BT_Events_Scapy_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that GetSubscriptionState() returns kSubscriptionPending when Subscribe() is executed
/// and subscription does not happen immediately.**
///
/// **Test Steps**
///     1. Check the Subscribe state with GetSubscriptionState().
///     2. Subscribe to events.
///     3. Not received SubscribeAck from Scapy yet.
///     4. Check the Subscribe state with GetSubscriptionState().
///     5. Received SubscribeAck from Scapy.
///     6. Check the Subscribe state using GetSubscriptionState() within WaitForEventSubscription().
///     7. Unsubscribe to events.
///     8. Check the Subscribe state with GetSubscriptionState().
///
/// **Expected Result:**
///     1. GetSubscriptionState() returns kNotSubscribed in step 1.
///     2. GetSubscriptionState() returns kSubscriptionPending in step 4.
///     3. GetSubscriptionState() returns kSubscribed in step 6.
///     4. GetSubscriptionState() returns kNotSubscribed in step 8.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_00316]}
/// @}
TEST_F(BT_Events_Scapy, CheckSubscribeStatePending)
{
    // kNotSubscribed
    ASSERT_EQ(proxy->DataApp_Profile04.GetSubscriptionState(), ara::com::SubscriptionState::kNotSubscribed);

    // kNotSubscribed to kSubscriptionPending (Because Scapy does not send SubscribeAck even if it receives Subscribe)
    controlSocket->send_message(RequestType::CHECK_SUBSCRIBESTATE_PENDING);
    proxy->DataApp_Profile04.Subscribe(10U);
    ASSERT_EQ(proxy->DataApp_Profile04.GetSubscriptionState(), ara::com::SubscriptionState::kSubscriptionPending);

    // kSubscriptionPending to kSubscribed (Because Scapy sends SubscribeAck)
    controlSocket->send_message(RequestType::CHECK_SUBSCRIBESTATE_SUBSCRIBED);
    WaitForEventSubscription(proxy->DataApp_Profile04);

    // kSubscribed to kNotSubscribed
    proxy->DataApp_Profile04.Unsubscribe();
    ASSERT_EQ(proxy->DataApp_Profile04.GetSubscriptionState(), ara::com::SubscriptionState::kNotSubscribed);
}

} // namespace bt_events_scapy
} // namespace binarytests
} // namespace tests
