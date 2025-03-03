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
 * \copyright  (c) 2016 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_RoutineCtrlManagerFSM.h>
#include <dia_core.h>

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>


using namespace ::testing;

namespace dia {

namespace routines {

namespace dia_RoutineCtrlManagerFSM {

#define DIA_FSM_ACTION_ADD_ROUTINE           0x01
#define DIA_FSM_ACTION_COLLECT_ROUTINES      0x02
#define DIA_FSM_ACTION_HANDLE_TIMEOUT        0x03
#define DIA_FSM_ACTION_REMOVE_ROUTINE        0x04
#define DIA_FSM_ACTION_RESET                 0x05
#define DIA_FSM_ACTION_STOP_NEXT_ROUTINE     0x06
#define DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE   0x07

class dia_UTRoutineCtrlManagerFSM
   : public ::testing::Test,
     protected FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions
   virtual void vFsmAddRoutine( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_ADD_ROUTINE;
   }

   virtual void vFsmCollectRoutines( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_COLLECT_ROUTINES;
   }

   virtual void vFsmHandleTimeout( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_TIMEOUT;
   }

   virtual void vFsmRemoveRoutine( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_REMOVE_ROUTINE;
   }

   virtual void vFsmReset( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_RESET;
   }

   virtual void vFsmStopNextRoutine( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_STOP_NEXT_ROUTINE;
   }

   // FSM guards
   virtual bool bFsmIsNoRoutineActive( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE;

      return mIsNoRoutineActive;
   }

   void resetToInitialState( void );
   void setState_ActiveIdle( void );
   void setState_TerminateRoutines( void );

protected:
   Fsm* mpFSM;

   int mTop;
   int mCallbackSequence[100];

