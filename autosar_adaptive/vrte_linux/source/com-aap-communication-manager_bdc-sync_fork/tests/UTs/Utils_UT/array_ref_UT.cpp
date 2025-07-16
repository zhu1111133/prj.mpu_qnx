//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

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

/**
 * @brief Basic function test.
 */
class array_ref_UT : public testing::Test
{
public:
    array_ref_UT()
    {
    }
    ArrayElementDataType arr[ARRAYSIZE] = {2, 4, 6};
};

class const_array_ref_UT : public testing::Test
{
public:
    const_array_ref_UT()
    {
    }
    ArrayElementDataType arr[ARRAYSIZE] = {2, 4, 6};
};

/**
 * @test Constructor for a C-style fixed-size array.
 */
TEST_F(array_ref_UT, Constructor_With_RefType)
{
    array_ref<ArrayElementDataType> arrayRef(arr);

    ASSERT_EQ(arrayRef.m_values, arr);
    ASSERT_EQ(arrayRef.m_size, ARRAYSIZE);
}

/**
 * @test Constructor for a pointer with separate size argument.
 */
TEST_F(array_ref_UT, Constructor_With_PointerType_And_Size)
{
    array_ref<ArrayElementDataType> arrayRef(arr, ARRAYSIZE);

    ASSERT_EQ(arrayRef.m_values, arr);
    ASSERT_EQ(arrayRef.m_size, ARRAYSIZE);
}

/**
 * @test Copy Constructor.
 */
TEST_F(array_ref_UT, Constructor_Copy)
{
    array_ref<ArrayElementDataType> arrayRef(arr, ARRAYSIZE);

    array_ref<ArrayElementDataType> c_arrayRef(arrayRef);

    ASSERT_EQ(c_arrayRef.m_values, arrayRef.m_values);
    ASSERT_EQ(c_arrayRef.m_size, arrayRef.m_size);
}

/**
 * @test Copy Assignment.
 */
TEST_F(array_ref_UT, Copy_Assignment)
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

/**
 * @test Begin Iterator.
 */
TEST_F(array_ref_UT, Begin_Iterator)
{
    array_ref<ArrayElementDataType> arrayRef(arr);

    ASSERT_EQ(arrayRef.begin(), &arrayRef.m_values[0]);
    ASSERT_EQ(arrayRef.begin(), &arr[0]);
}

/**
 * @test End Iterator.
 */
TEST_F(array_ref_UT, End_Iterator)
{
    array_ref<ArrayElementDataType> arrayRef(arr);

    ASSERT_EQ(arrayRef.end(), &arrayRef.m_values[arrayRef.m_size]);
    ASSERT_EQ(arrayRef.end(), &arr[ARRAYSIZE]);
}

/**
 * @test Size.
 */
TEST_F(array_ref_UT, Size)
{
    array_ref<ArrayElementDataType> arrayRef(arr);

    ASSERT_EQ(arrayRef.size(), arrayRef.m_size);
    ASSERT_EQ(arrayRef.size(), ARRAYSIZE);
}

/**
 * @test Index_Operator.
 */
TEST_F(array_ref_UT, Index_Operator)
{
    array_ref<ArrayElementDataType> arrayRef(arr);

    for (size_t idx = 0; idx < ARRAYSIZE - 1; idx++)
    {
        ASSERT_EQ(arrayRef[idx], arr[idx]);
    }
}

// Testing the class const_array_ref

/**
 * @test Constructor for a C-style fixed-size array.
 */
TEST_F(const_array_ref_UT, Constructor_With_RefType)
{
    array_ref<ArrayElementDataType> constArrayRef(arr);

    ASSERT_EQ(constArrayRef.m_values, arr);
    ASSERT_EQ(constArrayRef.m_size, ARRAYSIZE);
}

/**
 * @test Constructor for a pointer with separate size argument.
 */
TEST_F(const_array_ref_UT, Constructor_With_PointerType_And_Size)
{
    array_ref<ArrayElementDataType> constArrayRef(arr, ARRAYSIZE);

    ASSERT_EQ(constArrayRef.m_values, arr);
    ASSERT_EQ(constArrayRef.m_size, ARRAYSIZE);
}

/**
 * @test Copy Constructor.
 */
TEST_F(const_array_ref_UT, Constructor_Copy)
{
    const_array_ref<ArrayElementDataType> constArrayRef(arr, ARRAYSIZE);

    const_array_ref<ArrayElementDataType> c_constArrayRef(constArrayRef);

    ASSERT_EQ(c_constArrayRef.m_values, constArrayRef.m_values);
    ASSERT_EQ(c_constArrayRef.m_size, constArrayRef.m_size);
}

/**
 * @test Copy Assignment.
 */
TEST_F(const_array_ref_UT, Copy_Assignment)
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

/**
 * @test Begin Iterator.
 */
TEST_F(const_array_ref_UT, Begin_Iterator)
{
    const_array_ref<ArrayElementDataType> constArrayRef(arr);

    ASSERT_EQ(constArrayRef.begin(), &constArrayRef.m_values[0]);
    ASSERT_EQ(constArrayRef.begin(), &arr[0]);
}

/**
 * @test End Iterator.
 */
TEST_F(const_array_ref_UT, End_Iterator)
{
    const_array_ref<ArrayElementDataType> constArrayRef(arr);

    ASSERT_EQ(constArrayRef.end(), &constArrayRef.m_values[constArrayRef.m_size]);
    ASSERT_EQ(constArrayRef.end(), &arr[ARRAYSIZE]);
}

/**
 * @test Size.
 */
TEST_F(const_array_ref_UT, Size)
{
    const_array_ref<ArrayElementDataType> constArrayRef(arr);

    ASSERT_EQ(constArrayRef.size(), constArrayRef.m_size);
    ASSERT_EQ(constArrayRef.size(), ARRAYSIZE);
}

/**
 * @test Index_Operator.
 */
TEST_F(const_array_ref_UT, Index_Operator)
{
    const_array_ref<ArrayElementDataType> constArrayRef(arr);

    for (size_t idx = 0; idx < ARRAYSIZE - 1; idx++)
    {
        ASSERT_EQ(constArrayRef[idx], arr[idx]);
    }
}
} // namespace testing
} // namespace utils
