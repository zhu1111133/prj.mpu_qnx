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
#include "pipc/qnx/Channel.hpp"
#include "pipc/qnx/Connection.hpp"
#undef private
#include <functional>
#include <gtest/gtest.h>
#include <iostream>
#include <thread>

using namespace pipc;
using namespace qnx;
using namespace ::testing;

/// @defgroup CT_QnxMp
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: QnxMp_CT
///     :id: TS_CT_QNX_QnxMp
///     :status: accepted
///     :tests: SC_PIPC_QNX
///     :tags: test_interface
///
///         **Test Scope**
///
///             These component tests verify the public member functions of the
///             Channel and Connection class.
///
///         **Test Design**
///
///             Create instances of Channel and Connection, and transport data
///             using the instances.
///
///     .. doxygengroup:: CT_QnxMp_Test_Cases
///         :project: PIPC
/// @endverbatim
class QnxMp_CT : public ::testing::Test
{
public:
    QnxMp_CT()
    {
        channel.create();
    }

    ~QnxMp_CT()
    {
        channel.close();
    }

    /** @brief Unit under test. */
    Channel channel{"qnx_channel"};
    /** @brief Unit under test. */
    Connection connection{"qnx_channel"};
};

/** @brief Wait for a message and check its content. */
void ReceiveMsg(Channel& channel)
{
    qnx::Message<uint32_t> msg;
    qnx::MsgInfo info;
    auto ret = channel.receive(msg, info);
    EXPECT_TRUE(ret);
    EXPECT_EQ(msg.payload, 0xDEADDEE2);
}

/** @brief Wait for a message, check its content and then reply. */
void ReceiveMsgAndReply(Channel& channel)
{
    qnx::Message<uint32_t> msg;
    qnx::MsgInfo info;
    int replyToken;
    auto ret = channel.receive(msg, info, replyToken);
    EXPECT_TRUE(ret);
    EXPECT_EQ(msg.payload, 0xDEADDEE2);
    uint32_t reply = msg.payload + 1U;
    channel.reply(reply, replyToken);
}

/** @brief Wait for a message and check the client's uid. */
void ReceiveMsgAndCheckUid(Channel& channel)
{
    qnx::Message<uid_t> msg;
    qnx::MsgInfo msgInfo;
    struct _client_info clientInfo;
    auto ret = channel.receive(msg, msgInfo);
    EXPECT_TRUE(ret);
    auto scoid = msgInfo.scoid;
    ret        = ConnectClientInfo_r(scoid, &clientInfo, 0);
    EXPECT_EQ(clientInfo.cred.euid, 42U);
}

/// @addtogroup CT_QnxMp_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if a message is received correctly.**
///
/// **Test Steps**
///
///  1. Call send.
///  2. Wait for message and check its payload.
///
/// **Expected Result:**
///
///  1. send returns true.
///  2. receive returns true and payload is same with sent message.
///
/// @endverbatim
TEST_F(QnxMp_CT, Receive)
{
    std::thread receiver{ReceiveMsg, std::ref(channel)};
    qnx::Message<uint32_t> test{0xDEADDEE2};

    ASSERT_TRUE(connection.connect());
    ASSERT_TRUE(connection.send(test));
    receiver.join();
}

/// @addtogroup CT_QnxMp_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if a message is received and replied to correctly.**
///
/// **Test Steps**
///
///  1. Call send.
///  2. Wait for message and check its payload.
///  3. Call reply.
///
/// **Expected Result:**
///
///  1. send returns true.
///  2. receive returns true and payload is same with sent message.
///  3. Reply data is as expected..
///
/// @endverbatim
TEST_F(QnxMp_CT, ReceiveAndReply)
{
    std::thread receiver{ReceiveMsgAndReply, std::ref(channel)};
    qnx::Message<uint32_t> test{0xDEADDEE2};
    uint32_t reply;

    ASSERT_TRUE(connection.connect());
    ASSERT_TRUE(connection.send(test, reply));
    ASSERT_EQ(reply, 0xDEADDEE2 + 1U);
    receiver.join();
}

/// @addtogroup CT_QnxMp_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check if the uid is received correctly.**
///
/// **Test Steps**
///
///  1. Call seteuid.
///  2. Call send.
///  3. Wait for message and check its uid.
///
/// **Expected Result:**
///
///  1. seteuid returns 0.
///  2. send returns true.
///  3. receive returns true and uid is same with sent message.
///
/// @endverbatim
TEST_F(QnxMp_CT, ReceiveAndCheckUid)
{
    std::thread receiver{ReceiveMsgAndCheckUid, std::ref(channel)};
    auto oldUid = getuid();
    ASSERT_EQ(seteuid(42U), 0);
    qnx::Message<uid_t> test{42U};

    ASSERT_TRUE(connection.connect());
    ASSERT_TRUE(connection.send(test));
    receiver.join();
    ASSERT_EQ(seteuid(oldUid), 0);
}
