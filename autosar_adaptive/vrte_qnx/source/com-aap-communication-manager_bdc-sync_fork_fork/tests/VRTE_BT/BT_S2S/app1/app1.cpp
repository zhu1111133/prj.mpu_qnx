//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Definitions.hpp"
#include "client_sock_utils.h"
#include "com/testing/bt/s2s/bt_s2s_serviceinterface_proxy.h"
#include "com/testing/bt/s2s/bt_s2s_serviceinterface_skeleton.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#define MQ_APP_NAME "/app1" /* unique identifier */

using SMState = ara::com::e2e::SMState;
namespace tests
{
namespace binarytests
{
namespace bt_s2s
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

enum AdaptiveRequest : uint8_t
{
    OFFER_INSTANCE                  = 1,
    WAIT_FOR_EVENTS_SUBSCRIBE       = 2,
    SEND_E2E_KOK_EVENTS             = 3,
    SEND_E2E_KREPEATED_EVENTS       = 4,
    SEND_E2E_KWRONGSEQUENCE_EVENTS  = 5,
    SEND_E2E_KERROR_EVENTS          = 6,
    SEND_E2E2_KOK_EVENTS            = 7,
    SEND_E2E2_KREPEATED_EVENTS      = 8,
    SEND_E2E2_KWRONGSEQUENCE_EVENTS = 9,
    SEND_E2E2_KERROR_EVENTS         = 10,
    RESET_COUNTER                   = 11,
    EXIT_TEST_CASE                  = 12
};

std::unique_ptr<sock_utils::ClientSock> controlSocket;
} // namespace

using skeleton = com::testing::bt::s2s::skeleton::BT_S2S_ServiceInterfaceSkeleton;
using proxy    = com::testing::bt::s2s::proxy::BT_S2S_ServiceInterfaceProxy;

template<typename ProxyEvent, typename SkeletonEvent, typename EventType>
void SetEventHandler(ProxyEvent& proxyEvent, SkeletonEvent& skeletonEvent, EventType& latestValue)
{
    proxyEvent.SetReceiveHandler([&]() {
        proxyEvent.GetNewSamples([&](const ara::com::SamplePtr<const EventType>& sample) {
            latestValue = *sample;
            // Send data back
            skeletonEvent.Send(*sample);
        });
    });
}

/// @brief Binary tests for COM S2S.
/// @page BT_S2S
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_S2S
///     :id: TS_BT_S2S
///     :status: accepted
///     :tests: SWS_CM_EXT_90421_1, PRS_E2E_00668, SC_COM_S2S, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Scope**
///             Tests that S2S works correctly.
///             Tests that ProfileCheckStatus is set correctly.
///             Tests that the E2E State Machines Config works correctly.
///         **Test Design**
///             The test setup consists on starting two machines. On one machine the adaptive test
///             application and daemons are started, and on the other scapy scripts are started.
///             When the test application is ready, it will notify the scapy machine to start sending
///             message which have E2E settings of each Profile. The application receives message and
///             check that the recevied message is correctly, ProfileCheckStatus is set correctly and
///             the E2E State Machines Config works correctly. Some test cases are checked in pytest on
///             scapy machine side.
///
///         .. doxygenpage:: BT_S2S_Test_Cases
///             :project: VRTE
/// @endverbatim
/// @}

namespace fixture
{
class BT_S2S : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(MQ_APP_NAME);
        controlSocket.reset(new sock_utils::ClientSock("192.168.111.11", 5200));
        controlSocket->send_message(AdaptiveRequest::OFFER_INSTANCE);
    }

    static void TearDownTestCase()
    {
        ara::core::Deinitialize();
    }

    void SetUp() override
    {
        s2SProxy = GetProxy<proxy>(proxyInstance);
        ASSERT_TRUE(s2SProxy);
    }

    void TearDown() override
    {
        s2SProxy.reset();
    }

