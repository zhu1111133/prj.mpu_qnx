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
#define name_open Stub_name_open
#define name_close Stub_name_close
#define ConnectAttach_r Stub_ConnectAttach_r
#define MsgSend_r Stub_MsgSend_r
#include "Connection.cpp"
#undef name_open
#undef name_close
#undef ConnectAttach_r
#undef MsgSend_r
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
/// @defgroup Connection_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Connection_UT
///     :id: TS_UT_Connection
///     :status: accepted
///     :tests: SC_PIPC_QNX
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of Connection.
///
///     **Test Design**
///
///         Construct a new Connection instance, call its methods, and check the results.
///
///     .. doxygengroup:: Connection_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class Connection_UT : public ::testing::Test
{
public:
    Connection_UT()
    {
        MockQnx = &mockQnx;
    }

    ~Connection_UT()
    {
        if (connection.coId_ != -1)
        {
            EXPECT_CALL(*MockQnx, name_close).WillOnce(Return(0));
        }
    }

    // hint: connection depends on mockQnx. Please keep their order.
    mock::Mock_Qnx mockQnx;
    Connection connection{"qnx_channel"};
};

/// @addtogroup Connection_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The constructor with path name.**
///
/// **Test Steps**
///  1. Call constructor with path name.
///  2. Check the values of each field of the object created.
///
/// **Expected Result**
///  1. The value of field nodeId\_ is the same as the value of argument.
///  2. The value of field pId\_ is 0.
///  3. The value of field chId\_ is 0.
///  4. The value of field coId\_ is -1.
///
/// @endverbatim
TEST_F(Connection_UT, constructor_path)
{
    // hint: the constructor Connection is called within Connection_UT().
    EXPECT_EQ(std::string(connection.nodeId_), "qnx_channel");
    EXPECT_EQ(connection.pId_, 0);
    EXPECT_EQ(connection.chId_, 0);
    EXPECT_EQ(connection.coId_, -1);
}

/// @addtogroup Connection_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: The constructor with pid and chid.**
///
/// **Test Steps**
///  1. Call constructor with pid and chid.
///  2. Check the values of each field of the object created.
///
/// **Expected Result**
///  1. The value of field nodeId\_ is nullptr.
///  2. The value of field pId\_ is the same as the value of argument.
///  3. The value of field chId\_ is the same as the value of argument.
///  4. The value of field coId\_ is -1.
///
/// @endverbatim
TEST_F(Connection_UT, constructor_pid_chid)
{
    Connection Connection{1, 2};
    EXPECT_EQ(Connection.nodeId_, nullptr);
    EXPECT_EQ(Connection.pId_, 1);
    EXPECT_EQ(Connection.chId_, 2);
    EXPECT_EQ(Connection.coId_, -1);
}

/// @addtogroup Connection_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method connect.**
///
/// **Test Steps**
///  1. Call connect with nodeId\_ is set.
///  2. Call connect with nodeId\_ is not set.
///
/// **Expected Result**
///  1. The name_open is called if nodeId\_ is set.
///  2. The ConnectAttach_r is called if nodeId\_ is not set.
///  3. The result is true if the connection was successful.
///  4. The result is false if the connection failed.
///
/// @endverbatim
TEST_F(Connection_UT, connect)
{
    EXPECT_CALL(*MockQnx, name_open).WillOnce(Return(0));
    EXPECT_TRUE(connection.connect());

    Connection connection2{1, 1};
    EXPECT_CALL(*MockQnx, ConnectAttach_r).WillOnce(Return(0));
    EXPECT_TRUE(connection2.connect());

    EXPECT_CALL(*MockQnx, ConnectAttach_r).WillOnce(Return(-1));
    EXPECT_FALSE(connection2.connect());
}

/// @addtogroup Connection_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method disconnect.**
///
/// **Test Steps**
///  1. Call disconnect with coId\_ is not -1.
///  2. Call disconnect with coId\_ is -1.
///
/// **Expected Result**
///  1. The name_close is called if coId\_ is not -1.
///  2. The name_close is not called if coId\_ is -1.
///
/// @endverbatim
TEST_F(Connection_UT, disconnect)
{
    Connection connection{"qnx_channel"};
    connection.coId_ = 1;
    EXPECT_CALL(*MockQnx, name_close).WillOnce(Return(0));
    connection.disconnect();

    connection.coId_ = -1;
    EXPECT_CALL(*MockQnx, name_close).Times(0);
    connection.disconnect();
}

/// @addtogroup Connection_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method send without reply.**
///
/// **Test Steps**
///  1. Send a message without reply.
///  2. Check the result.
///
/// **Expected Result**
///  1. The MsgSend_r is called.
///  2. True if the send was successful.
///  3. False if the send failed.
///
/// @endverbatim
TEST_F(Connection_UT, send)
{
    connection.coId_ = 1;
    pipc::qnx::Message<int> msg{1};
    EXPECT_CALL(*MockQnx, MsgSend_r(Eq(1), Eq(&msg), Eq(sizeof(msg)), Eq(nullptr), Eq(0))).WillOnce(Return(EOK));
    EXPECT_TRUE(connection.send(msg));

    EXPECT_CALL(*MockQnx, MsgSend_r).WillOnce(Return(EIO));
    EXPECT_FALSE(connection.send(msg));
}

/// @addtogroup Connection_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Method send with reply.**
///
/// **Test Steps**
///  1. Send a message with reply.
///  2. Check the result.
///
/// **Expected Result**
///  1. The MsgSend_r is called.
///  2. The result is True and the value of reply is correct if the send was successful.
///  3. False if the send failed.
///
/// @endverbatim
TEST_F(Connection_UT, send_reply)
{
    connection.coId_ = 1;
    pipc::qnx::Message<int> msg{1};
    int reply{0};
    EXPECT_CALL(*MockQnx, MsgSend_r(Eq(1), Eq(&msg), Eq(sizeof(msg)), Eq(&reply), Eq(sizeof(reply))))
        .WillOnce([&](int, const void*, _Sizet, void* __rmsg, _Sizet) {
            auto _rmsg = static_cast<int*>(__rmsg);
            *_rmsg     = 2;
            return EOK;
        });
    EXPECT_TRUE(connection.send(msg, reply));
    EXPECT_EQ(reply, 2);

    EXPECT_CALL(*MockQnx, MsgSend_r).WillOnce(Return(EIO));
    EXPECT_FALSE(connection.send(msg, reply));
}

} // namespace qnx_ut
} // namespace test
