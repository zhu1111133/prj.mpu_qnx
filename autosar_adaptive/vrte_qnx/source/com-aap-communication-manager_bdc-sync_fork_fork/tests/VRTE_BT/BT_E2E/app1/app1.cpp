// =================================================================================================
// C O P Y R I G H T
// -------------------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of its
// contents to others without express authorization is prohibited. Offenders will be held liable for
// the payment of damages. All rights reserved in the event of the grant of a patent, utility model
// or design.
// =================================================================================================

// if verbose logging output is needed, uncomment this line
// #define STDOUT_MAX_LOG_LEVEL 6

#include "Definitions.hpp"
#include "TestControllerDefines.hpp"
#include "TestControllerImpl.hpp"
#include "ara/com/e2e/e2e_error_domain.h"
#include "ara/core/initialization.h"
#include "com/testing/bt/e2e/idatae2eprotection_proxy.h"
#include "pipc/utils/Semaphore.hpp"
#include "utils_new.h"

#include "gmock/gmock-matchers.h"
#include "gtest/gtest.h"

#define APP_NAME "/app1" // unique identifier

using namespace com::testing::proxy;
using namespace com::testing::bt::e2e::proxy;
using SMState            = ara::com::e2e::SMState;
using ProfileCheckStatus = ara::com::e2e::ProfileCheckStatus;
namespace tests
{
namespace binarytests
{
namespace bt_e2e
{
namespace
{
struct EventProfile
{
    ara::com::ProxyEvent<ProtectMeMessage>& event;
    ProfileType profile;
};

struct EventProfileTlv
{
    ara::com::ProxyEvent<ProtectMeMessageTlv>& event;
    ProfileType profile;
};

/*
 * The testController proxy instance to control the tests.
 */
std::unique_ptr<TestControllerProxyImpl> testControllerProxy;
} // namespace

/// @brief Binary tests for  E2E (end to end) configuration.
///
/// @page BT_E2E
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_E2E
///     :id: TS_BT_E2E
///     :status: accepted
///     :tests: SWS_CM_EXT_10475, SWS_CM_EXT_90401, SWS_CM_EXT_90407, SWS_CM_EXT_90411, SWS_CM_EXT_90420_1,
///             SWS_CM_EXT_90431_1, PRS_E2E_EXT_00320_00001, PRS_E2E_EXT_00323_00001, SWS_CM_EXT_90413,
///             SWS_CM_EXT_90417, SC_COM_E2E, SC_COM_ARA_COM, PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR, SB_LIB_PIPC
///     :tags: test_req_based
///
///         **Test Design**
///
///            1) Testing that the data protection mechanisms of E2E for events are working correctly.
///            2) In addition it uses different @size annotations as event configuration to check that samples are
///               allocated without errors or exceptions.
///            3) Check the contents of State retrieved by the GetE2EStateMachineState function.
///
///         .. doxygenpage:: BT_E2E_Test_Cases
///             :project: VRTE
///
/// @endverbatim
/// @}

namespace fixture
{
class BT_E2E : public testing::Test
{
protected:
    static void SetUpTestSuite()
    {
        ara::core::Initialize();
        ara::Runtime::GetInstance(APP_NAME);

        testControllerProxy = GetProxy<TestControllerProxyImpl>(testControllerInstance);
        if (testControllerProxy == nullptr)
        {
            std::cerr << "Could not find test controller proxy!" << std::endl;
            std::abort();
        }
    }

    static void TearDownTestSuite()
    {
        testControllerProxy.reset();
    }

    void SetUp()
    {
        // Notify the other app to offer E2EProtectionService.
        testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::OfferService{});

        // Start finding E2EProtectionService.
        dataE2EProtectionProxy = GetProxy<IDataE2EProtectionProxy>(dataE2EProtectionInstance);
        ASSERT_NE(dataE2EProtectionProxy, nullptr) << "Could not find e2e protected proxy!";

        protectedEvents.push_back(EventProfile{dataE2EProtectionProxy->ProtectMe_Profile4, kProfile4});
        protectedEvents.push_back(EventProfile{dataE2EProtectionProxy->ProtectMe_Profile5, kProfile5});
        protectedEvents.push_back(EventProfile{dataE2EProtectionProxy->ProtectMe_Profile6, kProfile6});
        protectedEvents.push_back(EventProfile{dataE2EProtectionProxy->ProtectMe_Profile7, kProfile7});
        protectedEvents.push_back(
            EventProfile{dataE2EProtectionProxy->ProtectMe_Profile11DataModeNibble, kProfile11Nibble});
        protectedEvents.push_back(EventProfile{dataE2EProtectionProxy->ProtectMe_Profile11DataModeBoth, kProfile11Both});
    }

