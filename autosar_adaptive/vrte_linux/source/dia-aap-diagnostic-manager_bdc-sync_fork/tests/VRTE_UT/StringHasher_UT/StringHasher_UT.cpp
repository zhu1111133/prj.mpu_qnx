/**
 * \file       StringHasher_UT.cpp
 *
 * \brief      Contains unit tests for class StringHasher
 *
 * \ingroup    Diagnosis
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <gtest/gtest.h>

using namespace bosch::vrte::dia::rb_diag_common;

/// @verbatim embed:rst:leading-slashes
///     Test the StringHasher::hash method
///
///     Test Steps
///     ----------
///
///     1. Compare the hash value obtained from hash methods taking std::string and ara::core::String as input
///
///         **Expected Result:**
///         equal
/// @endverbatim
TEST( StringHasher_UT, calculate_hash )
{
   std::string       input        = "string";
   ara::core::String input_string = static_cast<ara::core::String>( input );

   ASSERT_EQ( StringHasher::hash( input ), StringHasher::hash( input_string ) );
   ASSERT_EQ( StringHasher::hash( input ), "0398550328" );
}