    bool Subscribe()
    {
        return SubscribeEvents(s2SProxy->eventU8,
                               s2SProxy->eventU32,
                               s2SProxy->eventI16,
                               s2SProxy->eventI32,
                               s2SProxy->eventStruct,
                               s2SProxy->eventArray,
                               s2SProxy->eventE2E,
                               s2SProxy->eventE2E2,
                               s2SProxy->eventEnum);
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
        });
    }

    void checkStatus(std::queue<ara::com::SamplePtr<const StructE2E>>& samples,
                     pipc::utils::Semaphore& sem,
                     AdaptiveRequest ctrl_msg,
                     ara::com::e2e::ProfileCheckStatus expected_status)
    {
        controlSocket->send_message(ctrl_msg);

        ASSERT_TRUE(sem.waitFor(1s));

        auto& sample = samples.front();
        if (expected_status == ara::com::e2e::ProfileCheckStatus::kOk)
        {
            ASSERT_NE(sample.Get(), nullptr);
            ASSERT_EQ((*sample).group1.a, 0xff);
            ASSERT_EQ((*sample).group2.a, 0xfe);
            ASSERT_EQ((*sample).group2.b, 0xfffd);
            ASSERT_EQ((*sample).group3.a, 0x01);
            ASSERT_EQ((*sample).group4.a, 0xfffffffffffffffc);
            ASSERT_EQ((*sample).group5.a, 0xfb);
            ASSERT_EQ((*sample).data6, 0x01);
        }
        else
        {
            ASSERT_EQ(sample.Get(), nullptr);
        }
        ASSERT_EQ(sample.GetProfileCheckStatus(), expected_status);
        samples.pop();
    }

    template<typename Event>
    void changeStateNodataToInit(Event& e,
                                 std::queue<ara::com::SamplePtr<const StructE2E>>& samples,
                                 AdaptiveRequest ctrl_msg,
                                 pipc::utils::Semaphore& sem)
    {
        EXPECT_EQ(e.GetE2EStateMachineState(), SMState::kNoData);
        checkStatus(samples, sem, ctrl_msg, ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(e.GetE2EStateMachineState(), SMState::kInit);
    }

    template<typename Event>
    void changeStateInitToValid(Event& e,
                                std::queue<ara::com::SamplePtr<const StructE2E>>& samples,
                                AdaptiveRequest ctrl_msg,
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
                                  std::queue<ara::com::SamplePtr<const StructE2E>>& samples,
                                  AdaptiveRequest ctrl_msg,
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

    void WaitForScapyEvents()
    {
        skeleton s2sSkeleton(skeletonInstance);
        s2sSkeleton.OfferService();

        uint8_t u8LatestValue;
        uint32_t u32LatestValue;
        int16_t i16LatestValue;
        int32_t i32LatestValue;
        Struct1 structLatestValue;
        arrayOf10 arrayLatestValue;
        StructE2E structE2ELatestValue;
        DirectionsEnum directionsEnumLatestValue;

        ara::com::e2e::ProfileCheckStatus latestE2EStatus{ara::com::e2e::ProfileCheckStatus::kCheckDisabled};
        ara::com::e2e::ProfileCheckStatus latestNonE2EStatus{ara::com::e2e::ProfileCheckStatus::kCheckDisabled};

        SetEventHandler(s2SProxy->eventU32, s2sSkeleton.eventU32, u32LatestValue);
        SetEventHandler(s2SProxy->eventI16, s2sSkeleton.eventI16, i16LatestValue);
        SetEventHandler(s2SProxy->eventI32, s2sSkeleton.eventI32, i32LatestValue);
        SetEventHandler(s2SProxy->eventStruct, s2sSkeleton.eventStruct, structLatestValue);
        SetEventHandler(s2SProxy->eventArray, s2sSkeleton.eventArray, arrayLatestValue);
        SetEventHandler(s2SProxy->eventEnum, s2sSkeleton.eventEnum, directionsEnumLatestValue);

        s2SProxy->eventE2E.SetReceiveHandler([&]() {
                s2SProxy->eventE2E.GetNewSamples([&](const ara::com::SamplePtr<const StructE2E>& sample) {
                        latestE2EStatus = sample.GetProfileCheckStatus();
                        if (latestE2EStatus == ara::com::e2e::ProfileCheckStatus::kOk)
                        {
                        structE2ELatestValue = *sample;
                        // Send data back
                        s2sSkeleton.eventE2E.Send(*sample);
                        }
                        });
                });
        s2SProxy->eventU8.SetReceiveHandler([&]() {
                s2SProxy->eventU8.GetNewSamples([&](const ara::com::SamplePtr<const uint8_t>& sample) {
                        latestNonE2EStatus = sample.GetProfileCheckStatus();
                        u8LatestValue      = *sample;
                        // Send data back
                        s2sSkeleton.eventU8.Send(*sample);
                        });
                });

        ASSERT_TRUE(Subscribe());

        while (true)
        {
            ScapyRequest request;
            if (controlSocket->get_message(request) != 1)
            {
                break;
            }

            switch (request)
            {
                case kGetLatestU8:
                    controlSocket->send_message(u8LatestValue);
                    break;
                case kGetLatestU32:
                    controlSocket->send_message(u32LatestValue);
                    break;
                case kGetLatestI16:
                    controlSocket->send_message(i16LatestValue);
                    break;
                case kGetLatestI32:
                    controlSocket->send_message(i32LatestValue);
                    break;
                case kGetLatestStruct:
                    controlSocket->send_message(structLatestValue);
                    break;
                case kGetLatestArray:
                    controlSocket->send_message(arrayLatestValue);
                    break;
                case kGetLatestStructE2E:
                    controlSocket->send_message(structE2ELatestValue);
                    break;
                case kGetLatestEnum:
                    controlSocket->send_message(directionsEnumLatestValue);
                    break;
                case kGetSMState:
                    controlSocket->send_message(s2SProxy->eventE2E.GetE2EStateMachineState());
                    break;
                case kGetE2EStatus:
                    controlSocket->send_message(latestE2EStatus);
                    break;
                case kGetSMStateFromNonE2E:
                    controlSocket->send_message(s2SProxy->eventU8.GetE2EStateMachineState());
                    break;
                case kGetE2EStatusFromNonE2E:
                    controlSocket->send_message(latestNonE2EStatus);
                    break;
                default:
                    break;
            }
        }
    }

    std::unique_ptr<proxy> s2SProxy{nullptr};
};

} // namespace fixture

