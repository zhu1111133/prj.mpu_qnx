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

#define private public
#define protected public
#include "pipc/sd/Runtime.hpp"
#undef protected
#undef private

#include "common.hpp"
#include "pipc/pub_sub/Publisher.hpp"
#include "pipc/sd/App.hpp"

#include "gtest/gtest.h"

/// @defgroup BT_sd_check_peer_uid_publisher_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_sd_check_peer_uid_publisher
///     :id: TS_BT_sd_check_peer_uid_publisher
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     - uid_t pipc::network::internal::getPeerUID() const
///         - equivalence classes testing: applicable, the equivalence classes are valid and not valid values, in scope of this BT, *valid values* are tests/expected
///           More testing regarding this in Socket_UT under *network*
///         - boundary testing: not applicable, no boundary testing in scope of this BT
///         - requirement based testing: not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, the returned value of the function is tested (and therefore, the normal and expected behaviour of the function)
///
///     .. doxygengroup:: BT_sd_check_peer_uid_publisher_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class BT_sd_check_peer_uid_publisher : public testing::Test
{
public:
    static void SetUpTestSuite()
    {
        // Change process UID
        SwitchToNonRoot(providerUID);
        sd::Runtime::GetInstance("Publisher_1");
    }

    static void TearDownTestSuite()
    {
        // Root privileges still needed to write test result file
        SwitchToRootUser();
    }
};

/// @addtogroup BT_sd_check_peer_uid_publisher_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Subscribe and check UID**
///
/// **Test Steps**
///     #. Get the publisher instance
///     #. Start offering
///     #. Wait for the client to subscribe
///     #. Check that only one client is subscribed
///     #. Check that the subscribed client UID is the expected one (2345U)
///
/// **Expected Result:**
///     #. Server is able to offer and accept incoming subscriptions
///     #. Return value of the *getPeerUID* is the expected one (2345U)
/// @endverbatim
TEST_F(BT_sd_check_peer_uid_publisher, Subscribe_Check_UID)
{
    // The publisher
    sd::App<pub_sub::Publisher<DATA_CONTAINER>> publisher{publisherId, sd::Runtime::GetInstance()};

    publisher.startOffer();

    while (!publisher.hasSubscribers())
    {
        usleep(100000);
    }

    // We expect one connection with the subscriber process
    EXPECT_EQ(sd::Runtime::GetInstance().procConnectionsRegistry_.size(), 1);
    // Check that the UID of the subcriber process is set correctly
    EXPECT_EQ(sd::Runtime::GetInstance().procConnectionsRegistry_.entries_[0].socket.getPeerUID(), subscriberUID);

    endTestBarrier.wait();
}
