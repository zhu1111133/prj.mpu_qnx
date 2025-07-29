/*!
 * \file
 *
 * \brief      Timer for DoIP
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// C++ standard library headers
#include <algorithm>
#include <list>
#include <unistd.h>
#include <time.h>
#include <errno.h>

// 3rd library headers

// project headers
#include "DoIP_Lock.h"
#include "DoIP_Timer.h"
#include <dia_core.h>
#include <dia_trace.h>
#include <dia_Thread.h>
#include <dia_ConfigurationManager.h>
#include <dia_Logger.h>

namespace dia {

namespace doip {

static constexpr uint32_t m_MILLISECONDS_TO_NANOSECONDS_FACTOR { 1000000U };
static constexpr uint32_t m_SECONDS_TO_MILLISECONDS_FACTOR { 1000U };


DoIP_OsTimer::DoIP_OsTimer()
   : mTimerValid( false ),
     m_timerHandle( static_cast<timer_t>( 0 ) ),
     mCallbackFn( nullptr ),
     mArg( nullptr )
{
   // Try to overwrite default thread prio and scheduler policy by values from ConfigItem
   //  - if no values are provided we will use default values defined for all threads
   auto const threadInfo_ConfigItem = dia::ukernel::queryConfigurationItem( { "uCore", "Thread" } );

   if( nullptr != threadInfo_ConfigItem )
   {
      (void) threadInfo_ConfigItem->getAttributeByID( "Priority", m_ThreadPrio );
      DIA_TR_INF( "Timer Thread Priority  == %d", m_ThreadPrio );
      (void) threadInfo_ConfigItem->getAttributeByID( "Scheduler", m_ThreadSched );
      DIA_TR_INF( "Timer Thread Scheduler == %d", m_ThreadSched );
   }
}

DoIP_OsTimer::~DoIP_OsTimer()
{
   if( mTimerValid )
   {
      (void) timer_delete( m_timerHandle );
   }
   mTimerValid = false;
}

bool DoIP_OsTimer::init( void (* callbackFn ) ( void* ), void* arg )
{
   if( mTimerValid )
   {
      (void) timer_delete( m_timerHandle );
   }
   mCallbackFn = callbackFn;
   mArg        = arg;
   struct sigevent se;

   se.sigev_notify          = SIGEV_THREAD;
   se.sigev_value.sival_ptr = this;
   se.sigev_notify_function = vTimerThreadFunc;

   dia::ukernel::ThreadAttributes threadAttrs;

   threadAttrs.setScheduler( m_ThreadSched );
   threadAttrs.setPriority( m_ThreadPrio );  // Note that the priority range is dependent on the scheduler. Therefore the scheduler is set first.
   threadAttrs.setStackSize( 4U * 4096U );
   pthread_attr_t* threadAttr { new pthread_attr_t };

   threadAttrs.getPthreadAttr( *threadAttr );
   se.sigev_notify_attributes = threadAttr;

#if !defined ( __QNXNTO__ )
   // For QNX this must not be set as it is defined as a union
   // together with sigev_notify_function and thus would over-
   // write the previous set function-pointer.
   // For other POSIX systems it is only initialized to satisfy
   // Coverity as with SIGEV_THREAD it is not used by the OS
   // at all.
   se.sigev_signo = 0;
#endif

   int res { timer_create( CLOCK_MONOTONIC, &se, &m_timerHandle ) };

   if( 0 == res )
   {
      mTimerValid = true;
   }
   DIA_TR_VRB( "mTimerValid=%u", mTimerValid );

   return mTimerValid;
}

void DoIP_OsTimer::vTimerThreadFunc( union sigval arg )
{
   DIA_TR_SCOPE();
   (void) pthread_setname_np( pthread_self(), "DoIP@Timer" );

   DoIP_OsTimer* pThis { static_cast<DoIP_OsTimer*>( arg.sival_ptr ) };

   if( ( nullptr != pThis ) && ( nullptr != pThis->mCallbackFn ) )
   {
      pThis->mCallbackFn( pThis->mArg );
   }
   else
   {
      DIA_TR_VRB( "ERROR" );
   }
}

void DoIP_OsTimer::setTimeMs( uint32_t ms )
{
   DIA_TR_VRB( "setTimeMs %u ms", ms );
   struct itimerspec ts;

   ts.it_value.tv_sec     = ms / m_SECONDS_TO_MILLISECONDS_FACTOR;
   ts.it_value.tv_nsec    = ( ms % m_SECONDS_TO_MILLISECONDS_FACTOR ) * m_MILLISECONDS_TO_NANOSECONDS_FACTOR;
   ts.it_interval.tv_sec  = 0;
   ts.it_interval.tv_nsec = 0;
   (void) timer_settime( m_timerHandle, 0, &ts, nullptr );
}

DoIP_TimerManager& DoIP_TimerBase::getTimerManager()
{
   return m_TimerManager;
}

DoIP_TimerBase::DoIP_TimerBase( std::string const& f_name, DoIP_TimerManager& f_timerManager )
   : ukernel::ObjectWithUID( f_name ),
     m_TimerManager( f_timerManager ),
     m_Ms( 0U ),
     m_MsPeriod( 0U ),
     m_MsEnd( 0U )
{
}

DoIP_TimerBase::~DoIP_TimerBase()
{
   getTimerManager().stopTimer( *this, false ); // do not start global timer at end
}

void DoIP_TimerBase::start( uint32_t ms, uint32_t msPeriod )
{
   DIA_TR_VRB( "'%s', this=%p ms=%u, msPeriod=%u", getName(), this, ms, msPeriod );
   m_Ms       = ms;
   m_MsPeriod = msPeriod;
   getTimerManager().startTimer( *this );
}

void DoIP_TimerBase::stop()
{
   DIA_TR_VRB( "'%s' this=%p", getName(), this );
   m_MsPeriod = 0U;
   getTimerManager().stopTimer( *this );
}

DoIP_TimerManager::DoIP_TimerManager( DoIP_Lock& lock, DoIP_EventThread& eventThread, DoIP_OsTimer* osTimer )
   : mLock( lock ),
     mOsTimer( osTimer ),
     m_eventThread( eventThread ),
     m_MsNext( 0U ),
     mEventHandleExpiredTimers( *this )
{
   if( nullptr != osTimer )
   {
      (void) osTimer->init( DoIP_TimerManager::vCallbackFn, this );
   }
}

DoIP_TimerManager::~DoIP_TimerManager()
{
   delete mOsTimer;
   mOsTimer = nullptr;
}

void DoIP_TimerManager::startTimer( DoIP_TimerBase& timer )
{
   DIA_TR_VRB( "startTimer timer=%p '%s'", &timer, timer.getName() );

   if( timer.isRunning() )
   {
      DIA_TR_VRB( "stop the running timer" );
      auto iter = std::find( mRunningTimers.begin(), mRunningTimers.end(), &timer );

      if( iter != mRunningTimers.end() )
      {
         mRunningTimers.erase( iter );
      }
   }
   timer.m_MsEnd = now() + timer.m_Ms;
   DIA_TR_VRB( "set m_MsEnd=%llu", timer.m_MsEnd );
   queueTimer( timer );
   startGlobalTimer();
}

void DoIP_TimerManager::queueTimer( DoIP_TimerBase& timer )
{
   // put timer into queue in correct place
   DIA_TR_VRB( "timer=%p '%s'", &timer, timer.getName() );

   auto iter = mRunningTimers.begin();

   for(; iter != mRunningTimers.end(); ++iter )
   {
      // nullptr check actually not needed, because timer will always be valid,
      // but to avoid Coverity warning we do it
      if( ( nullptr != *iter ) && ( ( *iter )->m_MsEnd > timer.m_MsEnd ) )
      {
         break;
      }
   }
   mRunningTimers.insert( iter, &timer );
}

void DoIP_TimerManager::stopTimer( DoIP_TimerBase& timer, bool f_startGlobalTimer )
{
   DIA_TR_SCOPE();
   DIA_TR_VRB( "timer=%p '%s' isRunning=%u listSz=%u", &timer, timer.getName(), timer.isRunning(), static_cast<uint32_t>( mRunningTimers.size() ) );

   if( timer.isRunning() )
   {
      auto iter = std::find( mRunningTimers.begin(), mRunningTimers.end(), &timer );

      if( iter != mRunningTimers.end() )
      {
         DIA_TR_VRB( "timer=%p '%s': erase!", &timer, timer.getName() );
         DIA_TR_VRB( "list.size()=%u", static_cast<uint32_t>( mRunningTimers.size() ) );
         mRunningTimers.erase( iter );
      }
      else
      {
         DIA_TR_VRB( "timer=%p '%s' not found!", &timer, timer.getName() );
      }
   }

   DIA_TR_VRB( "list.size()=%u", static_cast<uint32_t>( mRunningTimers.size() ) );

   if( f_startGlobalTimer )
   {
      startGlobalTimer();
   }
}

uint64_t DoIP_TimerManager::now()
{
   struct timespec spec;

   (void) clock_gettime( CLOCK_MONOTONIC, &spec );

   uint64_t ms { static_cast<uint64_t>( spec.tv_sec * m_SECONDS_TO_MILLISECONDS_FACTOR + spec.tv_nsec / m_MILLISECONDS_TO_NANOSECONDS_FACTOR ) }; // Convert nanoseconds to milliseconds

   DIA_TR_VRB( "now=%llu", ms );

   return ms;
}

void DoIP_TimerManager::vCallbackFn( void* arg )
{
   DIA_TR_VRB( "arg=%p", arg );
   DoIP_TimerManager* pThis { static_cast<DoIP_TimerManager*>( arg ) };

   if( nullptr != pThis )
   {
      pThis->m_eventThread.post( pThis->mEventHandleExpiredTimers );
   }
}

void DoIP_TimerManager::onEvent( EventHandleExpiredTimers& /*evt */ )
{
   DoIP_LockScope lock( mLock ); // lock DoIP, no other actions in parallel

   handleExpiredTimers();
}

