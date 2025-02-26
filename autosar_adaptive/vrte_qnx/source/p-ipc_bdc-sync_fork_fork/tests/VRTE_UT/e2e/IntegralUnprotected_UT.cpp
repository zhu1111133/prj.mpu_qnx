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

// Unit Under Test
#define private public
#include "pipc/e2e/internal/IntegralUnprotected.hpp"
#undef private

// Other includes
#include <gtest/gtest.h>

using namespace pipc;
using namespace e2e;


namespace test
{
namespace e2e_ut
{
/// @defgroup IntegralUnprotected_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: IntegralUnprotected_UT
///     :id: TS_IntegralUnprotected_UT
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     *Extended test techniques rationale:*
///
///            - inline bool pipc::e2e::IntegralUnprotected<uint8_t>::get(uint8_t &value)
///                  - equi class testing: applicable. identified equi classes:
///                     - get(val) get called with a valid value
///                     - get(ival) get called with an invalid value
///
///                    In this UT, both equi classes are tested.
///                  - interface testing: applicable. For both equi classes above, the result of the function is asserted.
///
///            - static constexpr bool pipc::e2e::IntegralUnprotected<uint8_t>::check()
///                 - equi class testing: applicable. identified equi classes:
///                     - check() returns false if the current object is not valid (internal value is not with the respect of the constraints of the object)
///                     - check() returns true otherwise, if the internal value is valid
///
///                   However, in this UT, only the second equi class is being tested.
///                 - interface testing: applicable, the function is called in this UT and its result is asserted.
///
///            - inline void pipc::e2e::IntegralUnprotected<uint8_t>::add(uint8_t value)
///                 - equi class testing: applicable. Identified equi classes:
///                     - internal value{valid}
///                         - add the value passed as parameter and the internal value becomes invalid
///                         - add the value passed as parameter and the internal value remains valid
///
///                     - internal value{invalid}
///                         - add the value passed as parameter and the internal value becomes valid
///                         - add the value passed as parameter and the internal value remains invalid
///             
///                 For this UT, only the first class (with its second sub case) is tested.
///                 - interface testing: not applicable. the result is checked further by the get method of the class.
///
///            - inline void pipc::e2e::IntegralUnprotected<uint8_t>::sub(uint8_t value)
///                 - equi class testing: applicable. Identified equi classes:
///                     - internal value{valid}
///                         - subtract the value passed as parameter and the internal value becomes invalid
///                         - subtract the value passed as parameter and the internal value remains valid
///
///                     - internal value{invalid}
///                         - subtract the value passed as parameter and the internal value becomes valid
///                         - subtract the value passed as parameter and the internal value remains invalid
///             
///                 For this UT, only the first class (with its second sub case) is tested.
///                 - interface testing: not applicable. the result is checked further by the get method of the class.
///
///     .. doxygengroup:: IntegralUnprotected_UT_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class IntegralUnprotected_UT : public testing::Test
{
public:
    /** @brief Unit under Test. */
    IntegralUnprotected<uint8_t> integral{0};
};

/// @addtogroup IntegralUnprotected_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Create and initialize an IntegralUnprotected object, and check its inverse value.**
///
/// **Test Steps**
///     #. Create and initialize the object with default value 0 (this is done in the default constructor)
///     #. Check the internal value, make sure that is set to 0 (default).
///
/// **Expected Result:**
///     After construction of the object, its inverse value is set accordingly (for 0, it is 0).
///


/// @endverbatim
TEST_F(IntegralUnprotected_UT, ConstructorWithoutInitialValue)
{
    IntegralUnprotected<uint8_t> integral2;
    ASSERT_EQ(integral2.val_, 0);
}

/// @addtogroup IntegralUnprotected_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Create and initialize an IntegralUnprotected object, and check its inverse value.**
///
/// **Test Steps**
///     #. Create and initialize the object with value 0 (this is done in the testing class constructor, explicitly)
///     #. Check the internal value, make sure that is set to 0.
///
/// **Expected Result:**
///     After construction of the object, its internal value is set accordingly (for 0, it is 0).
///


/// @endverbatim
TEST_F(IntegralUnprotected_UT, Constructor)
{
    ASSERT_EQ(integral.val_, 0);
}

/// @addtogroup IntegralUnprotected_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test both valid and invalid values for representation.**
///
/// **Test Steps**
///     #. Fetch the value from the integral. Make sure that it is set to 0 at this point.
///     #. Check that the current value is valid.
///     #. Make sure that after validation, internal value is preserved (being still set to 0).
///
/// **Expected Result:**
///     By constructing the object with a valid value, the get function does not report anything. Value is preserved.
///


/// @endverbatim
TEST_F(IntegralUnprotected_UT, get)
{
    // Test with valid value
    uint8_t val = integral.get();
    ASSERT_EQ(val, 0);
    ASSERT_TRUE(integral.get(val));
    ASSERT_EQ(val, 0);
}

/// @addtogroup IntegralUnprotected_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the reset of the internal value.**
///
/// **Test Steps**
///     #. Reset the integral internal value to 2.
///     #. Fetch the internal value of the integral, make sure it is valid.
///     #. Make sure that after fetching, value is set to 2.
///
/// **Expected Result:**
///     When resetting the internal value of a certain object, the value itself is reset and validity can be checked
///     and reported accordingly on the new value that is being set on the object.
///


/// @endverbatim
TEST_F(IntegralUnprotected_UT, reset)
{
    integral.reset(2);
    uint8_t val;
    ASSERT_TRUE(integral.get(val));
    ASSERT_EQ(val, 2);
}

/// @addtogroup IntegralUnprotected_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the reset of the internal value.**
///
/// **Test Steps**
///     #. Add 1 to the internal value of the integral.
///     #. Fetch the interval value of the integral and make sure that it is valid.
///     #. Make sure that after fetching, the internal value is modified accordingly, being set to 1 in this case.
///
/// **Expected Result:**
///     When incrementing the internal value of a certain object, the value itself is incremented
///     and validity can be checked and reported accordingly on the new value that is being set on the object.
///


/// @endverbatim
TEST_F(IntegralUnprotected_UT, add)
{
    integral.add(1);
    uint8_t val;
    ASSERT_TRUE(integral.get(val));
    ASSERT_EQ(val, 1);
}

/// @addtogroup IntegralUnprotected_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the reset of the internal value.**
///
/// **Test Steps**
///     #. Retract 1 from the internal value of the integral.
///     #. Fetch the interval value of the integral and make sure that it is valid.
///     #. Make sure that after fetching, the internal value is modified accordingly, being set to 255 in this case.
///
/// **Expected Result:**
///     When decrementing the internal value of a certain object, the value itself is decremented
///     and validity can be checked and reported accordingly on the new value that is being set on the object.
///


/// @endverbatim
TEST_F(IntegralUnprotected_UT, sub)
{
    integral.sub(1);
    uint8_t val;
    ASSERT_TRUE(integral.get(val));
    ASSERT_EQ(val, 255);
}

/// @addtogroup IntegralUnprotected_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test the validity of the integral.**
///
/// **Test Steps**
///     #. Make sure the integral object is valid (internal value is modified).
///
/// **Expected Result:**
///     Object is valid.
///
/// @endverbatim
TEST_F(IntegralUnprotected_UT, check)
{
    ASSERT_TRUE(integral.check());
}
} // namespace e2e_ut
} // namespace test
