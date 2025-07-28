/*!
 * \file       dia_ResponseOnEventTimer.cpp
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

#include "dia_ResponseOnEventTimer.h"

#include <dia_LockScope.h>
#include <dia_ITimerListener.h>

namespace dia {

namespace roe {

//------------------------------------------------------------------------------

tDiaResult ResponseOnEventTimer::setup( uint32_t f_tickRate, bool f_bAutoStartAndStop )
{
   DIA_TR_SCOPE();

   m_msTickRate        = f_tickRate;
   m_bAutoStartAndStop = f_bAutoStartAndStop;

   const tDiaResult result { ukernel::Timer::createTimer() };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to create the timer!" );
   }

   return result;
}

tDiaResult ResponseOnEventTimer::tearDown()
{
   tDiaResult result { stopTimer() };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to stop the timer!" );
   }

   result = ukernel::Timer::deleteTimer();

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to delete the timer!" );
   }

   return result;
}

//------------------------------------------------------------------------------

tDiaResult ResponseOnEventTimer::startTimer()
{
   DIA_TR_SCOPE();

   if( 0U == m_msTickRate )
   {
      DIA_TR_ERR( "Invalid tick rate!" );

      return DIA_FAILED;
   }

   if( true == m_bStarted.exchange( true, std::memory_order_acq_rel ) )
   {
      DIA_TR_WRN( "Timer already started!" );

      return DIA_E_ALREADY_STARTED;
   }

   const tDiaResult result { setTime( m_msTickRate, m_msTickRate ) };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to set time!" );
      m_bStarted.store( false, std::memory_order_release );

      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

tDiaResult ResponseOnEventTimer::stopTimer()
{
   DIA_TR_SCOPE();

   if( false == m_bStarted.exchange( false, std::memory_order_acq_rel ) )
   {
      DIA_TR_WRN( "Timer already stopped!" );

      return DIA_SUCCESS;
   }

   const tDiaResult result { setTime( 0U, 0U ) };

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "Failed to set time!" );
      m_bStarted.store( true, std::memory_order_release );

      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 37, check_max_control_nesting_depth, "legacy code, to be further analyzed, see PWI #38183", true);
tDiaResult ResponseOnEventTimer::addTimerListener( ukernel::ITimerListener* f_pListener )
{
   DIA_TR_SCOPE();

   if( nullptr == f_pListener )
   {
      DIA_TR_ERR( "Invalid listener pointer!" );

      return DIA_E_INVALID_POINTER;
   }

   if( true == m_bAutoStartAndStop )
   {   // critical section
      ukernel::LockScope oLock { m_syncObj };

      // if we are about to add the first listener, we start the timer
      if( true == m_listenerRepository.empty() )
      {
         const tDiaResult result { startTimer() };

         if( ( DIA_SUCCESS != result ) && ( DIA_E_ALREADY_STARTED != result ) )
         {
            DIA_TR_ERR( "Failed to start the timer" );

            return DIA_FAILED;
         }
         // add the listener in the same critical section
         m_listenerRepository.push_back( f_pListener );

         DIA_TR_INF( "Successfully started the timer!" );

         return DIA_SUCCESS;
      }
   }

   return ukernel::Timer::addTimerListener( f_pListener );
}

// RULECHECKER_comment(1, 33, check_max_control_nesting_depth, "legacy code, to be further analyzed, see PWI #38183", true);
tDiaResult ResponseOnEventTimer::removeTimerListener( const ukernel::ITimerListener* f_pListener )
{
   DIA_TR_SCOPE();

   if( nullptr == f_pListener )
   {
      DIA_TR_ERR( "Invalid listener pointer!" );

      return DIA_E_INVALID_POINTER;
   }

   if( true == m_bAutoStartAndStop )
   {  // critical section
      ukernel::LockScope oLock { m_syncObj };

      // if we are about to remove the last listener, we stop the timer
      if( ( 1U == m_listenerRepository.size() ) && ( f_pListener == *m_listenerRepository.begin() ) )
      {
         const tDiaResult result { stopTimer() };

         if( DIA_SUCCESS != result )
         {
            DIA_TR_ERR( "Failed to stop the timer" );

            return DIA_FAILED;
         }

         DIA_TR_INF( "Successfully stopped the timer!" );
      }
   }

   return ukernel::Timer::removeTimerListener( f_pListener );
}

//------------------------------------------------------------------------------

} //roe

} //dia
