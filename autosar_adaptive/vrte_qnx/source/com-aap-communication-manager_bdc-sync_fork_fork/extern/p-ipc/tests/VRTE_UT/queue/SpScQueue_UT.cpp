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

#define private public
#include "pipc/queue/SpScQueue.hpp"
#undef private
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
namespace spsc_queue
{
/// @defgroup SpScQueue_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SpScQueue_UT
///     :id: TS_UT_SpScQueue
///     :status: accepted
///     :tests: SC_PIPC_QUEUE
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking different public methods of the SpScQueue class. It tests a series of operations, namely:
///
///         - pushing a value to the queue
///             - both static and non static methods are being asserted
///
///         - popping a value from the queue
///         - periodically checking whether the queue is empty or full
///
///         The operations above are tested under different scenarios.
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the SpScQueue class. See extended rationale for more details.
///         - **boundary testing**: applicable. In some tests, it is checked the overflowing of the queue by trying to add items above its capacity. See extended rationale.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the SpScQueue class are asserted.
///
///     *Extended test techniques rationale*
///
///     - pipc::ReturnCode pipc::queue::SpScQueue<TEST\_DATA, ...>::try\_push(const TEST\_DATA \&v)
///         - equi class testing: applicable. Identified equi classes:
///             - pushing if the queue is empty: will succeed in this case (for the current capacity)
///             - pushing if the queue is not empty:
///                 - if the queue is full: will end with return code kQueueFull and will not push the additional item
///                 - if the queue is not full: will succeed in this case
///
///
///         In this UT, all equi classes are being tested.
///         - boundary testing: applicable. As all the equi classes are being tested and some of them involve the superior limit testing: attempt to push in the case when the queue is full
///         - interface testing: applicable. The method ends with its return code that confirms the success or the failure of the operation. Then the value is further asserted. 
///
///     - pipc::ReturnCode pipc::queue::SpScQueue<TEST\_DATA, ...>::try\_pop(TEST\_DATA \&v)
///         - equi class testing: applicable. Identified equi classes:
///             - popping if the queue is empty: will fail in this case (with kQueueEmpty code)
///             - popping if the queue is not empty:
///                 - if the queue is full: will succeed and will pop the element
///                 - if the queue is not full: will succeed and will pop the element
///
///
///         In this UT, all equi classes are being tested.
///         - boundary testing: applicable. As all the equi classes are being tested and some of them involve the inferior limit testing: attempt to pop in the case when the queue is empty
///         - interface testing: applicable. The method ends with its return code that confirms the success or the failure of the operation. Then the value is further asserted. 
///
///     - bool pipc::queue::SpScQueue<TEST_DATA, ...>::empty()
///         - equi class testing: applicable. Identified equi classes:
///             - returning true if the queue is empty
///             - returning false if queue is not empty (or even full)
///
///
///         In this UT, all equi classes are being tested.
///         - boundary testing: not applicable. No superior nor inferior limits are involved.
///         - interface testing: applicable. The return value of the method is being asserted.
///
///
///     - bool pipc::queue::SpScQueue<TEST\_DATA, ...>::full()
///         - equi class testing: applicable. Identified equi classes:
///             - returning true if the queue is full
///             - returning false if queue is not full (or even empty)
///
///
///         In this UT, all equi classes are being tested.
///         - boundary testing: not applicable. No superior nor inferior limits are involved.
///         - interface testing: applicable. The return value of the method is being asserted.
///
///     .. doxygengroup:: SpScQueue_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class SpScQueue_UT : public ::testing::Test
{
public:
    SpScQueue_UT()
    {
    }

    /** @brief Unit under Test. */
    SpScQueue<TEST_DATA, 2> queue;
};

/// @addtogroup SpScQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Basic test of the SpScQueue's class public methods.**
///
/// **Test Steps**
///     #. Expect that the queue's capacity is 2.
///     #. Expect that initially the queue is empty (and therefore not full).
///     #. Try to push the first element to the queue. It is a non const element.
///     #. Expect that the queue is not empty.
///     #. Try to push the second element to the queue. It is a const element.
///     #. Expect that the queue is full.
///     #. Attempt another push. This will lead to the return code kQueueFull (as the queue's capacity is 2 and it already has 2 elements pushed).
///     #. Perform 2 consecutive pops:
///         #. The first one should return the first value pushed.
///         #. The second one should return the second value pushed.
///
///     #. The attempt to perform an additional pop will lead to the return code kQueueEmpty (as the queue was consumed by the previous 2 pops). 
///
/// **Expected Result**
///     #. Push returns ReturnCode::kOk (as long as the capacity is not exceeded)
///     #. Push returns ReturnCode::kQueueFull if the capacity would be exceeded after the current element is pushed to the queue.
///     #. Pop returns ReturnCode::kOk (as long as there are elements that can be consumed from the queue)
///     #. Pop return ReturnCode::kQueueEmpty if there are no more elements that can be consumed (thus, queue is empty).
///
/// @endverbatim
TEST_F(SpScQueue_UT, BasicTest)
{
    // const here is to force UT to use the copy try_push()
    TEST_DATA dataToPushMove{50u};
    const TEST_DATA dataToPushCopy{100u};
    ASSERT_EQ(queue.capacity(), 2u);

    ASSERT_TRUE(queue.empty());
    ASSERT_FALSE(queue.full());
    ASSERT_OK(queue.try_push(dataToPushMove));
    ASSERT_FALSE(queue.empty());
    ASSERT_OK(queue.try_push(dataToPushCopy));
    ASSERT_TRUE(queue.full());
    ASSERT_EQ(queue.try_push(dataToPushCopy), ReturnCode::kQueueFull);

    TEST_DATA dataToPop;
    ASSERT_OK(queue.try_pop(dataToPop));
    ASSERT_EQ(dataToPop.payload[0], 50u);
    ASSERT_OK(queue.try_pop(dataToPop));
    ASSERT_EQ(dataToPop.payload[0], 100u);
    ASSERT_EQ(queue.try_pop(dataToPop), ReturnCode::kQueueEmpty);
}
} // namespace spsc_queue
} // namespace test