    void TearDown() override
    {
        // Notify the other app to stop offer ExampleService.
        testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{});
        dataE2EProtectionProxy.reset();
    }

    // Check the each sample in the container to have ProfileCheckStatus Ok and to have the correct information from
    // the sender application
    void checkContainer(const ara::com::SampleContainer<ara::com::SamplePtr<ProtectMeMessage const>>& container,
                        const ProfileCheckStatus expectedProfileCheckStatus = ProfileCheckStatus::kOk)
    {
        uint32_t sampleCount = 0;
        for (auto& sample : container)
        {
            EXPECT_EQ(sample.GetProfileCheckStatus(), expectedProfileCheckStatus) << " in sample count " << sampleCount;

            for (uint32_t i = 0; i < sample->Data.size(); i++)
            {
                EXPECT_EQ(sample->Data[i], i);
            }
            sampleCount++;
        }
    }

    void checkContainerWithTvl(const ara::com::SampleContainer<ara::com::SamplePtr<ProtectMeMessageTlv const>>& container,
                               const ProfileCheckStatus expectedProfileCheckStatus = ProfileCheckStatus::kOk)
    {
        uint8_t sampleTlvCount{0U};
        ProtectMeMessageTlv expectedData{ara::core::Optional<uint16_t>(0x3412),
                               ara::core::Optional<ara::core::String>({"This is a test string!"}),
                               ara::core::Optional<ara::core::Vector<uint16_t>>(
                                   ara::core::Vector<uint16_t>(7, 0x3333U))};

        for (auto& sampleTlv : container)
        {
            EXPECT_EQ(sampleTlv.GetProfileCheckStatus(), expectedProfileCheckStatus)
                << " in sample with TLV #" << sampleTlvCount;

            if (sampleTlv->a.has_value())
            {
                ASSERT_TRUE(sampleTlv->a.has_value());
                ASSERT_EQ(*sampleTlv->a, *expectedData.a);
            }

            if (sampleTlv->b.has_value())
            {
                ASSERT_TRUE(expectedData.b.has_value());
                ASSERT_EQ(*sampleTlv->b, *expectedData.b);
            }

            if (sampleTlv->c.has_value() && !sampleTlv->c->empty())
            {
                ASSERT_TRUE(expectedData.c.has_value());
                ASSERT_FALSE(expectedData.c->empty());
                EXPECT_THAT(*sampleTlv->c, testing::ElementsAreArray(*expectedData.c));
            }
            sampleTlvCount++;
        }
    }

    void performGetSamples(const uint8_t nrOfExpectedEvents,
                           EventProfile eventProfile,
                           const SMState expectedMachineState,
                           const ProfileCheckStatus expectedProfileCheckStatus = ProfileCheckStatus::kOk)
    {
        auto& event  = eventProfile.event;
        auto profile = eventProfile.profile;

        pipc::utils::Semaphore sem{0, false};
        ara::com::SampleContainer<ara::com::SamplePtr<ProtectMeMessage const>> samples;
        // Setup event handlers and subscribe
        event.SetReceiveHandler([&]() {
            event.GetNewSamples([&](ara::com::SamplePtr<ProtectMeMessage const> sample) {
                samples.push_back(std::move(sample));
                if (samples.size() == nrOfExpectedEvents)
                {
                    sem.post();
                }
            });
        });

        event.Subscribe(10);
        ASSERT_TRUE(WaitForEventSubscription(event)) << "Subscription to event did not complete";

        // Notify the other app to send events.
        testControllerProxy->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::SendProtectedEvent{profile, nrOfExpectedEvents});

        // Check that we didn't timeout and we got the correct values.
        EXPECT_TRUE(sem.waitFor(timeout));

        // Check machine state
        EXPECT_EQ(event.GetE2EStateMachineState(), expectedMachineState);

        // Check values from app3
        checkContainer(samples, expectedProfileCheckStatus);
    }

    // The general timeout used throughout the whole test for sem_wait or future_wait.
    const std::chrono::seconds timeout{10s};

