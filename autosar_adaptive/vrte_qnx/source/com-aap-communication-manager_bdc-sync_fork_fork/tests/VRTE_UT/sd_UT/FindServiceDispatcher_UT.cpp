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

using Mock_FindServiceHandler = MockFunction<void(ServiceHandleContainer, FindServiceHandle)>;

namespace test
{
namespace sd_ut
{
/// @defgroup FindServiceDispatcher_UT_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: FindServiceDispatcher_UT
///     :id: TS_UT_FINDSERVICEDISPATCHER
///     :status: accepted
///     :tests: SC_COM_SD
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          FindServiceDispatcher class.
///
///      **Test Design**
///
///          Create an instance, a handler that redirects the call to a mock and
///          call the various member functions.
///
///          .. doxygengroup:: FindServiceDispatcher_UT_Test_Cases
///              :project: VRTE
/// @endverbatim

class FindServiceDispatcher_UT : public Test
{
public:
    FindServiceDispatcher_UT()
    {
        handler = [this](ServiceHandleContainer serviceHandles, FindServiceHandle findServiceHandle) {
            mockFindServiceHandler.Call(serviceHandles, findServiceHandle);
        };
    }

    FindServiceDispatcherId findServiceHandle0{NetworkBindingEnum::IPC, 0};
    FindServiceDispatcherId findServiceHandle1{NetworkBindingEnum::IPC, 1};
    ServiceHandle serviceHandle{ara::com::DeploymentType::IPC, 42U, 0U, 0};

    /** @brief The mocked FindServiceHandler. */
    Mock_FindServiceHandler mockFindServiceHandler;

    /** @brief Wrapper to call the mocked FindServiceHandler. */
    FindServiceHandler handler;

