/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "common.hpp"
#include "pipc/sd/Runtime.hpp"
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

namespace test
{
namespace sd_disconnect_bt
{
/**
 * @brief BTs for disconnect use cases.
 *
 * Tests various scenarios of disconnected providers & procs.
 */
class sd_disconnect_BT : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        pipc::sd::Runtime::GetInstance("Subscriber");
    }

    void init(const session::ProviderId& providerId)
    {
        subscriberOptional.emplace(providerId, pipc::sd::Runtime::GetInstance());

        subscriber.registerSubscriptionStateChangeCbk([&](pub_sub::SubscriberPublicState state) {
            PIPC_LOG_DEBUG() << "SubscriptionStateChangeHandler: Changed to " << ToString(state) << std::endl;
            if (state == SubscriberPublicState::kSubscribed)
            {
                subscribedSignal.post();
            }
            else if (state == SubscriberPublicState::kSubscriptionPending)
            {
                subscriptionPendingSignal.post();
            }
        });

        subscriber.registerEventReceivedCbk([&]() {
            PIPC_LOG_DEBUG() << "EventReceiveHandler: Received a new value." << std::endl;
            eventReceivedSignal.post();
        });

        subscriber.subscribe();
    }

    void runSubscriber(SharedBarrier& barrier)
    {
        // Wait for subscription
        subscribedSignal.wait();

        // Sync on subscriber subscribed
        barrier.wait();

        // Now wait until we receive something from the publisher
        PIPC_LOG_DEBUG() << "Waiting for data from publisher." << std::endl;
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

/**
 * @brief Disconnect recognition of a publisher.
 *
 * The process containing the publisher constructs it, destroys it
 * and then constructs it again.
 */
TEST_F(sd_disconnect_BT, publisher_disconnect)
{
    init(publisherIdDisconnect);
    SharedBarrier barrier{"publisher_disconnect", 2};

    runSubscriber(barrier);

    // Wait for disconnect
    subscriptionPendingSignal.wait();

    runSubscriber(barrier);
}

/**
 * @brief Abort recognition of a publisher.
 *
 * The process containing the publisher constructs it and then terminates abnormally.
 * The process (more specifically a different one, but with the same credentials)
 * comes back online and constructs it again.
 */
TEST_F(sd_disconnect_BT, publisher_abort)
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
