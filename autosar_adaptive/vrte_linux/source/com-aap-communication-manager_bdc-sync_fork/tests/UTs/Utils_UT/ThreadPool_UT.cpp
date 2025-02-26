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

} // namespace testing
} // namespace utils
} // namespace com
