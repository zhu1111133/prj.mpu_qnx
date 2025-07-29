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

#include "pipc/utils/Command.hpp"
#define private public
#define protected public
#include "pipc/sd/Runtime.hpp"
#undef protected
#undef private

#include "Barrier.hpp"
#include "DataContainer.hpp"
#include "SharedBarrier.hpp"
#include "pipc/pub_sub/Publisher.hpp"
#include "pipc/pub_sub/Subscriber.hpp"
#include "pipc/sd/App.hpp"

#include "gtest/gtest.h"

#define DATA_CONTAINER DataContainer<16>

using namespace pipc;
using namespace proc_reg;
using namespace pub_sub;

/// @defgroup BT_sd_loopback_pub_sub_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_sd_loopback_pub_sub
///     :id: TS_BT_sd_loopback_pub_sub
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///
///         The main scope of the test is to check wether or not a publisher and a subscriber
///         that run within the same process will switch to the loopback connectionMode. We expect
///         that this is the case. If the subscriber and publisher are both on the same Process, the ConnectionMode
///         should be kLoopback (same channel for rx \& tx)
///
///     **Test techniques rationale:**
///
///         - equivalence classes testing: applicable, sending of one valid value (42), as such, only partition that is
///           in scope of this BT is *valid values are sent*
///           more testing regarding the loopback connection mode in pimp/Socket_UT.cpp
///         - boundary testing: not applicable, due to the scope of this BT, we only check that communication is
///           possible using loopback connectionMode
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, due to the testing of the connectionMode of the PIMP socket that is used to
///           communicate
///
///     - ReturnCode pipc::pub_sub::Publisher::send(const T& value)
///
///         - equivalence classes testing: applicable, sending of one value (42), as such, only partition that is in
///           scope of this BT is *valid values are sent*
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *send* is a public function of the class Publisher and it is used here
///
///     - ReturnCode pipc::rte::Provider::startOffer()
///
///         - equivalence classes testing: not applicable, function does not have parameters
///         - boundary testing: is not applicable, no boundary testing in scope of this BT
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *startOffer* is a public function of the class Provider, which is one of
///           the base classes of Publisher class
///
///     - void pipc::pub_sub::Subscriber::registerSubscriptionStateChangeCbk(utils::Command\<void\*, void(void\*,
///       SubscriberPublicState)\> callback)
///
///         - equivalence classes testing: not applicable in this test, only one lambda function is tested here, more
///           testing regarding this in pub_sub/Subscriber_UT.cpp
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *registerSubscriptionStateChangeCbk* is a public function of the base class
///           of Subscriber class, that being SubscriberBase
///
///     - void pipc::pub_sub::Subscriber::registerEventReceivedCbk(EventReceivedCmd callback)
///
///         - equivalence classes testing: not applicable in this test, only one lambda function is tested here, more
///           testing regarding this in pub_sub/Subscriber_UT.cpp
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *registerEventReceivedCbk* is a public function of the base class of
///           Subscriber class, that being SubscriberBase
///
///     - void pipc::pub_sub::Subscriber::subscribe()
///
///         - equivalence classes testing: not applicable, no equivalence classes since the function does not have
///           parameters
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *subscribe* is a protected function of the base class of Subscriber class,
///           that being SubscriberBase
///
///     - bool pipc::pub_sub::Subscriber::tryReceive(T& value)
///
///         - equivalence classes testing: applicable, different values being sent from the publisher, only partition
///           that is in scope is *valid values are received*
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are te
///         - interface testing: applicable, *tryReceive* is a public function of the Subscriber class
///
///     - void publisher_loop():
///
///         - testing methods rationale are not applicable to this function because it is a helper function
///         - helper function for normal running of the test
///         - in this function following are checked/done
///
///             - publisher starts offering and wait for subscribers
///             - publisher sends data to the subscriber (42)
///             - it is checked if the connection mode is loopback
///
///     - void subscriber_loop():
///
///         - testing methods rationale are not applicable to this function because it is a helper function
///         - helper function for normal running of the test
///         - in this function following are checked/done
///
///             - subscriber registers subscriptionStateChangeCbk and eventReceiveCbk
///             - subscriber send subscribe to the publisher
///             - subscriber waits for its state to change to kSubscribed
///             - subscriber receives data from the publisher and checks if the correct values was sent (42)
///             - it is checked if the connection mode is loopback
///
///     .. doxygengroup:: BT_sd_loopback_pub_sub_Test_Cases
///         :project: PIPC
/// @endverbatim
class BT_sd_loopback_pub_sub : public testing::Test
{
public:
    using TestPublisher  = sd::App<Publisher<DATA_CONTAINER>>;
    using TestSubscriber = sd::App<Subscriber<DATA_CONTAINER>>;