using fixture::BT_S2S;

/// @page BT_S2S_Test_Cases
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
/// @ID{[SWS_CM_EXT_90421_1, PRS_E2E_00668]}
/// @}
TEST_F(BT_S2S, ConfigWindowSizeInit)
{
    std::queue<ara::com::SamplePtr<const StructE2E>> e2eSamples;
    pipc::utils::Semaphore e2eSem{0, false};

    controlSocket->send_message(AdaptiveRequest::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(Subscribe());

    setEventHandler(s2SProxy->eventE2E, e2eSamples, e2eSem);

    controlSocket->send_message(AdaptiveRequest::RESET_COUNTER);

    // Change the SMState to kInit(OkCount = 0, ErrorCount = 0).
    changeStateNodataToInit(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KOK_EVENTS, e2eSem);

    // To make WindowSizeInit = 1(kOk) + x(kWrongSequence) + (MinOkStateInit - 2)(kOk).
    {
        // Receive the kOk event once.
        checkStatus(e2eSamples,
                    e2eSem,
                    AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInit);

        // Receive the kWrongSequence event (WindowSizeInit - MinOkStateInit + 1) times.
        for (uint32_t i = 0; i < WindowSizeInit - MinOkStateInit + 1; i++)
        {
            checkStatus(e2eSamples,
                        e2eSem,
                        AdaptiveRequest::SEND_E2E_KWRONGSEQUENCE_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kWrongSequence);
            EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInit);
        }

        // Receive the kOk event (MinOkStateInit - 2) times.
        for (uint32_t i = 0; i < MinOkStateInit - 2; i++)
        {
            checkStatus(e2eSamples,
                        e2eSem,
                        AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kOk);
            EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInit);
        }
    }

    // Receive the kOk event twice.
    // It would be kInit on the first kOk and kValid on the second kOk.
    checkStatus(e2eSamples,
                e2eSem,
                AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInit);
    checkStatus(e2eSamples,
                e2eSem,
                AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kValid);
}

