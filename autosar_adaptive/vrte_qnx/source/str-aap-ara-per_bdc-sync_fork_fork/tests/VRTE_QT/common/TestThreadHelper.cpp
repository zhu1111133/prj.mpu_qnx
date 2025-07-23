/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "TestThreadHelper.h"

#include <chrono>
#include <iostream>
#include <thread>

///
/// @brief destructor.
///
TestThread::~TestThread()
{
    stop();
}

///
/// @brief start this test thread
///
void
TestThread::start()
{
    terminated = false;
    thread = new std::thread(TestThread::staticTestFunction, this);
}

///
/// @brief stop this test thread
///
void
TestThread::stop()
{
    std::thread* thisThread = nullptr;
    thisThread = thread.exchange(thisThread);
    if (thisThread)
    {
        terminated = true;
        thisThread->join();
        delete thisThread;
    }
}

///
/// @brief internal static function used for thread creation
///
/// @param[in] object : "this" pointer to the current thread object
///
void
TestThread::staticTestFunction(TestThread* object)
{
    object->testFunction();
}

///
/// @brief test function loop
///
void
TestThread::testFunction()
{
    error = false;
    while (!terminated)
    {
        if (error)
        {
            TestThreadPool::sleepMs(100);
        }
        else if (!testIteration())
        {
            std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
            std::cerr << "error in thread number " << getThreadNumber() << " !!!\n";
            error = true;
        }
        else
        {
            // comment out the following line to "see" the threads running by it numbers
            // std::cout << getThreadNumber() << std::flush;
            // schedule other threads
            std::this_thread::yield();
        }
    }
}

///
/// @brief append thread to test pool
///
/// @param[in] test : unique pointer to "TestThread" that implements one test
///
void
TestThreadPool::appendTestThread(std::unique_ptr<TestThread> test)
{
    test->setThreadNumber(threadNumber++);
    threadPool.push_back(std::move(test));
}

///
/// @brief start all test
///
/// all tests that are appended with "appendTestThread" are started with this call
void
TestThreadPool::start()
{
    for (auto& thread : threadPool)
    {
        thread->start();
    }
}

///
/// @brief stop all tests
///
bool
TestThreadPool::stop()
{
    bool result = true;
    for (auto& thread : threadPool)
    {
        TestThreadPool::logMutex.lock();
        std::cout << "stop thread " << thread->getThreadNumber() << " ...\n";
        TestThreadPool::logMutex.unlock();
        thread->stop();
        if (thread->errorOccurred())
        {
            std::cout << "error in thread " << thread->getThreadNumber() << " ...\n";
            result = false;
        }
    }
    return result;
}

/// @brief check if all running
///
/// @return true ->  all thread are still running
///         false -> at minimum one thread is terminated too early
bool
TestThreadPool::checkAllRunning()
{
    for (auto& thread : threadPool)
    {
        if (thread->isTerminated())
        {
            std::lock_guard<std::mutex> guard(TestThreadPool::logMutex);
            std::cout << "thread " << thread->getThreadNumber() << " is terminated\n";
            return false;
        }
    }
    return true;
}

///
/// @brief wrapper for sleep call
///
/// @param[in] milliseconds minimal time to sleep in milliseconds
void
TestThreadPool::sleepMs(uint64_t milliseconds)
{
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

///
/// @brief mutex for error log
///

std::mutex TestThreadPool::logMutex;
