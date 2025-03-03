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
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_core.h"
#include "dia_ActiveObject.h"
#include "dia_CondVar.h"
#include <dia_ThreadMonitor.h>
#include "dia_MockThreadMonitor.h"
#include <dia_utilities.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"  // Brings in Google Mock.

// C++ standard library headers
#include <limits.h>
#include <iostream>
#include <unistd.h>       //unsigned int sleep(unsigned int seconds);
#include <pthread.h>

#define DIA_C_CONDVAR_SIGNAL_THREAD_TERMINATE     DIA_C_CONDVAR_EVENT_01
#define DIA_C_CONDVAR_SIGNAL_THREAD_TERMINATE_2   DIA_C_CONDVAR_EVENT_02
#define DIA_C_CONDVAR_SIGNAL_THREAD_STARTED       DIA_C_CONDVAR_EVENT_01

using namespace ::testing;


namespace dia {

namespace ukernel {

class MyTestActiveObject
   : public ActiveObject
{
public:
   //! class constructor
   MyTestActiveObject( std::string const f_Name )
      : ActiveObject( std::move( f_Name ) ),
        mIsThreadEntryReached( false ),
        mIsThreadInitialized( false ),
        mIsThreadFinalized( false ),
        mUse2ndTerminationSignal( false ),
        m_CondVarThreadTerminated( "CondVarThreadTerminated" ),
        m_CondVarThreadStarted( "CondVarThreadStarted" )
   {
   }

   //! class destructor
   ~MyTestActiveObject() override = default;

   //! spawn the active objects thread with scheduler default (SCHED_OTHER)
   virtual tDiaResult mock_startThread( void )
   {
      return startThread();
   }

   //! spawn the active objects thread with scheduler SCHED_RR
   virtual tDiaResult mock_startThread_RR( void )
   {
      return startThread_RR();
   }

   //! spawn the active objects thread with scheduler SCHED_RR and specific priority
   virtual tDiaResult mock_startThread_RR_withPrio( int32_t const f_Priority )
   {
      return startThread_RR( f_Priority );
   }

   //! spawn the active objects thread with scheduler SCHED_FIFO
   virtual tDiaResult mock_startThread_FIFO( void )
   {
      return startThread_FIFO();
   }

   //! spawn the active objects thread with scheduler SCHED_FIFO and specific priority
   virtual tDiaResult mock_startThread_FIFO_withPrio( int32_t const f_Priority )
   {
      return startThread_FIFO( f_Priority );
   }

   //! terminate the active objects thread
   virtual tDiaResult mock_terminateThread( void )
   {
      return terminateThread();
   }

   std::string mock_getThreadName() const
   {
      std::string retString;

      uint32_t const nameLength { 200U };
      char           threadName[nameLength];
      int const      retVal { pthread_getname_np( getThreadID(), threadName, nameLength ) };

      if( 0 != retVal )
      {
         DIA_TR_ERR( "pthread_getname_np returned %d", retVal );
      }
      else
      {
         retString = threadName;
      }

      return retString;
   }

   pthread_t mock_getThreadID() const
   {
      return getThreadID();
   }

   pthread_attr_t mock_getThreadAttr() const
   {
      return m_threadAttr;
   }

   size_t mock_getDefaultStackSize() const
   {
      return getStackSize();
   }

   int32_t mock_getDefaultThreadPriority() const
   {
      return ActiveObject::getDefaultThreadPriority();
   }

   size_t mock_getActStackSize()
   {
      size_t actStackSize { 0U };

      int const retVal { pthread_attr_getstacksize( &m_threadAttr, &actStackSize ) };

      if( 0 != retVal )
      {
         DIA_TR_ERR( "pthread_attr_getstacksize returned %d", retVal );
      }

      return actStackSize;
   }

   size_t mock_getActPriorityByThreadID()
   {
      int                policy { 0 };
      struct sched_param schedParams;
      int                retVal { pthread_getschedparam( getThreadID(), &policy, &schedParams ) };

      if( 0 != retVal )
      {
         DIA_TR_ERR( "pthread_getschedparam returned %d", retVal );
      }

      return schedParams.sched_priority;
   }

   size_t mock_getActPriority()
   {
      struct sched_param schedParams;
      int                retVal { pthread_attr_getschedparam( &m_threadAttr, &schedParams ) };

      if( 0 != retVal )
      {
         DIA_TR_ERR( "pthread_getschedparam returned %d", retVal );
      }

      return schedParams.sched_priority;
   }

   int mock_getActSchedPolicy()
   {
      int       actPolicy { 0 };
      int const retVal { pthread_attr_getschedpolicy( &m_threadAttr, &actPolicy ) };

      if( 0 != retVal )
      {
         DIA_TR_ERR( "pthread_attr_getschedpolicy returned %d", retVal );
      }

      return actPolicy;
   }

public:
   bool mIsThreadEntryReached;
   bool mIsThreadInitialized;
   bool mIsThreadFinalized;

   bool mUse2ndTerminationSignal;


   //! object specific thread function
   virtual void* vThreadEntrypoint( void* f_obj_p )
   {
      ActiveObject::vThreadEntrypoint( f_obj_p );

      return nullptr;
   }

protected:
   //! object specific thread function
   virtual void vThreadEntrypointObject( void )
   {
      DIA_TR_INF( "vThreadEntrypointObject -- 1" );
      mIsThreadEntryReached = true;
      ukernel::utils::sleep_ms( 10U );
      DIA_TR_INF( "vThreadEntrypointObject -- 2" );
      m_CondVarThreadStarted.signal( DIA_C_CONDVAR_SIGNAL_THREAD_STARTED, true );
      DIA_TR_INF( "vThreadEntrypointObject -- 3" );
      m_CondVarThreadTerminated.wait( DIA_C_CONDVAR_SIGNAL_THREAD_TERMINATE | DIA_C_CONDVAR_SIGNAL_THREAD_TERMINATE_2 );
      DIA_TR_INF( "vThreadEntrypointObject -- 4" );
   }

   //! initialization of the thread
   virtual void vThreadInitialize()
   {
//      DIA_TR_INF("vThreadInitialize -- 1");
      mIsThreadInitialized = true;
   }

   //! finalization of the thread
   virtual void vThreadFinalize()
   {
//      DIA_TR_INF("vThreadFinalize -- 1");
      mIsThreadFinalized = true;
   }

   //! spawn the active objects thread
   virtual tDiaResult startThread( void )
   {
      DIA_TR_INF( "MyTestActiveObject::startThread -- 1" );
      tDiaResult retCode = ActiveObject::startThread();

      ActiveObject::getThreadID();
      DIA_TR_INF( "MyTestActiveObject::startThread -- 2" );
      m_CondVarThreadStarted.wait( DIA_C_CONDVAR_SIGNAL_THREAD_STARTED );
      DIA_TR_INF( "MyTestActiveObject::startThread -- 3" );

      return retCode;
   }

   //! spawn the active objects thread
   virtual tDiaResult terminateThread( void )
   {
      DIA_TR_INF( "MyTestActiveObject::terminateThread -- 1" );

      if( !mUse2ndTerminationSignal )
      {
         m_CondVarThreadTerminated.signal( DIA_C_CONDVAR_SIGNAL_THREAD_TERMINATE, true );
      }
      else
      {
         m_CondVarThreadTerminated.signal( DIA_C_CONDVAR_SIGNAL_THREAD_TERMINATE_2, true );
      }
      DIA_TR_INF( "MyTestActiveObject::terminateThread -- 2" );

      return ActiveObject::terminateThread();
   }

protected:
   CondVar m_CondVarThreadTerminated;
   CondVar m_CondVarThreadStarted;
};

//-----------------------------------------------------------------------------

class UTActiveObject
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
//   dia_HashCalculator* mpHashCalc;
};

//-----------------------------------------------------------------------------

void UTActiveObject::SetUp( void )
{
//   mpHashCalc = getInstanceOfHashCalculator();
   ukernel::MockThreadMonitor::useMockSingleton = true;
}

//-----------------------------------------------------------------------------

void UTActiveObject::TearDown( void )
{
//   releaseInstanceOfHashCalculator();
//   dia_MockHashCalculator::useMockSingleton = false;
//   mpHashCalc = 0;
   ukernel::MockThreadMonitor::useMockSingleton = false;
}

//-----------------------------------------------------------------------------

TEST_F( UTActiveObject, vThreadEntrypoint )
{
   const std::string name( "MyThreadObj" );

   MyTestActiveObject myThreadObj( name.c_str() );

   EXPECT_FALSE( myThreadObj.vThreadEntrypoint( nullptr ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTActiveObject, startThread )
{
   const std::string name( "MyThreadObj" );

   MyTestActiveObject myThreadObj( name.c_str() );

   EXPECT_FALSE( myThreadObj.mIsThreadEntryReached );
   EXPECT_FALSE( myThreadObj.mIsThreadInitialized );
   EXPECT_FALSE( myThreadObj.mIsThreadFinalized );
   MockThreadMonitor* pThreadMonitor = MockThreadMonitor::getInstance();

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( name ) ).WillOnce( Return( DIA_SUCCESS ) );

   myThreadObj.mock_startThread();

   EXPECT_TRUE( myThreadObj.mIsThreadEntryReached );
   EXPECT_TRUE( myThreadObj.mIsThreadInitialized );
   EXPECT_FALSE( myThreadObj.mIsThreadFinalized );

   myThreadObj.mock_terminateThread();

   EXPECT_TRUE( myThreadObj.mIsThreadEntryReached );
   EXPECT_TRUE( myThreadObj.mIsThreadInitialized );
   EXPECT_TRUE( myThreadObj.mIsThreadFinalized );

   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------
TEST_F( UTActiveObject, startThread_waitForDifferentSignals )
{
   const std::string name( "MyThreadObj" );

   MyTestActiveObject myThreadObj( name.c_str() );

   EXPECT_FALSE( myThreadObj.mIsThreadEntryReached );
   EXPECT_FALSE( myThreadObj.mIsThreadInitialized );
   EXPECT_FALSE( myThreadObj.mIsThreadFinalized );

   MockThreadMonitor* pThreadMonitor = MockThreadMonitor::getInstance();

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( name ) ).WillOnce( Return( DIA_SUCCESS ) );
   myThreadObj.mock_startThread();

   EXPECT_TRUE( myThreadObj.mIsThreadEntryReached );
   EXPECT_TRUE( myThreadObj.mIsThreadInitialized );
   EXPECT_FALSE( myThreadObj.mIsThreadFinalized );

   myThreadObj.mUse2ndTerminationSignal = true;
   myThreadObj.mock_terminateThread();

   EXPECT_TRUE( myThreadObj.mIsThreadEntryReached );
   EXPECT_TRUE( myThreadObj.mIsThreadInitialized );
   EXPECT_TRUE( myThreadObj.mIsThreadFinalized );

   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------

TEST_F( UTActiveObject, checkThreadValues_SCHED_OTHER )
{
   const std::string  threadName( "MyThreadObj" );
   MyTestActiveObject myThreadObj( threadName.c_str() );
   MockThreadMonitor* pThreadMonitor = MockThreadMonitor::getInstance();

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread() );
   ASSERT_NE( 0, myThreadObj.mock_getThreadID() );

   // TestStep: check thread values
   EXPECT_EQ( threadName, myThreadObj.mock_getThreadName() );

   EXPECT_EQ( myThreadObj.mock_getDefaultStackSize(), myThreadObj.mock_getActStackSize() );

   // In case of SCHED_OTHER (default case when starting the thread with startThread()),
   // no call of pthread_attr_setinheritsched( &m_threadAttr, PTHREAD_EXPLICIT_SCHED ) will be made in ActiveObject.
   // This leads to the case that the new created thread inherits scheduler and priority from the parent thread.

   // get attributes of the UT thread itself
   sched_param param;
   int         myPriority { 0 };
   int         myPolicy { 0 };

   ASSERT_EQ( 0, pthread_getschedparam( pthread_self(), &myPolicy, &param ) );
   myPriority = param.sched_priority;
   EXPECT_EQ( myPriority, myThreadObj.mock_getActPriorityByThreadID() );
   EXPECT_EQ( myPolicy, myThreadObj.mock_getActSchedPolicy() );

   // TestStep: cleanup
   myThreadObj.mock_terminateThread();
   EXPECT_TRUE( myThreadObj.mIsThreadEntryReached );
   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------

TEST_F( UTActiveObject, checkThreadValues_SCHED_FIFO )
{
   const std::string  threadName( "MyThreadObj" );
   MyTestActiveObject myThreadObj( threadName.c_str() );
   MockThreadMonitor* pThreadMonitor = MockThreadMonitor::getInstance();

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread_FIFO() );
   ASSERT_NE( 0, myThreadObj.mock_getThreadID() );

   // TestStep: check thread values
   EXPECT_EQ( threadName, myThreadObj.mock_getThreadName() );

   EXPECT_EQ( myThreadObj.mock_getDefaultStackSize(), myThreadObj.mock_getActStackSize() );


#if defined ( __QNX__ )
   EXPECT_EQ( myThreadObj.mock_getDefaultThreadPriority(), myThreadObj.mock_getActPriority() );
#else
   // for scheduler FIFO the min thread priority in linux system is 1
   EXPECT_EQ( 1U, myThreadObj.mock_getActPriority() );
#endif

   EXPECT_EQ( SCHED_FIFO, myThreadObj.mock_getActSchedPolicy() );

   // TestStep: cleanup
   myThreadObj.mock_terminateThread();
   EXPECT_TRUE( myThreadObj.mIsThreadEntryReached );
   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------

TEST_F( UTActiveObject, checkThreadValues_SCHED_RR )
{
   const std::string  threadName( "MyThreadObj" );
   MyTestActiveObject myThreadObj( threadName.c_str() );
   MockThreadMonitor* pThreadMonitor = MockThreadMonitor::getInstance();

   ASSERT_NE( nullptr, pThreadMonitor );

   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread_RR() );
   ASSERT_NE( 0, myThreadObj.mock_getThreadID() );

   // TestStep: check thread values
   EXPECT_EQ( threadName, myThreadObj.mock_getThreadName() );

   EXPECT_EQ( myThreadObj.mock_getDefaultStackSize(), myThreadObj.mock_getActStackSize() );

#if defined ( __QNX__ )
   EXPECT_EQ( myThreadObj.mock_getDefaultThreadPriority(), myThreadObj.mock_getActPriority() );
#else
   // for scheduler RR the min thread priority in linux system is 1
   EXPECT_EQ( 1U, myThreadObj.mock_getActPriority() );
#endif


   EXPECT_EQ( SCHED_RR, myThreadObj.mock_getActSchedPolicy() );

   // TestStep: cleanup
   myThreadObj.mock_terminateThread();
   EXPECT_TRUE( myThreadObj.mIsThreadEntryReached );
   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------

TEST_F( UTActiveObject, checkTooLongName )
{
   const std::string  threadName( "123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890" );
   MyTestActiveObject myThreadObj( threadName.c_str() );
   MockThreadMonitor* pThreadMonitor = MockThreadMonitor::getInstance();

   ASSERT_NE( nullptr, pThreadMonitor );

   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread() );
   ASSERT_NE( 0, myThreadObj.mock_getThreadID() );

   // TestStep: check thread values

#if defined ( __QNX__ )
   // QNX has a limitation to 99 characters for the thread name
   const std::string expectedThreadName { "123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789" };
#else
   // LINUX has a limitation to 15 characters for the thread name
   const std::string expectedThreadName { "123456789012345" };
#endif
   EXPECT_EQ( expectedThreadName, myThreadObj.mock_getThreadName() );

   // TestStep: cleanup
   myThreadObj.mock_terminateThread();
   EXPECT_TRUE( myThreadObj.mIsThreadEntryReached );
   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------

TEST_F( UTActiveObject, checkThreadValues_SCHED_RR_PrioTooLow )
{
   int const threadPriority { -1 };

   const std::string  threadName( "MyThreadObj" );
   MyTestActiveObject myThreadObj( threadName.c_str() );
   MockThreadMonitor* pThreadMonitor = MockThreadMonitor::getInstance();

   ASSERT_NE( nullptr, pThreadMonitor );

   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread_RR_withPrio( threadPriority ) );
   ASSERT_NE( 0, myThreadObj.mock_getThreadID() );

   // TestStep: check thread values
   int const prioMin = sched_get_priority_min( SCHED_RR );

   EXPECT_EQ( prioMin, myThreadObj.mock_getActPriority() );

   // TestStep: cleanup
   myThreadObj.mock_terminateThread();
   EXPECT_TRUE( myThreadObj.mIsThreadEntryReached );
   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------

TEST_F( UTActiveObject, checkThreadValues_SCHED_RR_PrioTooHigh )
{
   int const threadPriority { 10000 };

   const std::string  threadName( "MyThreadObj" );
   MyTestActiveObject myThreadObj( threadName.c_str() );
   MockThreadMonitor* pThreadMonitor = MockThreadMonitor::getInstance();

   ASSERT_NE( nullptr, pThreadMonitor );

   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread_RR_withPrio( threadPriority ) );
   ASSERT_NE( 0, myThreadObj.mock_getThreadID() );

   // TestStep: check thread values
   int const prioMax = sched_get_priority_max( SCHED_RR );

   EXPECT_EQ( prioMax, myThreadObj.mock_getActPriority() );

   // TestStep: cleanup
   myThreadObj.mock_terminateThread();
   EXPECT_TRUE( myThreadObj.mIsThreadEntryReached );
   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------

TEST_F( UTActiveObject, checkThreadValues_SCHED_FIFO_PrioTooLow )
{
   int const threadPriority { -1 };

   const std::string  threadName( "MyThreadObj" );
   MyTestActiveObject myThreadObj( threadName.c_str() );
   MockThreadMonitor* pThreadMonitor = MockThreadMonitor::getInstance();

   ASSERT_NE( nullptr, pThreadMonitor );

   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread_FIFO_withPrio( threadPriority ) );
   ASSERT_NE( 0, myThreadObj.mock_getThreadID() );

   // TestStep: check thread values
   int const prioMin = sched_get_priority_min( SCHED_FIFO );

   EXPECT_EQ( prioMin, myThreadObj.mock_getActPriority() );

   // TestStep: cleanup
   myThreadObj.mock_terminateThread();
   EXPECT_TRUE( myThreadObj.mIsThreadEntryReached );
   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------

TEST_F( UTActiveObject, checkThreadValues_SCHED_FIFO_PrioTooHigh )
{
   int const threadPriority { 10000 };

   const std::string  threadName( "MyThreadObj" );
   MyTestActiveObject myThreadObj( threadName.c_str() );
   MockThreadMonitor* pThreadMonitor = MockThreadMonitor::getInstance();

   ASSERT_NE( nullptr, pThreadMonitor );

   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread_FIFO_withPrio( threadPriority ) );
   ASSERT_NE( 0, myThreadObj.mock_getThreadID() );

   // TestStep: check thread values
   int const prioMax = sched_get_priority_max( SCHED_FIFO );

   EXPECT_EQ( prioMax, myThreadObj.mock_getActPriority() );

   // TestStep: cleanup
   myThreadObj.mock_terminateThread();
   EXPECT_TRUE( myThreadObj.mIsThreadEntryReached );
   pThreadMonitor->deleteInstance();
}

} // namespace ukernel

} // namespace dia
