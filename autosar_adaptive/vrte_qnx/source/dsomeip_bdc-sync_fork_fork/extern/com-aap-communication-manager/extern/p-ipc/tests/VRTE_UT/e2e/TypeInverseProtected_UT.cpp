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
#include "pipc/e2e/internal/TypeInverseProtected.hpp"
#undef private

// Other includes
#include <gtest/gtest.h>

using namespace pipc;
using namespace e2e;

struct TestStruct
{
    TestStruct() = default;

    TestStruct(uint64_t val) noexcept : val(val)
    {
    }

    uint64_t val;
};

/// @defgroup TypeInverseProtected_UT_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: TypeInverseProtected_UT
///     :id: TS_TypeInverseProtected_UT
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_interface
///
///     *Extended test techniques rationale:*
///            - inline bool pipc::e2e::TypeInverseProtected<TestStruct>::check()
///                 - equi class testing: applicable. identified equi classes:
///                     - check() returns false if the current object is not valid (internal value is not with the respect of the constraints of the object)
///                     - check() returns true otherwise, if the internal value is valid
///
///                   Both equi classes are being tested in this UT.
///                 - interface testing: applicable, the function is called in this UT and its result is asserted.
///
///            - inline bool pipc::e2e::TypeInverseProtected<TestStruct>::copy(TestStruct &obj)
///                 - equi class testing: applicable. identified equi classes (let's name the current caller of the method, "this")
///                     - this{nullptr} caller is null
///                         - copy(nullptr) copy from a null object
///                         - copy(obj) copy from a specific object
///
///                     - this{obj} caller is not null, is an actual object
///                         - copy(nullptr) copy from a null object
///                         - copy(obj2) construct with a specific object
///
///                     - const this{obj} caller is not null, is an actual object (const)
///                         - copy(nullptr) copy from a null object
///                         - copy(obj2) construct with a specific object
///
///                   In this UT, only the second and third cases are tested, both with the second sub case only.                  
///                 - interface testing: applicable, the function is called in this UT and its result is asserted.
///
///     .. doxygengroup:: TypeInverseProtected_UT_Test_Cases
///        :project: PIPC
///
/// @endverbatim

class TypeInverseProtected_UT : public testing::Test
{
public:
    TypeInverseProtected_UT()
    {
    }

    /** @brief Unit under Test. */
    TypeInverseProtected<TestStruct> type;
};

/// @addtogroup TypeInverseProtected_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Create and initialize a TypeInverseProtected object, and check how copy constructor behaves in different situations (copy simple object, constructed object, const type object).**
///
/// **Test Steps**
///     #. Construct the object with an initial value, set to 0.
///     #. Make sure that the value is valid.
///     #. Copy the clone object and make sure it is also valid.
///     #. Make sure the clone object has the internal value set also to 0, after successful copy.
///     #. Construct the object with another object of the same type.
///     #. Make sure the copy operation is successful.
///     #. Make sure the internal value, for the copy, is set to 0.
///     #. Construct and initialise a const type object. Set its internal value to 2.
///     #. Make sure that copy operation within the const object is successful.
///     #. Make sure that after copy operation, the internal value for the copied object is set to 2.
///
/// **Expected Result:**
///     Copy operations are behaving normally on different cases (whether it's about copying to a simple value,
///     another object or another const type object). Also, in each case above, the initial value is preserved
///     for both initial and copy object.
///
/// Test Methods:
///     test_equi_class, test_interface
/// @endverbatim
TEST_F(TypeInverseProtected_UT, construct)
{
    TestStruct copied;

    // Construct with an init value
    type.construct(0);
    ASSERT_TRUE(type.check());
    ASSERT_TRUE(type.copy(copied));
    ASSERT_EQ(copied.val, 0);

    // Construct with an object
    type.construct(copied);
    ASSERT_TRUE(type.copy(copied));
    ASSERT_EQ(copied.val, 0);

    // Construct with a const object
    const TestStruct blub{2};
    type.construct(blub);
    ASSERT_TRUE(type.copy(copied));
    ASSERT_EQ(copied.val, 2);
}

/// @addtogroup TypeInverseProtected_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Copy a TypeStruct inside the TypeInverseProtected container object. Make sure it's valid, copy is successful, and initial value is preserved. Unpack the inverse storage of bits, set it to 0, check the object is not valid anymore and check that internal value is preserved (still set to 0).**
///
/// **Test Steps**
///     #. Construct the object with an initial value, set to 0.
///     #. Make sure that the value is valid.
///     #. Copy the clone object and make sure it is also valid.
///     #. Make sure the clone object has the internal value set also to 0, after successful copy.
///     #. Unpack the storage of bits of the object and set it to 0.
///     #. Make sure object is not valid anymore.
///     #. Make sure copy was successful but copied object is not valid.
///     #. Make sure that internal value of copy is preserved, being set to 0.
///
/// **Expected Result:**
///     Copy operations are behaving normally on different cases (whether it's about copying to a simple value,
///     another object or another const type object). Also, in each case above, the initial value is preserved
///     for both initial and copy object.
///
/// Test Methods:
///     test_equi_class, test_interface
/// @endverbatim
TEST_F(TypeInverseProtected_UT, check_copy)
{
    TestStruct copied;

    // Construct with an init value
    type.construct(0);
    ASSERT_TRUE(type.check());
    ASSERT_TRUE(type.copy(copied));
    ASSERT_EQ(copied.val, 0);

    // Break it and make sure it's detected
    auto& inv = *reinterpret_cast<uint64_t*>(&type.inv_);
    inv       = 0;
    ASSERT_FALSE(type.check());
    ASSERT_FALSE(type.copy(copied));
    ASSERT_EQ(copied.val, 0);
}
