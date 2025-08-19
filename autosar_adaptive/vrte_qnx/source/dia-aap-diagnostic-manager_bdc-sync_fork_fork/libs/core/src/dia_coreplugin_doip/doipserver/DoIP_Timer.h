/*!
 * \file
 *
 * \brief      Timer for DoIP
 *
 * \details    Timer-handling for DoIP. We have a list of timers.
 *             The central os-timer is always started with the duration until the
 *             next timer in list expires.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef _DOIP_TIMER_
#define _DOIP_TIMER_
#include <unistd.h>
#include <time.h>
#include <sys/types.h>

#if defined ( __QNXNTO__ )
   #include <sys/siginfo.h>
#else
   #include <signal.h>
#endif

#include "DoIP_ServerCfg.h"
#include "DoIP_Event.h"
#include <dia_core.h>

namespace dia {

namespace doip {

class DoIP_Lock;
class DoIP_TimerManager;

//! Implementation of operating system timer, basing on posix
//! DoIP can be provided with a derived class of DoIP_OsTimer
//! if needed as mock for unit-tests.
class DoIP_OsTimer
{
public:
   DoIP_OsTimer();

   virtual ~DoIP_OsTimer();

   virtual bool init( void (* callbackFn ) ( void* ), void* arg );
   virtual void setTimeMs( uint32_t ms );

private:

   static void vTimerThreadFunc( union sigval arg );

   bool    mTimerValid;
   timer_t m_timerHandle;
   void    (* mCallbackFn)( void* );
   void*   mArg;

   int32_t m_ThreadPrio { dia::DIA_DEFAULT_THREAD_PRIORITY };    //!< Priority  which shall be used for thread creation step (can be overwritten via ConfigItem)
   int32_t m_ThreadSched { dia::DIA_DEFAULT_THREAD_SCHEDULER };  //!< Scheduler which shall be used for thread creation step (can be overwritten via ConfigItem)
};

//! base-class for all timers
class DoIP_TimerBase
   : public ukernel::ObjectWithUID
{
   friend  class DoIP_TimerManager;

public:
   DoIP_TimerBase( std::string const& f_name, DoIP_TimerManager& f_timerManager );

   virtual ~DoIP_TimerBase();

   void start( uint32_t ms, uint32_t msPeriod = 0U );
   void stop();

   bool isRunning()
   {
      return 0U != m_Ms;
   }

   virtual void execute() = 0;

private:
   DoIP_TimerManager& getTimerManager();

   DoIP_TimerManager& m_TimerManager;
   uint32_t           m_Ms;           //!< duration until first timeout in milliseconds
   uint32_t           m_MsPeriod;     //!< period in milliseconds, 0 if one shot timer
   uint64_t           m_MsEnd;        //!< populated by friend timerManager
};

//! template from which all timer derive
//! on timeout the given object of class USR will be called with
//! usrObj->onEvent(EVT evt)
template<class USR, class EVT>
class DoIP_Timer
   :  public DoIP_TimerBase
{
public:
   DoIP_Timer( std::string const& f_name, DoIP_TimerManager& f_timerManager, USR& f_usr )
      : DoIP_TimerBase( f_name, f_timerManager ),
        mUsr( f_usr )
   {
   };
   void execute() override
   {
      mUsr.onEvent( mEvt );
   }

   void setEvent( EVT const& evt )
   {
      mEvt = evt;
   }

private:
   USR& mUsr;
   EVT  mEvt;
};

//! manages a list of all active in list mRunningTimers
class DoIP_TimerManager
{
public:
   class EventHandleExpiredTimers
   {
   };

   DoIP_TimerManager( DoIP_Lock& mLock, DoIP_EventThread& eventThread, DoIP_OsTimer* osTimer );

   virtual ~DoIP_TimerManager();

   DoIP_TimerManager( const DoIP_TimerManager& ) = delete;

   DoIP_TimerManager( DoIP_TimerManager&& ) = delete;

   DoIP_TimerManager& operator=( const DoIP_TimerManager& ) = delete;

   DoIP_TimerManager& operator=( DoIP_TimerManager&& ) = delete;

   //! queue the timer. start os-timer if os-timer is not running
   //! or if the timer needs an earlier timeout.
   void startTimer( DoIP_TimerBase& timer );

   void stopTimer( DoIP_TimerBase& timer, bool f_startGlobalTimer = true );

   uint64_t now();

   //! Event to handle execute the expired timers
   virtual void onEvent( EventHandleExpiredTimers& /*evt */ );


private:

   void queueTimer( DoIP_TimerBase& timer );
   static void vCallbackFn( void* arg );

   //! execute all timers that have expired:
   //! iterate to queue and execute timer if timer.msEnd<=now.
   void handleExpiredTimers();

   //! start the os-timer
   void startGlobalTimer();
   void setGlobalTimer( uint64_t ms );

   DoIP_Lock&                                              mLock;          //!< central lock to prevent other doip-thread from running when timeouts are processed
   DoIP_OsTimer*                                           mOsTimer;       //!< the os-timer
   DoIP_EventThread&                                       m_eventThread;  //!< timer events shall be executed in context of event-thread
   std::list<DoIP_TimerBase*>                              mRunningTimers; //!< list of active timers sorted by expiration time
   uint64_t                                                m_MsNext;       //!< system-time in ms when mOsTimer will expire.
   DoIP_Event<DoIP_TimerManager, EventHandleExpiredTimers> mEventHandleExpiredTimers;
};

} // namespace doip

} // namespace dia

#endif
