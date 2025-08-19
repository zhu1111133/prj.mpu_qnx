/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#include <unistd.h>

#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_MeteringPoint.h>
#include <dia_ProfilerTypes.h>
#include <dia_HashCalculator.h>

using namespace ::testing;

namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

class UTMeteringPoint
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   };
   void TearDown() override
   {
   };

protected:
};

//-----------------------------------------------------------------------------

TEST_F( UTMeteringPoint, test_Constructor_UID )
{
   MeteringPoint testObject( 0x12345678U );

   EXPECT_EQ( 0x12345678U, testObject.getUID() );
}

//-----------------------------------------------------------------------------

TEST_F( UTMeteringPoint, test_Constructor_String )
{
   MeteringPoint testObject( "TestApplication" );

   EXPECT_EQ( getHashCodeFromString( "TestApplication" ), testObject.getUID() );
}

//-----------------------------------------------------------------------------

TEST_F( UTMeteringPoint, test_getSerialNumber )
{
   MeteringPoint testObject( 0x12345678U );
   uint32_t      serialNumber { testObject.getSerialNumber() };

   MeteringPoint testObject2( 0xF2345678U );

   EXPECT_EQ( serialNumber + 1U, testObject2.getSerialNumber() );
}

//-----------------------------------------------------------------------------

TEST_F( UTMeteringPoint, test_getTypeUid )
{
   MeteringPoint testObject( 0x12345678U );

   EXPECT_EQ( METERPT_CLASSTYPE_BASE, testObject.getTypeUid() );
}

//-----------------------------------------------------------------------------

TEST_F( UTMeteringPoint, test_getMeteringPointName )
{
   MeteringPoint testObject( 0x12345678U );

   EXPECT_STREQ( "N/A", testObject.getMeteringPointName().c_str() );
}

//-----------------------------------------------------------------------------

TEST_F( UTMeteringPoint, test_MeteringPointGeneric_getMeteringPointName )
{
   MeteringPointGeneric testObject( 0x12345678U, "testObject" );

   EXPECT_STREQ( "testObject", testObject.getMeteringPointName().c_str() );
}

//-----------------------------------------------------------------------------

TEST_F( UTMeteringPoint, test_MeteringPointGeneric_getTypeUid )
{
   MeteringPointGeneric testObject( 0x12345678U, "testObject" );

   EXPECT_EQ( METERPT_CLASSTYPE_GENERIC, testObject.getTypeUid() );
}

//-----------------------------------------------------------------------------

TEST_F( UTMeteringPoint, test_MeteringPointGeneric_getUID )
{
   MeteringPointGeneric testObject( 0x12345678U, "testObject" );

   EXPECT_EQ( getHashCodeFromString( "testObject" ), testObject.getUID() );
}

} // namespace ukernel

} // namespace dia
