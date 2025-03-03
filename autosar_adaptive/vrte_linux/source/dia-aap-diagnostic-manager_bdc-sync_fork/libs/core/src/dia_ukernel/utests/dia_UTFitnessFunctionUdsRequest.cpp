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
#include <dia_FitnessFunctionUdsRequest.h>

using namespace ::testing;

namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

class UTFitnessFunctionUdsRequest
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

TEST_F( UTFitnessFunctionUdsRequest, test_ConstructionDestruction )
{
   FitnessFunctionUdsRequest testObject;
}

} // namespace ukernel

} // namespace dia
