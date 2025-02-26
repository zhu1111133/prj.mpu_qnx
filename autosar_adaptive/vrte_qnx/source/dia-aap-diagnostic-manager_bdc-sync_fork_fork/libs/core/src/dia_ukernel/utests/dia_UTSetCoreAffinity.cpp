/*!
 * \file
 *
 * \brief      UT for SetCoreAffinitySingleCore
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_SetCoreAffinity.h>

namespace dia {

// ------------------------------------------------------------------

class UTSetCoreAffinity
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

// ------------------------------------------------------------------
#if defined ( __QNX__ )
TEST_F( UTSetCoreAffinity, TestForQNX )
{
   EXPECT_EQ( DIA_SUCCESS, setCoreAffinitySingleCore() );
}
#elif defined ( __linux__ )
TEST_F( UTSetCoreAffinity, TestForLinux )
{
   EXPECT_EQ( DIA_SUCCESS, setCoreAffinitySingleCore() );
}
#else
TEST_F( UTSetCoreAffinity, Test_Failure )
{
   EXPECT_EQ( DIA_FAILED, setCoreAffinitySingleCore() );
}
#endif
// ------------------------------------------------------------------

} // namespace dia