/// @page BT_S2S_Test_Cases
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
/// @ID{[SWS_CM_EXT_90421_1, PRS_E2E_00668]}
/// @}
TEST_F(BT_S2S, ConfigMinOkStateInit)
{
    std::queue<ara::com::SamplePtr<const StructE2E>> e2eSamples;
    pipc::utils::Semaphore e2eSem{0, false};

    controlSocket->send_message(AdaptiveRequest::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(Subscribe());

    setEventHandler(s2SProxy->eventE2E, e2eSamples, e2eSem);

    controlSocket->send_message(AdaptiveRequest::RESET_COUNTER);

    // Change the SMState to kInit(OkCount = 0, ErrorCount = 0).
    changeStateNodataToInit(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KOK_EVENTS, e2eSem);

    // Receive the kOk event MinOkStateInit times, the SMState is expected to change to kValid.
    for (uint32_t i = 0; i < MinOkStateInit - 1; i++)
    {
        checkStatus(e2eSamples,
                    e2eSem,
                    AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInit);
    }
    checkStatus(e2eSamples,
                e2eSem,
                AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kValid);
}

/// @page BT_S2S_Test_Cases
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
/// @ID{[SWS_CM_EXT_90421_1, PRS_E2E_00668]}
/// @}
TEST_F(BT_S2S, ConfigMaxErrorStateInit)
{
    std::queue<ara::com::SamplePtr<const StructE2E>> e2eSamples;
    pipc::utils::Semaphore e2eSem{0, false};

    controlSocket->send_message(AdaptiveRequest::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(Subscribe());

    setEventHandler(s2SProxy->eventE2E, e2eSamples, e2eSem);

    controlSocket->send_message(AdaptiveRequest::RESET_COUNTER);

    // Change the SMState to kInit(OkCount = 0, ErrorCount = 0).
    changeStateNodataToInit(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KOK_EVENTS, e2eSem);

    // Receive the kError event (MaxErrorStateInit + 1) times, the SMState is expected to change to kInvalid.
    for (uint32_t i = 0; i < MaxErrorStateInit; i++)
    {
        checkStatus(e2eSamples,
                    e2eSem,
                    AdaptiveRequest::SEND_E2E_KERROR_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kError);
        EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInit);
    }
    checkStatus(e2eSamples,
                e2eSem,
                AdaptiveRequest::SEND_E2E_KERROR_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kError);
    EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInvalid);
}

/// @page BT_S2S_Test_Cases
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
///     2. The SMState change to kInvalid in step 7.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90421_1, PRS_E2E_00668]}
/// @}
TEST_F(BT_S2S, ConfigWindowSizeValid)
{
    std::queue<ara::com::SamplePtr<const StructE2E>> e2eSamples;
    pipc::utils::Semaphore e2eSem{0, false};

    controlSocket->send_message(AdaptiveRequest::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(Subscribe());

    setEventHandler(s2SProxy->eventE2E, e2eSamples, e2eSem);

    controlSocket->send_message(AdaptiveRequest::RESET_COUNTER);

    // Change the SMState to kInit.
    changeStateNodataToInit(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KOK_EVENTS, e2eSem);

    // Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
    changeStateInitToValid(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KOK_EVENTS, e2eSem);

    // To make WindowSizeValid = 1(kError) + x(kOk) + (MaxErrorStateValid - 1)(kError)
    {
        // Receive the kError event once(the first kError).
        checkStatus(e2eSamples,
                    e2eSem,
                    AdaptiveRequest::SEND_E2E_KERROR_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kError);
        EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kValid);

        // x = WindowSizeValid - 1 - (MaxErrorStateValid - 1) =  WindowSizeValid - MaxErrorStateValid
        // Receive the kOk event (WindowSizeValid - MaxErrorStateValid) times.
        for (uint32_t i = 0; i < WindowSizeValid - MaxErrorStateValid; i++)
        {
            checkStatus(e2eSamples,
                        e2eSem,
                        AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kOk);
            EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kValid);
        }

        // Receive the kError event (MaxErrorStateValid - 1) times.
        for (uint32_t i = 0; i < MaxErrorStateValid - 1; i++)
        {
            checkStatus(e2eSamples,
                        e2eSem,
                        AdaptiveRequest::SEND_E2E_KERROR_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kError);
            EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kValid);
        }
    }

    // Receive the kError event once.
    // The first kError is outside the WindowSizeValid range, so SMState remains kValid.
    checkStatus(e2eSamples,
                e2eSem,
                AdaptiveRequest::SEND_E2E_KERROR_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kError);
    EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kValid);

    // Receive the kError event once, SMState change to kInvalid.
    checkStatus(e2eSamples,
                e2eSem,
                AdaptiveRequest::SEND_E2E_KERROR_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kError);
    EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInvalid);
}

