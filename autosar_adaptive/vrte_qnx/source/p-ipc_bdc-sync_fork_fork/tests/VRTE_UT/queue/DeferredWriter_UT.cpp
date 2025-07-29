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

// Unit under Test
#define private public
#include "pipc/queue/DeferredWriter.hpp"
#undef private

// Other includes
#include <gtest/gtest.h>
#include <iostream>

#define TEST_DATA uint64_t

using namespace pipc;
using namespace queue;

namespace test
{
namespace queue_ut
{
/// @defgroup DeferredWriter_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: DeferredWriter_UT
///     :id: TS_UT_DeferredWriter
///     :status: accepted
///     :tests: SC_PIPC_QUEUE
///     :tags: test_equi_class, test_boundary, test_interface
///
///
///     **Test design**
///
///         This test is about checking different methods of the DeferredWriter object. It tests a series of operations, namely:
///
///         - reading a reference
///         - writing a value
///             - normally, using the public method
///             - by the assignment custom operator of the class
///                 - with value both left and right side
///
///
///         The operations above are tested under different scenarios.
///
///     *Test techniques rationale*
///
///         - **equi class testing**: applicable. Different partitions are identified and tested for the public methods of the DeferredWriter class. See extended rationale for more details.
///         - **boundary testing**: applicable. Current queue of the test is limited to only one element and consecutive write method calls are being tested (the current object being overwritten at each step, in the case of this test).
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the DeferredWriter class are asserted.
///
///     *Extended test techniques rationale*
///
///     - uint64_t \&pipc::queue::DeferredWriter<uint64_t>::read()
///         - equi class testing: applicable. Identified equi classes:
///             - reading if the queue is empty: in this case, the default value will be returned (0 for this test)
///             - reading if the queue is not empty: in this case, the last value will be returned from the queue
///
///         In this UT, only the second case is being tested.
///         - boundary testing: applicable. Reading is involved in this test also for the case when the queue is full.
///         - interface testing: applicable. The method returns a reference to the values that was read. Then the value is further asserted. 
///
///     - void pipc::queue::DeferredWriter<uint64_t>::write<int>(int \&\&args)
///         - equi class testing: applicable. Identified equi classes:
///             - write if the queue is empty: the value will be stored normally
///             - write if the queue is full (already contains, in this case, one element): the value will be stored and will overwrite the old value
///
///         In this UT, both equi classes are being tested.
///         - boundary testing: applicable. Current queue of the test is limited to only one element and consecutive write method calls are being tested, according to the second equi class above (the current object being overwritten at each step, in the case of this test).
///         - interface testing: applicable. The behaviour of the function is being indirectly tested by calling read further (to confirm the presence of the written value).
///
///     - pipc::queue::DeferredWriter<T> \&pipc::queue::DeferredWriter<T>::operator\=(const T \&value)
///         - equi class testing: not applicable. It just calls the write method and returns a reference to the current object.
///         - boundary testing: not applicable. No superior nor inferior limits are involved.
///         - interface testing: applicable. The behaviour of the function is being indirectly tested by calling read further (to confirm the presence of the written value).
///
///     - pipc::queue::DeferredWriter<T> \&pipc::queue::DeferredWriter<T>::operator\=(T \&\&value)
///         - equi class testing: not applicable. It just calls the write method and returns a reference to the current object. The only difference is that this is a move assignment operator (destroys the right side value).
///         - boundary testing: not applicable. No superior nor inferior limits are involved.
///         - interface testing: applicable. The behaviour of the function is being indirectly tested by calling read further (to confirm the presence of the written value).
///
///     .. doxygengroup:: DeferredWriter_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class DeferredWriter_UT : public testing::Test
{
public:
    DeferredWriter_UT()
    {
    }
};

/// @addtogroup DeferredWriter_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the reading and writing of the reference of the DeferredWriter object, as well as its custom defined operators.**
///
/// **Test Steps**
///
///     #. Create a DeferredWriter.
///     #. Write the initial value, 0.
///     #. Read the reference twice:
///         #. Read twice the reference that was written.
///         #. Expectation here is that the address should be the same, after reading twice.
///
///     #. Read the reference again and overwrite its value:
///         #. Read the reference again.
///         #. Check its value, it should remain unchanged.
///         #. Overwrite the reference (with different value, that is 1).
///         #. Check again the value, after overwriting, the initial value that was previously read should remain unchanged (still set to 0).
///
///     #. Read the reference again and assert its overwritten value from the previous steps:
///         #. Read the reference again.
///         #. Now, after overwriting at previous steps and reading it again, the value should be the modified one (that is 1).
///
///     #. Write 2 different values:
///         #. Write the 2 values (that are 42 and 43).
///         #. Read the current value. Expect that the last one that is written is being read.
///
///     #. Write with assignment operator (\=, with the value that is being copied on the right side):
///         #. Write the value 55.
///         #. Then read the value and make sure it is indeed set to 55.
///
///     #. Write with assignment operator (\=, with the value that is being copied on the left side):
///         #. Initialise a TEST\_DATA object with value 55.
///         #. Copy it into the deferred writer. This should involve also writing the value.
///         #. Then read the value and make sure it is indeed set to 55 also in this case.
///
/// **Expected Result:**
///
///     #. Expectations are:
///         #. Reading the data works correctly.
///         #. Writing the data works correctly and the data is updated correctly if the data:
///             #. Is written normally
///             #. Is overwritten
///             #. Is written using assignment operator (both on left and right sides)
///
///         #. If the data is written twice (or multiple times), and read once, the last value is read.
///
/// 
/// @endverbatim
TEST_F(DeferredWriter_UT, BasicTest)
{
    DeferredWriter<TEST_DATA> test;

    // Initial value 0
    test.write(0);

    // Read by reference twice, should be the same address
    {
        auto& tmp = test.read();
        auto& tmp2 = test.read();
        ASSERT_EQ(&tmp, &tmp2);
    }

    // Get the reference and overwrite it, reference shall stay 0
    {
        auto& tmp = test.read();
        ASSERT_EQ(tmp, 0);
        test.write(tmp + 1);
        ASSERT_EQ(tmp, 0);
    }

    // Next read shall return 1
    {
        auto& tmp = test.read();
        ASSERT_EQ(tmp, 1);
    }

    // Write twice, read shall receive the last write
    {
        test.write(42);
        test.write(43);
        auto& tmp = test.read();
        ASSERT_EQ(tmp, 43);
    }

    // Write with assignment operator, rval ref
    {
        test = 55;
        auto& tmp = test.read();
        ASSERT_EQ(tmp, 55);
    }

    // Write with assignment operator, lval ref
    {
        TEST_DATA x = 55;
        test = x;
        auto& tmp = test.read();
        ASSERT_EQ(tmp, 55);
    }
}

} // namespace utils_ut
} // namespace test
