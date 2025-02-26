/*!
 * \file
 *
 * \brief      UT for AnyType
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 *
 */
// project headers
#include <dia_AnyType.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers


namespace dia {

namespace ukernel {

class UTAnyType
   : public ::testing::Test
{
};

// ------------------------------------------------------------------------------------------------

TEST_F( UTAnyType, constructor )
{
   std::string          myString( "hello String" );
   AnyType<std::string> anyType { myString };

   ASSERT_EQ( myString, anyType.m_typeData );
}

// ------------------------------------------------------------------------------------------------

#if not defined( DIA_ENABLE_DBG_TRACE )
TEST_F( UTAnyType, toString_empty )
{
   std::string          myString( "hello String" );
   AnyType<std::string> anyType { myString };

   ASSERT_EQ( std::string( "" ), anyType.toString() );
}
#endif

// ------------------------------------------------------------------------------------------------

// This test is for coverage of AnyType::AnyType()
TEST_F( UTAnyType, constructor_empty )
{
   AnyType<std::string> anyType;

   EXPECT_EQ( std::string( "" ), anyType.m_typeData );
}

} // namespace ukernel

} // namespace dia
