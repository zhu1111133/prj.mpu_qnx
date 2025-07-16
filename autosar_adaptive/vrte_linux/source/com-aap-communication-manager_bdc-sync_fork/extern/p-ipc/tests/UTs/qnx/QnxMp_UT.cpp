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

/**
 * @brief Basic function test.
 */
class T_QnxMp_UT : public ::testing::Test
{
public:
    T_QnxMp_UT()
    {
        channel.create();
        EXPECT_TRUE(connection.connect());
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

/**
 * @test Check if a message is received correctly.
 */
TEST_F(T_QnxMp_UT, Receive)
{
    std::thread receiver{ReceiveMsg, std::ref(channel)};
    qnx::Message<uint32_t> test{0xDEADDEE2};
    ASSERT_TRUE(connection.send(test));
    receiver.join();
}

/**
 * @test Check if a message is received and replied to correctly.
 */
TEST_F(T_QnxMp_UT, ReceiveAndReply)
{
    std::thread receiver{ReceiveMsgAndReply, std::ref(channel)};
    qnx::Message<uint32_t> test{0xDEADDEE2};
    uint32_t reply;
    ASSERT_TRUE(connection.send(test, reply));
    ASSERT_EQ(reply, 0xDEADDEE2 + 1U);
    receiver.join();
}

/**
 * @test Check if the uid is received correctly.
 */
TEST_F(T_QnxMp_UT, ReceiveAndCheckUid)
{
    std::thread receiver{ReceiveMsgAndCheckUid, std::ref(channel)};
    auto oldUid = getuid();
    ASSERT_EQ(seteuid(42U), 0);
    qnx::Message<uid_t> test{42U};
    ASSERT_TRUE(connection.send(test));
    receiver.join();
    ASSERT_EQ(seteuid(oldUid), 0);
}
