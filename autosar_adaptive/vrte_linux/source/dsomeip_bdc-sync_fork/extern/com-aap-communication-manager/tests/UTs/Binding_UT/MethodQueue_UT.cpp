/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/com/utils/ThreadPool.hpp"

// Unit Under Test
#define private public
#include "MethodQueue.cpp"
#undef private

// Other includes
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

using namespace com::binding;
using namespace ::testing;

///
/// @defgroup MethodQueue_UT_tests MethodQueue UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodQueue_UT
///     :id: TS_MethodQueue_UT
///     :status: accepted
///     :tests:
///
///         **Test Design**
///             Test that MethodQueue fullfills the AUTOSAR requirements and successfully behaves for all
///             ara::com::MethodCallProcessingMode.
///
///         .. doxygengroup:: MethodQueue_UT_Test_Cases
///             :project: VRTE
/// @endverbatim

namespace com
{
namespace binding
{
namespace testing
{
class MethodQueue_UT : public ::testing::Test
{
public:
    using Mode = ara::com::MethodCallProcessingMode;

    MethodQueue_UT()
    {
        methodQueueOptional.emplace(Mode::kEvent);
    }

    ~MethodQueue_UT()
    {
        // Destructor will lead to stop() call to thread pool
        EXPECT_CALL(methodQueue.threadPool_, stop());
    }

    static void CallMethodCommand(MethodQueue_UT* obj)
    {
        auto cmd = obj->cmdFunction.AsStdFunction();
        cmd();
    }

    static ara::core::Result<bool> executor(std::function<bool()> methodQueueProcessCall)
    {
        ara::core::Result<bool> retVal = methodQueueProcessCall();
        return retVal;
    }

    /** @brief A mocked E2E error handler. */
    MockFunction<void(ara::com::e2e::E2EErrorCode, ara::com::e2e::DataID, ara::com::e2e::MessageCounter)> e2eErrorHandler;

    /** @brief A mocked method command. */
    MockFunction<void()> cmdFunction;

    /** @brief The command to be pushed to the queue. */
    MethodQueue::Command cmd{&CallMethodCommand, this};

