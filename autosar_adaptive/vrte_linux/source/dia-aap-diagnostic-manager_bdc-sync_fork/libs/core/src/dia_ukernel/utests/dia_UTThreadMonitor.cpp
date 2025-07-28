/*!
 * \file
 *
 * \brief      Unit tests for class dia::ThreadMonitor
 *
 * \details    Unit tests for class dia::ThreadMonitor
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2012-2020 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#include <dia_ThreadMonitor.h>
#include <dia_CondVar.h>
#include "dia_MockThreadMonitor.h"
#include "gtest/gtest.h"

#include <unistd.h>
#include <pthread.h>

#define DIA_C_CONDVAR_SIGNAL_THREAD_TERMINATE   DIA_C_CONDVAR_EVENT_01
#define DIA_C_CONDVAR_SIGNAL_THREAD_STARTED     DIA_C_CONDVAR_EVENT_01

using namespace ::testing;

namespace dia {

namespace ukernel {

class UTThreadMonitor
   : public ::testing::Test
{
public:
   UTThreadMonitor()
      : m_pThreadMonitor( 0 ),
        m_CondVar1( "MyCondVar1" ),
        m_CondVar2( "MyCondVar2" )
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   //! thread entrypoint method
   static void* vThreadEntrypointWithoutRegistration( void* f_pActiveObj )
   {
      DIA_TR_SCOPE();

      if( f_pActiveObj )
      {
         UTThreadMonitor* pObj = (UTThreadMonitor*) f_pActiveObj;
         usleep( 100000U );
         pObj->m_CondVar2.signal( DIA_C_CONDVAR_SIGNAL_THREAD_STARTED, true );
         pObj->m_CondVar1.wait( DIA_C_CONDVAR_SIGNAL_THREAD_TERMINATE );
      }

      pthread_exit( 0 );

      return 0;
   }

   //! thread entrypoint method
   static void* vThreadEntrypointWithRegistration( void* f_pActiveObj )
   {
      DIA_TR_SCOPE();

      if( f_pActiveObj )
      {
         UTThreadMonitor* pObj = (UTThreadMonitor*) f_pActiveObj;
         pObj->m_pThreadMonitor->ThreadMonitor::registerThread( std::string( "vThreadEntrypointWithRegistration" ) );
         usleep( 100000U );
         pObj->m_CondVar2.signal( DIA_C_CONDVAR_SIGNAL_THREAD_STARTED, true );
         pObj->m_CondVar1.wait( DIA_C_CONDVAR_SIGNAL_THREAD_TERMINATE );
      }

      pthread_exit( 0 );

      return 0;
   }

protected:
   MockThreadMonitor* m_pThreadMonitor;
   CondVar            m_CondVar1;
   CondVar            m_CondVar2;
};

//-----------------------------------------------------------------------------

void UTThreadMonitor::SetUp()
{
   DIA_TR_SCOPE();

   // we don't use the factory method here, because we want to work with the real object
   MockThreadMonitor::useMockSingleton = true;
   m_pThreadMonitor                    = (MockThreadMonitor*) createInstanceOfThreadMonitor();
   m_pThreadMonitor->mock_setup();
   EXPECT_EQ( 0, ThreadMonitor::readThreadIdentifierFromTLS() );
}

//-----------------------------------------------------------------------------

void UTThreadMonitor::TearDown()
{
   DIA_TR_SCOPE();

   m_pThreadMonitor->mock_teardown();
   shutdownInstanceOfThreadMonitor();
   ThreadMonitor::removeThreadIdentifierFromTLS();
   MockThreadMonitor::useMockSingleton = false;
}

//-----------------------------------------------------------------------------

TEST_F( UTThreadMonitor, registerThread )
{
   std::string threadName( "MyTestThread" );

   EXPECT_EQ( 0U, m_pThreadMonitor->getNumberOfRegisteredThreads() );
   EXPECT_EQ( DIA_SUCCESS, m_pThreadMonitor->ThreadMonitor::registerThread( threadName ) );
   EXPECT_EQ( 1U, m_pThreadMonitor->getNumberOfRegisteredThreads() );

   logThreadInfo();
   EXPECT_EQ( DIA_SUCCESS, m_pThreadMonitor->ThreadMonitor::unregisterThread( threadName ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTThreadMonitor, runThreadWithoutRegistration )
{
   std::string threadName( "MyTestThread" );

   EXPECT_EQ( 0U, m_pThreadMonitor->getNumberOfRegisteredThreads() );
   EXPECT_EQ( DIA_SUCCESS, m_pThreadMonitor->ThreadMonitor::registerThread( threadName ) );
   EXPECT_EQ( 1U, m_pThreadMonitor->getNumberOfRegisteredThreads() );

   pthread_t mThreadID;

   DIA_TR_INF( "Starting Thread ... (pObject = %p)", this );

   EXPECT_EQ( 0, pthread_create( &mThreadID, 0, &( UTThreadMonitor::vThreadEntrypointWithoutRegistration ), this ) );
   EXPECT_EQ( DIA_SUCCESS, m_CondVar2.wait( DIA_C_CONDVAR_SIGNAL_THREAD_STARTED ) );
   EXPECT_EQ( DIA_SUCCESS, m_CondVar1.signal( DIA_C_CONDVAR_SIGNAL_THREAD_TERMINATE, true ) );

   DIA_TR_INF( "Thread informed to shutdown !!" );

   usleep( 100000U );

   EXPECT_EQ( 1U, m_pThreadMonitor->getNumberOfRegisteredThreads() );

   logThreadInfo();
   EXPECT_EQ( DIA_SUCCESS, m_pThreadMonitor->ThreadMonitor::unregisterThread( threadName ) );

   pthread_join( mThreadID, NULL );
}

//-----------------------------------------------------------------------------

TEST_F( UTThreadMonitor, runThreadWithRegistration )
{
   std::string threadName( "MyTestThread" );

   EXPECT_EQ( 0U, m_pThreadMonitor->getNumberOfRegisteredThreads() );
   EXPECT_EQ( DIA_SUCCESS, m_pThreadMonitor->ThreadMonitor::registerThread( threadName ) );
   EXPECT_EQ( 1U, m_pThreadMonitor->getNumberOfRegisteredThreads() );

   pthread_t mThreadID;

   DIA_TR_INF( "Starting Thread ... (pObject = %p)", this );

   EXPECT_EQ( 0, pthread_create( &mThreadID, 0, &( UTThreadMonitor::vThreadEntrypointWithRegistration ), this ) );
   EXPECT_EQ( DIA_SUCCESS, m_CondVar2.wait( DIA_C_CONDVAR_SIGNAL_THREAD_STARTED ) );

   logThreadInfo();

   EXPECT_EQ( DIA_SUCCESS, m_CondVar1.signal( DIA_C_CONDVAR_SIGNAL_THREAD_TERMINATE, true ) );

   DIA_TR_INF( "Thread informed to shutdown !!" );

   usleep( 100000U );

   EXPECT_EQ( 2U, m_pThreadMonitor->getNumberOfRegisteredThreads() );

   // unregister threads
   EXPECT_EQ( DIA_SUCCESS, m_pThreadMonitor->ThreadMonitor::unregisterThread( threadName ) );
   // \TODO: Remove usage of a string defined in the function vThreadEntrypointWithRegistration(...)
   EXPECT_EQ( DIA_SUCCESS, m_pThreadMonitor->ThreadMonitor::unregisterThread( "vThreadEntrypointWithRegistration" ) );

   pthread_join( mThreadID, NULL );
}

} // namespace ukernel

} // namespace dia}
