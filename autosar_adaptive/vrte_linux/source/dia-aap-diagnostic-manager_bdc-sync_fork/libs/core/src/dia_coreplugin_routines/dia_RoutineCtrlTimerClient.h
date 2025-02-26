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
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_ROUTINE_CONTROL_TIMER_CLIENT__
#define __INCLUDED_DIA_ROUTINE_CONTROL_TIMER_CLIENT__

#include <dia_core.h>

namespace dia {

namespace routines {

class RoutineCtrlTimerClient
{
public:
   //! method called by the timer after a timer tick (resolution 1s)
   virtual tDiaResult onTimerTickRoutineCtrl( void ) = 0;

protected:
   //! class destructor
   virtual ~RoutineCtrlTimerClient()
   {
   }
};

} // namespace routines

} // namespace dia
#endif /* __INCLUDED_DIA_ROUTINE_CONTROL_TIMER_CLIENT__ */
