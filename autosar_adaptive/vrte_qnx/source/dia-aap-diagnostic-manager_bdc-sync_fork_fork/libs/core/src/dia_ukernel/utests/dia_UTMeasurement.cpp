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
// project headers
#include <dia_Measurement.h>
#include <dia_ProfilerTypes.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.

// C++ standard library headers
#include <unistd.h>


using namespace ::testing;

namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------
class MyMeasurement
   : public Measurement
{
public:
   MyMeasurement()
      : Measurement( MEASUREMENT_TYPE_TEST_DUMMY )
   {
   }

   void measure() override
   {
   }

   void trace() const override
   {
   }
};

//-----------------------------------------------------------------------------

class UTMeasurement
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
