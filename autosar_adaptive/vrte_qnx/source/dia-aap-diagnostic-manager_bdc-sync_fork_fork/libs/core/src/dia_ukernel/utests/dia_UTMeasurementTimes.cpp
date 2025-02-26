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
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include <dia_MeasurementTimes.h>

using namespace ::testing;

namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

class MyMeasurementTimes
   : public MeasurementTimes
{
public:
   MyMeasurementTimes()
      : MeasurementTimes()
   {
   }

   void setWallTime( double f_wallTime )
   {
      m_wallTime = f_wallTime;
   }
};

class UTMeasurementTimes
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   };
   void TearDown() override
   {
   };
};

// -----------------------------------------------------------------------------

TEST_F( UTMeasurementTimes, test_getElapsedTime_StartTimeTooBig )
{
   MyMeasurementTimes  testObject;
   ProfilerElapsedTime elapsedTime;
   MyMeasurementTimes  startMeasurementTimes;

   testObject.setWallTime( 10.0 );
   startMeasurementTimes.setWallTime( 2000.0 );

   EXPECT_FALSE( testObject.getElapsedTime( startMeasurementTimes, elapsedTime ) );
}

} // namespace ukernel

} // namespace dia