    /** @brief Unit Under Test. */
    pipc::utils::Optional<MethodQueue> methodQueueOptional;
    MethodQueue& methodQueue = *methodQueueOptional;
};

/// @addtogroup MethodQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Construct with different method modes**
///
/// **Test Steps**
///
///  1. Check the MethodQueue Constructor.
///
/// **Expected Result:**
///     The Constructor does not throw any exception if constructed with the correct parameters.
///     The Constructor throws an exception if not correct parameters are passed.
/// @endverbatim
TEST_F(MethodQueue_UT, construct)
{
    EXPECT_NO_THROW(MethodQueue methodQueue(Mode::kPoll));
    EXPECT_NO_THROW(MethodQueue methodQueue(Mode::kEvent));
    EXPECT_NO_THROW(MethodQueue methodQueue(Mode::kEventSingleThread));
    // Note: Negativ values will be translated to a positive value between 0 and 254 because the enum basetype is uint8_t.
    EXPECT_THROW(MethodQueue methodQueue(static_cast<Mode>(3)), ara::com::ComException);
}

/// @addtogroup MethodQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Start with all method modes**
///
/// **Test Steps**
///
///  1. Check that the MethodQueue threadPool can be started with all modes.
///
/// **Expected Result:**
///     Calls to threadPool member functions.
/// @endverbatim
TEST_F(MethodQueue_UT, start)
{
    // kEventSingleThread
    EXPECT_CALL(methodQueue.threadPool_, start(1));
    EXPECT_CALL(methodQueue.threadPool_, registerCallback);
    methodQueue.mode_ = Mode::kEventSingleThread;
    methodQueue.start();

    // kEvent
    EXPECT_CALL(methodQueue.threadPool_, start(std::thread::hardware_concurrency()));
    EXPECT_CALL(methodQueue.threadPool_, registerCallback);
    methodQueue.mode_ = Mode::kEvent;
    methodQueue.start();

    // kPoll
    methodQueue.mode_ = Mode::kPoll;
    methodQueue.start();
}

/// @addtogroup MethodQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to MethodQueue's internal processNextMethodCall**
///
/// **Test Steps**
///
///  1. Check MethodQueue's processNextMethodCall.
///
/// **Expected Result:**
///     The expected Calls to handlers and commands.
///     The decrementing of the commandQueue after each processNextMethodCall.
/// @endverbatim
TEST_F(MethodQueue_UT, processNextMethodCall)
{
    // We test with polling mode and an e2e error handler
    methodQueue.mode_ = Mode::kPoll;
    methodQueue.setE2EErrorHandler(e2eErrorHandler.AsStdFunction());

    // Call with empty queue
    EXPECT_CALL(e2eErrorHandler, Call);
    ASSERT_FALSE(methodQueue.processNextMethodCall());

    // Call with one command
    methodQueue.addMethodInvocation(cmd);
    EXPECT_CALL(cmdFunction, Call);
    ASSERT_FALSE(methodQueue.processNextMethodCall());

    // Call with two commands
    methodQueue.addMethodInvocation(cmd);
    methodQueue.addMethodInvocation(cmd);
    EXPECT_CALL(cmdFunction, Call);
    ASSERT_TRUE(methodQueue.processNextMethodCall());
}

/// @addtogroup MethodQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to AUTOSAR's ProcessNextMethodCall API**
///
/// **Test Steps**
///
///  1. Check that the AUTOSAR ProcessNextMethodCall API behaves as required.
///
/// **Expected Result:**
///     The expected Calls to handlers and commands.
///     The decrementing of the commandQueue after each processNextMethodCall.
///     The futures include the expected Results or Errors.
/// @endverbatim
//@ID{[SWS_CM_00199]}
TEST_F(MethodQueue_UT, ProcessNextMethodCall)
{
    // We test with polling mode and an e2e error handler
    methodQueue.mode_ = Mode::kPoll;
    methodQueue.setE2EErrorHandler(e2eErrorHandler.AsStdFunction());

    // Call with empty queue
    EXPECT_CALL(e2eErrorHandler, Call);
    auto future1 = methodQueue.ProcessNextMethodCall();
    auto result1 = future1.GetResult();
    ASSERT_TRUE(result1.HasValue());
    // No command in commandQueue.
    ASSERT_FALSE(result1.Value());

    // Call with one command
    methodQueue.addMethodInvocation(cmd);
    EXPECT_CALL(cmdFunction, Call);
    auto future2 = methodQueue.ProcessNextMethodCall();
    auto result2 = future2.GetResult();
    ASSERT_TRUE(result2.HasValue());
    // No command in commandQueue.
    ASSERT_FALSE(result2.Value());

    // Call with two commands
    methodQueue.addMethodInvocation(cmd);
    methodQueue.addMethodInvocation(cmd);
    EXPECT_CALL(cmdFunction, Call);
    auto future3 = methodQueue.ProcessNextMethodCall();
    auto result3 = future3.GetResult();
    ASSERT_TRUE(result3.HasValue());
    // One additional command in CommandQueue left.
    ASSERT_TRUE(result3.Value());

    methodQueue.mode_ = Mode::kEvent;
    auto future4      = methodQueue.ProcessNextMethodCall();
    auto result4      = future4.GetResult();
    ASSERT_FALSE(result4.HasValue());
    ASSERT_EQ(result4.Error(), ara::com::ComErrc::kWrongMethodCallProcessingMode);
}

/// @addtogroup MethodQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to addMethodInvocation**
///
/// **Test Steps**
///
///  1. Check that addMethodInvocation notifies if an event driven mode is set.
///
/// **Expected Result:**
///     A Notification about a new method invocation is fired.
/// @endverbatim
TEST_F(MethodQueue_UT, addMethodInvocation)
{
    // Add an invocation, where the thread pool gets notified
    methodQueue.mode_ = Mode::kEventSingleThread;
    EXPECT_CALL(methodQueue.threadPool_, notify());
    methodQueue.addMethodInvocation(cmd);
}

/// @addtogroup MethodQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to unregistered invokeE2EErrorHandler**
///
/// **Test Steps**
///
///  1. Check that the E2EErrorHandler is not invoked if it is not registered.
///
/// **Expected Result:**
///     No E2EErrorHandler is invoked, if no handler is set.
/// @endverbatim
TEST_F(MethodQueue_UT, invokeUnregisteredE2EErrorHandler)
{
    // Invoke it, while there is no error handler set
    EXPECT_CALL(e2eErrorHandler, Call).Times(0);
    methodQueue.invokeE2EErrorHandler(ara::com::e2e::E2EErrorCode::kError, 0, 0);
}

} // namespace testing
} // namespace binding
} // namespace com
