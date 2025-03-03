/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Unit Under Test
#define private public
#include "utils/FixedCapacityData.hpp"
#undef private

#include "gmock/gmock.h"
#include "gtest/gtest.h"

using namespace com::utils;
using namespace ::testing;

namespace com
{
namespace utils
{
namespace testing
{
/// @defgroup FixedCapacityData_UT_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: FixedCapacityData_UT
///     :id: TS_UT_FIXEDCAPACITYDATA
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          FixedCapacityData class.
///
///      **Test Design**
///
///          GoogleTests that create instances with different capacities and
///          call the various member functions of the FixedCapacityData class.
///
///          .. doxygengroup:: FixedCapacityData_UT_Test_Cases
///              :project: VRTE
/// @endverbatim
class FixedCapacityData_UT : public ::testing::Test
{
public:
    FixedCapacityData_UT()
    {
    }
};

/// @addtogroup FixedCapacityData_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that the default constructor sets the size to 0 and the
/// internal storage is properly aligned**
///
/// **Test Steps**
///
///  1. Create an instance with the capacity of 16 and default alignment.
///
/// **Expected Result**
///
///  1. The size is set to 0.
///  2. The alignment of the internal storage is set to the default value, which is alignof(size_t).
///
/// @endverbatim
TEST_F(FixedCapacityData_UT, DefaultConstructor)
{
    FixedCapacityData<16U> data;
    EXPECT_EQ(data.size_, 0U);
    EXPECT_EQ(alignof(FixedCapacityData<16U>), alignof(size_t));
}

/// @addtogroup FixedCapacityData_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that the constructor sets the size to the value supplied
/// as parameter and that an explicitly specified alignment is properly
/// applied**
///
/// **Test Steps**
///
///  1. Create an instance with the capacity of 32, the alignment of 16 and the
///     size of 16.
///
/// **Expected Result**
///
///  1. The size is set to 16.
///  2. The alignment of the internal storage is set to 16.
///  3. The result of size() is 16.
///
/// @endverbatim
TEST_F(FixedCapacityData_UT, ConstructorWithSize)
{
    // create a FixedCapacityData with capacity 32 and alignment 16
    FixedCapacityData<32U, 16U> data(16U);
    EXPECT_EQ(data.size_, 16U);
    EXPECT_EQ(alignof(FixedCapacityData<32U, 16U>), 16U);

    // Test size()
    EXPECT_EQ(data.size(), data.size_);
}

/// @addtogroup FixedCapacityData_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that bytes can be stored and loaded via data()**
///
/// **Test Steps**
///
///  1. Create an instance with the capacity of 16, the default alignment and a
///     size of 10.
///  2. Call data() and fill the bytes the returned pointer points to with 10
///     values.
///
/// **Expected Result**
///
///  1. Another call to data() returns a pointer to the memory that contains the
///     stored values.
///
/// @endverbatim
TEST_F(FixedCapacityData_UT, CheckData)
{
    FixedCapacityData<16U> data(10U);
    uint8_t* start_address = data.data();
    for (size_t i = 0U; i < data.size(); i++)
    {
        start_address[i] = static_cast<uint8_t>(i);
    }

    const uint8_t* start_address_const = data.data();
    for (size_t i = 0U; i < data.size(); i++)
    {
        EXPECT_EQ(start_address_const[i], i);
    }
}

} // namespace testing
} // namespace utils
} // namespace com
