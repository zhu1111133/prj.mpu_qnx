/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit under Test
#define private public
#include "ThreadPool.cpp"
#undef private

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include <mutex>
#include <unordered_set>

namespace com
{
namespace utils
{
namespace testing
{
/// @defgroup ThreadPool_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ThreadPool_UT
///     :id: TS_UT_THREADPOOL
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          ThreadPool class.
///
///      **Test Design**
///
///          GoogleTests that create an instance of the ThreadPool class and
///          call the various member functions.
///
///     .. doxygengroup:: ThreadPool_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class ThreadPool_UT : public ::testing::Test
{
public:
    bool function_callback()
    {
        testMutex.lock();

        std::thread::id this_id = std::this_thread::get_id();
        setOfThreadsID.insert(this_id);

        testMutex.unlock();
        usleep(100000);
        return true;
    }

    bool function_callbackCounter()
    {
        testMutex.lock();

        numberOfCallbacks++;

        testMutex.unlock();
        return true;
    }

    int numberOfCallbacks = 0;
    std::unordered_set<std::thread::id> setOfThreadsID;
    std::mutex testMutex;
    ThreadPool threadPool;
};

/// @addtogroup ThreadPool_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Callback setup and execution confirmation in one thread**
///
/// **Test Steps**
///
///  1. Start one thread.
///  2. Set the callback(function_callbackCounter) execution function.
///  3. Notify the thread (200 times).
///
/// **Expected Result**
///
///  1. The number of callbacks executed (numberOfCallbacks) matches the number
///     of thread notifications.
///
/// @endverbatim
TEST_F(ThreadPool_UT, OneThread_CallbackCounter)
{
    threadPool.start(1);
    EXPECT_EQ(threadPool.m_threads.size(), 1U);
    threadPool.registerCallback([this]() { return function_callbackCounter(); });
    for (size_t i = 0; i < 200; i++)
    {
        threadPool.notify();
    }
    while (numberOfCallbacks != 200)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    EXPECT_EQ(numberOfCallbacks, 200);
}

/// @addtogroup ThreadPool_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Callback setup and execution confirmation in multi threads**
///
/// **Test Steps**
///
///  1. Start multi threads.
///  2. Set the callback(function_callbackCounter) execution function.
///  3. Notify the thread (200 times).
///
/// **Expected Result**
///
///  1. The number of callbacks executed (numberOfCallbacks) matches the number
///     of thread notifications.
///
/// @endverbatim
TEST_F(ThreadPool_UT, MultiThread_CallbackCounter)
{
    threadPool.start(8);
    EXPECT_EQ(threadPool.m_threads.size(), 8U);
    threadPool.registerCallback([this]() { return function_callbackCounter(); });
    for (size_t i = 0; i < 200; i++)
    {
        threadPool.notify();
    }
    while (numberOfCallbacks != 200)
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    EXPECT_EQ(numberOfCallbacks, 200);
}

/// @addtogroup ThreadPool_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check thread execution start and execution stop. Check for
/// continuous starts and stops**
///
/// **Test Steps**
///
///  1. Start multi threads.
///  2. Start one thread(Thread start after start execution is disabled).
///  3. Stop thread.
///  4. Stop thread(Thread stop after stop execution is disabled).
///
/// **Expected Result**
///
///  1. The thread size(threadPool.m_threads.size) matches the number of threads
///     originally started.
///  2. After the thread stops, the thread size(threadPool.m_threads.size)
///     becomes 0.
///
/// @endverbatim
TEST_F(ThreadPool_UT, StartStopTwice)
{
    threadPool.start(8);
    EXPECT_EQ(threadPool.m_threads.size(), 8U);
    threadPool.start(1);
    EXPECT_EQ(threadPool.m_threads.size(), 8U);
    threadPool.stop();
    EXPECT_EQ(threadPool.m_threads.size(), 0U);
    threadPool.stop();
    EXPECT_EQ(threadPool.m_threads.size(), 0U);
}

/// @addtogroup ThreadPool_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Notify thread before start**
///
/// **Test Steps**
///
///  1. Notify the thread(thread notification before thread start is disabled).
///
/// **Expected Result**
///
///  1. The number of threads notified (m_callbacksCount) is 0.
///
/// @endverbatim
TEST_F(ThreadPool_UT, NotifyWithoutStart)
{
    threadPool.notify();
    EXPECT_EQ(threadPool.m_callbacksCount, 0U);
}

/// @addtogroup ThreadPool_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Thread stop after thread join**
///
/// **Test Steps**
///
///  1. Start threads.
///  2. Notify the all threads.
///  3. Join all threads.
///  4. Stop threads.
///
/// **Expected Result**
///
///  1. Thread stop completes without error.
///
/// @endverbatim
TEST_F(ThreadPool_UT, StopAfterThreadJoin)
{
    threadPool.start(8);
    EXPECT_EQ(threadPool.m_threads.size(), 8U);

    threadPool.m_stopThreads = true;
    threadPool.m_poolCv.notify_all();

    for (auto& thread : threadPool.m_threads)
    {
        if (thread.joinable())
        {
            thread.join();
        }
    }
    threadPool.m_stopThreads = false;

    threadPool.stop();
    EXPECT_EQ(threadPool.m_stopThreads, true);
}

} // namespace testing
} // namespace utils
} // namespace com
