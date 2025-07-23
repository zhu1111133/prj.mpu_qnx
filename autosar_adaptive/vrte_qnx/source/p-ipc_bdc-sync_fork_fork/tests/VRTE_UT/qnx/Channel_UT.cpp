//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Stubs
#include "stubs/Stub_Qnx.hpp"

// Unit under Test
#define private public
#define ConnectDetach Stub_ConnectDetach
#define MsgReceive_r Stub_MsgReceive_r
#define MsgReply Stub_MsgReply
#define MsgError Stub_MsgError
#define name_attach Stub_name_attach
#define name_detach Stub_name_detach
#include "Channel.cpp"
#undef ConnectDetach
#undef MsgReceive_r
#undef MsgReply
#undef MsgError
#undef name_attach
#undef name_detach
#undef private

// Regular includes
#include <gtest/gtest.h>

using namespace pipc;
using namespace qnx;
using namespace ::testing;
namespace test
{
namespace qnx_ut
{
/// @defgroup Channel_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Channel_UT
///     :id: TS_UT_Channel
///     :status: accepted
///     :tests: SC_PIPC_QNX
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of Channel.
///
///     **Test Design**
///
///         Construct a new Channel instance, call its methods, and check the results.
///
///     .. doxygengroup:: Channel_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Channel_UT : public ::testing::Test
{
public:
    Channel_UT()
    {
        MockQnx = &mockQnx;
    }

    ~Channel_UT()
    {
        if (channel.isOpen_)
        {
            EXPECT_CALL(*MockQnx, name_detach).WillOnce(Return(0));
        }
    }

    // hint: channel depends on mockQnx. Please keep their order.
    mock::Mock_Qnx mockQnx;
    Channel channel{"qnx_channel"};
};

/// @addtogroup Channel_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The constructor with path name.**
///
/// **Test Steps**
///  1. Call constructor with path name.
///  2. Check the values of each field of the object created.
///
/// **Expected Result**
///  1. The value of field name\_ is the same as the value of argument.
///  2. The value of field attach\_ is nullptr.
///  3. The value of field isOpen\_ is false.
///
/// @endverbatim
TEST_F(Channel_UT, constructor)
{
    // hint: the constructor Channel is called within Channel_UT().
    EXPECT_EQ(std::string(channel.name_), "qnx_channel");
    EXPECT_EQ(channel.attach_, nullptr);
    EXPECT_EQ(channel.isOpen_, false);
}

/// @addtogroup Channel_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method create.**
///
/// **Test Steps**
///  1. Call method create to create a channel.
///  2. Check the result of method.
///  3. Call method create again.
///  4. Check the result of method.
///
/// **Expected Result**
///  1. The value of field isOpen\_ is true.
///  2. The value of field attach\_ is the same as the value created.
///  3. The function name_attach is called only once.
///
/// @endverbatim
TEST_F(Channel_UT, create)
{
    name_attach_t attach;

    channel.isOpen_ = false;
    EXPECT_CALL(*MockQnx, name_attach).WillOnce(Return(&attach));
    channel.create();
    EXPECT_TRUE(channel.isOpen_);
    EXPECT_EQ(channel.attach_, &attach);

    // create again and do nothing
    EXPECT_CALL(*MockQnx, name_attach).Times(0);
    channel.create();
    EXPECT_TRUE(channel.isOpen_);
    EXPECT_EQ(channel.attach_, &attach);
}

/// @addtogroup Channel_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method close.**
///
/// **Test Steps**
///  1. Call method close to close a channel.
///  2. Check the result of method.
///  3. Call method close again.
///  4. Check the result of method.
///
/// **Expected Result**
///  1. The value of field isOpen\_ is false.
///  2. The function name_detach is called only once.
///
/// @endverbatim
TEST_F(Channel_UT, close)
{
    channel.isOpen_ = true;
    EXPECT_CALL(*MockQnx, name_detach).WillOnce(Return(0));
    channel.close();
    EXPECT_FALSE(channel.isOpen_);

    // close again and do nothing
    EXPECT_CALL(*MockQnx, name_detach).Times(0);
    channel.close();
    EXPECT_FALSE(channel.isOpen_);
}

/// @addtogroup Channel_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method receive without ReplyToken.**
///
/// **Test Steps**
///  1. Call method receive without ReplyToken to receive a message.
///  2. Check the result of method.
///
/// **Expected Result**
///  1. The result is true, the values of Message and MsgInfo are correct if a message has been received.
///  2. The MsgReply is called if a message and ReplyToken have been received.
///  3. The result is false if the channel is closed.
///
/// @endverbatim
TEST_F(Channel_UT, receive)
{
    Sequence seq;
    pipc::qnx::Message<uint32_t> msg;
    pipc::qnx::MsgInfo info;
    name_attach_t attach{nullptr, 1, 0, {0, 0}};
    channel.attach_ = &attach;

    // received a message
    EXPECT_CALL(*MockQnx, MsgReply(Eq(1), Eq(EOK), Eq(nullptr), Eq(0))).Times(1);
    EXPECT_CALL(*MockQnx, MsgReceive_r(Eq(attach.chid), Eq(&msg), Eq(sizeof(msg)), Eq(&info)))
        .WillOnce([&](int, void* __msg, _Sizet, struct _msg_info* __info) {
            auto _msg                   = static_cast<pipc::qnx::Message<uint32_t>*>(__msg);
            _msg->pulse.type            = _IO_BASE - 1;
            _msg->pulse.subtype         = 1;
            _msg->pulse.code            = 2;
            _msg->pulse.zero[0]         = 0;
            _msg->pulse.zero[1]         = 0;
            _msg->pulse.zero[2]         = 0;
            _msg->pulse.value.sival_int = 3;
            _msg->pulse.scoid           = 4;
            _msg->payload               = 0xDEADDEE2;
            __info->nd                  = 1;
            __info->srcnd               = 2;
            __info->pid                 = 3;
            __info->tid                 = 4;
            __info->chid                = 5;
            __info->scoid               = 6;
            __info->coid                = 7;
            __info->msglen              = 8;
            __info->srcmsglen           = 9;
            __info->dstmsglen           = 10;
            __info->priority            = 11;
            __info->flags               = 12;
            __info->type_id             = 13;
            return 1;
        });
    EXPECT_TRUE(channel.receive(msg, info));
    EXPECT_EQ(msg.payload, 0xDEADDEE2);
    EXPECT_EQ(msg.pulse.type, _IO_BASE - 1);
    EXPECT_EQ(msg.pulse.subtype, 1);
    EXPECT_EQ(msg.pulse.code, 2);
    EXPECT_EQ(msg.pulse.zero[0], 0);
    EXPECT_EQ(msg.pulse.zero[1], 0);
    EXPECT_EQ(msg.pulse.zero[2], 0);
    EXPECT_EQ(msg.pulse.value.sival_int, 3);
    EXPECT_EQ(msg.pulse.scoid, 4);
    EXPECT_EQ(info.nd, 1);
    EXPECT_EQ(info.srcnd, 2);
    EXPECT_EQ(info.pid, 3);
    EXPECT_EQ(info.tid, 4);
    EXPECT_EQ(info.chid, 5);
    EXPECT_EQ(info.scoid, 6);
    EXPECT_EQ(info.coid, 7);
    EXPECT_EQ(info.msglen, 8);
    EXPECT_EQ(info.srcmsglen, 9);
    EXPECT_EQ(info.dstmsglen, 10);
    EXPECT_EQ(info.priority, 11);
    EXPECT_EQ(info.flags, 12);
    EXPECT_EQ(info.type_id, 13);

    // channel is closed.
    EXPECT_CALL(*MockQnx, MsgReceive_r).WillOnce(Return(-ESRCH));
    EXPECT_FALSE(channel.receive(msg, info));
}

/// @addtogroup Channel_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method receive with ReplyToken.**
///
/// **Test Steps**
///  1. Call method receive without ReplyToken to receive a message.
///  2. Check the result of method.
///
/// **Expected Result**
///  1. The result is true, the values of Message and MsgInfo are correct if a message has been received.
///  2. The result is false if the channel is closed.
///
/// @endverbatim
TEST_F(Channel_UT, receive_ReplyToken)
{
    pipc::qnx::Message<uint32_t> msg;
    pipc::qnx::MsgInfo info;
    ReplyToken replyToken{0};
    name_attach_t attach;
    channel.attach_ = &attach;

    // received a message
    EXPECT_CALL(*MockQnx, MsgReceive_r(_, Eq(&msg), _, _))
        .WillOnce([&](int, void* __msg, _Sizet, struct _msg_info* __info) {
            auto _msg                   = static_cast<pipc::qnx::Message<uint32_t>*>(__msg);
            _msg->pulse.type            = _IO_BASE - 1;
            _msg->pulse.subtype         = 1;
            _msg->pulse.code            = 2;
            _msg->pulse.zero[0]         = 0;
            _msg->pulse.zero[1]         = 0;
            _msg->pulse.zero[2]         = 0;
            _msg->pulse.value.sival_int = 3;
            _msg->pulse.scoid           = 4;
            _msg->payload               = 0xDEADDEE2;
            __info->nd                  = 1;
            __info->srcnd               = 2;
            __info->pid                 = 3;
            __info->tid                 = 4;
            __info->chid                = 5;
            __info->scoid               = 6;
            __info->coid                = 7;
            __info->msglen              = 8;
            __info->srcmsglen           = 9;
            __info->dstmsglen           = 10;
            __info->priority            = 11;
            __info->flags               = 12;
            __info->type_id             = 13;
            return 1;
        });
    EXPECT_TRUE(channel.receive(msg, info, replyToken));
    EXPECT_EQ(msg.payload, 0xDEADDEE2);
    EXPECT_EQ(msg.pulse.type, _IO_BASE - 1);
    EXPECT_EQ(msg.pulse.subtype, 1);
    EXPECT_EQ(msg.pulse.code, 2);
    EXPECT_EQ(msg.pulse.zero[0], 0);
    EXPECT_EQ(msg.pulse.zero[1], 0);
    EXPECT_EQ(msg.pulse.zero[2], 0);
    EXPECT_EQ(msg.pulse.value.sival_int, 3);
    EXPECT_EQ(msg.pulse.scoid, 4);
    EXPECT_EQ(info.nd, 1);
    EXPECT_EQ(info.srcnd, 2);
    EXPECT_EQ(info.pid, 3);
    EXPECT_EQ(info.tid, 4);
    EXPECT_EQ(info.chid, 5);
    EXPECT_EQ(info.scoid, 6);
    EXPECT_EQ(info.coid, 7);
    EXPECT_EQ(info.msglen, 8);
    EXPECT_EQ(info.srcmsglen, 9);
    EXPECT_EQ(info.dstmsglen, 10);
    EXPECT_EQ(info.priority, 11);
    EXPECT_EQ(info.flags, 12);
    EXPECT_EQ(info.type_id, 13);
    EXPECT_EQ(replyToken, 1);

    // channel is closed.
    EXPECT_CALL(*MockQnx, MsgReceive_r).WillOnce(Return(-ESRCH));
    EXPECT_FALSE(channel.receive(msg, info));
}

/// @addtogroup Channel_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method receive that performs loop processing.**
///
/// **Test Steps**
///  1. Call method receive to receive a message.
///  2. Check the result of method.
///
/// **Expected Result**
///  1. If a message other than a normal message is received, the loop continues.
///  2. If a pulse other than _PULSE_CODE_DISCONNECT is received, the loop continues.
///  3. If a return code other than -ESRCH is received, the loop continues.
///
/// @endverbatim
TEST_F(Channel_UT, receive_loop)
{
    Sequence seq;
    pipc::qnx::Message<uint32_t> msg;
    pipc::qnx::MsgInfo info;
    name_attach_t attach{nullptr, 1, 0, {0, 0}};
    channel.attach_ = &attach;

    // Handle message
    EXPECT_CALL(*MockQnx, MsgError);
    EXPECT_CALL(*MockQnx, MsgReply).Times(2);
    EXPECT_CALL(*MockQnx, MsgReceive_r(Eq(attach.chid), Eq(&msg), Eq(sizeof(msg)), Eq(&info)))
        .InSequence(seq)
        .WillOnce([&](int, void* __msg, _Sizet, struct _msg_info*) {
            auto _msg        = static_cast<pipc::qnx::Message<uint32_t>*>(__msg);
            _msg->pulse.type = _IO_BASE + 1;
            return 1;
        })
        .WillOnce([&](int, void* __msg, _Sizet, struct _msg_info*) {
            auto _msg        = static_cast<pipc::qnx::Message<uint32_t>*>(__msg);
            _msg->pulse.type = _IO_CONNECT;
            return 1;
        })
        .WillOnce([&](int, void* __msg, _Sizet, struct _msg_info* __info) {
            auto _msg        = static_cast<pipc::qnx::Message<uint32_t>*>(__msg);
            _msg->pulse.type = _IO_BASE - 1;
            _msg->payload    = 0xDEADDEE2;
            __info->scoid    = 3;
            return 1;
        });
    EXPECT_TRUE(channel.receive(msg, info));
    EXPECT_EQ(msg.payload, 0xDEADDEE2);
    EXPECT_EQ(info.scoid, 3);

    // Handle pulse
    EXPECT_CALL(*MockQnx, ConnectDetach);
    EXPECT_CALL(*MockQnx, MsgReceive_r(_, Eq(&msg), _, _))
        .InSequence(seq)
        .WillOnce([&](int, void* __msg, _Sizet, struct _msg_info*) {
            auto _msg        = static_cast<pipc::qnx::Message<uint32_t>*>(__msg);
            _msg->pulse.code = _PULSE_CODE_COIDDEATH;
            return 0;
        })
        .WillOnce([&](int, void* __msg, _Sizet, struct _msg_info*) {
            auto _msg        = static_cast<pipc::qnx::Message<uint32_t>*>(__msg);
            _msg->pulse.code = _PULSE_CODE_MINAVAIL;
            return 0;
        })
        .WillOnce([&](int, void* __msg, _Sizet, struct _msg_info*) {
            auto _msg        = static_cast<pipc::qnx::Message<uint32_t>*>(__msg);
            _msg->pulse.code = _PULSE_CODE_DISCONNECT;
            return 0;
        });
    EXPECT_TRUE(channel.receive(msg, info));

    // recvid contains a return code
    EXPECT_CALL(*MockQnx, MsgReceive_r).InSequence(seq).WillOnce(Return(-EINTR)).WillOnce(Return(-ESRCH));
    EXPECT_FALSE(channel.receive(msg, info));
}

/// @addtogroup Channel_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method reply.**
///
/// **Test Steps**
///  1. Call method reply to reply a message.
///  2. Check the result of method.
///
/// **Expected Result**
///  1. MsgReply is called.
///
/// @endverbatim
TEST_F(Channel_UT, reply)
{
    pipc::qnx::Message<uint32_t> msg;
    ReplyToken replyToken{0};
    EXPECT_CALL(*MockQnx, MsgReply);
    channel.reply(msg, replyToken);
}

} // namespace qnx_ut
} // namespace test
