//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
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

#include "common.hpp"
#include "pipc/pub_sub/Subscriber.hpp"
#include "pipc/sd/App.hpp"

#include "gtest/gtest.h"

using namespace proc_reg;
using namespace pub_sub;

/// @defgroup BT_sd_check_peer_uid_subscriber_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_sd_check_peer_uid_subscriber
///     :id: TS_BT_sd_check_peer_uid_subscriber
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     - uid_t pipc::network::internal::getPeerUID() const
///
///         - equivalence classes testing: applicable, the equivalence classes are valid and not valid values, in scope
///           of this BT, *valid values* are tests/expected
///           More testing regarding this in Socket_UT under *network*
///         - boundary testing: not applicable, no boundary testing in scope of this BT
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, the returned value of the function is tested (and therefore, the normal and
///           expected behaviour of the function)
///
///     .. doxygengroup:: BT_sd_check_peer_uid_subscriber_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class BT_sd_check_peer_uid_subscriber : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        // Change process UID
        SwitchToNonRoot(subscriberUID);
        sd::Runtime::GetInstance("Subscriber_1");
    }

    static void TearDownTestSuite()
    {
        // Root privileges still needed to write test result file
        SwitchToRootUser();
    }
};

/// @addtogroup BT_sd_check_peer_uid_subscriber_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Subscribe and check UID**
///
/// **Test Steps**
///
///     #. Get the subscriber instance
///     #. Register subscriptionStateChangeCbk and eventReceiveCbk
///     #. Send subscribe
///     #. Check that we are connected to only one publisher
///     #. Check that the publisher's UID is the expected one (1234U)
///
/// **Expected Result:**
///
///     #. Client is able to subscribe and connect to the publisher
///     #. Return value of the *getPeerUID* is the expected one (1234U)
/// @endverbatim
TEST_F(BT_sd_check_peer_uid_subscriber, Subscribe_Check_UID)
{
    sd::App<Subscriber<DATA_CONTAINER>> subscriber{publisherId, sd::Runtime::GetInstance()};

    subscriber.registerSubscriptionStateChangeCbk({pipc::utils::CreateWithLambda{},
                                                   [](decltype(*this)&, pub_sub::SubscriberPublicState state) {
                                                       PIPC_LOG_DEBUG() << "SubscriptionStateChangeHandler: Changed to "
                                                                        << ToString(state);
                                                   },
                                                   *this});
    subscriber.registerEventReceivedCbk(
        {pipc::utils::CreateWithLambda{},
         [](decltype(*this)&) { PIPC_LOG_DEBUG() << "EventReceiveHandler: Received a new value."; },
         *this});

    subscriber.subscribe();

    while (subscriber.getSubscriptionState() != SubscriberPublicState::kSubscribed)
        ;

    // We expect one connection with the provider process
    EXPECT_EQ(sd::Runtime::GetInstance().procConnectionsRegistry_.size(), 1);
    // Check that the UID of the provider process is set correctly
    EXPECT_EQ(sd::Runtime::GetInstance().procConnectionsRegistry_.entries_[0].socket.getPeerUID(), providerUID);

    endTestBarrier.wait();
}