    /** @brief Unit Under Test. */
    FindServiceDispatcher testDispatcher;
};

/// @addtogroup FindServiceDispatcher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to start() and stop()**
///
/// **Test Steps**
///
///  1. Mock wait() of the internal signal to set ``stop_`` to true.
///  2. Call start().
///  3. Call stop().
///
/// **Expected Result**
///
///  1. wait() and post() of the internal signal were called.
///
/// @endverbatim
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

/// @addtogroup FindServiceDispatcher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to addFindServiceHandler()**
///
/// **Test Steps**
///
///  1. Call addFindServiceHandler().
///
/// **Expected Result**
///
///  1. The map of find service handlers is empty before the call.
///  2. The map of find service handlers contains one item after the call that
///     has its pendingRemoval and running set to false.
///
/// @endverbatim
TEST_F(FindServiceDispatcher_UT, addFindServiceHandler)
{
    // Check size of the map and reference counter of the FindServiceHandler after calling addFindServiceHandler
    ASSERT_EQ(testDispatcher.findServiceHandlers_.size(), 0);
    testDispatcher.addFindServiceHandler(findServiceHandle0, handler);
    ASSERT_EQ(testDispatcher.findServiceHandlers_.size(), 1);
    ASSERT_FALSE(testDispatcher.findServiceHandlers_.at(findServiceHandle0).pendingRemoval);
    ASSERT_FALSE(testDispatcher.findServiceHandlers_.at(findServiceHandle0).running);
}

/// @addtogroup FindServiceDispatcher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to addFindServiceInvocation()**
///
/// **Test Steps**
///
///  1. Call addFindServiceInvocation() with a nonexistent service handler.
///  2. Call addFindServiceInvocation() with an existing service handler.
///
/// **Expected Result**
///
///  1. post() of the internal signal was called once.
///
/// @endverbatim
TEST_F(FindServiceDispatcher_UT, addFindServiceInvocation)
{
    ServiceHandleContainer serviceHandles;
    FindServiceDispatcherId findServiceHandle{NetworkBindingEnum::IPC, 0};

    // Add a new entry
    EXPECT_CALL(testDispatcher.signal_, post);
    testDispatcher.addFindServiceInvocation(serviceHandles, findServiceHandle);

    // Override an existing entry
    testDispatcher.addFindServiceInvocation(serviceHandles, findServiceHandle);
}

/// @addtogroup FindServiceDispatcher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to removeFindServiceHandler()**
///
/// **Test Steps**
///
///  1. Call removeFindServiceHandler() with a nonexistent service handler.
///  2. Call removeFindServiceHandler() with a service handler that was added
///     via addFindServiceInvocation().
///
/// **Expected Result**
///
///  1. The first call returned false.
///  2. The second call returned true.
///  3. The map of service handlers does not contain the removed handler.
///
/// @endverbatim
TEST_F(FindServiceDispatcher_UT, removeFindServiceHandler)
{
    // Try to remove a findServiceHandler, which is not existing
    ASSERT_FALSE(testDispatcher.removeFindServiceHandler(findServiceHandle0));

    // Remove a findServiceHandler, which is existing
    testDispatcher.addFindServiceHandler(findServiceHandle0, handler);
    ASSERT_TRUE(testDispatcher.removeFindServiceHandler(findServiceHandle0));
    ASSERT_EQ(testDispatcher.findServiceHandlers_.find(findServiceHandle0), testDispatcher.findServiceHandlers_.end());
}

/// @addtogroup FindServiceDispatcher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check creation of HandlerInvocation**
///
/// **Test Steps**
///
///  1. Create a new HandlerInvocation instance with a single service handle.
///
/// **Expected Result**
///
///  1. The created interface contains the passed values.
///
/// @endverbatim
TEST_F(FindServiceDispatcher_UT, HandlerInvocation)
{
    ServiceHandleContainer serviceHandles{serviceHandle};
    FindServiceDispatcher::HandlerInvocation handlerInvocation{serviceHandles, findServiceHandle0};
    ASSERT_EQ(handlerInvocation.availableServiceHandles.size(), 1);
    ASSERT_EQ(findServiceHandle0, handlerInvocation.dispatcherId_);
}

/// @addtogroup FindServiceDispatcher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Calls to main()**
///
/// **Test Steps**
///
///  1. Add one find service handler.
///  2. Add two find service invocations.
///  3. Mock wait() of the internal signal to set ``stop_`` to true on the third
///     call.
///  4. Call main().
///
/// **Expected Result**
///
///  1. post() of the internal singal was called twice.
///  2. wait() of the internal singal was called three times.
///  3. The added find service handler was called.
///  4. The dispatcher queue is empty after the call to main().
///
/// @endverbatim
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

/// @addtogroup FindServiceDispatcher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check removeFindServiceHandler() while the FindServiceHandler
/// is running**
///
/// **Test Steps**
///
///  1. Add one find service handler that will remove the service handle.
///  2. Add one find service invocation.
///  3. Mock wait() of the internal signal to set ``stop_`` to true on the
///     second call.
///  4. Call main().
///
/// **Expected Result**
///
///  1. post() of the internal singal was called once.
///  2. wait() of the internal singal was called two times.
///  3. The added find service handler was called.
///  4. The map of find service handlers is empty after the call to main().
///
/// @endverbatim
TEST_F(FindServiceDispatcher_UT, RemoveFindServiceHandlerWhileRunning)
{
    testDispatcher
        .addFindServiceHandler(findServiceHandle0,
                               [this](ServiceHandleContainer serviceHandles, FindServiceHandle findServiceHandle) {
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

    EXPECT_CALL(mockFindServiceHandler, Call);

    testDispatcher.main();
    ASSERT_EQ(testDispatcher.findServiceHandlers_.size(), 0);
}

/// @addtogroup FindServiceDispatcher_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check FindServiceDispatcherId operator <**
///
/// **Test Steps**
///  1. Create FindServiceDispatcherIds with valid ids and all bindings types to cover all elements of networkBindingEnum.
///  2. Check the operator '<' of two FindServiceDispatcherId.
///
/// **Expected Result**
///  InstanceIdentifier is comparable with "less than" operator '<'.
///
/// @endverbatim
TEST_F(FindServiceDispatcher_UT, FindServiceDispatcherIdLessComparison)
{
    std::vector<FindServiceDispatcherId> findServiceDispatchers;
    // These come in ascending order so findServiceDispatchers[i] < findServiceDispatchers[j] for i < j and
    // !(findServiceDispatchers[i] < findServiceDispatchers[j]) for i > j.
    // Order is binding - service id
    findServiceDispatchers.push_back(FindServiceDispatcherId{NetworkBindingEnum::IMPLICIT, 10});
    findServiceDispatchers.push_back(FindServiceDispatcherId{NetworkBindingEnum::IMPLICIT, 12});
    findServiceDispatchers.push_back(FindServiceDispatcherId{NetworkBindingEnum::IPC, 6});
    findServiceDispatchers.push_back(FindServiceDispatcherId{NetworkBindingEnum::IPC, 8});
    findServiceDispatchers.push_back(FindServiceDispatcherId{NetworkBindingEnum::SOME_IP, 2});
    findServiceDispatchers.push_back(FindServiceDispatcherId{NetworkBindingEnum::SOME_IP, 4});

    for (auto it = findServiceDispatchers.begin(); it != findServiceDispatchers.end(); ++it)
    {
        for (auto jt = it + 1; jt != findServiceDispatchers.end(); ++jt)
        {
            EXPECT_TRUE(*it < *jt);
        }
    }

    for (auto it = findServiceDispatchers.rbegin(); it != findServiceDispatchers.rend(); ++it)
    {
        for (auto jt = it + 1; jt != findServiceDispatchers.rend(); ++jt)
        {
            EXPECT_FALSE(*it < *jt);
        }
    }
}

} // namespace sd_ut
} // namespace test