    std::unique_ptr<IDataE2EProtectionProxy> dataE2EProtectionProxy{nullptr};
    ara::core::Vector<EventProfile> protectedEvents;
};
} // namespace fixture

using fixture::BT_E2E;

/// @page BT_E2E_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The SMState shall be available globally after the last call of the E2E_Check function**
///
/// **Test Steps**
///
///            1. Check the current state machine to be NoData
///            2. App3 sends some samples to App1
///            3. App1 checks the samples and the state machine to be Init
///            4. App3 sends some more samples to App1
///            5. App1 checks the samples and the state machine to be Valid
///            6. App1 calls GetNewSamples when App3 does not sends samples
///            7. App1 checks the state machine to be Invalid
///            8. App1 sends non E2E samples to App1
///            9. App1 checks the samples and the state machine to be StateMDisabled
///
/// **Expected Result:**
///
///  Each event should have a getter function to access the SM status.
///  After calling the GetE2EStateMachineState, access to global SMState should be provided.
///
/// @endverbatim
/// @ID{[PRS_E2E_EXT_00320_00001, SWS_CM_EXT_90413, SWS_CM_EXT_90417]}
/// @ID{[SWS_CM_EXT_10475]}
/// @ID{[SWS_CM_EXT_90401]}
/// @ID{[PRS_E2E_EXT_00323_00001]}
/// @}

TEST_F(BT_E2E, ProtectEventStateMachine)
{
    // Check no data state
    for (auto& eventPair : protectedEvents)
        EXPECT_EQ(eventPair.event.GetE2EStateMachineState(), SMState::kNoData);

    // Check init state after some samples
    for (auto& eventPair : protectedEvents)
        performGetSamples(2, eventPair, SMState::kInit);

    // Check valid state after some more samples
    for (auto& eventPair : protectedEvents)
        performGetSamples(10, eventPair, SMState::kValid);

    // Check invalid state after no data samples
    for (auto& eventPair : protectedEvents)
    {
        auto& event = eventPair.event;

        for (int i = 0; i < 100; ++i)
        {
            event.GetNewSamples([&](ara::com::SamplePtr<ProtectMeMessage const>) { EXPECT_TRUE(false); });
        }

        EXPECT_EQ(event.GetE2EStateMachineState(), SMState::kInvalid);
    }

    // Check StateMDisabled state after non E2E event samples
    EventProfile eventProfileNoe2e{dataE2EProtectionProxy->ProtectMe_NoE2E, kProfileNoE2E};
    performGetSamples(1, eventProfileNoe2e, SMState::kStateMDisabled, ProfileCheckStatus::kCheckDisabled);
}

/// @page BT_E2E_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: GetNewSamples shall first get the collection of all serialized data that have not been fetched during
/// the last call of this GetNewSamples function**
///
/// **Test Steps**
///
///            1. App3 sends some samples to App1
///            2. App1 fetches some of the samples but not all
///            3. App3 sends some more samples to App1
///            4. App1 fetches all samples including what it has not fetched in the last call
///            5. App1 checks the samples to be Valid
///
/// **Expected Result:**
///
///  In the second fetching, App1 gets the collection of all serialized data that has not been fetched during the first.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90407]}
/// @}

TEST_F(BT_E2E, E2EProtectedEventsGetNewSamples)
{
    for (auto& eventPair : protectedEvents)
    {
        auto& event  = eventPair.event;
        auto profile = eventPair.profile;

        pipc::utils::Semaphore sem{0, false};
        ara::com::SampleContainer<ara::com::SamplePtr<ProtectMeMessage const>> samples;
        const uint8_t numOfFirstReceiving  = 9U;
        const uint8_t numOfFirstGetting    = 1U;
        const uint8_t numOfSecondReceiving = 1U;
        const uint8_t numOfSecondGetting   = numOfFirstReceiving + numOfSecondReceiving - numOfFirstGetting;
        uint16_t countOfReceiving          = 0U;

        // Setup event handlers and subscribe
        event.SetReceiveHandler([&]() {
            if ((++countOfReceiving == numOfFirstReceiving)
                || (countOfReceiving == numOfFirstReceiving + numOfSecondReceiving))
            {
                sem.post();
            }
        });

        event.Subscribe(numOfFirstReceiving + numOfSecondReceiving);
        ASSERT_TRUE(WaitForEventSubscription(event)) << "Subscription to event did not complete";

        // Notify the other app to send events.
        testControllerProxy->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::SendProtectedEvent{profile, numOfFirstReceiving});

        EXPECT_TRUE(sem.waitFor(timeout));

        event.GetNewSamples([&](ara::com::SamplePtr<ProtectMeMessage const>
                                    sample) { samples.push_back(std::move(sample)); },
                            numOfFirstGetting);

        EXPECT_EQ(samples.size(), numOfFirstGetting);

        // Notify the other app to send events.
        testControllerProxy->callActionWithReturn<TestControllerMsg>(
            TestControllerMsgs::SendProtectedEvent{profile, numOfSecondReceiving});

        EXPECT_TRUE(sem.waitFor(timeout));

        event.GetNewSamples([&](ara::com::SamplePtr<ProtectMeMessage const>
                                    sample) { samples.push_back(std::move(sample)); },
                            numOfSecondGetting);

        EXPECT_EQ(samples.size(), numOfFirstGetting + numOfSecondGetting);

        // Check values from app3
        checkContainer(samples);
    }
}

