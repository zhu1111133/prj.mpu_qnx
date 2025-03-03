//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "stubs/Stub_atomic.hpp"

#define atomic Stub_atomic
#define private public
#include "pipc/queue/MpMcQueueHeap.hpp"
#undef private
#undef atomic
#include "DataContainer.hpp"

#include <gtest/gtest.h>
#include <iostream>

using TEST_DATA = DataContainer<8U, false>;

using namespace ::testing;
using namespace pipc;
using namespace pipc::queue;

#define ASSERT_OK(expr) ASSERT_EQ((expr), ReturnCode::kOk)

namespace test
{
namespace mpmc_heap_queue
{
/// @defgroup MpMcQueueHeap_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MpMcQueueHeap_UT
///     :id: TS_UT_MpMcQueueHeap
///     :status: accepted
///     :tests: SC_PIPC_QUEUE
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///     This test is about checking different public methods of the MpMcQueueHeap class. It tests a series of operations, namely:
///
///     - pushing a value to the queue
///         - both static and non static methods are being asserted
///
///     - popping a value from the queue
///     - periodically checking whether the queue is empty or full
///
///     The operations above are tested under different scenarios.
///
///     *Test techniques rationale*
///
///     - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the MpMcQueueHeap class. See extended rationale for more details.
///     - **boundary testing**: applicable. In some tests, it is checked the overflowing of the queue by trying to add items above its capacity. See extended rationale.
///     - **requirements testing**: not applicable. They are checked in COM.
///     - **interface testing**: applicable. The returned results of the public methods of the MpMcQueueHeap class are asserted.
///
///     *Extended test techniques rationale*
///
///     - static pipc::ReturnCode pipc::queue::MpMcQueueHeap<...>::Try_push(pipc::queue::MpMcQueueHeap<TEST_DATA> \&obj, TEST\_DATA v)
///         - equi class testing: applicable. Identified equi classes:
///             - pushing if the queue is empty: will succeed in this case (for the current capacity)
///             - pushing if the queue is not empty:
///                 - if the queue is full: will end with return code kQueueFull and will not push the additional item
///                 - if the queue is not full: will succeed in this case
///
///
///           In this UT, all equi classes are being tested.
///         - boundary testing: applicable. As all the equi classes are being tested and some of them involve the superior limit testing: attempt to push in the case when the queue is full
///         - interface testing: applicable. The method ends with its return code that confirms the success or the failure of the operation. Then the value is further asserted.
///
///     - pipc::ReturnCode pipc::queue::MpMcQueueHeap<TEST_DATA>::try_push(const TEST_DATA \&v)
///         - equi class testing: applicable. Identified equi classes:
///             - pushing if the queue is empty: will succeed in this case (for the current capacity)
///             - pushing if the queue is not empty:
///                 - if the queue is full: will end with return code kQueueFull and will not push the additional item
///                 - if the queue is not full: will succeed in this case
///
///
///           In this UT, all equi classes are being tested.
///         - boundary testing: applicable. As all the equi classes are being tested and some of them involve the superior limit testing: attempt to push in the case when the queue is full
///         - interface testing: applicable. The method ends with its return code that confirms the success or the failure of the operation. Then the value is further asserted.
///
///     - pipc::ReturnCode pipc::queue::MpMcQueueHeap<TEST\_DATA>::try_pop(TEST\_DATA \&v)
///         - equi class testing: applicable. Identified equi classes:
///             - popping if the queue is empty: will fail in this case (with kQueueEmpty code)
///             - popping if the queue is not empty (whether it is full or the capacity is not exceeded)
///
///           In this UT, all equi classes are being tested.
///         - boundary testing: applicable. As all the equi classes are being tested and some of them involve the inferior limit testing: attempt to pop in the case when the queue is empty
///         - interface testing: applicable. The method ends with its return code that confirms the success or the failure of the operation. Then the value is further asserted.
///
///     - bool pipc::queue::MpMcQueueHeap<TEST\_DATA>::empty()
///         - equi class testing: applicable. Identified equi classes:
///             - returning true if the queue is empty
///             - returning false if queue is not empty (or even full)
///
///           In this UT, all equi classes are being tested.
///         - boundary testing: not applicable. No superior nor inferior limits are involved.
///         - interface testing: applicable. The return value of the method is being asserted.
///
///     - bool pipc::queue::MpMcQueueHeap<TEST_DATA>::full()
///         - equi class testing: applicable. Identified equi classes:
///             - returning true if the queue is full
///             - returning false if queue is not full (or even empty)
///
///           In this UT, all equi classes are being tested.
///         - boundary testing: not applicable. No superior nor inferior limits are involved.
///         - interface testing: applicable. The return value of the method is being asserted.
///
///     - pipc::ReturnCode pipc::queue::MpMcQueueHeap<TEST\_DATA>::try_emplace<TEST\_DATA \&>(TEST\_DATA \&args)
///         - equi class testing: applicable. Identified equi classes:
///             - emplacing item if the queue is empty: will succeed in this case (for the current capacity)
///             - emplacing item if the queue is not empty:
///                 - if the queue is full: will end with return code kQueueFull and will not push the additional item
///                 - if the queue is not full: will succeed in this case
///
///
///           In this UT, all equi classes are being tested.
///         - boundary testing: applicable. As all the equi classes are being tested and some of them involve the superior limit testing: attempt to emplace an item in the case when the queue is full
///         - interface testing: applicable. The method ends with its return code that confirms the success or the failure of the operation. Then the value is further asserted.
///
///     .. doxygengroup:: MpMcQueueHeap_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class MpMcQueueHeap_UT : public ::testing::Test
{
};

/// @addtogroup MpMcQueueHeap_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test a push when a push or pop occurs during a push**
///
/// **Test Steps**
///
///     #. The initial queue's (that is used in this test) capacity is set currently to 2. Initialise the data that is going to be pushed, that is 42.
///     #. Expect that the queue is initially empty.
///     #. Try to push the value with first argument set to nullptr. Expect pushing fails in this case since the input is invalid (target queue not specified, being nullptr).
///     #. Push the value 42 to the desired queue twice. Expect that this works in both cases:
///         #. the static method call will work as it operates on the desired queue (that is passed to the method, the existing one, from the previous steps). Queue is not full nor empty at this step.
///         #. the member method call will work as it operates on the current queue (that is already defined)
///
///     #. Expect that the queue is full at this point.
///     #. Try to push one more value to the queue. Expect that the operation will fail with kQueueFull code, since the queue is full.
///     #. Try to pop the queue twice (containing at this point 2 elements):
///         #. First pop will succeed (removing the second element from the queue and will return the object having value 42 contained in its payload). Queue is not empty at this step.
///         #. Second pop will also succeed (removing the remaining element from the queue and will return another object like the one from the previous step)
///
///     #. Try to pop the queue again. As it is empty, the operation will end with ReturnCode::kQueueEmpty.
///
/// **Expected Result**
///
///     #. Preparation completes without error.
///     #. Two pushes return ReturnCode::kOk.
///     #. Preparation completes without error.
///     #. Push returns ReturnCode::kQueueFull.
///     #. Two pops return ReturnCode::kOk.
///     #. The last pop returns ReturnCode::kQueueEmpty.
///
/// @endverbatim
TEST_F(MpMcQueueHeap_UT, BasicTest)
{
    MpMcQueueHeap<TEST_DATA> queue;
    queue.init(2U);

    ASSERT_EQ(queue.capacity(), 2U);

    TEST_DATA tmp{42};

    EXPECT_EQ(queue.empty(), true);
    ASSERT_OK(queue.Try_push(queue, tmp));
    EXPECT_EQ(queue.full(), false);
    EXPECT_EQ(queue.empty(), false);

    ASSERT_OK(queue.try_push(tmp));
    EXPECT_EQ(queue.full(), true);

    ASSERT_EQ(queue.try_push(tmp), ReturnCode::kQueueFull);

    TEST_DATA tmp2;
    ASSERT_OK(queue.try_pop(tmp2));
    EXPECT_EQ(queue.empty(), false);
    ASSERT_EQ(tmp2.payload[0], 42);

    ASSERT_OK(queue.try_pop(tmp2));
    EXPECT_EQ(queue.empty(), true);
    ASSERT_EQ(tmp2.payload[0], 42);

    ASSERT_EQ(queue.try_pop(tmp2), ReturnCode::kQueueEmpty);
}

/// @addtogroup MpMcQueueHeap_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test the push of the values (the static method of the class) by calling it differently than the previous tests.**
///
/// **Test Steps**
///     #. Initialise the initial queue (that is used in this test) with its capacity is set to 10.
///     #. Expect that initially queue is empty (and therefore not full).
///     #. Push the 10 values (from 0 to 9) to the queue. Expect that each push works accordingly. Check that the pushed values are correct.
///     #. Push an additional value to the queue. Expect that this additional push won't work (queue is already full, code kQueueFull being returned).
///     #. Try to pop the queue ten times (containing at this point 10 elements): each pop will succeed. Check that the popped values are correct.
///     #. Try to pop the queue again. As it is empty, the operation will end with ReturnCode::kQueueEmpty.
///     #. Expect that now queue is empty (and therefore not full).
///
/// **Expected Result**
///     #. For a queue with a capacity of 10 elements:
///         #. first 10 pushes work then the last one ends with ReturnCode::kQueueFull.
///         #. first 10 pops work then the last one ends with ReturnCode::kQueueEmpty.
///         #. the static method TryPush works if it is called with the class name and not on the current object.
///
/// @endverbatim
TEST_F(MpMcQueueHeap_UT, PushWithClassStaticMethodCall)
{
    MpMcQueueHeap<TEST_DATA> queueCustom;

    queueCustom.init(10U);

    // define the values that are going to be pushed
    std::vector<uint64_t> datasToPush{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    // Initially: queue is empty (thus, is not full, because its capacity is 10)
    EXPECT_TRUE(queueCustom.empty());

    EXPECT_FALSE(queueCustom.full());

    // Push the values into the queue
    for (auto& valPush : datasToPush)
    {
        TEST_DATA dataToPush{valPush};
        // Values that are being pushed are correctly constructed
        EXPECT_EQ(dataToPush.payload[0], valPush);

        // Pushing succeeds
        ASSERT_OK((MpMcQueueHeap<TEST_DATA>::Try_push(queueCustom, dataToPush)));
    }

    // Pushing an additional value should not work
    TEST_DATA dataToPush{11};
    EXPECT_EQ((MpMcQueueHeap<TEST_DATA>::Try_push(queueCustom, dataToPush)), ReturnCode::kQueueFull);

    // Limit reached: queue is full and thus not empty (it should contain 10 elements)
    EXPECT_TRUE(queueCustom.full());

    EXPECT_FALSE(queueCustom.empty());

    for (auto& valPop : datasToPush)
    {
        // Values that are being popped are correctly constructed
        TEST_DATA dataToPop{valPop};
        ASSERT_EQ(dataToPop.payload[0], valPop);

        // Popping succeeds
        ASSERT_OK(queueCustom.try_pop(dataToPop));
    }

    // Popping an additional value shouldn't work (all values were consumed, queue is empty at this stage)
    TEST_DATA dataToPop{0};

    EXPECT_EQ(queueCustom.try_pop(dataToPop), ReturnCode::kQueueEmpty);

    // Popped all the 10 values, so queue is empty (and not full, containing less than 10 elements, that is 0 elements)
    EXPECT_TRUE(queueCustom.empty());

    EXPECT_FALSE(queueCustom.full());
}

/// @addtogroup MpMcQueueHeap_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: The emplacement of an item on the queue.**
///
/// **Test Steps**
///
///     #. Set the initial queue's (that is used in this test) capacity is set currently to 1.
///     #. Expect that the queue's capacity is 1.
///     #. Initialise the data that is going to be pushed, that is 42.
///     #. Expect that queue is empty at this step.
///     #. Emplace the value 42 on the desired queue twice. Expect these cases:
///         #. First emplacement will succeed because queue is not full at this step.
///         #. Second emplacement will not succeed because the queue is full (assert this and the return code of the emplacement method, that is kQueueFull in this case)
///
///
/// **Expected Result**
///
///     #. The queue is properly initialised (with the correct corresponding capacity)
///     #. For a queue of capacity of 1 element:
///         #. First element is successfully emplaced
///         #. Second element is not emplaced because the number of the elements would exceed the capacity (would be 2 elements in this case), thus the corresponding operation ends in ReturnCode::kQueueFull.
///
///
/// @endverbatim
TEST_F(MpMcQueueHeap_UT, EmplaceItem)
{
    MpMcQueueHeap<TEST_DATA> queue;
    queue.init(1U);

    ASSERT_EQ(queue.capacity(), 1U);

    TEST_DATA tmp{42};

    EXPECT_EQ(queue.empty(), true);
    ASSERT_OK(queue.try_emplace(tmp));
    EXPECT_EQ(queue.full(), true);
    ASSERT_EQ(queue.try_emplace(tmp), ReturnCode::kQueueFull);
}

/// @addtogroup MpMcQueueHeap_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: The emplacement of an item on the queue.**
///
/// **Test Steps**
///
///     #. Set the initial queue's (that is used in this test) capacity is set currently to 1.
///     #. Expect that the queue's capacity is 1.
///     #. Initialise the data that is going to be pushed, that is 42, mark the data object as const.
///     #. Expect that queue is empty at this step.
///     #. Push the value 42 on the desired queue once. Expect the operation ends successfully (with ReturnCode::kOk).
///
/// **Expected Result**
///
///     #. The queue is properly initialised (with the correct corresponding capacity)
///     #. For a queue of capacity of 1 element, the first (const) element is successfully pushed
///
/// @endverbatim
TEST_F(MpMcQueueHeap_UT, pushConstItem)
{
    MpMcQueueHeap<TEST_DATA> queue;
    queue.init(1U);

    ASSERT_EQ(queue.capacity(), 1U);

    const TEST_DATA tmp{42};

    EXPECT_EQ(queue.empty(), true);
    ASSERT_OK(queue.try_push(tmp));
}

/// @addtogroup MpMcQueueHeap_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: The emplacement of an item on the queue.**
///
/// **Test Steps**
///
///     #. Set the initial queue's (that is used in this test) capacity is set currently to 1.
///     #. Expect that the queue's capacity is 1.
///     #. Initialise the data that is going to be pushed, that is 42.
///     #. Expect that queue is empty at this step.
///     #. Push the value 42 on the desired queue once. Destroy the initial data object after calling the push method. Expect the operation ends successfully (with ReturnCode::kOk).
///
/// **Expected Result**
///
///     #. The queue is properly initialised (with the correct corresponding capacity)
///     #. For a queue of capacity of 1 element, the first element is successfully pushed, even though its original value is destroyed after the method call.
///
/// @endverbatim
TEST_F(MpMcQueueHeap_UT, movePushItem)
{
    MpMcQueueHeap<TEST_DATA> queue;
    queue.init(1U);

    ASSERT_EQ(queue.capacity(), 1U);

    TEST_DATA tmp{42};

    EXPECT_EQ(queue.empty(), true);
    ASSERT_OK(queue.try_push(std::move(tmp)));
}

/// @addtogroup MpMcQueueHeap_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test a push when a push or pop occurs during a push**
///
/// **Test Steps**
///
///     #. Change the return value of the queue head variable comparison result and prepare to fail the queue placement check.
///     #. Push to the queue (2 times).
///     #. Change the read settings and timing values of the head of queue variable and prepare to fail the queue full check.
///     #. Push to the queue.
///
/// **Expected Result**
///
///     #. Preparation completes without error.
///     #. Two pushes return ReturnCode::kOk.
///     #. Preparation completes without error.
///     #. Push returns ReturnCode::kQueueFull.
///
/// @endverbatim
TEST_F(MpMcQueueHeap_UT, PushQueueFull)
{
    MpMcQueueHeap<TEST_DATA> queue;
    queue.init(2U);

    TEST_DATA tmp{42};

    // Test a push when simulating a push occurs during the push.
    queue.head_.testCompareExchangeStrong = false;
    ASSERT_OK(queue.Try_push(queue, tmp));
    ASSERT_OK(queue.try_push(tmp));

    // Test a push against full queue when simulating a pop occurs during the push.
    queue.head_.testLoadTimingCount = 2;
    ASSERT_EQ(queue.try_push(tmp), ReturnCode::kQueueFull);
}

/// @addtogroup MpMcQueueHeap_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test a pop when a pop or push occurs during a pop**
///
/// **Test Steps**
///
///     #. Push to the queue.
///     #. Change the return value of the comparison result of the queue tail variable to prepare the queue acquisition check to fail.
///     #. Pop to the queue.
///     #. Prepare for the queue empty check to fail by changing the tail read settings and timing values of the queue variables.
///     #. Pop to the queue.
///
/// **Expected Result**
///
///     #. Push returns ReturnCode::kOk.
///     #. Preparation completes without error.
///     #. Pop returns ReturnCode::kOk.
///     #. Preparation completes without error.
///     #. Pop returns ReturnCode::kQueueEmpty.
///
/// @endverbatim
TEST_F(MpMcQueueHeap_UT, PopQueueEmpty)
{
    MpMcQueueHeap<TEST_DATA> queue;
    queue.init(2U);

    TEST_DATA tmp{42};
    ASSERT_OK(queue.Try_push(queue, tmp));

    // Test a pop when simulating a pop occurs during the pop.
    TEST_DATA tmp2;
    queue.tail_.testCompareExchangeStrong = false;
    ASSERT_OK(queue.try_pop(tmp2));

    // Test a pop against empty queue when simulating a push occurs during the pop.
    queue.tail_.testLoadTimingCount = 2;
    ASSERT_EQ(queue.try_pop(tmp2), ReturnCode::kQueueEmpty);
}

} // namespace mpmc_heap_queue
} // namespace test
