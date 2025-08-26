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
#include "gtest/gtest.h"
#include <dia_MeasurementCcr.h>

using namespace ::testing;

namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

class UTMeasurementCcr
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
 * Construct/Destruct element for coverage.
 */
TEST_F( UTMeasurementCcr, test_ConstructoreDestructor )
{
   MeasurementCcr testObject;
}

// -----------------------------------------------------------------------------

// This test is for coverage of ( MeasurementCcr const& f_startMeasurementCcr, double& f_diff ) for the case that the method returns false
TEST_F( UTMeasurementCcr, test_get_vmUsageDiff_false )
{
   MeasurementCcr testObject;
   MeasurementCcr testObject2;
   double         diff { 0.0 };

   EXPECT_FALSE( testObject.get_vmUsageDiff( testObject2, diff ) );
}

// -----------------------------------------------------------------------------

// This test is for coverage of get_residentDiff( MeasurementCcr const& f_startMeasurementCcr, double& f_diff ) for the case that the method returns false
TEST_F( UTMeasurementCcr, test_get_residentDiff_false )
{
   MeasurementCcr testObject;
   MeasurementCcr testObject2;
   double         diff { 0.0 };

   EXPECT_FALSE( testObject.get_residentDiff( testObject2, diff ) );
}

} // namespace ukernel

} // namespace dia
