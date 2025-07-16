/*!
 * \file
 *
 * \brief      UT for functions that are defined in dia_core.h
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

#include <dia_core.h>

#include "gtest/gtest.h"
#include "gmock/gmock.h"

namespace dia {

class UTCore
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};


/// Description:
///    test all the helper functions in dia_core.h.
///
/// Expected result:
///    helper cast functions work fine
TEST_F( UTCore, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   const tArgsType data1 = 0xFFFFFFFF;

   EXPECT_EQ( 0xFFFFFFFF, VoidCast<uint32_t>( data1 ) );
   tArgsType data2 = 0xFFFFFFFF;

   EXPECT_EQ( 0xFFFFFFFF, VoidCast<uint32_t>( data2 ) );
   const tArgsType data3 = 0xffff02;

   EXPECT_EQ( 0x02, VoidCast<uint8_t>( data3 ) );
   tArgsType data4 = 0xffff02;

   EXPECT_EQ( 0x02, VoidCast<uint8_t>( data4 ) );
   EXPECT_EQ( 0xFF02, VoidCast<uint16_t>( data4 ) );
   tCookieType  data5;
   tCookieType  data5_address_as_int = (tCookieType) ( &data5 );
   tCookieType* pData5               = &data5;

   EXPECT_EQ( pData5, UnsafeVoidCast<tCookieType>( data5_address_as_int ) );
   tCookieType c = 0;

   EXPECT_EQ( true, isCookieEmpty( c ) );
   const tArgsType data6 = 0xFFFFFFFF;
   EXPECT_EQ( 0xFFFFFFFF, VoidCast<tCookieType>( data6 ) );
   tArgsType data7 = 0xFFFFFFFF;
   EXPECT_EQ( 0xFFFFFFFF, VoidCast<tCookieType>( data7 ) );
}

}// namespace dia
