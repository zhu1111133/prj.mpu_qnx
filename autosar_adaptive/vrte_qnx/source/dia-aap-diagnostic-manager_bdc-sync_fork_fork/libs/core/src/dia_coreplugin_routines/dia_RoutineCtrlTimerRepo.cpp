/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include <dia_RoutineCtrlTimerRepo.h>

// C++ standard library headers

namespace dia {

namespace routines {

tDiaResult TimerRepository::addTimer( std::shared_ptr<Routine> f_routine_sp )
{
   DIA_TR_SCOPE();

   if( !m_factory_sp )
   {
      DIA_TR_ERR( "Timer factory not set" );

      return DIA_E_INVALID_POINTER;
   }

   std::shared_ptr<ukernel::Timer> timer_sp { m_factory_sp->create() };

   if( !timer_sp )
   {
      DIA_TR_ERR( "Failed to create timer" );

      return DIA_E_INVALID_POINTER;
   }

   tDiaResult retValue { timer_sp->createTimer() };

   if( DIA_SUCCESS == retValue )
   {
      m_repository.insert( std::make_pair( timer_sp->getID(), std::make_pair( timer_sp, f_routine_sp ) ) );
   }
   else
   {
      DIA_TR_ERR( "Failed to create timer" );
   }

   return retValue;
}

tDiaResult TimerRepository::addTimerListener( std::shared_ptr<Routine> f_routine_sp, ukernel::ITimerListener* f_listener_p )
{
   DIA_TR_SCOPE();
   auto timer_sp { getTimer( f_routine_sp ) };

   if( timer_sp )
   {
      return timer_sp->addTimerListener( f_listener_p );
   }

   return DIA_E_NOT_FOUND;
}

tDiaResult TimerRepository::removeTimerListener( std::shared_ptr<Routine> f_routine_sp, ukernel::ITimerListener const* f_listener_p )
{
   DIA_TR_SCOPE();
   auto timer_sp { getTimer( f_routine_sp ) };

   if( timer_sp )
   {
      return timer_sp->removeTimerListener( f_listener_p );
   }

   return DIA_E_NOT_FOUND;
}

void TimerRepository::tearDown()
{
   DIA_TR_SCOPE();

   // stop all timers
   for(auto& pair : m_repository)
   {
      if( pair.second.first )
      {
         pair.second.first->stop();
      }
   }

   // delete all timers
   m_repository.clear();
}

tDiaResult TimerRepository::removeTimer( std::shared_ptr<Routine> f_routine_sp )
{
   DIA_TR_SCOPE();
   auto it { std::find_if( m_repository.begin(), m_repository.end(),
                           [&f_routine_sp](const auto& pair)
            {
               return pair.second.second == f_routine_sp;
            } ) };

   if( ( m_repository.end() != it ) && it->second.first )
   {
      // Stop the timer before removing it
      it->second.first->stop();
      m_repository.erase( it );

      return DIA_SUCCESS;
   }

   return DIA_E_NOT_FOUND;
}

tDiaResult TimerRepository::removeTimer( uint32_t f_timerId )
{
   DIA_TR_SCOPE();

   if( m_repository.erase( f_timerId ) > 0U )
   {
      return DIA_SUCCESS;
   }

   return DIA_E_NOT_FOUND;
}

std::shared_ptr<Routine> TimerRepository::getRoutine( uint32_t f_timerId )
{
   DIA_TR_SCOPE();
   auto it { m_repository.find( f_timerId ) };

   if( m_repository.end() != it )
   {
      return it->second.second;
   }

   return nullptr;
}

std::shared_ptr<ukernel::Timer> TimerRepository::getTimer( uint32_t f_timerId )
{
   DIA_TR_SCOPE();
   auto it { m_repository.find( f_timerId ) };

   if( m_repository.end() != it )
   {
      return it->second.first;
   }

   return nullptr;
}

std::shared_ptr<ukernel::Timer> TimerRepository::getTimer( std::shared_ptr<Routine> f_routine_sp )
{
   DIA_TR_SCOPE();
   auto it { std::find_if( m_repository.begin(), m_repository.end(),
                           [&f_routine_sp](const auto& pair)
            {
               return pair.second.second == f_routine_sp;
            } ) };

   if( m_repository.end() != it )
   {
      return it->second.first;
   }

   return nullptr;
}

tDiaResult TimerRepository::startTimer( std::shared_ptr<Routine> f_routine_sp, uint32_t f_msec, uint32_t f_msecInterval )
{
   DIA_TR_SCOPE();
   auto timer_sp { getTimer( f_routine_sp ) };

   if( timer_sp )
   {
      return timer_sp->setTime( f_msec, f_msecInterval );
   }

   return DIA_E_NOT_FOUND;
}

tDiaResult TimerRepository::stopTimer( uint32_t f_timerId )
{
   DIA_TR_SCOPE();
   auto timer_sp { getTimer( f_timerId ) };

   if( timer_sp )
   {
      return timer_sp->stop();
   }

   return DIA_E_NOT_FOUND;
}

tDiaResult TimerRepository::stopTimer( std::shared_ptr<Routine> f_routine_sp )
{
   DIA_TR_SCOPE();
   auto timer_sp { getTimer( f_routine_sp ) };

   if( timer_sp )
   {
      return timer_sp->stop();
   }

   return DIA_E_NOT_FOUND;
}

} // namespace routines

} // namespace dia
