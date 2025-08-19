//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/utils/FastSemaphore.hpp"
#include "mockins/pipc/utils/extern/ErrorHandler.hpp"
#include "mockins/pthread/pthread.h"

// Unit Under test
#define private public
#include "pipc/sd/ListenerThread.hpp"
#undef private

#include <gtest/gtest.h>

using namespace pipc;
using namespace sd;
using namespace ::testing;

namespace test
{
namespace sd_ut
{
// clang-format off
/// @defgroup ListenerThread_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ListenerThread_UT
///     :id: TS_UT_ListenerThread
///     :status: accepted
///     :tests: SC_PIPC_SD
///     :tags: test_equi_class, test_interface
///
///     **Test Design**
///         The main goal of the test is to check the correct behavior of the ListenerThread class
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, please see extended rationale below.
///         - **boundary testing** is not applicable, no superior nor inferior limits are involved.
///         - **requirement based testing** is not applicable, requirements are not present.
///         - **interface testing** is applicable, all public functions of sd ListenerThread class are tested.
///
///     **Extended test techniques rationale**
///
///         -void pipc::sd::ListenerThread::start(bool setCustomName)
///             - equivalence classes testing: applicable, tested in different scenarios (different errors encountered
///               and standard use case)
///             - interface testing: applicable, this is a public function of the ListenerThread class and it is tested
///
///         -void pipc::sd::ListenerThread::stop()
///             - equivalence classes testing: applicable, tested in different scenarios (different errors encountered
///               and standard use case)
///             - interface testing: applicable, this is a public function of the ListenerThread class and it is tested
///
///         -bool pipc::sd::ListenerThread::startListening(Command command)
///             - equivalence classes testing: applicable, tested in different scenarios (different errors encountered
///               and standard use case)
///             - interface testing: applicable, this is a public function of the ListenerThread class and it is tested
///
///         -void pipc::sd::ListenerThread::\*listen(void \*ptr)
///             - equivalence classes testing: applicable, tested in different scenarios (different errors encountered
///               and standard use case)
///             - interface testing: applicable, this is a public function of the ListenerThread class and it is tested
///
///     .. doxygengroup:: ListenerThread_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
/** @test Mock function used to capture the calls from TestListener::listen */
std::unique_ptr<MockFunction<void()>> MockListen;
/** @test Test class containing a command provided to the listener thread. */
struct TestListener
{
    static void listen(TestListener&)
    {
        // Redirect call to the mock function
        MockListen->Call();
    }
};

/**
 * @brief Testing of ListenerThread.
 */
class ListenerThread_UT : public ::testing::Test
{
public:
    ListenerThread_UT()
    {
        global_mockPthread                   = &mockPthread;
        utils::mock::CallExitInCriticalError = false;
        utils::mock::ErrorHandler            = &errorHandler;
    }

    ~ListenerThread_UT()
    {
        global_mockPthread        = nullptr;
        utils::mock::ErrorHandler = nullptr;
    }

