//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
/// @copyright (c) 2021-2024 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//===============================================================================================

// Unit Under Test
#define private public
#include "utils/array_ref.hpp"
#undef private

#include "gtest/gtest.h"
#include <cstddef>

using namespace com::utils;

namespace utils
{
namespace testing
{
using namespace ::testing;

using ArrayElementDataType = int;
const size_t ARRAYSIZE     = 3;

// clang-format off
/// @defgroup ArrayRef_UT_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ArrayRef_UT
///     :id: TS_UT_ARRAYREF
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          array_ref class.
///
///      **Test Design**
///
///          GoogleTests that create an array of 3 integers, create an array_ref
///          instance referencing this array and call the various member
///          functions.
///
///     .. doxygengroup:: ArrayRef_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
// clang-format on
class ArrayRef_UT : public testing::Test
{
public:
    ArrayRef_UT()
    {
    }

    ArrayElementDataType arr[ARRAYSIZE] = {2, 4, 6};
};

// clang-format off
/// @addtogroup ArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that the constructor assigns correct values to the fields**
///
/// **Test Steps**
///
///     #. Call the constructor.
///
/// **Expected Result**
///
///     #. The m_values field points to the beginning of the array.
///     #. The m_size field holds 3.
///
/// @endverbatim
// clang-format on
TEST_F(ArrayRef_UT, Constructor_With_RefType)
{
    array_ref<ArrayElementDataType> arrayRef(arr);

    ASSERT_EQ(arrayRef.m_values, arr);
    ASSERT_EQ(arrayRef.m_size, ARRAYSIZE);
}

// clang-format off
/// @addtogroup ArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that the constructor assigns correct values to the fields with explicit size argument**
///
/// **Test Steps**
///
///     #. Call the constructor with an explicit size argument of 3.
///
/// **Expected Result**
///
///     #. The m_values field points to the beginning of the array.
///     #. The m_size field holds 3.
///
/// @endverbatim
// clang-format on
TEST_F(ArrayRef_UT, Constructor_With_PointerType_And_Size)
{
    array_ref<ArrayElementDataType> arrayRef(arr, ARRAYSIZE);

    ASSERT_EQ(arrayRef.m_values, arr);
    ASSERT_EQ(arrayRef.m_size, ARRAYSIZE);
}

// clang-format off
/// @addtogroup ArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that the copy constructor creates an instance that points to the exact same array with the exact same size**
///
/// **Test Steps**
///
///     #. Call the constructor with an explicit size argument of 3.
///     #. Create a copy.
///
/// **Expected Result**
///
///     #. The m_values field of the copy contains the same value as the source.
///     #. The m_size field of the copy contains the same value as the source.
///
/// @endverbatim
// clang-format on
TEST_F(ArrayRef_UT, Constructor_Copy)
{
    array_ref<ArrayElementDataType> arrayRef(arr, ARRAYSIZE);

    array_ref<ArrayElementDataType> c_arrayRef(arrayRef);

    ASSERT_EQ(c_arrayRef.m_values, arrayRef.m_values);
    ASSERT_EQ(c_arrayRef.m_size, arrayRef.m_size);
}

// clang-format off
/// @addtogroup ArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that the copy assignment creates an instance that points to the exact same array with the exact same size**
///
/// **Test Steps**
///
///     #. Call the constructor with an explicit size argument of 3.
///     #. Create a copy via assignment.
///
/// **Expected Result**
///
///     #. The m_values field of the copy contains the same value as the source.
///     #. The m_size field of the copy contains the same value as the source.
///     #. The subscript operator applied to both instances returns the same
///        values.
///     #. The size() member function returns the same values for both instances.
///
/// @endverbatim
// clang-format on
TEST_F(ArrayRef_UT, Copy_Assignment)
{
    array_ref<ArrayElementDataType> arrayRef(arr, ARRAYSIZE);

    array_ref<ArrayElementDataType> a_arrayRef = arrayRef;

    ASSERT_EQ(a_arrayRef.m_values, arrayRef.m_values);
    ASSERT_EQ(a_arrayRef.m_size, arrayRef.m_size);

    for (size_t idx = 0; idx < arrayRef.size() - 1; idx++)
    {
        ASSERT_EQ(a_arrayRef[idx], arrayRef[idx]);
    }
    ASSERT_EQ(a_arrayRef.size(), arrayRef.size());
}

// clang-format off
/// @addtogroup ArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that begin() points to the beginning of the referenced array**
///
/// **Test Steps**
///
///     #. Call the constructor.
///
/// **Expected Result**
///
///     #. The result of begin() points to the beginning of the referenced array.
///     #. The result of begin() points to the same location as the subscript
///        operator with index 0.
///
/// @endverbatim
// clang-format on
TEST_F(ArrayRef_UT, Begin_Iterator)
{
    array_ref<ArrayElementDataType> arrayRef(arr);

    ASSERT_EQ(arrayRef.begin(), &arrayRef.m_values[0]);
    ASSERT_EQ(arrayRef.begin(), &arr[0]);
}

// clang-format off
/// @addtogroup ArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that end() points behind the end of the referenced array**
///
/// **Test Steps**
///
///     #. Call the constructor.
///
/// **Expected Result**
///
///     #. The result of end() points behind the end of the referenced array.
///     #. The result of end() points to the same location as the subscript
///        operator with index 3.
///
/// @endverbatim
// clang-format on
TEST_F(ArrayRef_UT, End_Iterator)
{
    array_ref<ArrayElementDataType> arrayRef(arr);

    ASSERT_EQ(arrayRef.end(), &arrayRef.m_values[arrayRef.m_size]);
    ASSERT_EQ(arrayRef.end(), &arr[ARRAYSIZE]);
}

// clang-format off
/// @addtogroup ArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that size() returns the size of the underlying array without explicit size argument**
///
/// **Test Steps**
///
///     #. Call the constructor.
///
/// **Expected Result**
///
///     #. The result of size() is the same as the content of the m_size field.
///     #. The result of size() is 3.
///
/// @endverbatim
// clang-format on
TEST_F(ArrayRef_UT, Size)
{
    array_ref<ArrayElementDataType> arrayRef(arr);

    ASSERT_EQ(arrayRef.size(), arrayRef.m_size);
    ASSERT_EQ(arrayRef.size(), ARRAYSIZE);
}

// clang-format off
/// @addtogroup ArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that the subscript operator resolves to the same values as the underlying array**
///
/// **Test Steps**
///
///     #. Call the constructor.
///
/// **Expected Result**
///
///     #. The subscript operator returns the same values as when applied to the
///        underlying array.
///
/// @endverbatim
// clang-format on
TEST_F(ArrayRef_UT, Index_Operator)
{
    array_ref<ArrayElementDataType> arrayRef(arr);

    for (size_t idx = 0; idx < ARRAYSIZE - 1; idx++)
    {
        ASSERT_EQ(arrayRef[idx], arr[idx]);
    }
}

// clang-format off
/// @addtogroup ArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test the basic methods of the class on a null array.**
///
/// **Test Steps**
///
///     #. Create a mutable array and set its underlying content to nullptr.
///     #. Test the begin method: the iterator returns nullptr in this case.
///     #. Test the end method: the iterator returns nullptr in this case.
///     #. Call the indexing operator with an invalid index (but array is not null): expect that the out of range exception is yielded if calling the method this way (saying that either index is out of bounds or array is null)
///     #. Repeat the test above with index 0: expect that also the exception is yielded in this case.
///     #. Repeat the test above in a \"good case\": array is not null and the index is valid (being set to 0), and the array contains 3 elements.
///
/// **Expected Result**
///
///     #. The methods above work as intended.
///
/// @endverbatim
// clang-format on
TEST_F(ArrayRef_UT, NullArrayAndInvalidIndex)
{
    constexpr size_t invalidIdx{14};
    // now do the same with array ref
    array_ref<ArrayElementDataType> arrayRef(nullptr, 0);
    EXPECT_EQ(arrayRef.begin(), nullptr);
    EXPECT_EQ(arrayRef.end(), nullptr);

    // test with index out of range
    array_ref<ArrayElementDataType> arrayRefNonNull(arr);
    EXPECT_THROW(arrayRefNonNull[invalidIdx], std::out_of_range);

    // test with null array
    EXPECT_THROW(arrayRef[0], std::out_of_range);

    // now test for correct index and non null array ("good case")
    EXPECT_EQ(arrayRefNonNull[0], static_cast<ArrayElementDataType>(2));
}

// clang-format off
/// @defgroup ConstArrayRef_UT_Test ConstArrayRef unit test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: ConstArrayRef_UT
///     :id: TS_UT_CONSTARRAYREF
///     :status: accepted
///     :tests:
///     :tags: test_interface
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          const_array_ref class.
///
///      **Test Design**
///
///          GoogleTests that create an array of 3 integers, create a
///          const_array_ref instance referencing this array and call the
///          various member functions.
///
///     .. doxygengroup:: ConstArrayRef_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
// clang-format on
class ConstArrayRef_UT : public testing::Test
{
public:
    ConstArrayRef_UT()
    {
    }

