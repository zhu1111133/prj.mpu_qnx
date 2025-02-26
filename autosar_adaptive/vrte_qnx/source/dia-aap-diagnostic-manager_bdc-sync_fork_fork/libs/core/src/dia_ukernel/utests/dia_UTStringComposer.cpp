/*!
 * \file
 *
 * \brief      UT for StringComposer Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_StringComposer.h>

using namespace ::testing;

namespace dia {

namespace ukernel {

class UTStringComposer
   : public ::testing::Test
{
public:

   const char* composeStringVtester( StringComposer* f_composer_p, const char* format, ... )
   {
      va_list args;

      va_start( args, format );
      // Call the composeStringV function with the format string and argument list

      auto result = f_composer_p->composeStringV( format, args );

      va_end( args );

      return result;
   }

   std::string composeStlStringVtester( StringComposer* f_composer_p, const char* format, ... )
   {
      va_list args;

      va_start( args, format );
      // Call the composeStlStringV function with the format string and argument list

      auto result = f_composer_p->composeStlStringV( format, args );

      va_end( args );

      return result;
   }

protected:
   void SetUp() override;
   void TearDown() override;

   StringComposer* m_pStringComposerPtr;
};

// ------------------------------------------------------------------

void UTStringComposer::SetUp()
{
   m_pStringComposerPtr = getInstanceOfStringComposer();

   ASSERT_NE( nullptr, m_pStringComposerPtr );
}

// ------------------------------------------------------------------

void UTStringComposer::TearDown()
{
   m_pStringComposerPtr = nullptr;
   releaseInstanceOfStringComposer();
}

// ------------------------------------------------------------------

/// Description:
///    Test composeStringV function.
///
/// Expected result:
///    Check composed C string as expected.
TEST_F( UTStringComposer, composeStringV )
{
   auto res = composeStringVtester( m_pStringComposerPtr, "Test_%d", 12 );

   EXPECT_STREQ( "Test_12", res );
}

// ------------------------------------------------------------------

TEST_F( UTStringComposer, composeStringV_Error )
{
   char veryLongString[] { "23456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890_%d" };

   EXPECT_EQ( 512U, strlen( veryLongString ) ); // StringComposer::mDIA_C_STRING_COMPOSER_MAX_STRING_SIZE
   auto res = composeStringVtester( m_pStringComposerPtr, veryLongString, 12 );

   EXPECT_EQ( nullptr, res );
}

// ------------------------------------------------------------------

// This test is for coverage of composeStlStringV()
TEST_F( UTStringComposer, composeStlStringV )
{
   auto res = composeStlStringVtester( m_pStringComposerPtr, "Test_%d", 12 );

   EXPECT_EQ( std::string( "Test_12" ), res );
}

// ------------------------------------------------------------------

// This test is for coverage of composeStlStringV()
TEST_F( UTStringComposer, composeStlStringV_Error )
{
   char veryLongString[] { "23456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890_%d" };

   EXPECT_EQ( 512U, strlen( veryLongString ) ); // StringComposer::mDIA_C_STRING_COMPOSER_MAX_STRING_SIZE
   auto res = composeStlStringVtester( m_pStringComposerPtr, veryLongString, 12 );

   EXPECT_EQ( std::string( "" ), res );
}

// ------------------------------------------------------------------

// This test is for coverage of constructor and destructor
TEST_F( UTStringComposer, double_call_of_constructor_and_destructor )
{
   auto stringComposer_p = getInstanceOfStringComposer();

   EXPECT_EQ( stringComposer_p, m_pStringComposerPtr );
   releaseInstanceOfStringComposer();
}

// ------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