    /** @brief Unit under test. */
    ListenerThread listenerThread;
    /** @brief Pthread library mock. */
    pthread::mock::Mock_pthread mockPthread;
    /** @brief Mocked error callback. */
    utils::mock::Mock_ErrorHandler errorHandler;
};

// clang-format off
/// @addtogroup ListenerThread_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling start() with no input parameter**
///
/// **Test Steps**
///     #. Call ListenerThread::start().
///     #. State that upon starting the ListenerThread, the pthread_create is called and will succeeds.
///     #. Check that the ListenerThread started flag is set to true.
///     #. Call ListenerThread::start().
///     #. State that upon starting the ListenerThread, the pthread_create is called and will return an error.
///     #. Check that the ListenerThread started flag is set to false.
///
/// **Expected Result**
///     #. When pthread_create succeeds, the ListenerThread started flag is set to true.
///     #. When pthread_create fails, the ListenerThread started flag is set to false.
///
/// @endverbatim
// clang-format on
TEST_F(ListenerThread_UT, start)
{
    // pthread_create succeds
    {
        EXPECT_CALL(mockPthread, pthread_create_).WillOnce(Return(0));
        listenerThread.start();
        EXPECT_TRUE(listenerThread.isStarted());
    }

    // pthread_create fails
    {
        // Reset started status
        listenerThread.started_ = false;
        EXPECT_CALL(mockPthread, pthread_create_).WillOnce(Return(EPERM));
        EXPECT_CALL(errorHandler,
                    CriticalError(utils::ErrorType::kPosix,
                                  "pthread_create in ListenerThread::create",
                                  ReturnCode::kPermissionDenied));

        listenerThread.start();
        EXPECT_FALSE(listenerThread.isStarted());
    }
}

// clang-format off
/// @addtogroup ListenerThread_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Start listener thread with a custom name**
///
/// **Test Steps**
///     #. Call ListenerThread::start(true).
///     #. State that upon starting the ListenerThread, the pthread_create is called and will succeeds.
///     #. State that the pthread_setname_np is called and will succeeds.
///     #. Call ListenerThread::start(true).
///     #. State that upon starting the ListenerThread, the pthread_create is called and will succeeds.
///     #. State that the pthread_setname_np is called and will return an error.
///     #. Check that an error is thrown.
///
/// **Expected Result**
///     #. When pthread_setname_np succeeds, no error is thrown.
///     #. When pthread_setname_np fails, an error is thrown.
///
/// @endverbatim
// clang-format on
TEST_F(ListenerThread_UT, startCustomName)
{
    // pthread_create and pthread_setname_np succeds
    {
        EXPECT_CALL(mockPthread, pthread_create_).WillOnce(Return(0));
        EXPECT_CALL(mockPthread, pthread_setname_np_(_)).WillOnce(Return(0));
        listenerThread.start(true);
        EXPECT_TRUE(listenerThread.started_);
    }

    // pthread_setname_np fails
    {
        // Reset started status
        listenerThread.started_ = false;
        EXPECT_CALL(mockPthread, pthread_create_).WillOnce(Return(0));
        EXPECT_CALL(mockPthread, pthread_setname_np_(_)).WillOnce(Return(EPERM));
        EXPECT_CALL(errorHandler, Error(utils::ErrorType::kPosix, "pthread_setname_np in ListenerThread::start"));

        listenerThread.start(true);
        EXPECT_TRUE(listenerThread.started_);
    }
}

// clang-format off
/// @addtogroup ListenerThread_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling stop() with possible scenarios**
///
/// **Test Steps**
///     #. Call ListenerThread::stop() when the thread is not started.
///     #. Call ListenerThread::stop() when the thread is started and the ListenerThread state is kIdle.
///     #. Call ListenerThread::stop() when the when the thread is started and ListenerThread state is KBusy.
///     #. State that upon stopping the ListenerThread, the pthread_join is called and will succeeds.
///     #. Call ListenerThread::stop() when the thread is started and ListenerThread state is KBusy.
///     #. State that upon stopping the ListenerThread, the pthread_join is called and will return an error.
///
/// **Expected Result**
///     #. When the thread is not started, pthread_join should not be called.
///     #. When the thread is started the ListenerThread state is kIdle, the thread should be signaled to stop.
///     #. When pthread_join succeeds, the ListenerThread started flag is set to false.
///     #. When pthread_join fails, the ListenerThread started flag remains true.
///
/// @endverbatim
// clang-format on
TEST_F(ListenerThread_UT, stop)
{
    // Thread not started
    {
        EXPECT_CALL(mockPthread, pthread_join_).Times(0);
        listenerThread.stop();
    }

    // Thread started, state is kIdle
    {
        listenerThread.started_ = true;
        EXPECT_CALL(listenerThread.signal, post).Times(1);
        EXPECT_CALL(mockPthread, pthread_join_).WillOnce(Return(0));

        listenerThread.stop();
        EXPECT_EQ(listenerThread.state_, ListenerThread::State::kStop);
        EXPECT_FALSE(listenerThread.started_);
    }

    // Thread started, state is kBusy, pthread_join succeds
    {
        listenerThread.started_ = true;
        listenerThread.state_   = ListenerThread::State::kBusy;
        EXPECT_CALL(mockPthread, pthread_join_).WillOnce(Return(0));

        listenerThread.stop();
        EXPECT_EQ(listenerThread.state_, ListenerThread::State::kStop);
        EXPECT_FALSE(listenerThread.started_);
    }

    // Thread started, state is kBusy, pthread_join fails
    {
        listenerThread.started_ = true;
        listenerThread.state_   = ListenerThread::State::kBusy;
        EXPECT_CALL(mockPthread, pthread_join_).WillOnce(Return(EPERM));
        EXPECT_CALL(errorHandler,
                    CriticalError(utils::ErrorType::kPosix,
                                  "pthread_join in ListenerThread::stop",
                                  ReturnCode::kPermissionDenied));

        listenerThread.stop();
        EXPECT_EQ(listenerThread.state_, ListenerThread::State::kBusy);
        EXPECT_TRUE(listenerThread.started_);
    }
}

// clang-format off
/// @addtogroup ListenerThread_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check listen function**
///
/// **Test Steps**
///     #. Call ListenerThread::listen() when the ListenerThread state is not KBusy.
///     #. Set the listen command for the ListenerThread object.
///     #. Call ListenerThread::listen() when the ListenerThread state is KBusy.
///     #. State that upon calling listen function, the listen command will be executed.
///
/// **Expected Result**
///     #. When ListenerThread state is not kBusy, the listener command should not be executed.
///     #. When ListenerThread state is kBusy, the listener command should be executed.
///
/// @endverbatim
// clang-format on
TEST_F(ListenerThread_UT, listen)
{
    ListenerThread listenerThread1;
    TestListener listenerObject;
    MockListen = std::make_unique<MockFunction<void()>>();

    // ListenerThread state is not kBusy, so the listener command should not be executed
    {
        EXPECT_CALL(listenerThread1.signal, wait).Times(1);
        ListenerThread::listen(&listenerThread1);
    }

    // ListenerThread state is kBusy, the listener command should execute
    {
        listenerThread1.state_ = ListenerThread::State::kBusy;
        auto command = ListenerThread::Command::create<decltype(&TestListener::listen), &TestListener::listen>(
            listenerObject);
        listenerThread1.listen_.set(command);
        EXPECT_CALL(listenerThread1.signal, wait).Times(1);
        EXPECT_CALL(*MockListen, Call).Times(1);

        ListenerThread::listen(&listenerThread1);
    }

    MockListen.reset();
}

// clang-format off
/// @addtogroup ListenerThread_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calling startListening(\.\.) with possible scenarios**
///
/// **Test Steps**
///     #. Create a command to be provided as input parameter to the startListening function.
///     #. Call startListening(command) when state is kIdle and the the thread is started
///     #. Check that the return value is true and the state is kBusy.
///     #. Set the listen command for the ListenerThread object.
///     #. Call startListening(command) when state is kIdle and the the thread is not started.
///     #. Check that the thread was started during the call.
///     #. Check that the return value is true and the state is kBusy.
///     #. Call startListening(command) when state is kBusy.
///     #. Check that the return value is false.
///
/// **Expected Result**
///    #. startListening function works as intended and has the correct return value based on the availability of the
///    thread.
///
/// @endverbatim
// clang-format on
TEST_F(ListenerThread_UT, startListening)
{
    TestListener listenerObject;
    auto command = ListenerThread::Command::create<decltype(&TestListener::listen), &TestListener::listen>(
        listenerObject);

    // State is kIdle, thread is started
    {
        listenerThread.state_   = ListenerThread::State::kIdle;
        listenerThread.started_ = true;
        EXPECT_CALL(listenerThread.signal, post).Times(1);
        EXPECT_TRUE(listenerThread.startListening(command));
        EXPECT_EQ(listenerThread.state_, ListenerThread::State::kBusy);
    }

    // State is kIdle, thread is not started
    {
        listenerThread.state_   = ListenerThread::State::kIdle;
        listenerThread.started_ = false;
        EXPECT_CALL(listenerThread.signal, post).Times(1);
        EXPECT_CALL(mockPthread, pthread_create_).WillOnce(Return(0));
        EXPECT_CALL(mockPthread, pthread_setname_np_("ara_com_conn_th")).WillOnce(Return(0));
        EXPECT_TRUE(listenerThread.startListening(command));
        EXPECT_EQ(listenerThread.state_, ListenerThread::State::kBusy);
        EXPECT_TRUE(listenerThread.started_);
    }

    // State is kBusy, the function should return false
    {
        listenerThread.state_ = ListenerThread::State::kBusy;
        EXPECT_FALSE(listenerThread.startListening(command));
    }
}

} // namespace sd_ut
} // namespace test