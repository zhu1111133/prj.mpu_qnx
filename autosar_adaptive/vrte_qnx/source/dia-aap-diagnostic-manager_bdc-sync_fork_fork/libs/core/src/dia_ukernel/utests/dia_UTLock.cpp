/*!
 * \file
 *
 * \brief      UT for Lock Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_Lock.h>

namespace dia {

namespace ukernel {

class UTLock
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<Lock> m_TestObj { nullptr };
};

// ------------------------------------------------------------------

void UTLock::SetUp()
{
   m_TestObj = std::make_shared<Lock>( "myLock" );
}

// ------------------------------------------------------------------

void UTLock::TearDown()
{
   m_TestObj = nullptr;
}

// ------------------------------------------------------------------

TEST_F( UTLock, lock )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->lock() );
}

// ------------------------------------------------------------------

TEST_F( UTLock, lock_twice )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->lock() );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->lock() );
}

// ------------------------------------------------------------------

TEST_F( UTLock, lock_unlock )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->lock() );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->unlock() );
}

// ------------------------------------------------------------------

TEST_F( UTLock, unlock_withoutLock )
{
   EXPECT_EQ( DIA_FAILED, m_TestObj->unlock() );
}

/// Description:
///    test lock function that with timoutMilliSec paramter when the mutex can be locked.
///
/// Expected result:
///    return DIA_SUCCESS
TEST_F( UTLock, lock_timeoutInMilliSec_Succeed )
{
   uint32_t timeout = 1;

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->lock( timeout ) );
}


// ------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
