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

#include "pipc/pub_sub/Subscriber.hpp"

#include "Barrier.hpp"
#include "common.hpp"
#include "pipc/sd/App.hpp"
#include "pipc/sd/Runtime.hpp"
#include "pipc/utils/Command.hpp"

#include "gtest/gtest.h"

using namespace proc_reg;
using namespace pub_sub;

/// @defgroup BT_SD_Multi_Pub_Sub_Subscriber_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_SD_Multi_Pub_Sub_Subscriber
///     :id: TS_BT_SD_Multi_Pub_Sub_Subscriber
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     - Runtime& pipc::sd::Runtime::GetInstance(const char* name)
///
///         - equivalence classes testing: applicable, identified partitions are *valid* and *invalid* values for *name*
///           parameter, *valid* values are in scope
///         - boundary testing: not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable *GetInstance* is a public function of the Runtime class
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
///     - SubscriberPublicState pipc::pub_sub::SubscriberBase::getSubscriptionState() const
///
///         - equivalence classes testing: not applicable, no equivalence classes since the function does not have
///           parameters
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, *subscribe* is a public function of the base class of Subscriber class,
///           that being SubscriberBase
///
///     - void testThread(): helper function for normal running of the test
///
///         - testing methods rationales are not applicable for this function
///
///     .. doxygengroup:: BT_SD_Multi_Pub_Sub_Subscriber_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class BT_SD_Multi_Pub_Sub_Subscriber : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        sd::Runtime::GetInstance("Subscriber_1");
    }

    void testThread()
    {
        barrier.wait();

        auto& sdRuntime = sd::Runtime::GetInstance();
        sd::App<Subscriber<DATA_CONTAINER>> subscriber{publisherId, sdRuntime};

        subscriber.registerSubscriptionStateChangeCbk(
            {pipc::utils::CreateWithLambda{},
             [](BT_SD_Multi_Pub_Sub_Subscriber&, pub_sub::SubscriberPublicState state) {
                 PIPC_LOG_DEBUG() << "SubscriptionStateChangeHandler: Changed to " << ToString(state);
             },
             *this});
        subscriber.registerEventReceivedCbk(
            {pipc::utils::CreateWithLambda{},
             [](BT_SD_Multi_Pub_Sub_Subscriber&) { PIPC_LOG_DEBUG() << "EventReceiveHandler: Received a new value."; },
             *this});

        subscriber.subscribe();

        while (subscriber.getSubscriptionState() != SubscriberPublicState::kSubscribed)
            ;

        // Now poll until we receive something from the publisher
        PIPC_LOG_DEBUG() << "Waiting for data from publisher.";
        DATA_CONTAINER valRx;
        while (!subscriber.tryReceive(valRx))
            ;
        ASSERT_EQ(valRx.payload[0], 42);
        ASSERT_EQ(valRx.payload[1], 42);
        while (!subscriber.tryReceive(valRx))
            ;
        ASSERT_EQ(valRx.payload[0], 43);
        ASSERT_EQ(valRx.payload[1], 43);
    }

    Barrier barrier{6};
};

/// @addtogroup BT_SD_Multi_Pub_Sub_Subscriber_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Subscribe, send receive**
///
/// **Test Steps**
///
///     #. Start 5 threads that run testThread() function
///     #. For each thread:
///
///         #. Get current instance of subscriber for which the publisher's id is publisherId{12, 10, 1};
///         #. Register subscriptionStateChangeCbk and eventReceivedCbk
///         #. Subscribe
///         #. While the state is not subscribed, wait
///         #. TryReceive data that was sent by the publisher
///         #. Assert that the value received is 42
///         #. TryReceive data that was sent by the publisher
///         #. Assert that the values received is 42
///
///     #. Wait for the test to finish
///
/// **Expected Result:**
///
///     #. Clients are able to subscribe to the publishers and receive data
///     #. Values received by the clients are the expected ones (42 and 43)
///
/// @endverbatim
TEST_F(BT_SD_Multi_Pub_Sub_Subscriber, Subscribe_Send_Receive)
{
    std::thread t1{&BT_SD_Multi_Pub_Sub_Subscriber::testThread, this};
    std::thread t2{&BT_SD_Multi_Pub_Sub_Subscriber::testThread, this};
    std::thread t3{&BT_SD_Multi_Pub_Sub_Subscriber::testThread, this};
    std::thread t4{&BT_SD_Multi_Pub_Sub_Subscriber::testThread, this};
    std::thread t5{&BT_SD_Multi_Pub_Sub_Subscriber::testThread, this};

    barrier.wait();

    t1.join();
    t2.join();
    t3.join();
    t4.join();
    t5.join();

    endTestBarrier.wait();
}