/// @page BT_S2S_Test_Cases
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
/// @ID{[SWS_CM_EXT_90421_1, PRS_E2E_00668]}
/// @}
TEST_F(BT_S2S, ConfigMinOkStateValid)
{
    std::queue<ara::com::SamplePtr<const StructE2E>> e2eSamples;
    pipc::utils::Semaphore e2eSem{0, false};

    controlSocket->send_message(AdaptiveRequest::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(Subscribe());

    setEventHandler(s2SProxy->eventE2E, e2eSamples, e2eSem);

    controlSocket->send_message(AdaptiveRequest::RESET_COUNTER);

    // Change the SMState to kInit.
    changeStateNodataToInit(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KOK_EVENTS, e2eSem);

    // Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
    changeStateInitToValid(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KOK_EVENTS, e2eSem);

    // Receive the kRepeated event (WindowSizeValid - MinOkStateValid + 1) times.
    // note: MinOkStateInit > MinOkStateValid
    // SMState change to kInvalid.
    for (uint32_t i = 0; i < WindowSizeValid - MinOkStateValid; i++)
    {
        checkStatus(e2eSamples,
                    e2eSem,
                    AdaptiveRequest::SEND_E2E_KREPEATED_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kRepeated);
        EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kValid);
    }
    checkStatus(e2eSamples,
                e2eSem,
                AdaptiveRequest::SEND_E2E_KREPEATED_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kRepeated);
    EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInvalid);
}

/// @page BT_S2S_Test_Cases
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
/// @ID{[SWS_CM_EXT_90421_1, PRS_E2E_00668]}
/// @}
TEST_F(BT_S2S, ConfigMaxErrorStateValid)
{
    std::queue<ara::com::SamplePtr<const StructE2E>> e2eSamples;
    pipc::utils::Semaphore e2eSem{0, false};

    controlSocket->send_message(AdaptiveRequest::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(Subscribe());

    setEventHandler(s2SProxy->eventE2E, e2eSamples, e2eSem);

    controlSocket->send_message(AdaptiveRequest::RESET_COUNTER);

    // Change the SMState to kInit.
    changeStateNodataToInit(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KOK_EVENTS, e2eSem);

    // Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
    changeStateInitToValid(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KOK_EVENTS, e2eSem);

    // Receive the kError event until ErrorCount > MaxErrorStateValid.
    // The SMState is expected to change to kInvalid.
    for (uint32_t i = 0; i < MaxErrorStateValid; i++)
    {
        checkStatus(e2eSamples,
                    e2eSem,
                    AdaptiveRequest::SEND_E2E_KERROR_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kError);
        EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kValid);
    }
    checkStatus(e2eSamples,
                e2eSem,
                AdaptiveRequest::SEND_E2E_KERROR_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kError);
    EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInvalid);
}

/// @page BT_S2S_Test_Cases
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
/// @ID{[SWS_CM_EXT_90421_1, PRS_E2E_00668]}
/// @}
TEST_F(BT_S2S, ConfigWindowSizeInvalid)
{
    std::queue<ara::com::SamplePtr<const StructE2E>> e2eSamples;
    pipc::utils::Semaphore e2eSem{0, false};

    controlSocket->send_message(AdaptiveRequest::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(Subscribe());

    setEventHandler(s2SProxy->eventE2E, e2eSamples, e2eSem);

    controlSocket->send_message(AdaptiveRequest::RESET_COUNTER);

    // Change the SMState to kInit.
    changeStateNodataToInit(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KOK_EVENTS, e2eSem);

    // Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
    changeStateInitToInvalid(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KERROR_EVENTS, e2eSem);

    // To make WindowSizeInvalid = (MaxErrorStateInvalid + 1)(kError) + (WindowSizeInvalid - MaxErrorStateInvalid - 1)(kOk)
    {
        // Receive the kError event (MaxErrorStateInvalid + 1) times.
        for (uint32_t i = 0; i < MaxErrorStateInvalid + 1; i++)
        {
            checkStatus(e2eSamples,
                        e2eSem,
                        AdaptiveRequest::SEND_E2E_KERROR_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kError);
            EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInvalid);
        }

        // Receive the kOk event (WindowSizeInvalid - MaxErrorStateInvalid - 1) times.
        // The SMState remains kInvalid.
        for (uint32_t i = 0; i < WindowSizeInvalid - MaxErrorStateInvalid - 1; i++)
        {
            checkStatus(e2eSamples,
                        e2eSem,
                        AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kOk);
            EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInvalid);
        }
    }

    // Receive the kOk event once.
    // Because the first kError is out of WindowSizeInvalid, the SMState change to kValid.
    checkStatus(e2eSamples,
                e2eSem,
                AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kValid);
}

