//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "pipc/session/UserMsg.hpp"

#include <gtest/gtest.h>

using namespace pipc;
using namespace session;
using namespace ::testing;

/// @defgroup UserMsg_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: UserMsg_UT
///     :id: TS_UT_UserMsg
///     :status: accepted
///     :tests: SC_PIPC_SESSION
///     :tags: test_interface, test_equi_class
///
///     **Test Design**
///         The main scope of this test is to check the Session UserMsg class public methods
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable for UserMsgs::ConnectionRequest.
///         - **boundary testing** is not applicable, no superior nor inferior limits are involved.
///         - **requirement based testing** is not applicable, requirements are not present, but they are tested in COM.
///         - **interface testing** is applicable, all public functions of session UserMsgs class are tested.
///
///     **Extended test techniques rationale**
///
///         - bool pipc::session::UserMsgs::ConnectionRequest::operator==(const ConnectionRequest& other)
///             - equivalence classes testing: applicable, equal and not equal values used when comparing
///             - interface testing: applicable, this is a public function of the UserMsgs::ConnectionRequest class and it is tested
///
///         - bool pipc::session::UserMsgs::DisconnectNotification::operator==(DisconnectNotification)
///             - equivalence classes testing: not applicable, this functions always returns true
///             - interface testing: applicable, this is a public function of the UserMsgs::DisconnectNotification class and it is tested
///
///     .. doxygengroup:: UserMsg_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class UserMsg_UT : public ::testing::Test
{
public:
    UserMsg_UT()
    {
    }

    /** @brief Unit Under Test. */
    UserMsgs::ConnectionRequest connectionRequest{ProviderId{0xDEAD, 0xC0DE, 0x12}};
    UserMsgs::DisconnectNotification disconnectNotification;
};

/// @addtogroup UserMsg_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: test equality operator**
///
/// **Test Steps**
///     #. In the UT constructor declare and initialize UserMsgs::ConnectionRequest connectionRequest{ProviderId{0xDEAD, 0xC0DE, 0x12}}.
///     #. In the UT constructor declare UserMsgs::DisconnectNotification disconnectNotification.
///     #. Declare and initialize UserMsgs::ConnectionRequest sameConnectionRequest{ProviderId{0xDEAD, 0xC0DE, 0x12}}.
///     #. Declare and initialize UserMsgs::ConnectionRequest differentConnectionRequest{ProviderId{0x123, 0xDEAD, 0x13}}.
///     #. Compare connectionRequest with sameConnectionRequest using equality operator, expect that the return is true.
///     #. Compare connectionRequest with differentConnectionRequest using equality operator, expect that the return is false.
///     #. Declare UserMsgs::DisconnectNotification sameDisconnectNotification.
///     #. Compare disconnectNotification with sameDisconnectNotification using equality operator, expect that the return is true.
///
/// **Expected Result**
///     #. Equality operator works as expected.
///
/// @endverbatim
TEST_F(UserMsg_UT, EqualOperator)
{
    UserMsgs::ConnectionRequest sameConnectionRequest{ProviderId{0xDEAD, 0xC0DE, 0x12}};
    UserMsgs::ConnectionRequest differentConnectionRequest{ProviderId{0x123, 0xDEAD, 0x13}};

    EXPECT_TRUE(connectionRequest == sameConnectionRequest);
    EXPECT_FALSE(connectionRequest == differentConnectionRequest);

    UserMsgs::DisconnectNotification sameDisconnectNotification;

    EXPECT_TRUE(disconnectNotification == sameDisconnectNotification);
}
