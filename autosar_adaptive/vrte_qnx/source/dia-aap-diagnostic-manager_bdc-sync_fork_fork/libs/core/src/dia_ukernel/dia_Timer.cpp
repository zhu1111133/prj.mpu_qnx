/*!
 * \file
 *
 * \brief      Platform specific implementation of a timer resource
 *
 * \details    Platform specific implementation of a timer resource
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_ConfigurationManager.h>
#include <dia_Timer.h>
#include <dia_ITimerListener.h>
#include <dia_LockScope.h>
#include <dia_ThreadMonitor.h>
#include <dia_StringComposer.h>
#include <dia_Thread.h>

// 3rd library headers

// C++ standard library headers
#include <list>
#include <unistd.h>
#include <ctime>
#include <cerrno>

#if defined ( __QNXNTO__ )
   #include <sys/siginfo.h>
#else
   #include <csignal>
#endif

namespace dia {

namespace ukernel {

//! initialization of static member variable
uint32_t Timer::m_serial { 0U };

// ----------------------------------------------------------------------------

Timer::Timer()
   : m_id( m_serial++ ),
     m_syncObj( std::string( "Timer_" + std::to_string( static_cast<int>( m_id ) ) + "_LK" ) )
{
   m_name = std::string( "Timer_" + std::to_string( static_cast<int>( m_id ) ) );

   // Try to overwrite default thread prio and scheduler policy by values from ConfigItem
   //  - if no values are provided we will use default values defined for all threads
   auto const threadInfo_ConfigItem { dia::ukernel::queryConfigurationItem( { "uCore", "Thread" } ) };

   if( nullptr != threadInfo_ConfigItem )
   {
      threadInfo_ConfigItem->getAttributeByID( "Priority", m_ThreadPrio );
      DIA_TR_INF( "Timer Thread Priority  == %d", m_ThreadPrio );
      threadInfo_ConfigItem->getAttributeByID( "Scheduler", m_ThreadSched );
      DIA_TR_INF( "Timer Thread Scheduler == %d", m_ThreadSched );
   }
}

// ----------------------------------------------------------------------------

void Timer::vTimerThreadFunc( union sigval f_SigVal )
{
   Timer* pObj { static_cast<ukernel::Timer*>( f_SigVal.sival_ptr ) };

   if( nullptr != pObj )
   {
      pObj->vOnAlarm();
   }
   else
   {
      DIA_TR_ERR( "timer pObj points to nullptr" );
   }
}

// ----------------------------------------------------------------------------

void Timer::vOnAlarm()
{
   DIA_TR_SCOPE();

   if( !m_isTimerThreadRegistered )
   {
      (void) ukernel::registerThread( m_name );
      m_isTimerThreadRegistered = true;
   }

   ukernel::LockScope oLock( m_syncObj );

   std::list<ITimerListener*> notificationList { m_listenerRepository };

   std::list<ITimerListener*>::iterator listIter { notificationList.begin() };

   for( ; listIter != notificationList.end(); ++listIter )
   {
      if( nullptr != ( *listIter ) )
      {
         ( *listIter )->vOnTimerElapsed( static_cast<TimerID>( m_id ) );
      }
   }
}

// ----------------------------------------------------------------------------

tDiaResult Timer::deleteTimer()
{
   DIA_TR_SCOPE();

   if( m_isTimerValid )
   {
      DIA_TR_INF( "Timer will now be deleted." );
      auto timerDeleteResult = timer_delete( m_timerHandle );

      if( timerDeleteResult == -1 )
      {
         DIA_TR_INF( "Error occurred during delete" );
         handleTimerDeleteError();

         return DIA_FAILED;
      }
      m_timerHandle  = 0;
      m_isTimerValid = false;
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult Timer::createTimer()
{
   /*
    * Set the sigevent structure to cause the signal to be
    * delivered by creating a new thread.
    */
   struct sigevent se;

   se.sigev_notify          = SIGEV_THREAD;
   se.sigev_value.sival_ptr = this;
   se.sigev_notify_function = vTimerThreadFunc;

   ukernel::ThreadAttributes threadAttrs;

   threadAttrs.setScheduler( m_ThreadSched );
   threadAttrs.setPriority( m_ThreadPrio );    // Note that the priority range is dependent on the scheduler. Therefore the scheduler is set first.
   threadAttrs.setStackSize( 12U * 4096U );
   pthread_attr_t* threadAttr = new pthread_attr_t;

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

   auto timerCreateResult = timer_create( CLOCK_MONOTONIC, &se, &m_timerHandle );
   DIA_TR_INF( "m_timerHandle = %d ", m_timerHandle );

   if( timerCreateResult == -1 )
   {
      handleTimerCreateError();

      return DIA_FAILED;
   }
   else
   {
      m_isTimerValid = true;
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

struct itimerspec Timer::convertToTimerSpec( uint64_t const f_Msec, uint64_t const f_MsecInterval )
{
   struct itimerspec returnValue {};

   fillTimeSpec( returnValue.it_value, f_Msec );
   fillTimeSpec( returnValue.it_interval, f_MsecInterval );

   return returnValue;
}

// ----------------------------------------------------------------------------

void Timer::fillTimeSpec( struct timespec& f_TimeValue, uint64_t const f_Msec )
{
   f_TimeValue.tv_sec  = f_Msec / m_SECONDS_TO_MILLISECONDS_FACTOR;
   f_TimeValue.tv_nsec = ( f_Msec % m_SECONDS_TO_MILLISECONDS_FACTOR ) * m_MILLISECONDS_TO_NANOSECONDS_FACTOR;
}

// ----------------------------------------------------------------------------

uint64_t Timer::timeSpecToMs( timespec const& f_Spec )
{
   static constexpr uint64_t m_MILLISECONDS_TO_NANOSECONDS_FACTOR { 1000000U };
   static constexpr uint64_t m_SECONDS_TO_MILLISECONDS_FACTOR { 1000U };
   uint64_t                  ms { f_Spec.tv_sec * m_SECONDS_TO_MILLISECONDS_FACTOR + f_Spec.tv_nsec / m_MILLISECONDS_TO_NANOSECONDS_FACTOR }; // Convert nanoseconds to milliseconds

   return ms;
}

// ----------------------------------------------------------------------------

uint64_t Timer::getClockMs()
{
   struct timespec spec {};

   clock_gettime( CLOCK_MONOTONIC, &spec );

   return timeSpecToMs( spec );
}

// ----------------------------------------------------------------------------

tDiaResult Timer::setTime( uint32_t f_Msec, uint32_t f_MsecInterval )
{
   tDiaResult returnValue { DIA_SUCCESS };

   if( m_isTimerValid )
   {
      struct itimerspec const currentTimerSpecification { convertToTimerSpec( f_Msec, f_MsecInterval ) };
      auto const timerSetTimeResult = timer_settime( m_timerHandle, 0, &currentTimerSpecification, nullptr );

      if( timerSetTimeResult == -1 )
      {
         handleTimerSetTimeError();
         returnValue = DIA_FAILED;
      }
   }
   else
   {
      returnValue = DIA_FAILED;
   }

   return returnValue;
}

// ----------------------------------------------------------------------------

bool Timer::isArmed() const
{
   bool bIsArmed { false };

   if( m_isTimerValid )
   {
      struct itimerspec currentTimerSpecification {};
      ( void ) memset( &currentTimerSpecification, 0, sizeof( struct itimerspec ) );

      auto const timerGetTimeResult = timer_gettime( m_timerHandle, &currentTimerSpecification );

      if( -1 != timerGetTimeResult )
      {
         bIsArmed = ( ( 0 != currentTimerSpecification.it_value.tv_sec ) || ( 0 != currentTimerSpecification.it_value.tv_nsec ) );
      }
   }

   return bIsArmed;
}

// ----------------------------------------------------------------------------

void Timer::handleTimerCreateError() const
{
   switch( errno )
   {
      case EAGAIN:
         DIA_TR_ERR( "Temporary error during kernel allocation of timer structures" );
         break;

      case EINVAL:
         DIA_TR_ERR( "Invalid parameter passed" );
         break;

      case ENOMEM:
         DIA_TR_ERR( "Could not allocate memory." );
         break;

      default:
         DIA_TR_ERR( "Unknown exception occurred in timer creation" );
         break;
   }
}

// ----------------------------------------------------------------------------

void Timer::handleTimerSetTimeError() const
{
   switch( errno )
   {
      case EFAULT:
         DIA_TR_ERR( "Invalid internal data passed" );
         break;

      case EINVAL:
         DIA_TR_ERR( "Invalid timer " );
         break;

      default:
         DIA_TR_ERR( "Unknown exception occurred in setting the timer value" );
         break;
   }
}

// ----------------------------------------------------------------------------

void Timer::handleTimerDeleteError() const
{
   switch( errno )
   {
      case EINVAL:
         DIA_TR_ERR( "Invalid timer" );
         break;

      default:
         DIA_TR_ERR( "Unknown exception occurred in stopping the timer" );
         break;
   }
}

// ----------------------------------------------------------------------------

tDiaResult Timer::addTimerListener( ITimerListener* pListener )
{
   DIA_TR_SCOPE();

   ukernel::LockScope oLock( m_syncObj );

   tDiaResult retCode { DIA_FAILED };

   if( pListener != nullptr )
   {
      std::list<ITimerListener*>::iterator listIter { m_listenerRepository.begin() };

      for( ; listIter != m_listenerRepository.end(); ++listIter )
      {
         if( ( *listIter ) == pListener )
         {
            break;
         }
      }

      if( listIter == m_listenerRepository.end() )
      {
         m_listenerRepository.push_back( pListener );
         retCode = DIA_SUCCESS;
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult Timer::removeTimerListener( const ITimerListener* f_pListener )
{
   DIA_TR_SCOPE();

   ukernel::LockScope oLock( m_syncObj );

   tDiaResult retCode { DIA_FAILED };

   for( auto listIter = m_listenerRepository.begin(); listIter != m_listenerRepository.end(); ++listIter )
   {
      if( ( *listIter ) == f_pListener )
      {
         m_listenerRepository.erase( listIter );
         retCode = DIA_SUCCESS;
         break;
      }
   }

   return retCode;
}

// ----------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
