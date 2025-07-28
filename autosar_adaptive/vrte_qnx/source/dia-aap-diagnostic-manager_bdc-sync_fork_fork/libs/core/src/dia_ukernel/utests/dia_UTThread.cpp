/*!
 * \file
 *
 * \brief      Unit tests for class dia::Thread
 *
 * \details    Unit tests for class dia::Thread
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "dia_MockThreadMonitor.h"
#include <dia_Thread.h>
#include <dia_CondVar.h>
#include <dia_utilities.h>
#define protected   public
#include "dia_ActiveObject.h"
#undef protected

#include <unistd.h>

#define DIA_C_CONDVAR_SIGNAL_THREAD_TERMINATE   DIA_C_CONDVAR_EVENT_01
#define DIA_C_CONDVAR_SIGNAL_THREAD_STARTED     DIA_C_CONDVAR_EVENT_01

using namespace ::testing;

namespace dia {

namespace ukernel {

class MyThread
   : public Thread,
     public ActiveObject
{
public:
   //! class constructor
   MyThread( std::string const name, size_t stackSize, int priority, int32_t const schedPolicy )
      : Thread( name ),
        ActiveObject( name ),
        m_CondVarThreadTerminated( "CondVarThreadTerminated" ),
        m_CondVarThreadStarted( "CondVarThreadStarted" ),
        m_Name( name )
   {
      setStackSize( stackSize );
      setPriority( priority );
      setScheduler( schedPolicy );
   }

   //! class destructor
   virtual ~MyThread()
   {
   }

   //! spawn the thread - call the base class method startThread()
   virtual tDiaResult mock_startThread( void )
   {
      return startThread();
   }

   //! terminate the thread - call protected base class method terminateThread()
   virtual void mock_terminateThread( void )
   {
      terminateThread();
   }

   //! determine the current name of the thread via POSIX thread function pthread_getname_np()
   std::string mock_getThreadName() const
   {
      std::string retString;

      uint32_t const nameLength { 200U };
      char           threadName[nameLength];
      int const      retVal { pthread_getname_np( ActiveObject::getThreadID(), threadName, nameLength ) };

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

public:
   bool m_IsThreadEntryReached { false };

protected:
   //! object specific thread function
   virtual void vThreadEntrypointObject( void )
   {
      m_IsThreadEntryReached = true;
      ukernel::utils::sleep_ms( 10U );
      m_CondVarThreadStarted.signal( DIA_C_CONDVAR_SIGNAL_THREAD_STARTED, true );
      m_CondVarThreadTerminated.wait( DIA_C_CONDVAR_SIGNAL_THREAD_TERMINATE );
   }

   //! spawn the thread
   virtual tDiaResult startThread( void )
   {
      tDiaResult retCode = ActiveObject::startThread();

      m_CondVarThreadStarted.wait( DIA_C_CONDVAR_SIGNAL_THREAD_STARTED );

      return retCode;
   }

   //! terminate the thread
   virtual tDiaResult terminateThread( void )
   {
      m_CondVarThreadTerminated.signal( DIA_C_CONDVAR_SIGNAL_THREAD_TERMINATE, true );

      return ActiveObject::terminateThread();
   }

protected:
   CondVar     m_CondVarThreadTerminated;
   CondVar     m_CondVarThreadStarted;
   std::string m_Name;
};

//-----------------------------------------------------------------------------

class UTThread
   : public ::testing::Test
{
public:
   UTThread()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
};

//-----------------------------------------------------------------------------

void UTThread::SetUp()
{
   DIA_TR_SCOPE();
   ukernel::MockThreadMonitor::useMockSingleton = true;
}

//-----------------------------------------------------------------------------

void UTThread::TearDown()
{
   DIA_TR_SCOPE();
   ukernel::MockThreadMonitor::useMockSingleton = false;
}

//-----------------------------------------------------------------------------

TEST_F( UTThread, start_and_join_thread )
{
   std::string const threadName( "MyThreadObj" );
   size_t const      threadStackSize { 1234U };
   int const         threadPriority { 22 };
   int32_t const     threadSchedulerPolicy { SCHED_OTHER };

   // TestStep: init thread monitor
   MockThreadMonitor* pThreadMonitor { MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );

   // TestStep: set up thread
   MyThread myThreadObj( threadName.c_str(), threadStackSize, threadPriority, threadSchedulerPolicy );

   // expect thread not started yet
   EXPECT_FALSE( myThreadObj.m_IsThreadEntryReached );

   // TestStep: start thread
   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread() );
   // expect thread started but not finalized
   EXPECT_TRUE( myThreadObj.m_IsThreadEntryReached );
   EXPECT_NE( 0, myThreadObj.ActiveObject::getThreadID() );

   // TestStep: terminate thread, expect thread finalized (ThreadID is 0)
   EXPECT_NE( 0, myThreadObj.ActiveObject::getThreadID() );
   myThreadObj.mock_terminateThread();
   EXPECT_EQ( 0, myThreadObj.ActiveObject::getThreadID() );

   // TestStep: cleanup
   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------

TEST_F( UTThread, checkThreadValues_SCHED_FIFO )
{
   std::string const threadName { "MyThreadObj" };
   size_t const      threadStackSize { 4U * 4096U };
   int const         threadPriority { 1 };
   int32_t const     threadSchedulerPolicy { SCHED_FIFO };

   MockThreadMonitor* pThreadMonitor { MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );

   // TestStep: set up thread
   MyThread myThreadObj( threadName.c_str(), threadStackSize, threadPriority, threadSchedulerPolicy );

   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread() );
   ASSERT_NE( 0, myThreadObj.ActiveObject::getThreadID() );

   // TestStep: check thread values
   EXPECT_EQ( threadName, myThreadObj.getName() );
   EXPECT_EQ( threadStackSize, myThreadObj.Thread::getStackSize() );
   EXPECT_EQ( threadPriority, myThreadObj.getPriority() );
   EXPECT_EQ( threadSchedulerPolicy, myThreadObj.getSchedulerPolicy() );

   // TestStep: cleanup
   myThreadObj.mock_terminateThread();
   EXPECT_TRUE( myThreadObj.m_IsThreadEntryReached );
   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------

TEST_F( UTThread, checkThreadValues_SCHED_RR )
{
   std::string const threadName { "MyThreadObj" };
   size_t const      threadStackSize { 4U * 4096U };
   int const         threadPriority { 1 };
   int32_t const     threadSchedulerPolicy { SCHED_RR };

   MockThreadMonitor* pThreadMonitor { MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );

   // TestStep: set up thread
   MyThread myThreadObj( threadName.c_str(), threadStackSize, threadPriority, threadSchedulerPolicy );

   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread() );
   ASSERT_NE( 0, myThreadObj.ActiveObject::getThreadID() );

   // TestStep: check thread values
   EXPECT_EQ( threadName, myThreadObj.getName() );
   EXPECT_EQ( threadStackSize, myThreadObj.Thread::getStackSize() );
   EXPECT_EQ( threadPriority, myThreadObj.getPriority() );
   EXPECT_EQ( threadSchedulerPolicy, myThreadObj.getSchedulerPolicy() );
   // set to invalid value and test that the internal variable has not been changed
   myThreadObj.setScheduler( 999 );
   EXPECT_EQ( threadSchedulerPolicy, myThreadObj.getSchedulerPolicy() );

   // TestStep: cleanup
   myThreadObj.mock_terminateThread();
   EXPECT_TRUE( myThreadObj.m_IsThreadEntryReached );
   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------

TEST_F( UTThread, stackSizeTooSmall )
{
   std::string const threadName { "MyThreadObj" };
   size_t const      threadStackSize { 1U };
   int const         threadPriority { 22 };

   int32_t const threadSchedulerPolicy { SCHED_OTHER };

   MockThreadMonitor* pThreadMonitor { MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );

   // TestStep: set up thread
   MyThread myThreadObj( threadName.c_str(), threadStackSize, threadPriority, threadSchedulerPolicy );

   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread() );
   ASSERT_NE( 0, myThreadObj.ActiveObject::getThreadID() );

   // TestStep: check thread values
   EXPECT_EQ( (size_t) PTHREAD_STACK_MIN, myThreadObj.Thread::getStackSize() );

   // TestStep: cleanup
   myThreadObj.mock_terminateThread();
   EXPECT_TRUE( myThreadObj.m_IsThreadEntryReached );
   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------

TEST_F( UTThread, threadPriorityTooSmall )
{
   std::string const threadName { "MyThreadObj" };
   size_t const      threadStackSize { 4U * 4096U };
   int const         threadPriority { -10000 };
   int const         minPriority { sched_get_priority_min( SCHED_OTHER ) };

   int32_t const threadSchedulerPolicy { SCHED_OTHER };

   MockThreadMonitor* pThreadMonitor { MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );

   // TestStep: set up thread
   MyThread myThreadObj( threadName.c_str(), threadStackSize, threadPriority, threadSchedulerPolicy );

   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread() );
   ASSERT_NE( 0, myThreadObj.ActiveObject::getThreadID() );

   // TestStep: check thread values
   EXPECT_EQ( minPriority, myThreadObj.getPriority() );

   // TestStep: cleanup
   myThreadObj.mock_terminateThread();
   EXPECT_TRUE( myThreadObj.m_IsThreadEntryReached );
   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------

TEST_F( UTThread, threadPriorityTooBig )
{
   std::string const threadName { "MyThreadObj" };
   size_t const      threadStackSize { 4U * 4096U };
   int const         threadPriority { 10000 };
   int const         maxPriority { sched_get_priority_max( SCHED_OTHER ) };

   int32_t const threadSchedulerPolicy { SCHED_OTHER };

   MockThreadMonitor* pThreadMonitor { MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );

   // TestStep: set up thread
   MyThread myThreadObj( threadName.c_str(), threadStackSize, threadPriority, threadSchedulerPolicy );

   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread() );
   ASSERT_NE( 0, myThreadObj.ActiveObject::getThreadID() );

   // TestStep: check thread values
   EXPECT_EQ( maxPriority, myThreadObj.getPriority() );

   // TestStep: cleanup
   myThreadObj.mock_terminateThread();
   EXPECT_TRUE( myThreadObj.m_IsThreadEntryReached );
   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------

TEST_F( UTThread, checkTooLongName )
{
   std::string const threadName { "123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890" };
   size_t const      threadStackSize { 1234U };
   int const         threadPriority { 22 };
   int32_t const     threadSchedulerPolicy { SCHED_FIFO };

   MockThreadMonitor* pThreadMonitor { MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );

   // TestStep: set up thread
   MyThread myThreadObj( threadName.c_str(), threadStackSize, threadPriority, threadSchedulerPolicy );

   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread() );
   ASSERT_NE( 0, myThreadObj.ActiveObject::getThreadID() );

   // TestStep: check thread values
   EXPECT_EQ( threadName, myThreadObj.getName() );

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
   EXPECT_TRUE( myThreadObj.m_IsThreadEntryReached );
   pThreadMonitor->deleteInstance();
}

// test function setDetached() where mDetached is true by setting it twice
TEST_F( UTThread, setDetached_twice )
{
   std::string const threadName { "MyThreadObj" };
   size_t const      threadStackSize { 1234U };
   int const         threadPriority { 22 };
   int32_t const     threadSchedulerPolicy { SCHED_FIFO };

   MockThreadMonitor* pThreadMonitor { MockThreadMonitor::getInstance() };

   ASSERT_NE( nullptr, pThreadMonitor );
   EXPECT_CALL( *pThreadMonitor, registerThread( threadName ) ).WillOnce( Return( DIA_SUCCESS ) );

   // TestStep: set up thread
   MyThread myThreadObj( threadName.c_str(), threadStackSize, threadPriority, threadSchedulerPolicy );

   myThreadObj.setDetached();
   myThreadObj.setDetached();

   ASSERT_EQ( DIA_SUCCESS, myThreadObj.mock_startThread() );
   ASSERT_NE( 0, myThreadObj.ActiveObject::getThreadID() );

   // TestStep: cleanup
   myThreadObj.mock_terminateThread();
   EXPECT_TRUE( myThreadObj.m_IsThreadEntryReached );
   pThreadMonitor->deleteInstance();
}

//-----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia}
