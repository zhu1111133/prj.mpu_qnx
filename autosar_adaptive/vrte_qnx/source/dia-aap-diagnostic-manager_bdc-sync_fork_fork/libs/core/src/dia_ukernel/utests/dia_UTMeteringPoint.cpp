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
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_MeteringPoint.h>
#include <dia_ProfilerTypes.h>
#include <dia_HashCalculator.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.

// C++ standard library headers
#include <unistd.h>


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
   }

   void TearDown() override
   {
   }

protected:
};

//-----------------------------------------------------------------------------

TEST_F( UTMeteringPoint, test_Constructor_UID )
{
   MeteringPoint testObject( 0x12345678U );

   EXPECT_EQ( 0x12345678U, testObject.getUid() );
}

//-----------------------------------------------------------------------------

TEST_F( UTMeteringPoint, test_Constructor_String )
{
   MeteringPoint testObject( "TestApplication" );

   EXPECT_EQ( getHashCodeFromString( "TestApplication" ), testObject.getUid() );
}

//-----------------------------------------------------------------------------

TEST_F( UTMeteringPoint, test_Constructor_StringData )
{
   std::vector<uint8_t> dataIn { 0U, 12U };
   MeteringPoint        testObject( "TestApplication", dataIn );

   EXPECT_EQ( getHashCodeFromString( "TestApplication" ), testObject.getUid() );
   std::vector<uint8_t> dataOut { testObject.getAttachedData() };
   
   EXPECT_EQ( dataIn.at( 0U ), dataOut.at( 0U ) );
   EXPECT_EQ( dataIn.at( 1U ), dataOut.at( 1U ) );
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

TEST_F( UTMeteringPoint, test_MeteringPointGeneric_getUid )
{
   MeteringPointGeneric testObject( 0x12345678U, "testObject" );

   EXPECT_EQ( getHashCodeFromString( "testObject" ), testObject.getUid() );
}

// -----------------------------------------------------------------------------

// This test is for coverage of MeteringPoint::measure() for the case that m_measurements contains a nullptr.
// An automatic check is not possible because measure() has no return value.
TEST_F( UTMeteringPoint, test_MeteringPoint_measure )
{
   MeteringPoint testObject( 0x12345678U );

   testObject.addMeasurement( 0x12345678U, nullptr );

   testObject.measure();
}

// -----------------------------------------------------------------------------

// This test is for coverage of MeteringPoint::trace() for the case that m_measurements contains a nullptr.
// An automatic check is not possible because trace() has no return value.
TEST_F( UTMeteringPoint, test_MeteringPoint_trace )
{
   MeteringPoint testObject( 0x12345678U );

   testObject.addMeasurement( 0x12345678U, nullptr );

   testObject.trace();
}

// -----------------------------------------------------------------------------

// This test is for coverage of MeteringPoint::getMeasurementCcr() for the case that the method returns a nullptr.
TEST_F( UTMeteringPoint, test_MeteringPoint_getMeasurementCcr )
{
   class MyMockMeteringPoint
      : public MeteringPoint
   {
public:
      MyMockMeteringPoint( UID f_uid )
         : MeteringPoint( f_uid )
      {
      }

      MeasurementCcr const* getMeasurementCcr() const override
      {
         return MeteringPoint::getMeasurementCcr();
      }
   };

   MyMockMeteringPoint testObject( 0x12345678U );

   EXPECT_EQ( nullptr, testObject.getMeasurementCcr() );
}

// -----------------------------------------------------------------------------

// This test is for coverage of MeteringPoint::getCcrDiff( MeteringPoint const& f_startMeteringPoint, ProfilerCcrDiff& f_ccrDiff )
// for the case that the method returns false.
TEST_F( UTMeteringPoint, test_MeteringPoint_getCcrDiff_false )
{
   MeteringPoint   testObject( 0x12345678U );
   ProfilerCcrDiff ccrDiff {};

   EXPECT_FALSE( testObject.getCcrDiff( testObject, ccrDiff ) );
}

} // namespace ukernel

} // namespace dia
