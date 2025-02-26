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
/**
 * @test Check that HashFnv1a32 works correctly
 *
 */
TEST(HashFnv1aTest, HashFnv1a32)
{
    EXPECT_EQ(::com::utils::HashFnv1a32("test_string"), 0x8162e7ff);
}

/**
 * @test Check that HashFnv1a64 works correctly
 *
 */
TEST(HashFnv1aTest, HashFnv1a64)
{
    EXPECT_EQ(::com::utils::HashFnv1a64("test_string"), 0xa74a9df432a5ae3f);
}

} // namespace testing
} // namespace com