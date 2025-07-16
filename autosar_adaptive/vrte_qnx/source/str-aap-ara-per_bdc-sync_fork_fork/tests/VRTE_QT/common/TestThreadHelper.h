/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef COMMON_TEST_THREAD_HELPER_H
#define COMMON_TEST_THREAD_HELPER_H

#include <atomic>
#include <memory>
#include <mutex>
#include <thread>
#include <vector>

///
/// @brief TestThread
///
/// this class implements the base thread class for parallel testing
///
class TestThread
{
public:
    ///
    /// @brief constructor.
    ///
    TestThread() : thread(nullptr), terminated(false)
    { }

    ///
    /// @brief destructor.
    ///
    virtual ~TestThread();

    ///
    /// @brief start this test thread
    ///
    void
    start();

    ///
    /// @brief stop this test thread
    ///
    void
    stop();

    ///
    /// @brief check if an error is occurred
    ///
    /// this can be expanded by derived classes.
    ///
    /// @return true ->  there is an error
    virtual bool
    errorOccurred()
    {
        return error;
    }

    ///
    /// @brief check if this thread is terminated
    ///
    /// @return true ->  is is already terminated

    bool
    isTerminated()
    {
        return terminated || error;
    }

    ///
    /// @brief set the thread number of this test thread
    ///
    /// @param[in] itsThreadNumber : number of this thread
    ///
    void
    setThreadNumber(uint32_t itsThreadNumber)
    {
        threadNumber = itsThreadNumber;
    }

    ///
    /// @brief get the thread number of this test thread
    ///
    /// @return number that was set by "setThreadNumber"
    uint32_t
    getThreadNumber() const
    {
        return threadNumber;
    }

private:
    ///
    /// @brief implementation of one test iteration
    ///
    /// Make one iteration of a test thread. This thread should not block for a too long time
    ///
    /// @return true -> test was successsfull, "testIteration" can be called again
    virtual bool
    testIteration() = 0;

    ///
    /// @brief internal static function used for thread creation
    ///
    /// @param[in] object : "this" pointer to the current thread object
    ///
    static void
    staticTestFunction(TestThread* object);

    ///
    /// @brief test function loop
    ///
    void
    testFunction();

    ///
    /// @brief hold the thread information
    ///
    std::atomic<std::thread*> thread;

    ///
    /// @brief flag for termination. "true" -> thread is terminated
    ///
    bool terminated;
    ///
    /// @brief flag for error. "true" -> thread had an error terminated
    ///
    bool error;

    ///
    /// @brief test thread number
    ///
    uint32_t threadNumber;
};

///
/// @brief TestThreadPool
///
/// this class implements the thread memory pool for parallel testing
///
class TestThreadPool final
{
public:
    ///
    /// @brief constructor.
    ///
    TestThreadPool() : threadNumber(0U) {};

    ///
    /// @brief destructor. This is not virtual because "TestThreadPool" is final
    ///
    ~TestThreadPool() {};

    ///
    /// @brief append thread to test pool
    ///
    /// @param[in] test : unique pointer to "TestThread" that implements one test
    ///
    void
    appendTestThread(std::unique_ptr<TestThread> test);

    ///
    /// @brief start all test
    ///
    /// all tests that are appended with "appendTestThread" are started with this call
    void
    start();

    ///
    /// @brief check if all running
    ///
    /// @return true ->  all thread are still running
    ///         false -> at minimum one thread is terminated too early
    bool
    checkAllRunning();

    ///
    /// @brief stop all tests
    ///
    bool
    stop();

    ///
    /// @brief wrapper for sleep call
    ///
    /// @param[in] milliseconds minimal time to sleep in milliseconds
    static void
    sleepMs(uint64_t milliseconds);

    ///
    /// @brief mutex for error log
    ///
    static std::mutex logMutex;

private:
    ///
    /// @brief vector that holds all thread appended with "appendTestThread"
    ///
    std::vector<std::unique_ptr<TestThread>> threadPool;

    ///
    /// @brief number that will be given to thread numbers by calling "appendTestThread".
    /// first number will be zero, each call of "appendTestThread" increments this by one
    ///
    uint32_t threadNumber;
};

#endif