    ArrayElementDataType arr[ARRAYSIZE] = {2, 4, 6};
};

// clang-format off
/// @addtogroup ConstArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that the constructor assigns correct values to the fields**
///
/// **Test Steps**
///
///     #. Call the constructor.
///
/// **Expected Result**
///
///     #. The m_values field points to the beginning of the array.
///     #. The m_size field holds 3.
///
/// @endverbatim
// clang-format on
TEST_F(ConstArrayRef_UT, Constructor_With_RefType)
{
    const_array_ref<ArrayElementDataType> constArrayRef(arr);

    ASSERT_EQ(constArrayRef.m_values, arr);
    ASSERT_EQ(constArrayRef.m_size, ARRAYSIZE);
}

// clang-format off
/// @addtogroup ConstArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that the constructor assigns correct values to the fields with explicit size argument**
///
/// **Test Steps**
///
///     #. Call the constructor with an explicit size argument of 3.
///
/// **Expected Result**
///
///     #. The m_values field points to the beginning of the array.
///     #. The m_size field holds 3.
///
/// @endverbatim
// clang-format on
TEST_F(ConstArrayRef_UT, Constructor_With_PointerType_And_Size)
{
    const_array_ref<ArrayElementDataType> constArrayRef(arr, ARRAYSIZE);

    ASSERT_EQ(constArrayRef.m_values, arr);
    ASSERT_EQ(constArrayRef.m_size, ARRAYSIZE);
}

// clang-format off
/// @addtogroup ConstArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that the copy constructor creates an instance that points to the exact same array with the exact same size**
///
/// **Test Steps**
///
///     #. Call the constructor with an explicit size argument of 3.
///     #. Create a copy.
///
/// **Expected Result**
///
///     #. The m_values field of the copy contains the same value as the source.
///     #. The m_size field of the copy contains the same value as the source.
///
/// @endverbatim
// clang-format on
TEST_F(ConstArrayRef_UT, Constructor_Copy)
{
    const_array_ref<ArrayElementDataType> constArrayRef(arr, ARRAYSIZE);

    const_array_ref<ArrayElementDataType> c_constArrayRef(constArrayRef);

    ASSERT_EQ(c_constArrayRef.m_values, constArrayRef.m_values);
    ASSERT_EQ(c_constArrayRef.m_size, constArrayRef.m_size);
}

// clang-format off
/// @addtogroup ConstArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that the copy assignment creates an instance that points to the exact same array with the exact same size**
///
/// **Test Steps**
///
///     #. Call the constructor with an explicit size argument of 3.
///     #. Create a copy via assignment.
///
/// **Expected Result**
///
///     #. The m_values field of the copy contains the same value as the source.
///     #. The m_size field of the copy contains the same value as the source.
///     #. The subscript operator applied to both instances returns the same
///        values.
///     #. The size() member function returns the same values for both instances.
///
/// @endverbatim
// clang-format on
TEST_F(ConstArrayRef_UT, Copy_Assignment)
{
    const_array_ref<ArrayElementDataType> constArrayRef(arr, ARRAYSIZE);

    const_array_ref<ArrayElementDataType> a_constArrayRef = constArrayRef;

    ASSERT_EQ(a_constArrayRef.m_values, constArrayRef.m_values);
    ASSERT_EQ(a_constArrayRef.m_size, constArrayRef.m_size);

    for (size_t idx = 0; idx < constArrayRef.size() - 1; idx++)
    {
        ASSERT_EQ(a_constArrayRef[idx], constArrayRef[idx]);
    }
    ASSERT_EQ(a_constArrayRef.size(), constArrayRef.size());
}

// clang-format off
/// @addtogroup ConstArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that begin() points to the beginning of the referenced array**
///
/// **Test Steps**
///
///     #. Call the constructor.
///
/// **Expected Result**
///
///     #. The result of begin() points to the beginning of the referenced array.
///     #. The result of begin() points to the same location as the subscript
///        operator with index 0.
///
/// @endverbatim
// clang-format on
TEST_F(ConstArrayRef_UT, Begin_Iterator)
{
    const_array_ref<ArrayElementDataType> constArrayRef(arr);

    ASSERT_EQ(constArrayRef.begin(), &constArrayRef.m_values[0]);
    ASSERT_EQ(constArrayRef.begin(), &arr[0]);
}

// clang-format off
/// @addtogroup ConstArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that end() points behind the end of the referenced array**
///
/// **Test Steps**
///
///     #. Call the constructor.
///
/// **Expected Result**
///
///     #. The result of end() points behind the end of the referenced array.
///     #. The result of end() points to the same location as the subscript
///        operator with index 3.
///
/// @endverbatim
// clang-format on
TEST_F(ConstArrayRef_UT, End_Iterator)
{
    const_array_ref<ArrayElementDataType> constArrayRef(arr);

    ASSERT_EQ(constArrayRef.end(), &constArrayRef.m_values[constArrayRef.m_size]);
    ASSERT_EQ(constArrayRef.end(), &arr[ARRAYSIZE]);
}

// clang-format off
/// @addtogroup ConstArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that end(const T* const values[]) points behind the end of the referenced array**
///
/// **Test Steps**
///
///     #. Call the constructor.
///
/// **Expected Result**
///
///     #. The result of end(const T* const values[]) points behind the end of the referenced array.
///     #. The result of end(const T* const values[]) points to the same location as the subscript
///        operator with index 3.
///
/// @endverbatim
// clang-format on
TEST_F(ConstArrayRef_UT, End_Iterator2)
{
    const_array_ref<ArrayElementDataType> constArrayRef(arr);

    ASSERT_EQ(constArrayRef.end(&constArrayRef.m_values), &constArrayRef.m_values[constArrayRef.m_size]);
    ASSERT_EQ(constArrayRef.end(&constArrayRef.m_values), &arr[ARRAYSIZE]);
}

// clang-format off
/// @addtogroup ConstArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that size() returns the size of the underlying array without explicit size argument**
///
/// **Test Steps**
///
///     #. Call the constructor.
///
/// **Expected Result**
///
///     #. The result of size() is the same as the content of the m_size field.
///     #. The result of size() is 3.
///
/// @endverbatim
// clang-format on
TEST_F(ConstArrayRef_UT, Size)
{
    const_array_ref<ArrayElementDataType> constArrayRef(arr);

    ASSERT_EQ(constArrayRef.size(), constArrayRef.m_size);
    ASSERT_EQ(constArrayRef.size(), ARRAYSIZE);
}

// clang-format off
/// @addtogroup ConstArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that the subscript operator resolves to the same values as the underlying array**
///
/// **Test Steps**
///
///     #. Call the constructor.
///
/// **Expected Result**
///
///     #. The subscript operator returns the same values as when applied to the
///        underlying array.
///
/// @endverbatim
// clang-format on
TEST_F(ConstArrayRef_UT, Index_Operator)
{
    const_array_ref<ArrayElementDataType> constArrayRef(arr);

    for (size_t idx = 0; idx < ARRAYSIZE - 1; idx++)
    {
        ASSERT_EQ(constArrayRef[idx], arr[idx]);
    }
}

// clang-format off
/// @addtogroup ConstArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Check that the get function resolves to the same values as the underlying array**
///
/// **Test Steps**
///
///     #. Call the constructor.
///
/// **Expected Result**
///
///     #. The get function returns the same values as when applied to the
///        underlying array.
///
/// @endverbatim
// clang-format on
TEST_F(ConstArrayRef_UT, Get_Function)
{
    const_array_ref<ArrayElementDataType> constArrayRef(arr);

    for (size_t idx = 0; idx < ARRAYSIZE - 1; idx++)
    {
        ASSERT_EQ(const_array_ref<ArrayElementDataType>::get(&constArrayRef.m_values, idx), arr[idx]);
    }
}

// clang-format off
/// @addtogroup ConstArrayRef_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Test the basic methods of the class on a null array.**
///
/// **Test Steps**
///
///     #. Create an immutable array and set its underlying content to nullptr.
///     #. Test the begin method: the iterator returns nullptr in this case.
///     #. Test the end method: the iterator returns nullptr in this case.
///     #. Call the indexing operator with an invalid index (but array is not null): expect that the out of range exception is yielded if calling the method this way (saying that either index is out of bounds or array is null)
///     #. Repeat the test above with index 0: expect that also the exception is yielded in this case.
///
/// **Expected Result**
///
///     #. The methods above work as intended.
///
/// @endverbatim
// clang-format on
TEST_F(ConstArrayRef_UT, NullArrayAndInvalidIndex)
{
    constexpr size_t invalidIdx{14};
    // test with const array ref
    // test with nullptr
    const_array_ref<ArrayElementDataType> constArrayRef(nullptr, 0);
    EXPECT_EQ(constArrayRef.begin(), nullptr);
    EXPECT_EQ(constArrayRef.end(), nullptr);
    EXPECT_THROW(constArrayRef[0], std::out_of_range);

    // test with null array and default constructor
    const_array_ref<ArrayElementDataType> constArrayRef1{};
    EXPECT_EQ(constArrayRef1.begin(), nullptr);
    EXPECT_EQ(constArrayRef1.end(), nullptr);
    EXPECT_THROW(constArrayRef1[0], std::out_of_range);
    
    // test with index out of range but with non null array
    const_array_ref<ArrayElementDataType> constArrayRefNonNull(arr);
    EXPECT_THROW(constArrayRefNonNull[invalidIdx], std::out_of_range);
}

} // namespace testing
} // namespace utils
