#include "Barrier.hpp"
#include "pipc/pimp/Queue.hpp"

#include "gtest/gtest.h"
#include <iostream>
#include <thread>

using namespace pipc;

class T_QueueMultithreading_UT : public testing::Test
{
public:
    static const size_t NumberOfSlots             = INT16_MAX + 1;
    static const uint16_t NumberOfThread          = 4;
    static constexpr uint16_t OperationsPerThread = NumberOfSlots / NumberOfThread;

    Barrier barrier{5};
    pimp::Queue<sizeof(uint64_t), NumberOfSlots> multiThreadQueue;
    uint8_t multiThreadPopdValues[NumberOfSlots]{0};

public:
    void queuePushThread(uint64_t startNumber, uint8_t increment)
    {
        barrier.wait();

        for (uint16_t i = 0; i < OperationsPerThread; i++)
        {
            ASSERT_EQ(multiThreadQueue.try_push(startNumber), ReturnCode::kOk);
            startNumber += increment;
        }
    }

    void queuePopThread()
    {
        barrier.wait();

        for (uint16_t i = 0; i < NumberOfSlots; i++)
        {
            uint64_t popValue = 0;
            // depending on the thread concurency, try_pop may fail if the queue is empty
            auto success = multiThreadQueue.try_pop(popValue);
            ASSERT_TRUE((success == ReturnCode::kOk) || (success == ReturnCode::kQueueEmpty));

            if (success == ReturnCode::kOk)
            {
                ASSERT_EQ(multiThreadPopdValues[popValue], 0);
                multiThreadPopdValues[popValue] = 1;
            }
        }
    }

    void popAllQueueValues()
    {
        while (true)
        {
            uint64_t popValue    = 0;
            ReturnCode popSuccess = multiThreadQueue.try_pop(popValue);
            if (popSuccess != ReturnCode::kOk)
            {
                EXPECT_EQ(popSuccess, ReturnCode::kQueueEmpty);
                break;
            }
            EXPECT_EQ(multiThreadPopdValues[popValue], 0);
            multiThreadPopdValues[popValue] = 1;
        }
    }

    void checkPopdValues()
    {
        for (uint64_t i = 0; i < NumberOfSlots; i++)
        {
            EXPECT_EQ(multiThreadPopdValues[i], 1);
        }
    }

    void clearPopdValues()
    {
        for (uint16_t i = 0; i < NumberOfSlots; i++)
        {
            multiThreadPopdValues[i] = 0;
        }
    }

    void pushQueueValues()
    {
        for (uint64_t i = 0; i < NumberOfSlots; i++)
        {
            ASSERT_EQ(multiThreadQueue.try_push(i), ReturnCode::kOk);
        }
    }
};

/**
 * @brief Perform 2^15 pushes and 2^15 pops on the same thread.
 * Check if all values that were pushed are also poped
 */
TEST_F(T_QueueMultithreading_UT, TestPushINT16_MAXElementsSingleThread)
{
    for (uint8_t i = 0; i < 10; i++)
    {
        pushQueueValues();

        popAllQueueValues();

        checkPopdValues();

        clearPopdValues();
    }
}

/**
 * @brief Perform 2^15 pushes from 4 different threads. Each thread performs 8192 pushes
 * After the threads have finished, pop all values from the queue(single thread), and check
 * if all values that were pushed are also poped
 */
TEST_F(T_QueueMultithreading_UT, TestPushINT16_MAXElementsMultiThread)
{
    std::thread pushT1{&T_QueueMultithreading_UT::queuePushThread, this, 0, 4};
    std::thread pushT2{&T_QueueMultithreading_UT::queuePushThread, this, 1, 4};
    std::thread pushT3{&T_QueueMultithreading_UT::queuePushThread, this, 2, 4};
    std::thread pushT4{&T_QueueMultithreading_UT::queuePushThread, this, 3, 4};

    barrier.wait();

    pushT1.join();
    pushT2.join();
    pushT3.join();
    pushT4.join();

    popAllQueueValues();

    checkPopdValues();
}

/**
 * @brief Push 2^15 values to the queue, then perform 30000 pops without getting the value. After that, pop the remainig
 * values from the queue, and check that the first 30000 elements were poped without getting the value and the remaining
 * were poped with getting value
 */
TEST_F(T_QueueMultithreading_UT, TestPopSimple50000ElementsMultiThread)
{
    pushQueueValues();

    for (uint16_t i = 0; i < 30000; i++)
    {
        ASSERT_EQ(multiThreadQueue.try_pop(), ReturnCode::kOk);
    }

    // pop the remaining values from the queue
    popAllQueueValues();

    // The first 30000 from multiThreadPopdValues should have value 0. The rest
    // elements should have value 1.
    for (uint16_t i = 0; i < 30000; i++)
    {
        ASSERT_EQ(multiThreadPopdValues[i], 0);
    }

    for (uint16_t i = 30000; i < NumberOfSlots; i++)
    {
        ASSERT_EQ(multiThreadPopdValues[i], 1);
    }
}

/**
 * @brief Perform 2^15 pushes from 4 different threads and aprox 2^15 pops from another thread.
 * After the threads have finished, pop the ramaining values from the queue(single thread), and check if all values that
 * were pushed are also poped
 */
TEST_F(T_QueueMultithreading_UT, TestPushPopWithValue50000ElementsMultiThread)
{
    std::thread pushT1{&T_QueueMultithreading_UT::queuePushThread, this, 0, 4};
    std::thread pushT2{&T_QueueMultithreading_UT::queuePushThread, this, 1, 4};
    std::thread pushT3{&T_QueueMultithreading_UT::queuePushThread, this, 2, 4};
    std::thread pushT4{&T_QueueMultithreading_UT::queuePushThread, this, 3, 4};

    std::thread popT1{&T_QueueMultithreading_UT::queuePopThread, this};

    pushT1.join();
    pushT2.join();
    pushT3.join();
    pushT4.join();
    popT1.join();

    // pop the remaining values from the queue
    popAllQueueValues();

    checkPopdValues();
}
