/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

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

#include "gtest/gtest.h"

#define APP_NAME "/BT_E2E_app1" // unique identifier

using namespace com::testing::proxy;
using namespace com::testing::bt::e2e::proxy;
using SMState = ara::com::e2e::SMState;

struct EventProfile {
    ara::com::ProxyEvent<ProtectMeMessage>& event;
    ProfileType profile;
};

/*
 * The testController proxy instance to control the tests.
 */
std::unique_ptr<TestControllerProxyImpl> testControllerProxy;

///
/// @defgroup BT_E2E_tests BT E2E tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_E2E
///     :id: TS_BT_E2E
///     :status: accepted
///     :tests: SWS_CM_10475, SWS_CM_90420,
///             SWS_CM_90431, SC_COM_E2E, SC_COM_ARA_COM,
///             PUB_COM_PROXY_SKELETON, SB_LIB_COM_MNGR
///
///         **Test Design**
///
///            Testing that the data protection mechanisms of E2E for events are working correctly
///
///         .. doxygengroup:: BT_E2E_Test_Cases
///             :project: VRTE
///
/// @endverbatim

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

        protectedEvents.push_back(EventProfile {dataE2EProtectionProxy->ProtectMe_Profile4, kProfile4});
        protectedEvents.push_back(EventProfile {dataE2EProtectionProxy->ProtectMe_Profile5, kProfile5});
        protectedEvents.push_back(EventProfile {dataE2EProtectionProxy->ProtectMe_Profile6, kProfile6});
        protectedEvents.push_back(EventProfile {dataE2EProtectionProxy->ProtectMe_Profile7, kProfile7});
        protectedEvents.push_back(EventProfile {dataE2EProtectionProxy->ProtectMe_Profile11DataModeNibble, kProfile11Nibble});
        protectedEvents.push_back(EventProfile {dataE2EProtectionProxy->ProtectMe_Profile11DataModeBoth  , kProfile11Both  });
    }

    void TearDown() override
    {
        // Notify the other app to stop offer ExampleService.
        testControllerProxy->callAction<TestControllerMsg>(TestControllerMsgs::StopOfferService{});
        dataE2EProtectionProxy.reset();
    }

    // Check the each sample in the container to have ProfileCheckStatus Ok and to have the correct information from
    // the sender application
    void checkContainer(const ara::com::SampleContainer<ara::com::SamplePtr<ProtectMeMessage const>>& container)
    {
        uint32_t sampleCount = 0;
        for (auto& sample : container)
        {
            EXPECT_EQ(sample.GetProfileCheckStatus(), ara::com::e2e::ProfileCheckStatus::kOk)
                    << " in sample count " << sampleCount;

            for (uint32_t i = 0; i < sample->Data.size(); i++)
            {
                EXPECT_EQ(sample->Data[i], i);
            }
            sampleCount++;
        }
    }

    void performGetSamples(const uint8_t nrOfExpectedEvents, EventProfile eventProfile, const SMState expectedMachineState)
    {
        auto &event= eventProfile.event;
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
        testControllerProxy->callActionWithReturn<TestControllerMsg>(TestControllerMsgs::SendProtectedEvent{profile, nrOfExpectedEvents});

        // Check that we didnt timeout and we got the correct values.
        EXPECT_TRUE(sem.waitFor(timeout));

        // Check machine state
        EXPECT_EQ(event.GetE2EStateMachineState(), expectedMachineState);

        // Check values from app3
        checkContainer(samples);
    }

    // The general timeout used throughout the whole test for sem_wait or future_wait.
    const std::chrono::seconds timeout{100};

    std::unique_ptr<IDataE2EProtectionProxy> dataE2EProtectionProxy{nullptr};
    ara::core::Vector<EventProfile> protectedEvents;
};

/// @addtogroup BT_E2E_Test_Cases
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
///
/// **Expected Result:**
///
///  Each event should have a getter function to access the SM status.
///  After calling the GetE2EStateMachineState, access to global SMState should be provided.
///
/// @endverbatim

TEST_F(BT_E2E, ProtectEventStateMachine)
{
    // Check no data state
    for(auto& eventPair: protectedEvents)
        EXPECT_EQ(eventPair.event.GetE2EStateMachineState(), SMState::kNoData);

    // Check init state after some samples 
    for(auto& eventPair: protectedEvents)
        performGetSamples(2, eventPair, SMState::kInit);

    // Check valid state after some more samples 
    for(auto& eventPair: protectedEvents)
        performGetSamples(10, eventPair, SMState::kValid);

    // Check invalid state after no data samples
    for(auto& eventPair: protectedEvents)
    {
        auto& event = eventPair.event;

        for(int i = 0; i < 100; ++i)
        {
            event.GetNewSamples([&](ara::com::SamplePtr<ProtectMeMessage const>) {
                EXPECT_TRUE(false);
            });
        }

        EXPECT_EQ(event.GetE2EStateMachineState(), SMState::kInvalid);
    }
}
