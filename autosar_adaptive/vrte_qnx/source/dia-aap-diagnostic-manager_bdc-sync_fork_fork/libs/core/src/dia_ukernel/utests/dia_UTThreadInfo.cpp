/*!
 * \file
 *
 * \brief      Unit tests for class dia::ThreadInfo
 *
 * \details    Unit tests for class dia::ThreadInfo
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_ThreadInfo.h>

// 3rd library headers
#include "gtest/gtest.h"

// C++ standard library headers
#include <limits.h>


using namespace ::testing;

namespace dia {

namespace ukernel {

class UTThreadInfo
   : public ::testing::Test
{
public:
   UTThreadInfo()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
};

// ------------------------------------------------------------------------------------------------

void UTThreadInfo::SetUp()
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

void UTThreadInfo::TearDown()
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTThreadInfo, ctor_01 )
{
   std::string const longName { "myLongName" };
   ThreadInfo*       threadInfo_p { new ThreadInfo( longName ) };

   EXPECT_FALSE( threadInfo_p->hasShortName() );
   EXPECT_EQ( longName, threadInfo_p->getName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTThreadInfo, ctor_02 )
{
   std::string const longName { "myLongName" };
   std::string const shortName { "myName" };
   ThreadInfo*       threadInfo_p { new ThreadInfo( longName, shortName ) };

   EXPECT_TRUE( threadInfo_p->hasShortName() );
   EXPECT_EQ( shortName, threadInfo_p->getShortName() );
   EXPECT_EQ( longName, threadInfo_p->getName() );

   threadInfo_p->getThreadId();
   threadInfo_p->getSystemThreadId();
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia}
