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
#ifndef DIA_UCORE_TIMER_H_INCLUDED
#define DIA_UCORE_TIMER_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_Lock.h>

// 3rd library headers

// C++ standard library headers
#include <time.h>
#include <list>
#if defined ( __QNXNTO__ )
   #include <sys/siginfo.h>
#else
   #include <signal.h>
#endif

namespace dia {

namespace ukernel {

class ITimerListener;

class Timer
{
public:
   //! class constructor
   Timer();

   //! class destructor
   virtual ~Timer() noexcept = default;

   virtual tDiaResult deleteTimer();
   virtual tDiaResult createTimer();
   virtual tDiaResult setTime( uint32_t f_Msec, uint32_t f_MsecInterval );

   //! add a new Listener to the timer
   virtual tDiaResult addTimerListener( ITimerListener* f_pListener );

   //! add a new Listener to the timer
   virtual tDiaResult removeTimerListener( ITimerListener const* f_pListener );

   //! retrieve the unique timer ID generated from mSerial
   virtual uint32_t getID() const
   {
      return m_id;
   }

   //! callback function that is called when the timer is elapsed
   virtual void vOnAlarm();

   //! check if the timer is armed(running)
   virtual bool isArmed() const;

   static void vTimerThreadFunc( union sigval f_SigVal );

   //! return itimerspec where value is filled with f_Msec and interval is filled with f_MsecInterval
   static struct itimerspec convertToTimerSpec( uint64_t const f_Msec, uint64_t const f_MsecInterval );

   //! fill f_TimeValue structure with time information in milliseconds f_Msec
   static void fillTimeSpec( struct timespec& f_TimeValue, uint64_t const f_Msec );

   //! convert timespec to milliseconds
   static uint64_t timeSpecToMs( timespec const& f_Spec );

   //! get now according to CLOCK_MONOTONIC in milliseconds
   static uint64_t getClockMs();

   virtual tDiaResult stop()
   {
      return setTime( 0U, 0U );
   }

   tDiaResult restart( uint32_t const f_value )
   {
      // setup the timer object
      if( DIA_SUCCESS == stop() )
      {
         return setTime( f_value, 0U );
      }
      else
      {
         DIA_TR_ERR( "stop timer failed" );
      }

      return DIA_FAILED;
   }

protected:
   void handleTimerCreateError() const;
   void handleTimerSetTimeError() const;
   void handleTimerDeleteError() const;

protected:
   //! unique name of the timer instance
   std::string m_name;
   //! ID generator
   static uint32_t m_serial;

   static constexpr uint32_t m_MILLISECONDS_TO_NANOSECONDS_FACTOR { 1000000U };
   static constexpr uint32_t m_SECONDS_TO_MILLISECONDS_FACTOR { 1000U };

   //! unique timer ID
   uint32_t              m_id;
   mutable ukernel::Lock m_syncObj;
   //! repository of registered listeners
   std::list<ITimerListener*> m_listenerRepository;
   //! flag to indicate whether the timer thread is already registered
   bool m_isTimerThreadRegistered { false };
   //! timer handle
   timer_t m_timerHandle { 0 };
   //! flag to indicate if the timer instance is valid
   bool m_isTimerValid { false };

   int32_t m_ThreadPrio { DIA_DEFAULT_THREAD_PRIORITY };    //!< Priority  which shall be used for thread creation step (can be overwritten via ConfigItem)
   int32_t m_ThreadSched { DIA_DEFAULT_THREAD_SCHEDULER };  //!< Scheduler which shall be used for thread creation step (can be overwritten via ConfigItem)
};

// for backward compatibility
typedef uint32_t TimerID;

constexpr uint32_t DIA_EN_TIMER_UNKNOWN = 0U;

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_TIMER_H_INCLUDED
