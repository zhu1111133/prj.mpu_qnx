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
 * \copyright  (c) 2021 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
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

void testHelperFunc( StringComposer* ptr, ... )
{
   va_list argList;

   va_start( argList, ptr );
   const char* data = ptr->composeStringV( "Test_%d", argList );

   va_end( argList );
   const char* expect = "Test_12";

   ASSERT_STREQ( data, expect );
   delete []data;
   data = nullptr;
}

/// Description:
///    Test composeStringV function.
///
/// Expected result:
///    Check composed C string as expected.
TEST_F( UTStringComposer, composeStringV )
{
   testHelperFunc( m_pStringComposerPtr, 12 );
}

} // namespace ukernel

} // namespace dia