/// @page BT_S2S_Test_Cases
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
/// @ID{[SWS_CM_EXT_90421_1, PRS_E2E_00668]}
/// @}
TEST_F(BT_S2S, ConfigMinOkStateInvalid)
{
    std::queue<ara::com::SamplePtr<const StructE2E>> e2eSamples;
    pipc::utils::Semaphore e2eSem{0, false};

    controlSocket->send_message(AdaptiveRequest::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(Subscribe());

    setEventHandler(s2SProxy->eventE2E, e2eSamples, e2eSem);

    controlSocket->send_message(AdaptiveRequest::RESET_COUNTER);

    // Change the SMState to kInit.
    changeStateNodataToInit(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KOK_EVENTS, e2eSem);

    // Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
    changeStateInitToInvalid(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KERROR_EVENTS, e2eSem);

    // Receive the kOk event MinOkStateInvalid times.
    // The SMState is expected change to kValid.
    for (uint32_t i = 0; i < MinOkStateInvalid - 1; i++)
    {
        checkStatus(e2eSamples,
                    e2eSem,
                    AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInvalid);
    }
    checkStatus(e2eSamples,
                e2eSem,
                AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kValid);
}

/// @page BT_S2S_Test_Cases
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
/// @ID{[SWS_CM_EXT_90421_1, PRS_E2E_00668]}
/// @}
TEST_F(BT_S2S, ConfigMaxErrorStateInvalid)
{
    std::queue<ara::com::SamplePtr<const StructE2E>> e2eSamples;
    pipc::utils::Semaphore e2eSem{0, false};

    controlSocket->send_message(AdaptiveRequest::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(Subscribe());

    setEventHandler(s2SProxy->eventE2E, e2eSamples, e2eSem);

    controlSocket->send_message(AdaptiveRequest::RESET_COUNTER);

    // Change the SMState to kInit.
    changeStateNodataToInit(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KOK_EVENTS, e2eSem);

    // Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
    changeStateInitToInvalid(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KERROR_EVENTS, e2eSem);

    // Receive the kError event WindowSizeInvalid times.
    for (uint32_t i = 0; i < WindowSizeInvalid; i++)
    {
        checkStatus(e2eSamples,
                    e2eSem,
                    AdaptiveRequest::SEND_E2E_KERROR_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kError);
        EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInvalid);
    }

    // Receive the kOk event until ErrorCount <= MaxErrorStateInvalid.
    for (uint32_t i = 0; i < WindowSizeInvalid - MaxErrorStateInvalid - 1; i++)
    {
        checkStatus(e2eSamples,
                    e2eSem,
                    AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInvalid);
    }
    checkStatus(e2eSamples,
                e2eSem,
                AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                ara::com::e2e::ProfileCheckStatus::kOk);
    EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kValid);
}

