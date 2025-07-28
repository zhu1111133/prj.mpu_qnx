/*!
 * \file
 *
 * \brief      unit test for DoIP_OsTimer
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"

// \todo Substitute this ugly hack which is necessary for DoIP UTs by i.e. adapter classes
#define private     public
#define protected   public

#include "mocks/mock_DoIP_Protocol.h"
#include "mocks/mock_DoIP_EVT_USR.h"
#include "mocks/mock_DoIP_Lock.h"
#include "mocks/mock_DoIP_Event.h"
#include "DoIP_Protocol.h"
#define private   public
#include "DoIP_Timer.h"
#undef private

using ::testing::_;
using ::testing::Return;

namespace dia {

namespace doip {

class MockDoipOsTimer
   : public DoIP_OsTimer
{
public:
   MOCK_METHOD1( mockcallbackFn, void (void*) );
   static void callbackFn( void* arg );
};

MockDoipOsTimer* mockDoipOsTimer { nullptr };

void MockDoipOsTimer::callbackFn( void* arg )
{
   if( nullptr != mockDoipOsTimer )
   {
      mockDoipOsTimer->mockcallbackFn( arg );
   }
   else
   {
      DIA_TR_ERR( "Initialize mockDoipOsTimer" );
   }
}

class MockDoIPTimerBase
   : public DoIP_TimerBase
{
public:
   MockDoIPTimerBase( DoIP_TimerManager& timerManager )
      : DoIP_TimerBase( "MockDoIPTimerBase", timerManager )
   {
   }

   ~MockDoIPTimerBase()
   {
   }

   MOCK_METHOD0( execute, void() );
};

class DoIP_OsTimer_UT
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
      mockDoipOsTimer = new MockDoipOsTimer();
      ASSERT_NE( nullptr, mockDoipOsTimer );
   }

   void TearDown() override
   {
      delete mockDoipOsTimer;
      mockDoipOsTimer = nullptr;
   }
};


/// Description:
///    test execute and setEvent
///
/// Expected result:
///    required mocks are called
TEST_F( DoIP_OsTimer_UT, DoIP_Timer_SetEvent )
{
   TestUSR testusr;
   TestEVT testevt;

   DoIP_OsTimer*   osTimer_p { nullptr };
   MockDoipLock    lock;
   MockEventThread mockEventthread( lock, "dummy", 12 );

   DoIP_TimerManager timerManager( lock, mockEventthread, osTimer_p );

   DoIP_Timer<TestUSR, TestEVT> timer( "TestTimer", timerManager, testusr );

   EXPECT_CALL( testusr, onEvent( _ ) ).Times( 1 );
   timer.execute();
   timer.setEvent( testevt );
}


/// Description:
///    vTimerThreadFunc is called with DoIP_OsTimer as nullptr
///    case pThis(DoIP_OsTimer) = nullptr
///
/// Expected result:
///   No return values
///   No Crash
TEST_F( DoIP_OsTimer_UT, vTimerThreadFunc_nullptr_check )
{
   sigval sigVal;

   sigVal.sival_ptr = nullptr;
   DoIP_OsTimer osTimer;

   osTimer.vTimerThreadFunc( sigVal ); // for coverage
}


/// Description:
///    vTimerThreadFunc is tested with mCallbackFn return nullptr
///    case pThis(DoIP_OsTimer), pThis->mCallbackFn = nullptr
///
/// Expected result:
///   No return values
///   No crash
TEST_F( DoIP_OsTimer_UT, vTimerThreadFunc_mCallbackFn_nullptr_check )
{
   DoIP_OsTimer osTimer;
   sigval       sigVal;

   sigVal.sival_ptr = &osTimer;
   osTimer.vTimerThreadFunc( sigVal ); // for coverage
}

/// Description:
///    vTimerThreadFunc is tested for valid case
///    case pThis(DoIP_OsTimer), pThis->mCallbackFn = mockcallbackFn
///
/// Expected result:
///   No return values
///   mockcallbackFn is called
TEST_F( DoIP_OsTimer_UT, vTimerThreadFunc_success )
{
   DoIP_OsTimer osTimer;
   sigval       sigVal;

   osTimer.init( MockDoipOsTimer::callbackFn, nullptr );
   sigVal.sival_ptr = &osTimer;
   EXPECT_CALL( *mockDoipOsTimer, mockcallbackFn( _ ) ).Times( 1 );
   osTimer.vTimerThreadFunc( sigVal ); // for coverage
}

//------------------------------------------------------------------------------------------------------------

// for coverage call init function twice
TEST_F( DoIP_OsTimer_UT, init_callTwice )
{
   DoIP_OsTimer osTimer;

   osTimer.init( MockDoipOsTimer::callbackFn, nullptr );
   osTimer.init( MockDoipOsTimer::callbackFn, nullptr );
}

//------------------------------------------------------------------------------------------------------------

// for coverage call startTimer function twice
TEST_F( DoIP_OsTimer_UT, startTimer_callTwice )
{
   DoIP_OsTimer*     osTimer_p { nullptr };
   MockDoipLock      lock;
   MockEventThread   mockEventthread( lock, "dummy", 12 );
   DoIP_TimerManager timerManager( lock, mockEventthread, osTimer_p );

   MockDoIPTimerBase mockTimerBase( timerManager );

   timerManager.startTimer( mockTimerBase );
   timerManager.startTimer( mockTimerBase );
}

//------------------------------------------------------------------------------------------------------------

// for coverage call setGlobalTimer with an argument which is > u32Max
TEST_F( DoIP_OsTimer_UT, setGlobalTimer_timeBiggerU32 )
{
   DoIP_OsTimer* osTimer_p { new DoIP_OsTimer }; // Note that this pointer will be deleted by timerManager

   MockDoipLock      lock;
   MockEventThread   mockEventthread( lock, "dummy", 12 );
   DoIP_TimerManager timerManager( lock, mockEventthread, osTimer_p );

   timerManager.setGlobalTimer( 0xFFFFFFFFFFFFU );
}

//------------------------------------------------------------------------------------------------------------

// for coverage call stopTimer for a timer which is not part of mRunningTimers
TEST_F( DoIP_OsTimer_UT, stopTimer_nonExistingTimer )
{
   TestUSR testusr;
   TestEVT testevt;

   DoIP_OsTimer*   osTimer_p { new DoIP_OsTimer() };
   MockDoipLock    lockObj;
   MockEventThread mockEventthread( lockObj, "dummy", 12 );

   osTimer_p->init( MockDoipOsTimer::callbackFn, nullptr );
   osTimer_p->setTimeMs( 5000U );
   DoIP_TimerManager timerManager( lockObj, mockEventthread, osTimer_p );

   MockDoIPTimerBase* mockTimerBase_p { new MockDoIPTimerBase( timerManager ) };

   mockTimerBase_p->m_Ms = 10U; // to pretend that timer is running

   timerManager.mRunningTimers.push_back( nullptr );

   timerManager.startGlobalTimer();                   // for coverage to enter the nullptr == *iter
   timerManager.stopTimer( *mockTimerBase_p, false ); // the function we really want to test

   delete mockTimerBase_p;
   mockTimerBase_p = nullptr;
}

//------------------------------------------------------------------------------------------------------------

// call handleExpiredTimers where a nullptr is part of mRunningTimers and where one timer which expires far in future is also present
TEST_F( DoIP_OsTimer_UT, handleExpiredTimers_withNullptr_in_mRunningTimers )
{
   TestUSR testusr;
   TestEVT testevt;

   DoIP_OsTimer*   osTimer_p { new DoIP_OsTimer() };
   MockDoipLock    lockObj;
   MockEventThread mockEventthread( lockObj, "dummy", 12 );

   osTimer_p->init( MockDoipOsTimer::callbackFn, nullptr );
   osTimer_p->setTimeMs( 0xFFFFFFFFU );
   DoIP_TimerManager timerManager( lockObj, mockEventthread, osTimer_p );

   MockDoIPTimerBase* mockTimerBase_p { new MockDoIPTimerBase( timerManager ) };

   mockTimerBase_p->m_MsEnd = 0xFFFFFFFFU; // to pretend that timer is running

   timerManager.mRunningTimers.push_back( nullptr );
   timerManager.mRunningTimers.push_back( mockTimerBase_p );

   ASSERT_EQ( 2, timerManager.mRunningTimers.size() );
   timerManager.handleExpiredTimers();

   EXPECT_EQ( 1, timerManager.mRunningTimers.size() );

   delete mockTimerBase_p;
   mockTimerBase_p = nullptr;
}

/// Description:
///    Increase coverage for DoIP_TimerManager
///    vCallbackFn()
///
/// Expected result:
///    required mocks are called
TEST_F( DoIP_OsTimer_UT, DoIP_TimerManager_vCallbackFn )
{
   TestUSR testusr;
   TestEVT testevt;

   DoIP_OsTimer*   osTimer_p { nullptr };
   MockDoipLock    lock;
   MockEventThread mockEventthread( lock, "dummy", 12 );

   DoIP_TimerManager  timerManager( lock, mockEventthread, osTimer_p );
   DoIP_TimerManager* timerManager_p { new DoIP_TimerManager( lock, mockEventthread, osTimer_p ) };

   timerManager.vCallbackFn( nullptr );

   EXPECT_CALL( mockEventthread, post( _ ) ).Times( 1 );
   timerManager.vCallbackFn( timerManager_p );

   delete timerManager_p;
   timerManager_p = nullptr;
}

/// Description:
///   Call onEvent(EventHandleExpiredTimers&)
///
/// Expected result:
///    required mocks are called
TEST_F( DoIP_OsTimer_UT, DoIP_TimerManager_onEvent )
{
   TestUSR testusr;
   TestEVT testevt;

   DoIP_OsTimer*   osTimer_p { nullptr };
   MockDoipLock    lockObj;
   MockEventThread mockEventthread( lockObj, "dummy", 12 );

   DoIP_TimerManager timerManager( lockObj, mockEventthread, osTimer_p );

   MockDoIPTimerBase* mockTimerBase_p { new MockDoIPTimerBase( timerManager ) };

   timerManager.mRunningTimers.push_back( mockTimerBase_p );

   ASSERT_EQ( 1, timerManager.mRunningTimers.size() );

   EXPECT_CALL( lockObj, lock() ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( lockObj, unlock() ).Times( 1 ).WillOnce( Return( true ) );

   EXPECT_CALL( *mockTimerBase_p, execute() ).Times( 1 );

   DoIP_TimerManager::EventHandleExpiredTimers obj;

   timerManager.onEvent( obj );

   ASSERT_EQ( 0, timerManager.mRunningTimers.size() );

   delete mockTimerBase_p;
   mockTimerBase_p = nullptr;
}

} // namespace doip

} // namespace dia
