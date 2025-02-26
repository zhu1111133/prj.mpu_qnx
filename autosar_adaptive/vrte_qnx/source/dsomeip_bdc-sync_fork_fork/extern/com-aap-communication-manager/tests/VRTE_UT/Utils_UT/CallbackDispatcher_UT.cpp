//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//============================================================================

#include <sstream>

// Unit Under Test
#define private public
#define protected public
#include "utils/CallbackDispatcher.hpp"
#undef protected
#undef private

#include "pipc/utils/Semaphore.hpp"

#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace ::testing;

namespace com
{
namespace utils
{
namespace testing
{
/// @defgroup CallbackDispatcher_UT_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: CallbackDispatcher_UT
///     :id: TS_UT_CALLBACKDISPATCHER
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          This unit test case verifies the functionalities of the
///          CallbackDispatcher class.
///
///      **Test Design**
///
///          GoogleTest that creates an instance and calls the various member
///          functions on it.
///
///     .. doxygengroup:: CallbackDispatcher_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class CallbackDispatcher_UT : public ::testing::Test
{
public:
    CallbackDispatcher_UT()
    {
    }

    /** @brief rxHandler. */
    void rxHandler()
    {
        semaphore.post();
        callback.Call();
    }

    /** @brief semaphore to avoid race conditions. */
    pipc::utils::Semaphore semaphore{0, 0};
    /** @brief Mocked callback function. */
    MockFunction<void()> callback;
    /** @brief Unit under test. */
    CallbackDispatcher dispatcher;
};

/// @addtogroup CallbackDispatcher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that the dispatcher can be started, notified and
/// stopped**
///
/// **Test Steps**
///
///  1. Register a callback that signals a semaphore.
///  2. Call start().
///  3. Call start() a second time.
///  4. Call notify().
///  5. Wait for the semaphore to get signaled.
///  6. Call notify().
///  7. Wait for the semaphore to get signaled.
///  8. Call stop().
///  9. Call stop() a second time.
///
/// **Expected Result**
///
///  1. The dispatcher is started only once.
///  2. The callback is called exactly 2 times.
///  3. The dispatcher is stopped only once.
///
/// @endverbatim
TEST_F(CallbackDispatcher_UT, FullScenario)
{
    EXPECT_CALL(callback, Call).Times(2);
    dispatcher.registerCallback([this]() { this->rxHandler(); });
    dispatcher.start();
    dispatcher.start(); // recalling start() for testing the case of not creating thread in start()
    dispatcher.notify();
    semaphore.wait();
    dispatcher.notify();
    semaphore.wait();
    dispatcher.stop();
    dispatcher.stop(); // recalling stop() again (without start in between) does not call semaphore_.post() or joins
                       // the thread again
}

} // namespace testing
} // namespace utils
} // namespace com
