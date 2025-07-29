/*!
 * \file
 *
 * \brief      UT for CentralLock Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include <map>
#include <memory>
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <dia_DoIP.h>
#include <dia_CommChannelDoIP.h>
#include "doipserver/utests/dia_UTbasicSetup.h"
#include "doipserver/DoIP_IThread.h"
#include <dia_MockDoIP.h>
namespace dia {

namespace doip {

class CentralLock_UT
   : public ::testing::Test
{
public:
   CentralLock_UT()
   {
      mlock = nullptr;
   }

   ~CentralLock_UT()
   {
   }

   virtual void SetUp();
   virtual void TearDown();

public:
   std::shared_ptr<CentralLock> m_TestObj { nullptr };
   ukernel::Lock*               mlock;
};

void CentralLock_UT::SetUp()
{
   mlock     = new ukernel::Lock( "DoIPLock" );
   m_TestObj = std::make_shared<CentralLock>( *mlock );
   ASSERT_NE( nullptr, m_TestObj );
}

void CentralLock_UT::TearDown()
{
   m_TestObj = nullptr;
   delete mlock;
   mlock = nullptr;
}

/// Description:
///    Test lock of class CentralLock.
///
/// Expected result:
///
TEST_F( CentralLock_UT, lock_success )
{
   ASSERT_EQ( true, m_TestObj->lock() );
   m_TestObj->unlock();
}
//TEST_F( CentralLock_UT, lock_failure ) ukernel::lock always returns DIA_SUCCESS, hence this usecase cannot be tested.
//{
//	m_TestObj->lock();// setup
//	ASSERT_EQ(false,m_TestObj->lock());
//}

/// Description:
///    Test unlock of class CentralLock for positive scenario.
///
/// Expected result:
///
TEST_F( CentralLock_UT, unlock_success )
{
   m_TestObj->lock();  // setup
   ASSERT_EQ( true, m_TestObj->unlock() );
}

/// Description:
///    Test unlock of class CentralLock for failure.
///
/// Expected result:
///
TEST_F( CentralLock_UT, unlock_failure )
{
   m_TestObj->lock();   // setup
   m_TestObj->unlock(); // setup
   ASSERT_EQ( false, m_TestObj->unlock() );
}

/// Description:
///    Test amIOwner of class CentralLock for positive scenario.
///
/// Expected result:
///
TEST_F( CentralLock_UT, amIOwner_success )
{
   m_TestObj->lock();   // setup
   ASSERT_EQ( true, m_TestObj->amIOwner() );
   m_TestObj->unlock(); // setup
}

/// Description:
///    Test amIOwner of class CentralLock for failure.
///
/// Expected result:
///
TEST_F( CentralLock_UT, amIOwner_failure )
{
   m_TestObj->lock();   // setup
   m_TestObj->unlock(); // setup
   ASSERT_EQ( false, m_TestObj->amIOwner() );
}

} // namespace doip

} // namespace dia
