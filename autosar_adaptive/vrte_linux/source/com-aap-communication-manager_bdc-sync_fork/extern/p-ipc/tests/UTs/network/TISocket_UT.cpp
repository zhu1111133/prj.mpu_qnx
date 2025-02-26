/// @copyright : 2022 Robert Bosch GmbH. All rights reserved

#define private public
#include "pipc/network/TISocket.hpp"
#undef private

#include "mocks/pipc/network/Mock_TISocket.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace network;

namespace test
{
namespace protocol_ut
{
/**
 * @brief Basic function test.
 */
class TISocket_UT : public ::testing::Test
{
public:
    TISocket_UT()
    {
    }

    /** @brief The mocked socket. */
    mock::Mock_TISocket socket;

    /** @brief Unit under Test. */
    TISocket<mock::Mock_TISocket>& tiSocket = socket;
};

/** @test Call forwarding of the send method. */
TEST_F(TISocket_UT, send)
{
    EXPECT_CALL(socket, trySend_).WillOnce(Return(ReturnCode::kGeneralError));
    ;
    ASSERT_EQ(tiSocket.trySend(42), ReturnCode::kGeneralError);
}

/** @test Call forwarding of the send_emplace method. */
TEST_F(TISocket_UT, send_emplace)
{
    EXPECT_CALL(socket, trySend_).WillOnce(Return(ReturnCode::kGeneralError));
    ;
    ASSERT_EQ(tiSocket.send_emplace<size_t>(42U), ReturnCode::kGeneralError);
}

/** @test Call forwarding of the send_no_notify method. */
TEST_F(TISocket_UT, send_no_notify)
{
    EXPECT_CALL(socket, send_no_notify_).WillOnce(Return(ReturnCode::kGeneralError));
    ;
    ASSERT_EQ(tiSocket.send_no_notify<size_t>(42U), ReturnCode::kGeneralError);
}

/** @test Call forwarding of the send_emplace_no_notify method. */
TEST_F(TISocket_UT, send_emplace_no_notify)
{
    EXPECT_CALL(socket, send_no_notify_).WillOnce(Return(ReturnCode::kGeneralError));
    ;
    ASSERT_EQ(tiSocket.send_emplace_no_notify<size_t>(42), ReturnCode::kGeneralError);
}

/** @test Call forwarding of the try_receive method. */
TEST_F(TISocket_UT, tryReceive)
{
    EXPECT_CALL(socket, tryReceive_).WillOnce(Return(ReturnCode::kGeneralError));
    size_t tmp = 42;
    ASSERT_EQ(tiSocket.tryReceive(tmp), ReturnCode::kGeneralError);
}

/** @test Call forwarding of the try_peek method. */
TEST_F(TISocket_UT, try_peek)
{
    EXPECT_CALL(socket, try_peek_).WillOnce(Return(ReturnCode::kGeneralError));
    size_t* tmp;
    ASSERT_EQ(tiSocket.try_peek<size_t>(tmp), ReturnCode::kGeneralError);
}

/** @test Call forwarding of the try_pop method. */
TEST_F(TISocket_UT, try_pop)
{
    EXPECT_CALL(socket, trySend_).WillOnce(Return(ReturnCode::kGeneralError));
    ASSERT_EQ(tiSocket.send_emplace<size_t>(42U), ReturnCode::kGeneralError);
}

/** @test Call forwarding of the wait method. */
TEST_F(TISocket_UT, wait)
{
    EXPECT_CALL(socket, wait);
    tiSocket.wait();
}

/** @test Call forwarding of the notify_self method. */
TEST_F(TISocket_UT, notifySelf)
{
    EXPECT_CALL(socket, notifySelf);
    tiSocket.notifySelf();
}

} // namespace protocol_ut
} // namespace test
