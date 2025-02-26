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
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_ROUTINE_CONTROL_TIMER__
#define __INCLUDED_DIA_ROUTINE_CONTROL_TIMER__

#include <dia_core.h>
#include <dia_routines.h>
#include <dia_Timer.h>
#include <list>

namespace dia {

namespace routines {

constexpr uint32_t DIA_C_U32_UDS_RTCTRL_TIMER_DEFAULT_TIMEOUT   = 1000U;  // timeout value in milliseconds
constexpr uint32_t DIA_C_U32_UDS_RTCTRL_TIMER_DEFAULT_CYCLETIME = 1000U;  // timeout value in milliseconds

class RoutineCtrlTimerClient;

////////////////////////////////////////////////////////////////////////////////
//
//
//
////////////////////////////////////////////////////////////////////////////////

class RoutineCtrlTimer
   : protected ukernel::Timer
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( RoutineCtrlTimer );

public:
   //! start the timer
   tDiaResult start(
      uint32_t timeoutValue = DIA_C_U32_UDS_RTCTRL_TIMER_DEFAULT_TIMEOUT,
      uint32_t cycleValue   = DIA_C_U32_UDS_RTCTRL_TIMER_DEFAULT_CYCLETIME
      );

   //! stop the timer
   tDiaResult stop() override;

   //! check if the timer is running
   bool bIsRunning() const;

   //! add a timer client
   virtual tDiaResult addTimerClient( std::shared_ptr<RoutineCtrlTimerClient> pClient );

   //! remove a timer client
   virtual tDiaResult removeTimerClient( std::shared_ptr<RoutineCtrlTimerClient> pClient );

   //! internal callback function called by the OSAL timer
   void vOnAlarm() override;

protected:
   //! default constructor
   RoutineCtrlTimer();

   //! class destructor
   ~RoutineCtrlTimer() override;

   //! setup (create objects,...)
   tDiaResult setup();

   //! tear down (destroy objects,...)
   tDiaResult tearDown();

protected:
   //! flag to indicate if the timer was already set up
   bool mIsSetup;
   //! flag to indicate if the timer is active or not
   bool mbIsActive;
   //! list of timer clients
   std::list<std::shared_ptr<RoutineCtrlTimerClient>> mClientRep;
};

///////////////////////////////////////////////////////////////////////////////
//
// Factory Methods
//
///////////////////////////////////////////////////////////////////////////////

//! Factory method for creating the singleton timer object
RoutineCtrlTimer* getInstanceOfRoutineCtrlTimer();

//! Factory method for destroying the singleton factory object
void releaseInstanceOfRoutineCtrlTimer();

using t_RoutineCtrlTimerFP = RoutineCtrlTimer * ( * ) ();
using t_voidFP             = void ( * ) ();
extern t_RoutineCtrlTimerFP g_getInstanceOfRoutineCtrlTimerFP;
extern t_voidFP             g_releaseInstanceOfRoutineCtrlTimerFP;
extern void setRoutineCtrlTimerFunctionPointers
(
   t_RoutineCtrlTimerFP getInstanceOfRoutineCtrlTimer,
   t_voidFP             releaseInstanceOfRoutineCtrlTimer
);

} // namespace routines

} // namespace dia
#endif /* __INCLUDED_DIA_ROUTINE_CONTROL_TIMER__ */