    static void SetUpTestSuite()
    {
        sd::Runtime::GetInstance("sd_loopback");
    }

    /** @brief the publisher thread. */
    void publisher_loop()
    {
        auto& sdRuntime = sd::Runtime::GetInstance();

        // The publisher
        TestPublisher publisher{publisherId, sdRuntime};

        publisher.startOffer();

        // wait for 1 subscriber
        while (!publisher.hasSubscribers())
        {
            usleep(100000);
        }

        PIPC_LOG_DEBUG() << "Publisher Sending data";
        DATA_CONTAINER valTx{42};
        publisher.send(valTx);
        // Check the ConnectionMode
        EXPECT_EQ(sdRuntime.procConnectionsRegistry_.entries_[0].socket.connectionMode_,
                  pimp::ConnectionMode::kLoopBack);
        endTestBarrier.wait();
    }

    /** @brief the subscriber thread. */
    void subscriber_loop()
    {
        // The subscriber
        auto& sdRuntime = sd::Runtime::GetInstance();
        TestSubscriber subscriber{publisherId, sdRuntime};

        subscriber.registerSubscriptionStateChangeCbk(
            {pipc::utils::CreateWithLambda{},
             [](BT_sd_loopback_pub_sub&, pub_sub::SubscriberPublicState state) {
                 PIPC_LOG_DEBUG() << "SubscriptionStateChangeHandler: Changed to " << ToString(state);
             },
             *this});
        subscriber.registerEventReceivedCbk(
            {pipc::utils::CreateWithLambda{},
             [](BT_sd_loopback_pub_sub&) { PIPC_LOG_DEBUG() << "EventReceiveHandler: Received a new value."; },
             *this});

        subscriber.subscribe();

        // wait till subscribed
        while (subscriber.getSubscriptionState() != SubscriberPublicState::kSubscribed)
            ;

        // Now poll until we receive something from the publisher
        PIPC_LOG_DEBUG() << "Waiting for data from publisher.";
        DATA_CONTAINER valRx;
        while (!subscriber.tryReceive(valRx))
            ;
        ASSERT_EQ(valRx.payload[0], 42);
        ASSERT_EQ(valRx.payload[1], 42);
        // Check the ConnectionMode
        EXPECT_EQ(sdRuntime.procConnectionsRegistry_.entries_[0].socket.connectionMode_,
                  pimp::ConnectionMode::kLoopBack);
        endTestBarrier.wait();
    }

    session::ProviderId publisherId{12, 10, 1};
    SharedBarrier endTestBarrier{"end_barrier_2_threads", 2};
};

/// @addtogroup BT_sd_loopback_pub_sub_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Subscribe then send and receive data**
///
/// **Test Steps**
///
///     #. Publisher thread is started: publisher_loop()
///     #. Subscriber thread is started: subscriber_loop()
///     #. Threads are joined, first the publisher then the subscriber
///
/// **Expected Result:**
///
///     #. The checks are done in publisher_loop() and subscriber_loop(), as such, the expected behaviour is explained
///     in the parent doxygengroup
///     #. It is expected that the checks don't fail and the connectionMode that is used is in fact kLoopBack
///
/// @endverbatim
TEST_F(BT_sd_loopback_pub_sub, Subscribe_Send_Receive)
{
    std::thread t1{&BT_sd_loopback_pub_sub::publisher_loop, this};
    std::thread t2{&BT_sd_loopback_pub_sub::subscriber_loop, this};

    t1.join();
    t2.join();
}
