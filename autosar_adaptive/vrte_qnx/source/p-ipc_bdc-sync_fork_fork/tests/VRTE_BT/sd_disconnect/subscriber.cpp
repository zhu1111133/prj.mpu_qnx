//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "common.hpp"
#include "pipc/sd/Runtime.hpp"
#include "pipc/utils/Command.hpp"
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

namespace test
{
namespace sd_disconnect_bt
{
/// @defgroup BT_sd_disconnect_subscriber_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_sd_disconnect_subscriber
///     :id: TS_BT_sd_disconnect_subscriber
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_boundary, test_interface
///
///     - void pipc::pub_sub::Subscriber::registerSubscriptionStateChangeCbk(utils::Command\<void\*, void(void\*,
///       SubscriberPublicState)\> callback)
///
///         - equivalence classes testing: not applicable in this test, only one lambda function is tested here, more
///           testing regarding this in pub_sub/Subscriber_UT.cpp
///         - boundary testing: is not applicable, no boundary testing in scope of this function.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *registerSubscriptionStateChangeCbk* is a public function of the base class
///           of Subscriber class, that being SubscriberBase
///
///     - void pipc::pub_sub::Subscriber::registerEventReceivedCbk(EventReceivedCmd callback)
///
///         - equivalence classes testing: not applicable in this test, only one lambda function is tested here, more
///           testing regarding this in pub_sub/Subscriber_UT.cpp
///         - boundary testing: is not applicable, no boundary testing in scope of this function.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *registerEventReceivedCbk* is a public function of the base class of
///           Subscriber class, that being SubscriberBase
///
///     - void pipc::pub_sub::Subscriber::subscribe()
///
///         - equivalence classes testing: not applicable, no equivalence classes since the function does not have
///           parameters
///         - boundary testing: is not applicable, no boundary testing in scope of this function.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *subscribe* is a protected function of the base class of Subscriber class,
///           that being SubscriberBase
///
///     - bool pipc::pub_sub::Subscriber::tryReceive(T& value)
///
///         - equivalence classes testing: applicable, different values being sent from the publisher, only partition
///           that is in scope is *valid values are received*
///         - boundary testing: is not applicable, no boundary testing in scope for this function.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *tryReceive* is a public function of the Subscriber class
///
///     - void runSubscriber(SharedBarrier& barrier)
///
///         - equivalence classes testing: not applicable, helper function for the normal execution of the test
///         - boundary testing: not applicable, helper function for the normal execution of the test
///         - requirement based testing: not applicable, helper function for the normal execution of the test
///         - interface testing: not applicable, helper function for the normal execution of the test
///
///     .. doxygengroup:: BT_sd_disconnect_subscriber_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class BT_sd_disconnect_subscriber : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        pipc::sd::Runtime::GetInstance("Subscriber");
    }

    void init(const session::ProviderId& providerId)
    {
        subscriberOptional.emplace(providerId, pipc::sd::Runtime::GetInstance());

        subscriber.registerSubscriptionStateChangeCbk(
            {pipc::utils::CreateWithLambda{},
             [](BT_sd_disconnect_subscriber& obj, pub_sub::SubscriberPublicState state) {
                 PIPC_LOG_DEBUG() << "SubscriptionStateChangeHandler: Changed to " << ToString(state);
                 if (state == SubscriberPublicState::kSubscribed)
                 {
                     obj.subscribedSignal.post();
                 }
                 else if (state == SubscriberPublicState::kSubscriptionPending)
                 {
                     obj.subscriptionPendingSignal.post();
                 }
             },
             *this});

        subscriber.registerEventReceivedCbk({pipc::utils::CreateWithLambda{},
                                             [](BT_sd_disconnect_subscriber& obj) {
                                                 PIPC_LOG_DEBUG() << "EventReceiveHandler: Received a new value.";
                                                 obj.eventReceivedSignal.post();
                                             },
                                             *this});

        subscriber.subscribe();
    }

    void runSubscriber(SharedBarrier& barrier)
    {
        // Wait for subscription
        subscribedSignal.wait();

        // Sync on subscriber subscribed
        barrier.wait();

        // Now wait until we receive something from the publisher
        PIPC_LOG_DEBUG() << "Waiting for data from publisher.";
        DATA_CONTAINER valRx;

        eventReceivedSignal.wait();
        subscriber.tryReceive(valRx);
        ASSERT_EQ(valRx.payload[0], 42);
        ASSERT_EQ(valRx.payload[1], 42);

        eventReceivedSignal.wait();
        subscriber.tryReceive(valRx);
        ASSERT_EQ(valRx.payload[0], 43);
        ASSERT_EQ(valRx.payload[1], 43);

        // Sync on data received
        barrier.wait();
    }

    /** @brief Subscriber used for testing. */
    utils::Optional<TestSubscriber> subscriberOptional;
    TestSubscriber& subscriber = *subscriberOptional;
    /** @brief Signal to recognize change to subscribed state. */
    utils::FastSemaphore subscribedSignal{0, false};
    /** @brief Signal to recognize change to subscription pending. */
    utils::FastSemaphore subscriptionPendingSignal{0, false};
    /** @brief Signal to recognize event received. */
    utils::FastSemaphore eventReceivedSignal{0, false};
};

/// @addtogroup BT_sd_disconnect_subscriber_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Publisher disconnect**
///
/// **Test Steps**
///
///     #. Create subscriber
///     #. Subscriber to the first publisher
///     #. Execute runSubscriber() which itself waits for the subscriber to be connected to the publisher
///        and receives two values twice
///     #. The provider sends data then disconnects normally
///     #. Provider comes back online (same process, same credentials) and sends data
///     #. Provider disconnects normally
///
/// **Expected Result:**
///
///     #. Subscriber is able to receive data before and after reconnection to the publisher
/// @endverbatim
TEST_F(BT_sd_disconnect_subscriber, publisher_disconnect)
{
    init(publisherIdDisconnect);
    SharedBarrier barrier{"publisher_disconnect", 2};

    runSubscriber(barrier);

    // Wait for disconnect
    subscriptionPendingSignal.wait();

    runSubscriber(barrier);
}

/// @addtogroup BT_sd_disconnect_subscriber_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Publisher abort**
///
/// **Test Steps**
///     #. Create subscriber
///     #. Subscriber to the first publisher
///     #. Execute runSubscriber() which itself waits for the subscriber to be connected to the publisher
///        and receives two values twice
///     #. The provider sends data then aborts
///     #. Provider comes back online (different process but with the same credentials) and sends data
///     #. Provider disconnects normally
///
/// **Expected Result:**
///     #. Subscriber is able to receive data before and after the abort of the publisher
/// @endverbatim
TEST_F(BT_sd_disconnect_subscriber, publisher_abort)
{
    init(publisherIdAbort);
    SharedBarrier barrier{"publisher_abort", 2};
    SharedBarrier barrier2{"publisher_abort_reconnect", 2};

    runSubscriber(barrier);

    // Wait for disconnect
    subscriptionPendingSignal.wait();

    // Sync on re-init phase of aborted publisher process
    barrier2.wait();

    runSubscriber(barrier);
}

} // namespace sd_disconnect_bt
} // namespace test
