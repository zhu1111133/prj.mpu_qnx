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
#include "pipc/utils/VariableSizeArray.hpp"
#undef private

#include "gtest/gtest.h"

using namespace pipc;
using namespace utils;

namespace test
{
namespace utils_ut
{
/// @defgroup VariableSizeArray_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: VariableSizeArray_UT
///     :id: TS_UT_VariableSizeArray
///     :status: accepted
///     :tests: SC_PIPC_UTILS
///     :tags: test_boundary, test_interface
///
///     **Test Design**
///
///         Basic function test.
///
///     *Test techniques rationale*
///
///         - **equi class testing**: not applicable. No equi classes identified.
///         - **boundary testing**: applicable. Different superior or inferior limits are tested (e.g. in IndexOperator).
///         - **requirements testing**: not applicable. They are checked in COM.
///         - **interface testing**: applicable. The returned results of the public methods of the class are asserted.
///
///     .. doxygengroup:: VariableSizeArray_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class VariableSizeArray_UT : public testing::Test
{
};

TEST_F(VariableSizeArray_UT, CreateArray)
{
    VariableSizeArray<int> array;
    array.init(5);

    EXPECT_EQ(array.size_, 5);
    EXPECT_TRUE(array.memory_ != nullptr);
}

TEST_F(VariableSizeArray_UT, IndexOperator)
{
    VariableSizeArray<size_t> array;
    array.init(50);

    for (size_t i = 0; i < array.size(); i++)
    {
        array[i] = i;
    }

    for (size_t i = array.size() - 1; i > 0; i--)
    {
        EXPECT_EQ(array[i], i);
    }
    EXPECT_EQ(array[0], 0);
}

} // namespace utils_ut
} // namespace test
