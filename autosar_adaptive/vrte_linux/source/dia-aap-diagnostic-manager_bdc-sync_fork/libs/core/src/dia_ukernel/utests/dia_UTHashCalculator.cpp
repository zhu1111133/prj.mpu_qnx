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
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>
#include <iostream>
#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.

#include "dia_MockHashCalculator.h"
#include <dia_core.h>
#include <dia_HashCalculator.h>

using namespace ::testing;

namespace dia {

namespace ukernel {

class UTHashCalculator
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   HashCalculator* mTestObj;
};

//-----------------------------------------------------------------------------

void UTHashCalculator::SetUp()
{
   MockHashCalculator::useMockSingleton = true;

   mTestObj = getInstanceOfHashCalculator();
}

//-----------------------------------------------------------------------------

void UTHashCalculator::TearDown()
{
   releaseInstanceOfHashCalculator();
   MockHashCalculator::useMockSingleton = false;
   mTestObj                             = 0;
}

//-----------------------------------------------------------------------------

TEST_F( UTHashCalculator, getHashCode_OK )
{
   releaseInstanceOfHashCalculator();
   MockHashCalculator::useMockSingleton = false;
   mTestObj                             = getInstanceOfHashCalculator();

   uint32_t expectedHash = 0x7C78C98F;

   EXPECT_EQ( expectedHash, mTestObj->getHashCode( "1234" ) );
}

} // namespace ukernel

} // namespace dia
