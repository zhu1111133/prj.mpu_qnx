//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "Barrier.hpp"
#include "pipc/pimp/Queue.hpp"

#include "gtest/gtest.h"
#include <iostream>
#include <thread>

using namespace pipc;

/// @defgroup QueueMultithreading_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: QueueMultithreading_UT
///     :id: TS_UT_QueueMultithreading_UT
///     :status: accepted
///     :tests: SC_PIPC_PIMP
///     :tags: test_equi_class, test_boundary, test_req_based, test_interface
///
///     - ReturnCode pipc::pimp::Queue::try_push(const T& v) noexcept
///         - equivalence classes testing: not applicable, only known values are in scope
///         - boundary testing: applicable, due to multithreading
///         - requirement based testing: not applicable, no requirement traced here, but they are tested in COM
///         - interface testing: applicable, *try_push(const T& v)* is a public function of Queue class and it is tested
///
///     - ReturnCode pipc::pimp::Queue::try_pop(T& v) noexcept
///         - equivalence classes testing: not applicable, only known values are in scope
///         - boundary testing: applicable, due to multithreading
///         - requirement based testing: not applicable, no requirement traced here, but they are tested in COM
///         - interface testing: applicable, *try_send(const T& v)* is a public function of Queue class and it is tested
///
///     - void queuePushThread(uint64_t startNumber, uint8_t increment)
///         - test techniques rationale not applicable, helper function for multithreading
///         - following are done/checked:
///             - try to push 2^13 (8192) times in the multiThreadQueue
///             - assert that the push was successful
///
///     - void queuePopThread()
///         - test techniques rationale not applicable, helper function for multithreading
///         - following are done/checked:
///             - try to pop 2^13 (8192) times from the multiThreadQueue
///             - assert that the pop was successful
///             - if the pop was successful, set it as such in multiThreadPopdValues
///
///     - void popAllQueueValues()
///         - test techniques rationale not applicable, helper function for multithreading
///         - following are done/checked
///             - while the multiThreadQueue is not empty, try to pop
///             - assert that pop was successful and save popped values in multiThreadPopdValues
///
///     - void checkPopdValues()
///         - test techniques rationale not applicable, helper function for multithreading
///         - checks that all values in multiThreadPopdValues have been successfully popped from the multiThreadQueue
///
///     - void clearPopdValues()
///         - test techniques rationale not applicable, helper function for multithreading
///         - clears all values in multiThreadPopdValues
///
///
///     - void pushQueueValues()
///         - test techniques rationale not applicable, helper function for multithreading
///         - pushes 2^15 (32768) values (from 0 to 2^15) in the multiThreadQueue
///
///     .. doxygengroup:: QueueMultithreading_UT_Test_Cases
///         :project: PIPC
/// @endverbatim
class QueueMultithreading_UT : public testing::Test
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

/// @addtogroup QueueMultithreading_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test Push maximum number of elements in a single thread**
///
/// **Test Steps**
///     #. Call pushQueueValues()
///     #. Call popAllQueueValues()
///     #. Call checkPopdValues()
///     #. Call clearPopdValues()
///     #. Repeat these steps 10 times
///
/// **Expected Result**
///     #. Execution is normal and no failures occurred for pushing/popping 10\*2^15 times
///
/// @endverbatim
TEST_F(QueueMultithreading_UT, TestPushINT16_MAXElementsSingleThread)
{
    for (uint8_t i = 0; i < 10; i++)
    {
        pushQueueValues();

        popAllQueueValues();

        checkPopdValues();

        clearPopdValues();
    }
}

/// @addtogroup QueueMultithreading_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test push maximum number of elements in multiple threads**
///
/// **Test Steps**
///     #. Start 4 threads that call queuePushThread()
///     #. Each call of queuePushThread() call pushes 2^13 values into the queue, for a total of 2^15 pushes
///     #. Wait for all threads to finish
///     #. Pop all values from the queue
///     #. Check that all values were popped correctly
///
/// **Expected Result**
///     #. Pushing 2^15 values into the queue from 4 threads was successful
///     #. Popping of all values was successful
///
/// @endverbatim
TEST_F(QueueMultithreading_UT, TestPushINT16_MAXElementsMultiThread)
{
    std::thread pushT1{&QueueMultithreading_UT::queuePushThread, this, 0, 4};
    std::thread pushT2{&QueueMultithreading_UT::queuePushThread, this, 1, 4};
    std::thread pushT3{&QueueMultithreading_UT::queuePushThread, this, 2, 4};
    std::thread pushT4{&QueueMultithreading_UT::queuePushThread, this, 3, 4};

    barrier.wait();

    pushT1.join();
    pushT2.join();
    pushT3.join();
    pushT4.join();

    popAllQueueValues();

    checkPopdValues();
}

/// @addtogroup QueueMultithreading_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Partial pop of 30000 values from the queue after pushing 2^15 values**
///
/// **Test Steps**
///     #. Push 2^15 values into the queue by calling pushQueueValues()
///     #. Pop 30000 values from the queue using try_pop()
///     #. Pop all remaining values from the queue
///     #. Check that the first 30000 popped elements have value 0 set in multiThreadPopdValues
///     #. Check that the remaining elements have value 1 set in multiThreadPopdValues
///
/// **Expected Result**
///     #. Pushing was successful
///     #. Popping of first 30000 elements was successful
///     #. Only first 30000 elements have value set to 0 in multiThreadPopdValues
///
/// @endverbatim
TEST_F(QueueMultithreading_UT, TestPopSimple50000ElementsMultiThread)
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

/// @addtogroup QueueMultithreading_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Push 2^15 values from 4 threads, pop approx 2^15 values from another thread**
///
/// **Test Steps**
///     #. Start 4 threads that calls queuePushThread()
///     #. Each call of queuePushThread() call pushes 2^13 values into the queue, for a total of 2^15 pushes
///     #. Start another thread that calls queuePopThread() which pops approx 2^15 values from the queue
///     #. Wait for all threads to finish
///     #. Pop all values from the queue
///     #. Check that all values were popped correctly
///
/// **Expected Result**
///     #. Pushing 2^15 values into the queue from 4 threads was successful
///     #. Popping of approx 2^15 values from the queue was successful
///     #. Popping of all values was successful
///
/// @endverbatim
TEST_F(QueueMultithreading_UT, TestPushPopWithValue50000ElementsMultiThread)
{
    std::thread pushT1{&QueueMultithreading_UT::queuePushThread, this, 0, 4};
    std::thread pushT2{&QueueMultithreading_UT::queuePushThread, this, 1, 4};
    std::thread pushT3{&QueueMultithreading_UT::queuePushThread, this, 2, 4};
    std::thread pushT4{&QueueMultithreading_UT::queuePushThread, this, 3, 4};

    std::thread popT1{&QueueMultithreading_UT::queuePopThread, this};

    pushT1.join();
    pushT2.join();
    pushT3.join();
    pushT4.join();
    popT1.join();

    // pop the remaining values from the queue
    popAllQueueValues();

    checkPopdValues();
}