void DoIP_TimerManager::handleExpiredTimers()
{
   DIA_TR_SCOPE();
   m_MsNext = 0U;
   uint64_t msNow { now() };

   DIA_TR_VRB( "START msNow=%llu", msNow );

   while( !mRunningTimers.empty() )
   {
      auto iter = mRunningTimers.begin();

      if( nullptr == *iter )
      {
         DIA_TR_WRN( "*iter is nullptr. It will be deleted from the list" );
         mRunningTimers.erase( iter );
         continue;
      }
      DoIP_TimerBase& curTimer { *( *iter ) };
      DIA_TR_VRB( "timer=%p '%s' m_MsEnd=%llu", &curTimer, curTimer.getName(), curTimer.m_MsEnd );

      if( curTimer.m_MsEnd > msNow )
      {
         // queue is sorted, all following timers are still pending empty
         break;
      }
      uint64_t oldMsEnd = curTimer.m_MsEnd;

      curTimer.m_MsEnd = 0U; // mark timer as expired
      DIA_TR_VRB( "timer=%p '%s': call execute()", &curTimer, curTimer.getName() );

      curTimer.execute();
      DIA_TR_VRB( "timer=%p '%s': execute() DONE", &curTimer, curTimer.getName() );
      auto iter2 = std::find( mRunningTimers.begin(), mRunningTimers.end(), &curTimer );

      if( iter2 != mRunningTimers.end() )
      {
         DIA_TR_VRB( "timer still there" );

         // check has not  been deleted
         if( 0U == curTimer.m_MsEnd )
         {
            DIA_TR_VRB( "timer not restarted m_MsPeriod=%u", curTimer.m_MsPeriod );
            // timer has not been restarted, remove it from list
            mRunningTimers.erase( iter2 );

            if( 0U != curTimer.m_MsPeriod )
            {
               // timer is periodic, reinsert with new value to list
               curTimer.m_MsEnd = oldMsEnd + curTimer.m_MsPeriod;
               DIA_TR_VRB( "timer=%p '%s': retrigger:m_MsEnd=%llu", &curTimer, curTimer.getName(), curTimer.m_MsEnd );
               queueTimer( curTimer );
            }
            else
            {
               DIA_TR_VRB( "timer=%p '%s': erase!", &curTimer, curTimer.getName() );
            }
         }
         else
         {
            DIA_TR_VRB( "timer=%p '%s': was restarted by user", &curTimer, curTimer.getName() );
         }
      }
   }
   startGlobalTimer();
}

