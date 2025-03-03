//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-24 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/com/ErrorHandler.hpp"
#include "mockins/com/utils/FixedSizeQueue.hpp"
#include "mockins/com/utils/ThreadPool.hpp"

// Unit Under Test
#define private public
#include "binding/MethodQueue.hpp"
#undef private

// Other includes
#include "pipc/utils/Optional.hpp"
#include "utils/MockFunctionWrapper.hpp"

#include "gtest/gtest.h"

using namespace com::binding;
using namespace ::testing;

namespace com
{
namespace binding
{
namespace testing
{
/// @defgroup MethodQueue_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodQueue_UT
///     :id: TS_MethodQueue_UT
///     :status: accepted
///     :tests: SWS_CM_EXT_00199_1
///     :tags: test_req_based
///
///     **Test Scope**
///
///         Test that MethodQueue fulfills the AUTOSAR requirements and successfully behaves for all
///         ara::com::MethodCallProcessingMode.
///
///     **Test Design**
///
///         Check the various member functions of MethodQueue.
///
///     .. doxygengroup:: MethodQueue_UT_Test_Cases
///         :project: VRTE
/// @endverbatim

class MethodQueue_UT : public ::testing::Test
{
public:
    using Mode = ara::com::MethodCallProcessingMode;

    MethodQueue_UT()
    {
        methodQueueOptional.emplace(Mode::kEvent);
        com::mock::ErrorHandler = &errorHandler;
    }

    ~MethodQueue_UT()
    {
        // Destructor will lead to stop() call to thread pool
        EXPECT_CALL(methodQueue.threadPool_, stop());
    }

    static void CallMethodCommand(MethodQueue_UT& obj)
    {
        auto cmd = obj.cmdFunction.AsStdFunction();
        cmd();
    }

    static ara::core::Result<bool> executor(std::function<bool()> methodQueueProcessCall)
    {
        ara::core::Result<bool> retVal = methodQueueProcessCall();
        return retVal;
    }

    /** @brief Limit of the methods for the capacity calculation of the command queue. */
    static constexpr size_t Methods{100};

    /** @brief A mocked E2E error handler. */
    MockFunctionWrapper<void(ara::com::e2e::E2EErrorCode, ara::com::e2e::DataID, ara::com::e2e::MessageCounter)> e2eErrorHandler;

    /** @brief A mocked method command. */
    MockFunction<void()> cmdFunction;

    /** @brief Mocked error handler. */
    com::mock::Mock_ErrorHandler errorHandler;

    /** @brief The command to be pushed to the queue. */
    MethodQueue<Methods>::Command cmd{MethodQueue<Methods>::Command::create<decltype(&CallMethodCommand), &CallMethodCommand>(*this)};

