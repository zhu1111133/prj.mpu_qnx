/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "fakes/com/someip/logger/someip_log.hpp"
#include "fakes/com/utils/Logger.hpp"
#include "mockins/pipc/utils/FastSemaphore.hpp"

// Unit Under Test
#define private public
#define protected public
#include "FindServiceDispatcher.cpp"
#undef private
#undef protected

// Other includes
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

using namespace ::testing;
using namespace com;
using namespace com::sd;

static constexpr FindServiceHandle findServiceHandle0{NetworkBindingEnum::IPC, 0};
static constexpr FindServiceHandle findServiceHandle1{NetworkBindingEnum::IPC, 1};
static ServiceHandle serviceHandle{ara::com::DeploymentType::IPC, 42U, 0U};

using Mock_FindServiceHandler = MockFunction<void(ServiceHandleContainer, FindServiceHandle)>;

namespace test
{
namespace sd_ut
{
class FindServiceDispatcher_UT : public Test
{
public:
    FindServiceDispatcher_UT()
    {
        handler = [this](ServiceHandleContainer serviceHandles, FindServiceHandle findServiceHandle) {
            mockFindServiceHandler.Call(serviceHandles, findServiceHandle);
        };
    }

    /** @brief The mocked FindServiceHandler. */
    Mock_FindServiceHandler mockFindServiceHandler;

    /** @brief Wrapper to call the mocked FindServiceHandler. */
    FindServiceHandler handler;

    /** @brief Unit Under Test. */
    FindServiceDispatcher testDispatcher;
};

/** @test Calls to start and stop. */
TEST_F(FindServiceDispatcher_UT, start_stop)
{
    // No branches to test
    // After the expected call of the wait method,
    // the stop_ flag shall be set to true, to break
    // out of the main method's while loop.
    // This is done to avoid running into pop out of an
    // empty dequeue, which leads to an undefined behavior.
    EXPECT_CALL(testDispatcher.signal_, wait).WillOnce([this]() { testDispatcher.stop_ = true; });
    testDispatcher.start();

    EXPECT_CALL(testDispatcher.signal_, post);
    testDispatcher.stop();
}

/** @test Calls to addFindServiceHandler. */
TEST_F(FindServiceDispatcher_UT, addFindServiceHandler)
{
    // Check size of the map and reference counter of the FindServiceHandler after calling addFindServiceHandler
    ASSERT_EQ(testDispatcher.findServiceHandlers_.size(), 0);
    testDispatcher.addFindServiceHandler(findServiceHandle0, handler);
    ASSERT_EQ(testDispatcher.findServiceHandlers_.size(), 1);
    ASSERT_FALSE(testDispatcher.findServiceHandlers_.at(findServiceHandle0).pendingRemoval);
    ASSERT_FALSE(testDispatcher.findServiceHandlers_.at(findServiceHandle0).running);
}

/** @test Calls to addFindServiceInvocation. */
TEST_F(FindServiceDispatcher_UT, addFindServiceInvocation)
{
    ServiceHandleContainer serviceHandles;
    FindServiceHandle findServiceHandle{NetworkBindingEnum::IPC, 0};

    // Add a new entry
    EXPECT_CALL(testDispatcher.signal_, post);
    testDispatcher.addFindServiceInvocation(serviceHandles, findServiceHandle);

    // Override an existing entry
    testDispatcher.addFindServiceInvocation(serviceHandles, findServiceHandle);
}

/** @test Calls to removeFindServiceHandler. */
TEST_F(FindServiceDispatcher_UT, removeFindServiceHandler)
{
    // Try to remove a findServiceHandler, which is not existing
    ASSERT_FALSE(testDispatcher.removeFindServiceHandler(findServiceHandle0));

    // Remove a findServiceHandler, which is existing
    testDispatcher.addFindServiceHandler(findServiceHandle0, handler);
    ASSERT_TRUE(testDispatcher.removeFindServiceHandler(findServiceHandle0));
    ASSERT_EQ(testDispatcher.findServiceHandlers_.find(findServiceHandle0), testDispatcher.findServiceHandlers_.end());
}

/** @test call HandlerInvocation. */
TEST_F(FindServiceDispatcher_UT, HandlerInvocation)
{
    ServiceHandleContainer serviceHandles{serviceHandle};
    FindServiceHandle findServiceHandle;
    FindServiceDispatcher::HandlerInvocation handlerInvocation{serviceHandles, findServiceHandle0};
    ASSERT_EQ(handlerInvocation.availableServiceHandles.size(), 1);
    ASSERT_EQ(findServiceHandle0, handlerInvocation.findServiceHandle);
}

/** @test Calls to main. */
TEST_F(FindServiceDispatcher_UT, main)
{
    // Add one valid and one invalid invocation
    testDispatcher.addFindServiceHandler(findServiceHandle0, handler);
    ServiceHandleContainer serviceHandles;
    EXPECT_CALL(testDispatcher.signal_, post).Times(2);
    testDispatcher.addFindServiceInvocation(serviceHandles, findServiceHandle0);
    testDispatcher.addFindServiceInvocation(serviceHandles, findServiceHandle1);

    // First call with valid invocation
    // Second call with invalid invocation
    // Third call will stop
    EXPECT_CALL(testDispatcher.signal_, wait).WillOnce(Return()).WillOnce(Return()).WillOnce([this]() {
        testDispatcher.stop_ = true;
    });
    ;
    EXPECT_CALL(mockFindServiceHandler, Call);

    testDispatcher.main();
    ASSERT_TRUE(testDispatcher.queue_.empty());
}

/** @test Check removeFindServiceHandler while the FindServiceHandler is running */
TEST_F(FindServiceDispatcher_UT, RemoveFindServiceHandlerWhileRunning)
{
    testDispatcher
        .addFindServiceHandler(findServiceHandle0,
                               [this](ServiceHandleContainer serviceHandles,
                                      FindServiceHandle findServiceHandle) {
                                   mockFindServiceHandler.Call(serviceHandles, findServiceHandle);
                                   ASSERT_TRUE(testDispatcher.findServiceHandlers_.at(findServiceHandle0).running);
                                   ASSERT_TRUE(testDispatcher.removeFindServiceHandler(findServiceHandle0));
                                   ASSERT_TRUE(
                                       testDispatcher.findServiceHandlers_.at(findServiceHandle0).pendingRemoval);
                                   ASSERT_TRUE(testDispatcher.removeFindServiceHandler(findServiceHandle0));
                                   ASSERT_EQ(testDispatcher.findServiceHandlers_.size(), 1);
                               });
    ASSERT_EQ(testDispatcher.findServiceHandlers_.size(), 1);

    ServiceHandleContainer serviceHandles;
    EXPECT_CALL(testDispatcher.signal_, post).Times(1);
    testDispatcher.addFindServiceInvocation(serviceHandles, findServiceHandle0);

    EXPECT_CALL(testDispatcher.signal_, wait).WillOnce(Return()).WillOnce([this]() { testDispatcher.stop_ = true; });
    ;
    EXPECT_CALL(mockFindServiceHandler, Call);

    testDispatcher.main();
    ASSERT_EQ(testDispatcher.findServiceHandlers_.size(), 0);
}

} // namespace sd_ut
} // namespace test
