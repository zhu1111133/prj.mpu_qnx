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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_RoutineCtrlTimer.h>
#include <dia_MockRoutineCtrlTimer.h>

#include <dia_RoutineCtrlManager.h>
#include <dia_MockRoutineCtrlManager.h>

namespace dia {

namespace routines {

/*
 * Initialize all function pointers for mocked classes of ukernel here
 */
void initializeMocks_routines()
{
   // initialize mock of RoutineCtrlTimer
   setRoutineCtrlTimerFunctionPointers
   (
      UTgetInstanceOfRoutineCtrlTimer,
      UTreleaseInstanceOfRoutineCtrlTimer
   );

   // initialize mock of RoutineManager
   setRoutineCtrlManagerFunctionPointers
   (
      MockRoutineCtrlManager::getInstanceGeneric,
      MockRoutineCtrlManager::releaseInstanceGeneric
   );
}

} // namespace routines

} // namespace dia
