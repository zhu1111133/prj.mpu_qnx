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
#include "gtest/gtest.h"
#include <dia_MeasurementSysTime.h>

using namespace ::testing;

namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

class UTMeasurementSysTime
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

//-----------------------------------------------------------------------------

/*
 * Call getTimeStamp() for coverage.
 */
TEST_F( UTMeasurementSysTime, test_getTimeStamp )
{
   MeasurementSysTime testObject;

   testObject.measure();
   auto timeStamp { testObject.getTimeStamp() };

   EXPECT_STRNE( "", timeStamp.c_str() );
}

} // namespace ukernel

} // namespace dia
