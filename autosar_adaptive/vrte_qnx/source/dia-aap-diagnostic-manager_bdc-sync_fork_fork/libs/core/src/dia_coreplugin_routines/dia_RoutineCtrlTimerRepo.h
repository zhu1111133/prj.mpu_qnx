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
#ifndef DIA_COREPLUGINROUTINES_DIA_ROUTINE_CTRL_TIMER_REPO_H_INCLUDED
#define DIA_COREPLUGINROUTINES_DIA_ROUTINE_CTRL_TIMER_REPO_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_routines.h>
#include <dia_Routine.h>
#include <dia_Timer.h>
#include <dia_ITimerFactory.h>

// C++ standard library headers
#include <algorithm>

namespace dia {

namespace routines {

class TimerRepository
{
public:

   //! class constructor
   TimerRepository( std::shared_ptr<ukernel::ITimerFactory> f_factory )
      : m_factory_sp( f_factory )
   {
   }

   // class destructor
   ~TimerRepository()
   {
      tearDown();
   }

   //! add a timer to the repository
   tDiaResult addTimer( std::shared_ptr<Routine> f_routine_sp );

   //! remove the timer from the repository which is specified by the routine
   tDiaResult removeTimer( std::shared_ptr<Routine> f_routine_sp );

   //! add timer listener to the timer which is specified by the routine
   tDiaResult addTimerListener( std::shared_ptr<Routine> f_routine_sp, ukernel::ITimerListener* f_listener_p );

   //! remove timer listener from the timer which is specified by the routine
   tDiaResult removeTimerListener( std::shared_ptr<Routine> f_routine_sp, ukernel::ITimerListener const* f_listener_p );

   //! cleanup
   void tearDown();

   // remove the timer from the repository which is specified by the timerId
   tDiaResult removeTimer( uint32_t f_timerId );

   // get the timer from the timer repository which is specified by the timerId
   std::shared_ptr<ukernel::Timer> getTimer( uint32_t f_timerId );

   //! get the timer from the timer repository which is specified by the routine
   std::shared_ptr<ukernel::Timer> getTimer( std::shared_ptr<Routine> f_routine_sp );

   //! get the routine from the timer repository which is specified by the timerId
   std::shared_ptr<Routine> getRoutine( uint32_t f_timerId );

   //! start the timer which is specified by the routine
   tDiaResult startTimer( std::shared_ptr<Routine> f_routine_sp, uint32_t f_msec, uint32_t f_msecInterval = 0U );

   //! stop the timer which is specified by the timerId
   tDiaResult stopTimer( uint32_t f_timerId );

   //! stop the timer which is specified by the routine
   tDiaResult stopTimer( std::shared_ptr<Routine> f_routine_sp );

   //! get the size of the repository
   size_t getSize() const
   {
      return m_repository.size();
   }

private:
   //! the timer factory
   std::shared_ptr<ukernel::ITimerFactory> m_factory_sp;

   //! Timer-Repo <TimerId, <timer_sp, routine_sp>>
   std::map<uint32_t, std::pair<std::shared_ptr<ukernel::Timer>, std::shared_ptr<Routine>>> m_repository;
};

} // namespace routines

} // namespace dia

#endif // DIA_COREPLUGINROUTINES_DIA_ROUTINE_CTRL_TIMER_REPO_H_INCLUDED
