//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//============================================================================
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

/**
 * @test test start notify stop full scenario.
 */
TEST_F(CallbackDispatcher_UT, FullScenario)
{
    EXPECT_CALL(callback, Call).Times(2);
    dispatcher.registerCallback([this]() { this->rxHandler(); });
    dispatcher.start();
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
