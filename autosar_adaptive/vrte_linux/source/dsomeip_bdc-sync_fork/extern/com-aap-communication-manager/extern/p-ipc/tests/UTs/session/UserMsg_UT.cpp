/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "pipc/session/UserMsg.hpp"

#include <gtest/gtest.h>

using namespace pipc;
using namespace session;
using namespace ::testing;

/**
 * @brief Basic function test.
 */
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

/**
 * @test Test equal operator
 */
TEST_F(UserMsg_UT, EqualOperator)
{
    UserMsgs::ConnectionRequest sameConnectionRequest{ProviderId{0xDEAD, 0xC0DE, 0x12}};
    UserMsgs::ConnectionRequest differentConnectionRequest{ProviderId{0x123, 0xDEAD, 0x13}};

    EXPECT_TRUE(connectionRequest == sameConnectionRequest);
    EXPECT_FALSE(connectionRequest == differentConnectionRequest);

    UserMsgs::DisconnectNotification sameDisconnectNotification;

    EXPECT_TRUE(disconnectNotification == sameDisconnectNotification);
}
