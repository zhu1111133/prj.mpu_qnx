/*!
 * \file       dia_ResponseOnEventTimer.h
 *
 * \brief      ROE Schedulers Timer class
 *
 * \details    ROE Schedulers Timer class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_ROE_TIMER_H_INCLUDED
#define DIA_COREPLUGIN_ROE_TIMER_H_INCLUDED

#include <atomic>

#include <dia_Timer.h>

namespace dia {

namespace roe {

class ResponseOnEventTimer
   : protected ukernel::Timer
{
public:
   ResponseOnEventTimer()
      : ukernel::Timer()
   {
   }

   //! setup the timer
   virtual tDiaResult setup( uint32_t f_tickRate, bool f_bAutoStartAndStop );

   //! tearDown the timer
   virtual tDiaResult tearDown();

   //! add a new Listener to the timer
   tDiaResult addTimerListener( ukernel::ITimerListener* f_pListener ) override;

   //! add a new Listener to the timer
   tDiaResult removeTimerListener( const ukernel::ITimerListener* f_pListener )  override;

   //! start the timer
   virtual tDiaResult startTimer();

   //! stop the timer
   virtual tDiaResult stopTimer();

   //! is the timer started
   inline bool isStarted() const
   {
      return m_bStarted.load( std::memory_order_acquire );
   }

   //! is the auto start and auto stop flag on
   inline bool isAutoStartAndStop() const
   {
      return m_bAutoStartAndStop;
   }

private:
   uint32_t          m_msTickRate { 0U };           //!< timer elapsed interval in milliseconds
   std::atomic<bool> m_bStarted { false };          //!< is the timer started (atomic flag)
   bool              m_bAutoStartAndStop { false }; //!< should the timer start/stop when adding/removing the first/last listener
};

} //roe

} //dia

#endif