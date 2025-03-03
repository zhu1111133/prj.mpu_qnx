/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/network/Socket.hpp"

// Unit Under test
#define private public
#include "pipc/network/Listener.hpp"
#undef private

// Mocks
#include "mocks/pipc/network/Mock_MsgReceiver.hpp"

// Other includes

#include <gtest/gtest.h>

using namespace pipc;
using namespace network;
using namespace ::testing;

namespace test
{
namespace pimp_ut
{
/**
 * @brief Basic function tests for network::Listener.
 */
class Listener_UT : public ::testing::Test
{
public:
    using TestListener = Listener<mock::Mock_MsgReceiver>;

    /** @brief Cast the signal member to a void*. */
    void* castSignal()
    {
        return reinterpret_cast<void*>(const_cast<bool*>(&signal));
    }

    /** @brief Static function wrapper for a test command. */
    static void TestCommand(void* tmp)
    {
        volatile bool* signal = reinterpret_cast<volatile bool*>(tmp);
        *signal               = true;
    }

    /** @brief The stubbed socket. */
    Socket socket;
    /** @brief The mocked msg receiver. */
    mock::Mock_MsgReceiver receiver;
    /** @brief Unit under test. */
    Listener<mock::Mock_MsgReceiver> listener{socket, receiver};
    /** @brief Flag to check for a condition. */
    volatile bool signal = false;
};

/**
 * @test Calling scheduleCommand().
 */
TEST_F(Listener_UT, scheduleComand)
{
    EXPECT_DEATH(listener.scheduleCommand(TestCommand, castSignal()), "");
    listener.state_ = TestListener::State::kRunning;
    listener.scheduleCommand(TestCommand, castSignal());
}

/**
 * @test Calling poll().
 */
TEST_F(Listener_UT, poll)
{
    // Poll with successful queue pop.
    EXPECT_CALL(socket, tryReceive_).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(receiver, receive);
    ASSERT_EQ(listener.poll(), ReturnCode::kOk);

    // Poll with queue error.
    EXPECT_CALL(socket, tryReceive_).WillOnce(Return(ReturnCode::kGeneralError));
    ASSERT_NE(listener.poll(), ReturnCode::kOk);
}

/**
 * @test Calling listen().
 */
TEST_F(Listener_UT, listen)
{
    listener.state_ = TestListener::State::kRunning;
    listener.scheduleCommand(TestCommand, castSignal());
    // 1st call: Running & successful pop.
    // 2nd call: Run a command.
    // 3rd call: Unknown state.
    // 4th call: Stop.
    EXPECT_CALL(socket, wait)
        .WillOnce([this]() { listener.state_ = TestListener::State::kRunning; })
        .WillOnce([this]() { listener.state_ = TestListener::State::kCommand; })
        .WillOnce([this]() { listener.state_ = TestListener::State::kInit; })
        .WillOnce([this]() { listener.state_ = TestListener::State::kStop; });
    EXPECT_CALL(socket, tryReceive_).WillOnce(Return(ReturnCode::kOk));
    EXPECT_CALL(receiver, receive).Times(1);

    listener.listen();
    EXPECT_TRUE(signal);
}

/**
 * @test Call listen and pop from an empty queue.
 */
TEST_F(Listener_UT, listen_no_receive)
{
    // 1st call: Running & unsuccessful pop (empty queue).
    // 2nd call: Stop.
    EXPECT_CALL(socket, wait).WillOnce([this]() { listener.state_ = TestListener::State::kRunning; }).WillOnce([this]() {
        listener.state_ = TestListener::State::kStop;
    });
    EXPECT_CALL(socket, tryReceive_).WillOnce(Return(ReturnCode::kQueueEmpty));
    EXPECT_CALL(receiver, receive).Times(0);

    listener.listen();
}

/**
 * @test Calling start() and stop().
 */
TEST_F(Listener_UT, start_stop)
{
    // Start the listener and stop it immediately.
    EXPECT_CALL(socket, wait).WillOnce([this] {
        listener.state_ = TestListener::State::kStop;
        signal          = true;
    });
    EXPECT_CALL(socket, notifySelf);

    listener.start();
    do
    {
    } while (!signal);
    listener.stop();
}

} // namespace pimp_ut
} // namespace test
