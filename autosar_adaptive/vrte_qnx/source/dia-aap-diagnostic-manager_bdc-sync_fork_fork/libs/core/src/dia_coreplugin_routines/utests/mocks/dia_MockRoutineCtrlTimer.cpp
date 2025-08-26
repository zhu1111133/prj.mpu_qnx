/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines_UT
 *
 * \copyright  (c) 2014 Robert Bosch GmbH. All rights reserved.
 */
#include <limits.h>

#include "dia_MockRoutineCtrlTimer.h"
#include <dia_RoutineCtrlTimer.h>

namespace dia {

namespace routines {

bool
MockRoutineCtrlTimer::preventSingletonCreation = false;

bool
MockRoutineCtrlTimer::useMockSingleton = true;

DIA_IMPL_SINGLETON( MockRoutineCtrlTimer )

//-----------------------------------------------------------------------------

RoutineCtrlTimer* UTgetInstanceOfRoutineCtrlTimer()
{
   if( MockRoutineCtrlTimer::useMockSingleton )
   {
      return (MockRoutineCtrlTimer::preventSingletonCreation) ? 0 : MockRoutineCtrlTimer::getInstance();
   }

   return RoutineCtrlTimer::getInstance();
}

//-----------------------------------------------------------------------------

void UTreleaseInstanceOfRoutineCtrlTimer()
{
   if( MockRoutineCtrlTimer::useMockSingleton )
   {
      MockRoutineCtrlTimer::deleteInstance();
   }
   else
   {
      RoutineCtrlTimer::deleteInstance();
   }
}

} // namespace routines

} // namespace dia
