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

// Mockins
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/utils/ErrorHandler.hpp"
#include "mockins/pthread/pthread.h"

// Unit Under test
#define private public
#define protected public
#include "pipc/network/Listener.hpp"
#undef private
#undef protected

// Mocks
#include "mocks/pipc/network/Mock_MsgReceiver.hpp"

// Other includes

#include <gtest/gtest.h>

using namespace pipc;
using namespace network;
using namespace ::testing;

namespace test
{
namespace network_ut
{
// clang-format off
/// @defgroup Listener_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Listener_UT
///     :id: TS_UT_Listener
///     :status: accepted
///     :tests: SC_PIPC_NETWORK
///     :tags: test_equi_class, test_interface
///
///
///     **Test Design**
///
///         The main goal of the test is to check the correct behavior of the Listener class object.
///         It tests some operations under basic scenarios, namely:
///
///         - polling the listener
///         - scheduling a command on the listener
///         - listening on the object
///         - listener is working even if the queue is empty
///         - starting and immediately stopping the listener
///         - scheduling a command in the listener's initial state
///
///     *Extended test techniques rationale*
///
///         - void pipc::network::Listener<TReceiver, TSocket>::scheduleCommand(TArgs \&&...args)
///             - equi class testing: applicable. Identified equi classes:
///                 - schedule a command when listener is not running
///                 - schedule a command when listener is active
///                 - schedule a command when listener is in an invalid state
///                 - schedule a command when listener is in its command state
///
///             For this UT, all the equi classes are applicable and being tested.
///             - interface testing: applicable. The status of the method as well as its return code are being tested.
///
///         - pipc::ReturnCode pipc::network::Listener<TReceiver, TSocket>::poll()
///             - equi class testing: applicable. identified classes:
///                 - successful poll (ends with OK return code)
///                 - unsuccessful poll (ends with error return code)
///                     - queue is empty
///                     - other error
///
///             Both equi classes are being tested in this UT.
///             - interface testing: applicable. the return code of the method is being asserted.
///
///         - void pipc::network::Listener<TReceiver, TSocket>::listen()
///             - equi class testing: applicable. identified equi classes:
///                 - listener starts (its state changes to kRunning)
///                 - listener is running (is in state kRunning) so it is polled (in the eventual case that error occurs, it is reported)
///                 - listener is executing a given command (is in state kCommand)
///                 - listener is in wrong state (and the error is reported in this case)
///
///             - interface testing: applicable. The function is called under different scenarios, enumerated above.
///
///         There are some other objects that are used for testing, namely:
///
///         - Socket socket; the stubbed socket used for the listener object
///         - mock::Mock_MsgReceiver receiver; the receiver
///         - Listener<mock::Mock_MsgReceiver> listener{socket, receiver}; the listener object
///         - bool signal; the signal that is changing according to the listener state
///
///         The socket and the receiver are wrapped into the listener object. The listener object is
///         the main unit under test. The signal is being tested to be changed according to the
///         current state of the listener.
///
///     .. doxygengroup:: Listener_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class Listener_UT : public ::testing::Test
{
public:
    using TestListener = Listener<mock::Mock_MsgReceiver>;

    Listener_UT()
    {
        global_mockPthread = &mockPthread;
    }

    /** @brief Function for a testing a command. */
    void testCommand()
    {
        signal.store(true, std::memory_order_release);
    }

    /** @brief The stubbed socket. */
    Socket socket;
    /** @brief The mocked msg receiver. */
    mock::Mock_MsgReceiver receiver;
    /** @brief Unit under test. */
    Listener<mock::Mock_MsgReceiver> listener{socket, receiver};
    /** @brief Flag to check for a condition. */
    std::atomic<bool> signal{false};
    /** @brief A command for executing TestCommand. */
    Listener<mock::Mock_MsgReceiver>::Command command{
        Listener<mock::Mock_MsgReceiver>::Command::create<decltype(&Listener_UT::testCommand), &Listener_UT::testCommand>(
            *this)};
    /** @brief Pthread library mock. */
    pthread::mock::Mock_pthread mockPthread;
};

/// @addtogroup Listener_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Scheduling an invalid command.**
///
/// **Test Steps**
///     #. Schedule an invalid command and expect that it causes the exit of the process.
///     #. State that the listener is running.
///     #. Schedule the cast signal command.
///
/// **Expected Result:**
///     #. Scheduling an invalid command will lead to the exit of the process.
///
/// @endverbatim
TEST_F(Listener_UT, scheduleCommand)
{
    EXPECT_DEATH(listener.scheduleCommand(command), "");
    listener.state_ = TestListener::State::kRunning;
    listener.scheduleCommand(command);
}

// clang-format off
/// @addtogroup Listener_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Polling the listener in both success and error cases.**
///
/// **Test Steps**
///     #. State that the listener is receiving a request on the queue in the first case.
///     #. Check that in this case the polling is successful (since the queue can be popped).
///     #. State that in the second case, no request is received.
///     #. Thus, in the second case, polling fails because the queue is empty (nothing can be popped).
///
/// **Expected Result:**
///     #. Polling when the requests queue is not empty ends in a success state. Polling when the requests queue is empty, ends in an error state.
///
/// @endverbatim
// clang-format on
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

/// @addtogroup Listener_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Listener is working accordingly even in the case of scheduling various tasks.**
///
/// **Test Steps**
///     #. State that the listener is running.
///     #. Schedule the following commands:
///         #. kRunning: performing a successful pop
///         #. kCommand: run a command
///         #. kInit: unknown state
///         #. kStop: stop
///
///     #. State that a request will be received.
///     #. Listen on the socket.
///     #. Check that the signal flag was changed.
///
/// **Expected Result:**
///     #. Test that listener works even after scheduling and performing various tasks.
///
/// @endverbatim
TEST_F(Listener_UT, listen)
{
    listener.state_ = TestListener::State::kRunning;
    listener.scheduleCommand(command);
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

    // mock
    utils::mock::Mock_ErrorHandler errorHandler;
    utils::mock::CallExitInCriticalError = false;
    utils::mock::ErrorHandler            = &errorHandler;

    EXPECT_CALL(errorHandler,
                CriticalError(utils::ErrorType::kGeneral, "Listener: Unknown state", ReturnCode::kGeneralError))
        .Times(1);

    // The first 3 calls, at 3rd call the listener will be in unknown state and the listen function will stop
    listener.listen(&listener);
    EXPECT_TRUE(signal.load(std::memory_order_acquire));

    // 4th call, listener state is kStop
    listener.listen(&listener);
}

/// @addtogroup Listener_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Listener works even if the queue is empty.**
///
/// **Test Steps**
///     #. State that the listener is in kRunning state and then afterwards that it is in kStop state.
///     #. State that this is the case that the listener's queue is empty.
///     #. State that no request is received.
///     #. Listen on the socket.
///
/// **Expected Result:**
///     #. Test that listener works even if its queue is empty.
///
/// @endverbatim
TEST_F(Listener_UT, listen_no_receive)
{
    // 1st call: Running & unsuccessful pop (empty queue).
    // 2nd call: Stop.
    EXPECT_CALL(socket, wait).WillOnce([this]() { listener.state_ = TestListener::State::kRunning; }).WillOnce([this]() {
        listener.state_ = TestListener::State::kStop;
    });
    EXPECT_CALL(socket, tryReceive_).WillOnce(Return(ReturnCode::kQueueEmpty));
    EXPECT_CALL(receiver, receive).Times(0);

    listener.listen(&listener);
}

/// @addtogroup Listener_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Starting the listener, waiting for the running flag to change, stopping the listener.**
///
/// **Test Steps**
///     #. State that upon starting the listener, the pthread_create is called and will succeds.
///     #. Start the listener.
///     #. Check that the running flag is set to true.
///     #. State that upon stopping the listener, the pthread_join is called and will succeds.
///     #. Stop the listener immediately.
///     #. Check that the running flag is set to false.
///
/// **Expected Result:**
///     #. Test that listener start and stop works accordingly.
///
/// @endverbatim
TEST_F(Listener_UT, start_stop)
{
    // Start the listener and stop it immediately.
    listener.threadRunning_ = false;
    EXPECT_CALL(mockPthread, pthread_attr_init).WillOnce(Return(0));
    EXPECT_CALL(mockPthread, pthread_attr_setstacksize).WillOnce(Return(0));
    EXPECT_CALL(mockPthread, pthread_create_).WillOnce(Return(0));
    listener.start();
    EXPECT_TRUE(listener.threadRunning_);

    EXPECT_CALL(mockPthread, pthread_join_).WillOnce(Return(0));
    EXPECT_CALL(socket, notifySelf).Times(1);
    listener.stop();
    EXPECT_FALSE(listener.threadRunning_);
}

/// @addtogroup Listener_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling start() and stop() when pthread_create and pthread_join fails.**
///
/// **Test Steps**
///     #. State that upon starting the listener, the pthread_create is called and will return an error.
///     #. Start the listener.
///     #. Check that the running flag is set to false.
///     #. Set the running flag to true.
///     #. State that upon stopping the listener, the pthread_join is called and will return an error
///     #. Stop the listener immediately.
///     #. Check that the running flag is still set to true.
///
/// **Expected Result:**
///     #. Test that listener start and stop works accordingly in case pthread_create and pthread_join returns errors.
///
/// @endverbatim
TEST_F(Listener_UT, start_stop_failed)
{
    utils::mock::Mock_ErrorHandler errorHandler;
    utils::mock::CallExitInCriticalError = false;
    utils::mock::ErrorHandler            = &errorHandler;

    EXPECT_CALL(mockPthread, pthread_attr_init).WillOnce(Return(0));
    EXPECT_CALL(mockPthread, pthread_attr_setstacksize).WillOnce(Return(0));
    EXPECT_CALL(mockPthread, pthread_create_).WillOnce(Return(EPERM));
    EXPECT_CALL(errorHandler,
                CriticalError(utils::ErrorType::kPosix,
                              "pthread_create in Listener::create",
                              ReturnCode::kPermissionDenied))
        .Times(1);
    listener.threadRunning_ = false;
    listener.start();
    EXPECT_FALSE(listener.threadRunning_);

    // simulate that the thread is running
    listener.threadRunning_ = true;
    EXPECT_CALL(errorHandler,
                CriticalError(utils::ErrorType::kPosix, "pthread_join in Listener::stop", ReturnCode::kPermissionDenied))
        .Times(1);
    EXPECT_CALL(mockPthread, pthread_join_).WillOnce(Return(EPERM));
    EXPECT_CALL(socket, notifySelf).Times(1);
    listener.stop();
    EXPECT_TRUE(listener.threadRunning_);

    listener.threadRunning_ = false;
}

/// @addtogroup Listener_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling scheduleCommand() in kInit state.**
///
/// **Test Steps**
///     #. Call scheduleCommand in TestListener::State::kInit.
///
/// **Expected Result**
///     #. It occurs CriticalError.
///
/// @endverbatim
TEST_F(Listener_UT, scheduleCommandInkInitState)
{
    // mock
    utils::mock::Mock_ErrorHandler errorHandler;
    utils::mock::CallExitInCriticalError = false;
    utils::mock::ErrorHandler            = &errorHandler;

    EXPECT_CALL(errorHandler,
                CriticalError(utils::ErrorType::kGeneral,
                              "Trying to schedule a command while not in state kRunning.",
                              ReturnCode::kGeneralError))
        .Times(1);
    listener.state_ = TestListener::State::kInit;
    listener.scheduleCommand(command);
}

} // namespace network_ut
} // namespace test