   bool mIsNoRoutineActive;
};

//-----------------------------------------------------------------------------

void dia_UTRoutineCtrlManagerFSM::SetUp( void )
{
   // create the state machine object
   mTop = 0;

   Fsm::createFSM( &mpFSM, this );

   mIsNoRoutineActive = false;
}

//-----------------------------------------------------------------------------

void dia_UTRoutineCtrlManagerFSM::TearDown( void )
{
   // create the state machine object
   delete mpFSM;
   mpFSM = nullptr;
}

//-----------------------------------------------------------------------------

void dia_UTRoutineCtrlManagerFSM::resetToInitialState( void )
{
   mIsNoRoutineActive = true;
   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTRoutineCtrlManagerFSM::setState_ActiveIdle( void )
{
   resetToInitialState();
   mpFSM->acceptEvent( evRoutineActivated, 0 );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

void dia_UTRoutineCtrlManagerFSM::setState_TerminateRoutines( void )
{
   setState_ActiveIdle();

   mpFSM->acceptEvent( evTerminateAllRoutines, 0 );
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, InitialState )
{
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evUnknown_InState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evCheckRoutines_InState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evCheckRoutines, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evNoRoutineActive_InState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evNoRoutineActive, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineActivated_InState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evRoutineActivated, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_ADD_ROUTINE, mCallbackSequence[0] );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineActivated_AndDeactivated_InState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evRoutineActivated, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_ADD_ROUTINE, mCallbackSequence[0] );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evRoutineDeactivated, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_REMOVE_ROUTINE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE, mCallbackSequence[2] );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineDeactivated_InState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evRoutineDeactivated, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evTerminateAllRoutines_InState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evTerminateAllRoutines, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evTimeout_InState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evUnknown_InState_ActiveIdle )
{
   setState_ActiveIdle();

   mTop = 0;
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evIdle_InState_ActiveIdle )
{
   setState_ActiveIdle();

   mTop = 0;
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evCheckRoutines_InState_ActiveIdle_NoRoutinesActive )
{
   setState_ActiveIdle();

   mIsNoRoutineActive = true;

   mTop = 0;
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evCheckRoutines, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evCheckRoutines_InState_ActiveIdle_RoutinesActive )
{
   setState_ActiveIdle();

   mIsNoRoutineActive = false;

   mTop = 0;
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evCheckRoutines, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE, mCallbackSequence[0] );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evNoRoutineActive_InState_ActiveIdle )
{
   setState_ActiveIdle();

   mTop = 0;
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evNoRoutineActive, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineActivated_InState_ActiveIdle )
{
   setState_ActiveIdle();

   mTop = 0;
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evRoutineActivated, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_ADD_ROUTINE, mCallbackSequence[0] );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineDeactivated_InState_ActiveIdle_RoutinesActive )
{
   setState_ActiveIdle();

   mIsNoRoutineActive = false;

   mTop = 0;
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evRoutineDeactivated, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_REMOVE_ROUTINE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE, mCallbackSequence[1] );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evTerminateAllRoutines_InState_ActiveIdle )
{
   setState_ActiveIdle();

   mTop = 0;
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evTerminateAllRoutines, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_COLLECT_ROUTINES, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_NEXT_ROUTINE, mCallbackSequence[1] );
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evTimeout_InState_ActiveIdle )
{
   setState_ActiveIdle();

   mTop = 0;
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evUnknown_InState_TerminateRoutines )
{
   setState_TerminateRoutines();

   mTop = 0;
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
   mpFSM->acceptEvent( evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evCheckRoutines_InState_TerminateRoutines_NoRoutinesActive )
{
   setState_TerminateRoutines();

   mIsNoRoutineActive = true;

   mTop = 0;
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
   mpFSM->acceptEvent( evCheckRoutines, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evCheckRoutines_InState_TerminateRoutines_RoutinesActive )
{
   setState_TerminateRoutines();

   mIsNoRoutineActive = false;

   mTop = 0;
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
   mpFSM->acceptEvent( evCheckRoutines, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_NEXT_ROUTINE, mCallbackSequence[1] );
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evNoRoutineActive_InState_TerminateRoutines )
{
   setState_TerminateRoutines();

   mTop = 0;
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
   mpFSM->acceptEvent( evNoRoutineActive, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineActivated_InState_TerminateRoutines )
{
   setState_TerminateRoutines();

   mTop = 0;
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
   mpFSM->acceptEvent( evRoutineActivated, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineDeactivated_InState_TerminateRoutines_RoutinesActive )
{
   setState_TerminateRoutines();

   mIsNoRoutineActive = false;

   mTop = 0;
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
   mpFSM->acceptEvent( evRoutineDeactivated, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_REMOVE_ROUTINE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_NEXT_ROUTINE, mCallbackSequence[2] );
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineDeactivated_InState_TerminateRoutines_NoRoutinesActive )
{
   setState_TerminateRoutines();

   mIsNoRoutineActive = true;

   mTop = 0;
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
   mpFSM->acceptEvent( evRoutineDeactivated, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_REMOVE_ROUTINE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[2] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evTerminateAllRoutines_InState_TerminateRoutines )
{
   setState_TerminateRoutines();

   mTop = 0;
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
   mpFSM->acceptEvent( evTerminateAllRoutines, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evTimeout_InState_TerminateRoutines )
{
   setState_TerminateRoutines();

   mTop = 0;
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evIdle_InState_TerminateRoutines )
{
   setState_TerminateRoutines();

   mTop = 0;
   EXPECT_STREQ( "TerminateRoutines", mpFSM->getStateName() );
   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, getEventName )
{
   FsmEvent inputEvent;

   inputEvent = FsmEvent::evUnknown;
   EXPECT_STREQ( "evUnknown", getEventName( inputEvent ) );
   inputEvent = FsmEvent::evCheckRoutines;
   EXPECT_STREQ( "evCheckRoutines", getEventName( inputEvent ) );
   inputEvent = FsmEvent::evIdle;
   EXPECT_STREQ( "evIdle", getEventName( inputEvent ) );
   inputEvent = FsmEvent::evNoRoutineActive;
   EXPECT_STREQ( "evNoRoutineActive", getEventName( inputEvent ) );
   inputEvent = FsmEvent::evRoutineActivated;
   EXPECT_STREQ( "evRoutineActivated", getEventName( inputEvent ) );
   inputEvent = FsmEvent::evRoutineDeactivated;
   EXPECT_STREQ( "evRoutineDeactivated", getEventName( inputEvent ) );
   inputEvent = FsmEvent::evTerminateAllRoutines;
   EXPECT_STREQ( "evTerminateAllRoutines", getEventName( inputEvent ) );
   inputEvent = FsmEvent::evTimeout;
   EXPECT_STREQ( "evTimeout", getEventName( inputEvent ) );
}

} // namespace dia_RoutineCtrlManagerFSM

} // namespace routines

} // namespace dia