    /** @brief Unit Under Test. */
    pipc::utils::Optional<MethodQueue<Methods>> methodQueueOptional;
    MethodQueue<Methods>& methodQueue = *methodQueueOptional;
};

/// @addtogroup MethodQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check the MethodQueue constructor for all modes**
///
/// **Test Steps**
///  1. Call the MethodQueue constructor with each valid mode from enum Mode.
///  2. Call the MethodQueue constructor with an invalid mode.
///
/// **Expected Result**
///  1. The constructor does not throw any exception if constructed with valid parameters.
///  2. The constructor throws an exception if invalid parameters are passed.
///
/// @endverbatim
TEST_F(MethodQueue_UT, construct)
{
    EXPECT_NO_THROW(MethodQueue<Methods> methodQueue(Mode::kPoll));
    EXPECT_NO_THROW(MethodQueue<Methods> methodQueue(Mode::kEvent));
    EXPECT_NO_THROW(MethodQueue<Methods> methodQueue(Mode::kEventSingleThread));
    // Note: Negativ values will be translated to a positive value between 0 and 254 because the enum basetype is uint8_t.
    EXPECT_THROW(MethodQueue<Methods> methodQueue(static_cast<Mode>(3)), ara::com::ComException);
}

/// @addtogroup MethodQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check start() with all method modes**
///
/// **Test Steps**
///  1. Check that the MethodQueue threadPool can be started with all modes.
///  2. Confirm that the set mode can be acquired.
///
/// **Expected Result**
///  1. Calls to threadPool member functions.
///  2. The get mode is correct.
///
/// @endverbatim
TEST_F(MethodQueue_UT, start)
{
    // kEventSingleThread
    EXPECT_CALL(methodQueue.threadPool_, start(1));
    EXPECT_CALL(methodQueue.threadPool_, registerCallback);
    methodQueue.mode_ = Mode::kEventSingleThread;

    // Checking getMethodMode return value(kEventSingleThread)
    EXPECT_EQ(methodQueue.getMethodMode(), Mode::kEventSingleThread);

    methodQueue.start();

    // kEvent
    EXPECT_CALL(methodQueue.threadPool_, start(std::thread::hardware_concurrency()));
    EXPECT_CALL(methodQueue.threadPool_, registerCallback);
    methodQueue.mode_ = Mode::kEvent;

    // Checking getMethodMode return value(kEvent)
    EXPECT_EQ(methodQueue.getMethodMode(), Mode::kEvent);

    methodQueue.start();

    // kPoll
    methodQueue.mode_ = Mode::kPoll;

    // Checking getMethodMode return value(kPoll)
    EXPECT_EQ(methodQueue.getMethodMode(), Mode::kPoll);

    methodQueue.start();
}

/// @addtogroup MethodQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to MethodQueue's internal processNextMethodCall**
///
/// **Test Steps**
///  1. Call MethodQueue's processNextMethodCall with varying numbers of commands in queue.
///
/// **Expected Result**
///  The expected Calls to handlers and commands.
///  The decrementing of the commandQueue after each processNextMethodCall.
///
/// @endverbatim
TEST_F(MethodQueue_UT, processNextMethodCall)
{
    // We test with polling mode and an e2e error handler
    methodQueue.mode_ = Mode::kPoll;
    methodQueue.setE2EErrorHandler(e2eErrorHandler.asCommand());

    // Call with empty queue;
    EXPECT_CALL(methodQueue.commandQueue_, empty).Times(1).WillOnce(Return(true));
    EXPECT_CALL(e2eErrorHandler, Call);
    ASSERT_FALSE(methodQueue.processNextMethodCall());

    // Call with one command
    EXPECT_CALL(methodQueue.commandQueue_, emplace);
    methodQueue.addMethodInvocation(cmd);
    EXPECT_CALL(methodQueue.commandQueue_, empty).Times(2).WillOnce(Return(false)).WillOnce(Return(true));
    EXPECT_CALL(methodQueue.commandQueue_, front).WillOnce(Return(cmd));
    EXPECT_CALL(methodQueue.commandQueue_, pop);
    EXPECT_CALL(cmdFunction, Call);
    ASSERT_FALSE(methodQueue.processNextMethodCall());

    // Call with two commands
    EXPECT_CALL(methodQueue.commandQueue_, emplace).Times(2);
    methodQueue.addMethodInvocation(cmd);
    methodQueue.addMethodInvocation(cmd);
    EXPECT_CALL(methodQueue.commandQueue_, empty).Times(2).WillRepeatedly(Return(false));
    EXPECT_CALL(methodQueue.commandQueue_, front).WillOnce(Return(cmd));
    EXPECT_CALL(methodQueue.commandQueue_, pop);
    EXPECT_CALL(cmdFunction, Call);
    ASSERT_TRUE(methodQueue.processNextMethodCall());
}

/// @addtogroup MethodQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the AUTOSAR ProcessNextMethodCall API behaves as required**
///
/// **Test Steps**
///  1. Call AUTOSAR ProcessNextMethodCall with varying numbers of commands in queue.
///
/// **Expected Result**
///  The expected Calls to handlers and commands.
///  The decrementing of the commandQueue after each ProcessNextMethodCall.
///  The futures include the expected results or errors.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_00199_1]}
TEST_F(MethodQueue_UT, ProcessNextMethodCall)
{
    // We test with polling mode and an e2e error handler
    methodQueue.mode_ = Mode::kPoll;
    methodQueue.setE2EErrorHandler(e2eErrorHandler.asCommand());

    // Call with empty queue
    EXPECT_CALL(methodQueue.commandQueue_, empty).Times(1).WillOnce(Return(true));
    EXPECT_CALL(e2eErrorHandler, Call);
    auto future1 = methodQueue.ProcessNextMethodCall();
    auto result1 = future1.GetResult();
    ASSERT_TRUE(result1.HasValue());
    // No command in commandQueue.
    ASSERT_FALSE(result1.Value());

    // Call with one command
    EXPECT_CALL(methodQueue.commandQueue_, emplace);
    methodQueue.addMethodInvocation(cmd);
    EXPECT_CALL(cmdFunction, Call);
    EXPECT_CALL(methodQueue.commandQueue_, empty).Times(2).WillOnce(Return(false)).WillOnce(Return(true));
    EXPECT_CALL(methodQueue.commandQueue_, front).WillOnce(Return(cmd));
    EXPECT_CALL(methodQueue.commandQueue_, pop);
    auto future2 = methodQueue.ProcessNextMethodCall();
    auto result2 = future2.GetResult();
    ASSERT_TRUE(result2.HasValue());
    // No command in commandQueue.
    ASSERT_FALSE(result2.Value());

    // Call with two commands
    EXPECT_CALL(methodQueue.commandQueue_, emplace).Times(2);
    methodQueue.addMethodInvocation(cmd);
    methodQueue.addMethodInvocation(cmd);
    EXPECT_CALL(cmdFunction, Call);
    EXPECT_CALL(methodQueue.commandQueue_, empty).Times(2).WillRepeatedly(Return(false));
    EXPECT_CALL(methodQueue.commandQueue_, front).WillOnce(Return(cmd));
    EXPECT_CALL(methodQueue.commandQueue_, pop);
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
/// **Test Case: Check that addMethodInvocation notifies if an event driven mode is set**
///
/// **Test Steps**
///  1. Set mode to an event driven mode.
///  2. Call addMethodInvocation().
///
/// **Expected Result**
///  A notification about a new method invocation is fired.
///
/// @endverbatim
TEST_F(MethodQueue_UT, addMethodInvocation)
{
    // Add an invocation, where the thread pool gets notified
    methodQueue.mode_ = Mode::kEventSingleThread;
    EXPECT_CALL(methodQueue.threadPool_, notify());
    EXPECT_CALL(methodQueue.commandQueue_, emplace);
    methodQueue.addMethodInvocation(cmd);
}

/// @addtogroup MethodQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check that the E2EErrorHandler is not invoked if it is not registered**
///
/// **Test Steps**
///  1. Call invokeE2EErrorHandler().
///
/// **Expected Result**
///  No E2EErrorHandler is invoked, if no handler is set.
///
/// @endverbatim
TEST_F(MethodQueue_UT, invokeUnregisteredE2EErrorHandler)
{
    // Invoke it, while there is no error handler set
    EXPECT_CALL(e2eErrorHandler, Call).Times(0);
    methodQueue.invokeE2EErrorHandler(ara::com::e2e::E2EErrorCode::kError, 0, 0);
}

/// @addtogroup MethodQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case:  Check that addMethodInvocation fails if commandQueue is full**
///
/// **Test Steps**
///  1. Mock emplace().
///  2. Mock CriticalError().
///  1. Call addMethodInvocation().
///
/// **Expected Result**
///  CriticalError() of the error handler is called.
///
/// @endverbatim
TEST_F(MethodQueue_UT, addCmdToFullQueue)
{
    EXPECT_CALL(methodQueue.threadPool_, notify());
    EXPECT_CALL(methodQueue.commandQueue_, emplace)
        .Times(AnyNumber())
        .WillOnce(Return(ara::core::Result<void>::FromError(ara::com::ComErrc::kCommunicationStackError)));
    EXPECT_CALL(errorHandler, CriticalError).WillOnce(Return());
    methodQueue.addMethodInvocation(cmd);
}

} // namespace testing
} // namespace binding
} // namespace com
