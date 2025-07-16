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
#include <dia_FitnessFunctionShutdown.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.

// C++ standard library headers
#include <unistd.h>


using namespace ::testing;

namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

class UTFitnessFunctionShutdown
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

// ------------------------------------------------------------------------------------------------

TEST_F( UTFitnessFunctionShutdown, test_ConstructionDestruction )
{
   FitnessFunctionShutdown testObject;
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
