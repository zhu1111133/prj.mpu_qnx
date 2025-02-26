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
#include <dia_Measurement.h>

using namespace ::testing;

namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------
class MyMeasurement
   : public Measurement
{
public:
   void measure() override
   {
   };
   void trace() override
   {
   };
};

//-----------------------------------------------------------------------------

class UTMeasurement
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
 * Construct and destruct instance for coverage
 */
TEST_F( UTMeasurement, test_ConstructorDestructor )
{
   MyMeasurement testObject;
}

} // namespace ukernel

} // namespace dia
