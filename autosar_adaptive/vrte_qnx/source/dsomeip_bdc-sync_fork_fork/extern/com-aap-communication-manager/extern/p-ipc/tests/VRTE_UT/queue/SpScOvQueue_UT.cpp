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

#include "stubs/Stub_atomic.hpp"

#define atomic Stub_atomic
#define private public
#include "pipc/queue/SpScOvQueue.hpp"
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
namespace spscov_queue
{
/// @defgroup SpScOvQueue_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SpScOvQueue_UT
///     :id: TS_UT_SpScOvQueue
///     :status: accepted
///     :tests: SC_PIPC_QUEUE
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking different public methods of the SpScOvQueue class. It tests a series of operations, namely:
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
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the SpScOvQueue class. See extended rationale for more details.
///         - **boundary testing**: applicable. In some tests, it is checked the popping of the queue when it does not contain any elements. See extended rationale.
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the SpScOvQueue class are asserted.
///
///     *Extended test techniques rationale*
///
///     - pipc::ReturnCode pipc::queue::SpScOvQueue<TEST\_DATA, ...>::try\_push(const TEST\_DATA \&v)
///         - equi class testing: not applicable. The SpScOvQueue is not limited to a certain capacity.
///         - boundary testing: not applicable. The queue is not limited to a certain capacity.
///         - interface testing: applicable. The method ends with its return code that confirms the success or the failure of the operation. Then the value is further asserted. 
///
///     - pipc::ReturnCode pipc::queue::SpScOvQueue<TEST\_DATA, ...>::try\_pop(TEST\_DATA \&v)
///         - equi class testing: applicable. Identified equi classes:
///             - popping if the queue is empty: will fail in this case (with kQueueEmpty code)
///             - popping if the queue is not empty: will succeed in this case
///
///
///         In this UT, all equi classes are being tested.
///         - boundary testing: applicable. As all the equi classes are being tested and some of them involve the inferior limit testing: attempt to pop in the case when the queue is empty
///         - interface testing: applicable. The method ends with its return code that confirms the success or the failure of the operation. Then the value is further asserted. 
///
///     - bool pipc::queue::SpScOvQueue<TEST\_DATA, ...>::empty()
///         - equi class testing: applicable. Identified equi classes:
///             - returning true if the queue is empty
///             - returning false if queue is not empty
///
///
///         In this UT, all equi classes are being tested.
///         - boundary testing: not applicable. No superior nor inferior limits are involved.
///         - interface testing: applicable. The return value of the method is being asserted.
///
///
///     .. doxygengroup:: SpScOvQueue_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class SpScOvQueue_UT : public ::testing::Test
{
public:
    SpScOvQueue_UT()
    {
    }

    /** @brief Unit under Test. */
    SpScOvQueue<TEST_DATA, 2> queue;
};


/// @addtogroup SpScOvQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test a push when a push or pop occurs during a push**
///
/// **Test Steps**
///     #. Initialise the data that is going to be pushed, that is 42. Queue's capacity is not limited to a certain value.
///     #. Push the value 42 to the desired queue 3 times. Expect that the first 3 pushes work accordingly. Queue will contain only 2 elements since the third one is destroyed.
///     #. Try to pop the queue 2 times (containing at this point 2 elements):
///         #. First pop will succeed (removing the third element from the queue and will return the object having value 42 contained in its payload)
///         #. Second pop will also succeed (removing the second remaining element from the queue and will return another object like the one from the previous step)
///
///     #. Try to pop the queue again. As it is empty, the operation will end with ReturnCode::kQueueEmpty.
///
/// **Expected Result**
///     #. For a queue with a capacity of 4 elements: 
///         #. first 2 pushes work then the last one will not add the data to the queue since the data is destroyed.
///         #. first 2 pops work then the last one ends with ReturnCode::kQueueEmpty.
///
/// @endverbatim
TEST_F(SpScOvQueue_UT, BasicTest)
{
    // const here is to force UT to use the copy try_push()
    const TEST_DATA dataToPush{42};

    ASSERT_TRUE(queue.empty());
    ASSERT_OK(queue.try_push(dataToPush));
    ASSERT_OK(queue.try_push(dataToPush));
    ASSERT_OK(queue.try_push(std::move(dataToPush)));

    TEST_DATA dataToPop;
    ASSERT_OK(queue.try_pop(dataToPop));
    ASSERT_EQ(dataToPop.payload[0], 42);
    ASSERT_OK(queue.try_pop(dataToPop));
    ASSERT_EQ(dataToPop.payload[0], 42);
    ASSERT_EQ(queue.try_pop(dataToPop), ReturnCode::kQueueEmpty);
}

/// @addtogroup SpScOvQueue_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test a push occurs during a pop**
///
/// **Test Steps**
///     #. Push to the queue.
///     #. Change the return value of the comparison result of the queue tail variable to prepare the queue acquisition
///        check to fail.
///     #. Pop to the queue.
///
/// **Expected Result**
///     #. Push returns ReturnCode::kOk.
///     #. Preparation completes without error.
///     #. Pop returns ReturnCode::kOk.
///
/// @endverbatim
TEST_F(SpScOvQueue_UT, PopQueue)
{
    const TEST_DATA dataToPush{42};
    TEST_DATA dataToPop;

    ASSERT_OK(queue.try_push(dataToPush));
    queue.tail_.testCompareExchangeWeak = false;
    ASSERT_OK(queue.try_pop(dataToPop));
}

} // namespace spscov_queue
} // namespace test
