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

#include "dia_MockRoutineCtrlManager.h"
#include <dia_RoutineCtrlManager.h>

namespace dia {

namespace routines {

bool
MockRoutineCtrlManager::preventSingletonCreation = false;

bool
MockRoutineCtrlManager::useMockSingleton = true;

DIA_IMPL_SINGLETON( MockRoutineCtrlManager )

//-----------------------------------------------------------------------------

RoutineCtrlManager* UTgetInstanceOfRoutineControlManager()
{
   if( MockRoutineCtrlManager::useMockSingleton )
   {
      return (MockRoutineCtrlManager::preventSingletonCreation) ? 0 : MockRoutineCtrlManager::getInstance();
   }

   return RoutineCtrlManager::getInstance();
}

//-----------------------------------------------------------------------------

void UTreleaseInstanceOfRoutineControlManager()
{
   if( MockRoutineCtrlManager::useMockSingleton )
   {
      MockRoutineCtrlManager::deleteInstance();
   }
   else
   {
      RoutineCtrlManager::deleteInstance();
   }
}

} // namespace routines

} // namespace dia
