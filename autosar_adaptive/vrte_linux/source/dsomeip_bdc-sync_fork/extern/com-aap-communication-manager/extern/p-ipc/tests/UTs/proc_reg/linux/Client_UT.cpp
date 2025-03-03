/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/linux/UdsConnection.hpp"

// Unit under Test
#define private public
#define protected public
#include "Client.cpp"
#undef private
#undef protected

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace proc_reg;

namespace test
{
namespace proc_reg_ut
{
/**
 * @brief Basic function test.
 */
class Client_UT : public ::testing::Test
{
public:
    /** @brief Some messages required for calling sendRequest. */
    ClientMsg clientMsg;
    ServerMsg serverMsg;
    /** @brief Unit under test. */
    Client client;
};

/** @test Call to sendRequest, connect fails. */
TEST_F(Client_UT, sendRequest_Err_connect)
{
    EXPECT_CALL(client.udsConnection_, close);
    EXPECT_CALL(client.udsConnection_, connect(An<const char*>())).WillOnce(Return(ReturnCode::kGeneralError));
    EXPECT_NE(client.sendRequest(clientMsg, serverMsg), ReturnCode::kOk);
}

/** @test Call to sendRequest, send fails. */
TEST_F(Client_UT, sendRequest_Err_send)
{
    EXPECT_CALL(client.udsConnection_, close);
    EXPECT_CALL(client.udsConnection_, connect(An<const char*>())).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(client.udsConnection_, send).WillOnce(Return(ReturnCode::kGeneralError));
    EXPECT_NE(client.sendRequest(clientMsg, serverMsg), ReturnCode::kOk);
}

/** @test Call to sendRequest, recv fails. */
TEST_F(Client_UT, sendRequest_Err_recv)
{
    EXPECT_CALL(client.udsConnection_, close).Times(2);
    EXPECT_CALL(client.udsConnection_, connect(An<const char*>())).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(client.udsConnection_, send).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(client.udsConnection_, recv).WillOnce(Return(false));
    EXPECT_NE(client.sendRequest(clientMsg, serverMsg), ReturnCode::kOk);
}

/** @test Call to sendRequest, success. */
TEST_F(Client_UT, sendRequest_Ok)
{
    EXPECT_CALL(client.udsConnection_, close).Times(2);
    EXPECT_CALL(client.udsConnection_, connect(An<const char*>())).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(client.udsConnection_, send).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(client.udsConnection_, recv).WillOnce(Return(true));
    EXPECT_EQ(client.sendRequest(clientMsg, serverMsg), ReturnCode::kOk);
}

} // namespace proc_reg_ut
} // namespace test
