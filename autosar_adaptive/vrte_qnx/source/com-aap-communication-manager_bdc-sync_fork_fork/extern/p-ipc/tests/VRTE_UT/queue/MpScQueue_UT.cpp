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
#include "pipc/queue/MpScQueue.hpp"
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
namespace mpsc_queue
{
/// @defgroup MpScQueue_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MpScQueue_UT
///     :id: TS_UT_MpScQueue
///     :status: accepted
///     :tests: SC_PIPC_QUEUE
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///     This test is about checking different public methods of the MpScQueue class. It tests a series of operations, namely:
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
///     - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the MpScQueue class. See extended rationale for more details.
///     - **boundary testing**: applicable. In some tests, it is checked the overflowing of the queue by trying to add items above its capacity. See extended rationale.
///     - **requirements testing**: not applicable. They are checked in COM.
///     - **interface testing**: applicable. The returned results of the public methods of the MpScQueue class are asserted.
///
///     *Extended test techniques rationale*
///
///     - static pipc::ReturnCode pipc::queue::MpScQueue<T, N, CacheAligned>::Try_push(pipc::queue::MpScQueue<TEST_DATA, 2UL> \&obj, TEST_DATA v)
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
///     - pipc::ReturnCode pipc::queue::MpScQueue<T, N, CacheAligned>::try_push(const TEST_DATA \&v)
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
///     - pipc::ReturnCode pipc::queue::MpScQueue<T, N, CacheAligned>::try_pop(T \&v)
///         - equi class testing: applicable. Identified equi classes:
///             - popping if the queue is empty: will fail in this case (with kQueueEmpty code)
///             - popping if the queue is not empty (whether it is full or the capacity is not exceeded)
///
///           In this UT, all equi classes are being tested.
///         - boundary testing: applicable. As all the equi classes are being tested and some of them involve the inferior limit testing: attempt to pop in the case when the queue is empty
///         - interface testing: applicable. The method ends with its return code that confirms the success or the failure of the operation. Then the value is further asserted.
///
///     - bool pipc::queue::MpScQueue<T, N, CacheAligned>::empty()
///         - equi class testing: applicable. Identified equi classes:
///             - returning true if the queue is empty
///             - returning false if queue is not empty (or even full)
///
///           In this UT, all equi classes are being tested.
///         - boundary testing: not applicable. No superior nor inferior limits are involved.
///         - interface testing: applicable. The return value of the method is being asserted.
///
///
///     - bool pipc::queue::MpScQueue<T, N, CacheAligned>::full()
///         - equi class testing: applicable. Identified equi classes:
///             - returning true if the queue is full
///             - returning false if queue is not full (or even empty)
///
///           In this UT, all equi classes are being tested.
///         - boundary testing: not applicable. No superior nor inferior limits are involved.
///         - interface testing: applicable. The return value of the method is being asserted.
///
///     .. doxygengroup:: MpScQueue_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class MpScQueue_UT : public ::testing::Test
{
public:
    MpScQueue_UT()
    {
    }

    /** @brief Unit under Test. */
    MpScQueue<TEST_DATA, 2> queue;
};

/// @addtogroup MpScQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test a push when a push or pop occurs during a push**
///
/// **Test Steps**
///     #. Initialise the data that is going to be pushed, that is 42. The initial queue's (that is used in this test)
///        capacity is set currently to 2.
///     #. Expect that the queue is initially empty.
///     #. Expect that the queue is not full initially.
///     #. Try to push the value with first argument set to nullptr. Expect pushing fails in this case since the input is invalid (target queue not specified, being nullptr).
///     #. Push the value 42 to the desired queue twice. Expect that this works in both cases:
///         #. the static method call will work as it operates on the desired queue (that is passed to the method, the existing one, from the previous steps)
///         #. the member method call will work as it operates on the current queue (that is already defined)
///
///     #. Expect that the queue is full at this point.
///     #. Try to push one more value to the queue. Expect that the operation will fail with kQueueFull code, since the queue is full.
///     #. Try to pop the queue twice (containing at this point 2 elements):
///         #. First pop will succeed (removing the second element from the queue and will return the object having value 42 contained in its payload)
///         #. Second pop will also succeed (removing the remaining element from the queue and will return another object like the one from the previous step)
///
///     #. Try to pop the queue again. As it is empty, the operation will end with ReturnCode::kQueueEmpty.
///
/// **Expected Result**
///     #. Preparation completes without error.
///     #. Two pushes return ReturnCode::kOk.
///     #. Preparation completes without error.
///     #. Push returns ReturnCode::kQueueFull.
///     #. Two pops return ReturnCode::kOk.
///     #. The last pop returns ReturnCode::kQueueEmpty.
///
/// @endverbatim
TEST_F(MpScQueue_UT, BasicTest)
{
    // const here is to force UT to use the copy try_push()
    const TEST_DATA dataToPush{42};

    ASSERT_TRUE(queue.empty());
    ASSERT_FALSE(queue.full());
    ASSERT_OK(queue.Try_push(queue, dataToPush));
    ASSERT_FALSE(queue.empty());
    ASSERT_OK(queue.try_push(dataToPush));
    ASSERT_TRUE(queue.full());
    ASSERT_EQ(queue.try_push(dataToPush), ReturnCode::kQueueFull);

    TEST_DATA dataToPop;
    ASSERT_OK(queue.try_pop(dataToPop));
    ASSERT_EQ(dataToPop.payload[0], 42);
    ASSERT_OK(queue.try_pop(dataToPop));
    ASSERT_EQ(dataToPop.payload[0], 42);
    ASSERT_EQ(queue.try_pop(dataToPop), ReturnCode::kQueueEmpty);
}

/// @addtogroup MpScQueue_UT_Test_Cases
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
TEST_F(MpScQueue_UT, PushWithClassStaticMethodCall)
{
    MpScQueue<TEST_DATA, 10> queueCustom;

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
        ASSERT_OK((MpScQueue<TEST_DATA, 10>::Try_push(queueCustom, dataToPush)));
    }

    // Pushing an additional value should not work
    TEST_DATA dataToPush{11};
    EXPECT_EQ((MpScQueue<TEST_DATA, 10>::Try_push(queueCustom, dataToPush)), ReturnCode::kQueueFull);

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

/// @addtogroup MpScQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test a push when a push or pop occurs during a push**
///
/// **Test Steps**
///     #. Change the return value of the queue head variable comparison result and prepare to fail the queue placement check.
///     #. Push to the queue (2 times).
///     #. Change the read settings and timing values of the head of queue variable and prepare to fail the queue full check.
///     #. Push to the queue.
///
/// **Expected Result**
///     #. Preparation completes without error.
///     #. Two pushes return ReturnCode::kOk.
///     #. Preparation completes without error.
///     #. Push returns ReturnCode::kQueueFull.
///
/// @endverbatim
TEST_F(MpScQueue_UT, PushQueueFull)
{
    const TEST_DATA dataToPush{42};

    // Test a push when simulating a push occurs during the push.
    queue.head_.testCompareExchangeStrong = false;
    ASSERT_OK(queue.Try_push(queue, dataToPush));
    ASSERT_OK(queue.Try_push(queue, dataToPush));

    // Test a push against full queue when simulating a pop occurs during the push.
    queue.head_.testLoadTimingCount = 2;
    ASSERT_EQ(queue.try_push(dataToPush), ReturnCode::kQueueFull);
}

} // namespace mpsc_queue
} // namespace test