/// @page BT_E2E_Test_Cases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: GetNewSamples shall first get the collection of all serialized data, including TLV tags, that have not
///    been fetched during the last call of this GetNewSamples function. This test also validates the TLV functionality.**
///
/// **Test Steps**
///
///            1. App3 sends some samples to App1
///            2. App1 fetches some of the samples but not all
///            3. App3 sends some more samples to App1
///            4. App1 fetches all samples including what it has not fetched in the last call
///            5. App1 checks the samples to be Valid
///
/// **Expected Result:**
///
///  In the second fetching, App1 gets the collection of all serialized data, including TLV tags, that has not been
///  fetched during the first. This confirms the correct handling and fetching of TLV tags functionality.
///
/// @endverbatim
/// @ID{[SWS_CM_EXT_90407]}
/// @}
TEST_F(BT_E2E, E2EProtectedEventsGetNewSamplesTlv)
{
    EventProfileTlv eventTlv{dataE2EProtectionProxy->ProtectMeTlv_Profile4, kTlvProfile4};

    pipc::utils::Semaphore semTlv{0, false};
    ara::com::SampleContainer<ara::com::SamplePtr<ProtectMeMessageTlv const>> samplesTlv;
    const uint8_t numOfFirstReceiving{3U};
    const uint8_t numOfFirstGetting{1U};
    const uint8_t numOfSecondReceiving{1U};
    const uint8_t numOfSecondGetting{numOfFirstReceiving + numOfSecondReceiving - numOfFirstGetting};
    uint16_t countOfReceiving{0U};

    // Setup event handlers and subscribe
    eventTlv.event.SetReceiveHandler([&]() {
        if ((++countOfReceiving == numOfFirstReceiving)
            || (countOfReceiving == numOfFirstReceiving + numOfSecondReceiving))
        {
            semTlv.post();
        }
    });

    eventTlv.event.Subscribe(numOfFirstReceiving + numOfSecondReceiving);
    ASSERT_TRUE(WaitForEventSubscription(eventTlv.event)) << "The subscription to the event did not complete";

    // Notify the other app to send events.
    testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::SendProtectedEvent{eventTlv.profile, numOfFirstReceiving});

    EXPECT_TRUE(semTlv.waitFor(timeout));

    eventTlv.event.GetNewSamples([&](ara::com::SamplePtr<ProtectMeMessageTlv const>
                                         sampleTlv) { samplesTlv.push_back(std::move(sampleTlv)); },
                                 numOfFirstGetting);

    EXPECT_EQ(samplesTlv.size(), numOfFirstGetting);

    // Notify the other App to send events.
    testControllerProxy->callActionWithReturn<TestControllerMsg>(
        TestControllerMsgs::SendProtectedEvent{eventTlv.profile, numOfSecondReceiving});

    EXPECT_TRUE(semTlv.waitFor(timeout));

    eventTlv.event.GetNewSamples([&](ara::com::SamplePtr<ProtectMeMessageTlv const>
                                         sampleTlv) { samplesTlv.push_back(std::move(sampleTlv)); },
                                 numOfSecondGetting);

    EXPECT_EQ(samplesTlv.size(), numOfFirstGetting + numOfSecondGetting);

    // Check values from App3
    checkContainerWithTvl(samplesTlv);
}

} // namespace bt_e2e
} // namespace binarytests
} // namespace tests
