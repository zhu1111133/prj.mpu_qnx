//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      ObjectStorage_UT.cpp
/// @brief     test cases of "ObjectStorage" class
/// @author    Thomas MIKHAEL
//=============================================================================

#include "gtest/gtest.h"

// Unit Under Test
#include "utils/HashFnv1a.hpp"

namespace com
{
namespace testing
{
/// @defgroup HashFnv1a_UT_Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: HashFnv1a_UT
///     :id: TS_UT_HASHFNV1A
///     :status: accepted
///     :tests:
///     :tags: test_equi_class
///
///      **Test Scope**
///
///          These unit test cases verify the functionalities of the
///          HashFnv1a32 and HashFnv1a64 functions.
///
///      **Test Design**
///
///          GoogleTests that compares the output of the hash functions with
///          precalculated values.
///
///     .. doxygengroup:: HashFnv1a_UT_Test_Cases
///         :project: VRTE
/// @endverbatim
class HashFnv1a_UT : public ::testing::Test
{
public:
    HashFnv1a_UT()
    {
    }
};

/// @addtogroup HashFnv1a_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Compare the output of HashFnv1a32() with a nullptr**
///
/// **Test Steps**
///
///  1. Call HashFnv1a32() with a nullptr.
///
/// **Expected Result**
///
///  1. The function returned the value 0x811c9dc5.
///
/// @endverbatim
TEST_F(HashFnv1a_UT, HashFnv1a32_Nullptr)
{
    EXPECT_EQ(::com::utils::HashFnv1a32(nullptr), 0x811c9dc5);
}

/// @addtogroup HashFnv1a_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Compare the output of HashFnv1a32() with a precomputed output**
///
/// **Test Steps**
///
///  1. Call HashFnv1a32() with the string "test_string".
///
/// **Expected Result**
///
///  1. The function returned the value 0x8162e7ff.
///
/// @endverbatim
TEST_F(HashFnv1a_UT, HashFnv1a32)
{
    EXPECT_EQ(::com::utils::HashFnv1a32("test_string"), 0x8162e7ff);
}

/// @addtogroup HashFnv1a_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Compare the output of HashFnv1a64() with a nullptr**
///
/// **Test Steps**
///
///  1. Call HashFnv1a64() with a nullptr.
///
/// **Expected Result**
///
///  1. The function returned the value 0xcbf29ce484222325.
///
/// @endverbatim
TEST_F(HashFnv1a_UT, HashFnv1a64_Nullptr)
{
    EXPECT_EQ(::com::utils::HashFnv1a64(nullptr), 0xcbf29ce484222325);
}

/// @addtogroup HashFnv1a_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// **Test Case: Compare the output of HashFnv1a64() with a precomputed output**
///
/// **Test Steps**
///
///  1. Call HashFnv1a64() with the string "test_string".
///
/// **Expected Result**
///
///  1. The function returned the value 0xa74a9df432a5ae3f.
///
/// @endverbatim
TEST_F(HashFnv1a_UT, HashFnv1a64)
{
    EXPECT_EQ(::com::utils::HashFnv1a64("test_string"), 0xa74a9df432a5ae3f);
}

} // namespace testing
} // namespace com