/// @page BT_S2S_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case:Test ClearToInvalid by checking whether count is cleared when the state is
/// changed from kInit to kInvalid.**
///
/// **Test Steps**
///     1. Change the SMState of eventE2E2 to kInit.
///     2. Change the SMState of eventE2E2 to kInvalid(OkCount = 0, ErrorCount = MaxErrorStateInit + 1).
///     3. Receive the kOk event until OkCount of eventE2E2 is equal to MinOkStateInvalid.
///     4. Check the SMState of eventE2E2.
///     5. Change the SMState of eventE2E to kInit.
///     6. Change the SMState of eventE2E to kInvalid(OkCount = 0, ErrorCount = 0).
///     7. Receive the kOk event until OkCount of eventE2E is equal to MinOkStateInvalid.
///     8. Check the SMState of eventE2E.
///
/// **Expected Result:**
///     1. The SMState of eventE2E2 remains kInvalid in step 4.
///     2. The SMState of eventE2E is expected change to kValid in step 8.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90421_1, PRS_E2E_00668]}
/// @}
TEST_F(BT_S2S, ConfigClearInitToInvalid)
{
    std::queue<ara::com::SamplePtr<const StructE2E>> e2eSamples;
    pipc::utils::Semaphore e2eSem{0, false};

    std::queue<ara::com::SamplePtr<const StructE2E>> e2e2Samples;
    pipc::utils::Semaphore e2e2Sem{0, false};

    controlSocket->send_message(AdaptiveRequest::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(Subscribe());

    setEventHandler(s2SProxy->eventE2E2, e2e2Samples, e2e2Sem);

    controlSocket->send_message(AdaptiveRequest::RESET_COUNTER);

    // Test not clear.
    {
        // Change the SMState to kInit.
        changeStateNodataToInit(s2SProxy->eventE2E2, e2e2Samples, AdaptiveRequest::SEND_E2E2_KOK_EVENTS, e2e2Sem);

        // Change the SMState to kInvalid(OkCount = 0, ErrorCount = MaxErrorStateInit + 1).
        changeStateInitToInvalid(s2SProxy->eventE2E2,
                                 e2e2Samples,
                                 AdaptiveRequest::SEND_E2E2_KERROR_EVENTS,
                                 e2e2Sem);

        // note: MaxErrorStateInit >= MaxErrorStateInvalid
        // Receive the kOk event until OkCount is equal to MinOkStateInvalid.
        // Because kErrors are not cleared in state kInvalid and ErrorCount should
        // be greater than MaxErrorStateInvalid, the SMState remains kInvalid.
        for (uint32_t i = 0; i < MinOkStateInvalid - 1; i++)
        {
            checkStatus(e2e2Samples,
                        e2e2Sem,
                        AdaptiveRequest::SEND_E2E2_KOK_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kOk);
            EXPECT_EQ(s2SProxy->eventE2E2.GetE2EStateMachineState(), SMState::kInvalid);
        }

        checkStatus(e2e2Samples,
                    e2e2Sem,
                    AdaptiveRequest::SEND_E2E2_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(s2SProxy->eventE2E2.GetE2EStateMachineState(), SMState::kInvalid);
    }

    ASSERT_TRUE(Subscribe());

    setEventHandler(s2SProxy->eventE2E, e2eSamples, e2eSem);

    // Test clear.
    {
        // Change the SMState to kInit.
        changeStateNodataToInit(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KOK_EVENTS, e2eSem);

        // Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
        changeStateInitToInvalid(s2SProxy->eventE2E,
                                 e2eSamples,
                                 AdaptiveRequest::SEND_E2E_KERROR_EVENTS,
                                 e2eSem);

        // note: MaxErrorStateInit >= MaxErrorStateInvalid
        // Receive the kOk event until OkCount is equal to MinOkStateInvalid.
        // The SMState is expect to change to kValid.
        for (uint32_t i = 0; i < MinOkStateInvalid - 1; i++)
        {
            checkStatus(e2eSamples,
                        e2eSem,
                        AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kOk);
            EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInvalid);
        }
        checkStatus(e2eSamples,
                    e2eSem,
                    AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kValid);
    }
}

/// @page BT_S2S_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test ClearToInvalid by checking whether count is cleared when the state is changed from kValid to
/// kInvalid.**
///
/// **Test Steps**
///     1. Change the SMState of eventE2E2 to kInit.
///     2. Change the SMState of eventE2E2 to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
///     3. Change the SMState of eventE2E2 to kInvalid
///        (OkCount = MinOkStateInit, ErrorCount = MaxErrorStateValid + 1).
///     4. Receive the kOk event until OkCount of eventE2E2 is equal to MinOkStateInvalid.
///     5. Check the SMState of eventE2E2.
///     6. Change the SMState of eventE2E to kInit.
///     7. Change the SMState of eventE2E to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
///     8. Change the SMState of eventE2E to kInvalid(OkCount = 0, ErrorCount = 0).
///     9. Receive the kOk event until OkCount of eventE2E is equal to MinOkStateInvalid.
///     10. Check the SMState of eventE2E.
///
/// **Expected Result:**
///     1. The SMState of eventE2E2 remains kInvalid in step 5.
///     2. The SMState of eventE2E is expected change to kValid in step 10.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90421_1, PRS_E2E_00668]}
/// @}
TEST_F(BT_S2S, ConfigClearValidToInvalid)
{
    std::queue<ara::com::SamplePtr<const StructE2E>> e2eSamples;
    pipc::utils::Semaphore e2eSem{0, false};

    std::queue<ara::com::SamplePtr<const StructE2E>> e2e2Samples;
    pipc::utils::Semaphore e2e2Sem{0, false};

    controlSocket->send_message(AdaptiveRequest::WAIT_FOR_EVENTS_SUBSCRIBE);

    // Subscribe
    ASSERT_TRUE(Subscribe());

    setEventHandler(s2SProxy->eventE2E2, e2e2Samples, e2e2Sem);

    controlSocket->send_message(AdaptiveRequest::RESET_COUNTER);

    // Test not clear.
    {
        // Change the SMState to kInit.
        changeStateNodataToInit(s2SProxy->eventE2E2, e2e2Samples, AdaptiveRequest::SEND_E2E2_KOK_EVENTS, e2e2Sem);

        // Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
        changeStateInitToValid(s2SProxy->eventE2E2, e2e2Samples, AdaptiveRequest::SEND_E2E2_KOK_EVENTS, e2e2Sem);

        // Change the SMState to kInvalid(OkCount = MinOkStateInit, ErrorCount = MaxErrorStateValid + 1).
        // note: MinOkStateInit > MinOkStateValid
        for (uint32_t i = 0; i < MaxErrorStateValid; i++)
        {
            checkStatus(e2e2Samples,
                        e2e2Sem,
                        AdaptiveRequest::SEND_E2E2_KERROR_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kError);
            EXPECT_EQ(s2SProxy->eventE2E2.GetE2EStateMachineState(), SMState::kValid);
        }
        checkStatus(e2e2Samples,
                    e2e2Sem,
                    AdaptiveRequest::SEND_E2E2_KERROR_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kError);
        EXPECT_EQ(s2SProxy->eventE2E2.GetE2EStateMachineState(), SMState::kInvalid);

        // Receive the kOk event until OkCount is equal to MinOkStateInvalid.
        // Because kErrors are not cleared in state kInvalid and ErrorCount should
        // be greater than MaxErrorStateInvalid, the SMState remains kInvalid.
        for (uint32_t i = 0; i < MinOkStateInvalid - 1; i++)
        {
            checkStatus(e2e2Samples,
                        e2e2Sem,
                        AdaptiveRequest::SEND_E2E2_KOK_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kOk);
            EXPECT_EQ(s2SProxy->eventE2E2.GetE2EStateMachineState(), SMState::kInvalid);
        }
        checkStatus(e2e2Samples,
                    e2e2Sem,
                    AdaptiveRequest::SEND_E2E2_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(s2SProxy->eventE2E2.GetE2EStateMachineState(), SMState::kInvalid);
    }

    ASSERT_TRUE(Subscribe());

    setEventHandler(s2SProxy->eventE2E, e2eSamples, e2eSem);

    // Test clear.
    {
        // Change the SMState to kInit.
        changeStateNodataToInit(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KOK_EVENTS, e2eSem);

        // Change the SMState to kValid(OkCount = MinOkStateInit, ErrorCount = 0).
        changeStateInitToValid(s2SProxy->eventE2E, e2eSamples, AdaptiveRequest::SEND_E2E_KOK_EVENTS, e2eSem);

        // Change the SMState to kInvalid(OkCount = 0, ErrorCount = 0).
        // note: MinOkStateInit > MinOkStateValid
        for (uint32_t i = 0; i < MaxErrorStateValid; i++)
        {
            checkStatus(e2eSamples,
                        e2eSem,
                        AdaptiveRequest::SEND_E2E_KERROR_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kError);
            EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kValid);
        }
        checkStatus(e2eSamples,
                    e2eSem,
                    AdaptiveRequest::SEND_E2E_KERROR_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kError);
        EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInvalid);

        // Receive the kOk event until OkCount is equal to MinOkStateInvalid.
        // The SMState is expect to change to kValid.
        for (uint32_t i = 0; i < MinOkStateInvalid - 1; i++)
        {
            checkStatus(e2eSamples,
                        e2eSem,
                        AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                        ara::com::e2e::ProfileCheckStatus::kOk);
            EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kInvalid);
        }
        checkStatus(e2eSamples,
                    e2eSem,
                    AdaptiveRequest::SEND_E2E_KOK_EVENTS,
                    ara::com::e2e::ProfileCheckStatus::kOk);
        EXPECT_EQ(s2SProxy->eventE2E.GetE2EStateMachineState(), SMState::kValid);
    }
}

// The test cases are described on the Scapy side.
TEST_F(BT_S2S, S2SCase)
{
    controlSocket->send_message(AdaptiveRequest::EXIT_TEST_CASE);
    WaitForScapyEvents();
}

} // namespace bt_s2s
} // namespace binarytests
} // namespace tests
