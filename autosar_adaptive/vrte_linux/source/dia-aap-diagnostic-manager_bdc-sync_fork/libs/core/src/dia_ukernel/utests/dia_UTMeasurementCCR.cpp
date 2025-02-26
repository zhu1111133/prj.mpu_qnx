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
#include <dia_MeasurementCCR.h>

using namespace ::testing;

namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

class UTMeasurementCCR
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
TEST_F( UTMeasurementCCR, test_ConstructoreDestructor )
{
   MeasurementCCR testObject;
}

} // namespace ukernel

} // namespace dia