void DoIP_TimerManager::startGlobalTimer()
{
   DIA_TR_VRB( "m_MsNext=%llu", m_MsNext );
   auto iter = mRunningTimers.begin();

   if( iter == mRunningTimers.end() )
   {
      DIA_TR_VRB( "queue empty" );
      m_MsNext = 0U;
      setGlobalTimer( 0U );
   }
   else if( nullptr == *iter )
   {
      DIA_TR_WRN( "*iter is nullptr" );
      // do nothing
   }
   else
   {
      // since queue is sorted, first timer is the first that will fire
      DoIP_TimerBase& nextTimer { *( *iter ) };

      // get duration until timeout
      int64_t diff = static_cast<int64_t>( nextTimer.m_MsEnd ) - static_cast<int64_t>( now() );
      DIA_TR_VRB( "nextTimer.m_MsEnd=%llu diff=%lli", nextTimer.m_MsEnd, diff );

      if( diff <= 0 )
      {
         // next timer has already expired
         m_MsNext = nextTimer.m_MsEnd;
         setGlobalTimer( 1U );
      }
      else
      {
         m_MsNext = nextTimer.m_MsEnd;
         setGlobalTimer( static_cast<uint64_t>( diff ) );
      }
   }
}

void DoIP_TimerManager::setGlobalTimer( uint64_t ms )
{
   DIA_TR_VRB( "ms=%llu", ms );

   if( nullptr != mOsTimer )
   {
      if( ms > 0xFFFFFFFF )
      {
         DIA_TR_WRN( "ms exceeds size of 32bit" );
      }
      mOsTimer->setTimeMs( static_cast<uint32_t>( ms ) );
   }
   else
   {
      DIA_TR_VRB( "no osTimer" );
   }
}

} // namespace doip

} // namespace dia
