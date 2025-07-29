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
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>
#include "gtest/gtest.h"

#include <dia_RandomGenerator.h>
#include <dia_MockRandomGenerator.h>

namespace dia {

namespace ukernel {

class UTRandomGenerator
   : public ::testing::Test
{
public:
   UTRandomGenerator()
   {
   }

   ~UTRandomGenerator()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   // protected:
   RandomGenerator* mTestObj { nullptr };
};


void UTRandomGenerator::SetUp()
{
   MockRandomGenerator::useMockSingleton = false;

   mTestObj = getInstanceOfRandomGenerator();
}

// ----------------------------------------------------------------------------

void UTRandomGenerator::TearDown()
{
   releaseInstanceOfRandomGenerator();
}

// ----------------------------------------------------------------------------

/// Description:
///    Get a random number.
///
/// Expected result:
///    Random number.
TEST_F( UTRandomGenerator, getRandomNumber )
{
   // no correct implementation
   ASSERT_EQ( 0xFFFFFFFFU, mTestObj->getRandomNumber() );
}

} // namespace ukernel

} // namespace dia
