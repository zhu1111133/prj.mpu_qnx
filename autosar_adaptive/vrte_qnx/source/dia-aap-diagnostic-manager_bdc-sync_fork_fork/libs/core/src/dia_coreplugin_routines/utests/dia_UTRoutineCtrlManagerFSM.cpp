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
 * \copyright  (c) 2016-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
#include <dia_RoutineCtrlManagerFSM.cpp>
#else
#include <dia_RoutineCtrlManagerFSM.h>
#endif

#include <dia_core.h>
#include <dia_Logger.h>

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

using namespace ::testing;

namespace dia {

namespace routines {

namespace dia_RoutineCtrlManagerFSM {

constexpr uint16_t DIA_FSM_ACTION_ADD_ROUTINE { 0x01 };
constexpr uint16_t DIA_FSM_ACTION_COLLECT_ROUTINES { 0x02 };
constexpr uint16_t DIA_FSM_ACTION_HANDLE_TIMEOUT { 0x03 };
constexpr uint16_t DIA_FSM_ACTION_REMOVE_ROUTINE { 0x04 };
constexpr uint16_t DIA_FSM_ACTION_RESET { 0x05 };
constexpr uint16_t DIA_FSM_ACTION_STOP_NEXT_ROUTINE { 0x06 };
constexpr uint16_t DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE { 0x07 };
constexpr uint16_t DIA_FSM_ACTION_START_ROUTINE { 0x08 };
constexpr uint16_t DIA_FSM_ACTION_STOP_ROUTINE { 0x09 };
constexpr uint16_t DIA_FSM_ACTION_RESET_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED { 0x0A };
constexpr uint16_t DIA_FSM_ACTION_INFORM_LISTENERS { 0x0B };
constexpr uint16_t DIA_FSM_ACTION_ROUTINE_UPDATE { 0x0C };
constexpr uint16_t DIA_FSM_ACTION_HANDLE_TIMER_EXPIRED { 0x0D };
constexpr uint16_t DIA_FSM_ACTION_INIT { 0x0E };
constexpr uint16_t DIA_FSM_ACTION_HANDLE_ROUTINE_CANCELED { 0x0F };

constexpr uint16_t DIA_FSM_GUARD_CURRENT_TO_BE_REMOVED_ROUTINES_EMPTY { 0x10 };
constexpr uint16_t DIA_FSM_GUARD_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED { 0x11 };


#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
/// Subclass of the abstract dia_RoutineCtrlManagerFSM::FsmState class.
class FsmRoutineCtrlManagerStateDerived
   : public dia_RoutineCtrlManagerFSM::FsmState
{
};


class FsmRoutineCtrlManagerBehaviourMock
   : public dia_RoutineCtrlManagerFSM::FsmBehaviour
{
public:
   MOCK_METHOD( void, vFsmAddRoutine, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmCollectRoutines, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmHandleTimeout, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmRemoveRoutine, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmReset, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStopNextRoutine, ( void* ), ( override ) );

   MOCK_METHOD( bool, bFsmIsNoRoutineActive, ( void* ), ( override ) );
};
#endif

class dia_UTRoutineCtrlManagerFSM
   : public ::testing::Test,
     protected FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions
   void vFsmAddRoutine( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_ACTION_ADD_ROUTINE;
   }

   void vFsmCollectRoutines( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_ACTION_COLLECT_ROUTINES;
   }

   void vFsmHandleTimeout( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_ACTION_HANDLE_TIMEOUT;
   }

   void vFsmRemoveRoutine( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_ACTION_REMOVE_ROUTINE;
   }

   void vFsmReset( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_ACTION_RESET;
   }

   void vFsmStopNextRoutine( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_ACTION_STOP_NEXT_ROUTINE;
   }

   void vFsmStartRoutine( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_ACTION_START_ROUTINE;
   }

   void vFsmStopRoutine( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_ACTION_STOP_ROUTINE;
   }

   void vFsmResetCurrentToBeStartedRoutineDelayed( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_ACTION_RESET_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED;
   }

   void vFsmInformListener( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_ACTION_INFORM_LISTENERS;
   }

   void vFsmRoutineUpdate( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_ACTION_ROUTINE_UPDATE;
   }

   void vFsmHandleTimerExpired( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_ACTION_HANDLE_TIMER_EXPIRED;
   }

   void vFsmInit( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_ACTION_INIT;
   }

   void vFsmHandleRoutineCanceled( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_ACTION_HANDLE_ROUTINE_CANCELED;
   }

   // FSM guards
   bool bFsmIsNoRoutineActive( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE;

      return mIsNoRoutineActive;
   }

   bool bFsmCurrentToBeRemovedRoutinesEmpty( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_GUARD_CURRENT_TO_BE_REMOVED_ROUTINES_EMPTY;

      return mCurrentToBeRemovedRoutinesEmpty;
   }

   bool bFsmCurrentToBeStartedRoutineDelayed( void* ) override
   {
      mCallbackSequence[m_top++] = DIA_FSM_GUARD_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED;

      return mCurrentToBeStartedRoutineDelayed;
   }

   void setCallback();

   void resetToInitialState();
   void setState_ActiveIdle();
   void setState_TerminateRoutines();

protected:
   Fsm* m_fsm_p;

   int m_top;
   int mCallbackSequence[100U];

   bool mIsNoRoutineActive { false };
   bool mCurrentToBeRemovedRoutinesEmpty { false };
   bool mCurrentToBeStartedRoutineDelayed { false };
};

//-----------------------------------------------------------------------------

void dia_UTRoutineCtrlManagerFSM::SetUp( void )
{
   // create the state machine object
   m_top = 0;

   Fsm::createFSM( &m_fsm_p, this );

   m_fsm_p->setOnProcessEventCallback( nullptr );
   m_fsm_p->setOnDeferEventCallback( nullptr );
   m_fsm_p->setOnTriggerEventCallback( nullptr );

   mIsNoRoutineActive                = false;
   mCurrentToBeRemovedRoutinesEmpty  = true;
   mCurrentToBeStartedRoutineDelayed = false;
}

//-----------------------------------------------------------------------------

void dia_UTRoutineCtrlManagerFSM::setCallback()
{
   // install trace callbacks
   m_fsm_p->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "dia_UTRoutineCtrlManagerFSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_fsm_p->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "dia_UTRoutineCtrlManagerFSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_fsm_p->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "dia_UTRoutineCtrlManagerFSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
}

//-----------------------------------------------------------------------------

void dia_UTRoutineCtrlManagerFSM::TearDown( void )
{
   // create the state machine object
   delete m_fsm_p;
   m_fsm_p = nullptr;
}

//-----------------------------------------------------------------------------

void dia_UTRoutineCtrlManagerFSM::resetToInitialState()
{
   mIsNoRoutineActive = true;
   m_fsm_p->acceptEvent( evIdle, nullptr );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTRoutineCtrlManagerFSM::setState_ActiveIdle()
{
   resetToInitialState();
   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   m_fsm_p->acceptEvent( evRoutineUpdate, nullptr );
   EXPECT_STREQ( "ActiveIdle", m_fsm_p->getStateName() );
   m_top = 0;
}

//-----------------------------------------------------------------------------

void dia_UTRoutineCtrlManagerFSM::setState_TerminateRoutines()
{
   resetToInitialState();

   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   m_fsm_p->acceptEvent( evRoutineUpdate, nullptr );
   m_fsm_p->acceptEvent( evTerminateAllRoutines, nullptr );
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );
   m_top = 0;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, InitialState )
{
   EXPECT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evUnknown_InState_Idle )
{
   m_top = 0;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( evUnknown, nullptr );
   EXPECT_EQ( 0, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evCheckRoutines_InState_Idle )
{
   m_top = 0;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( evCheckRoutines, nullptr );
   EXPECT_EQ( 0, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineDeactivated_InState_TerminateRoutines )
{
   setState_TerminateRoutines();
   m_top = 0;
   m_fsm_p->acceptEvent( evRoutineDeactivated, nullptr );
   ASSERT_EQ( 6, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_REMOVE_ROUTINE, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE, mCallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_REMOVED_ROUTINES_EMPTY, mCallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED, mCallbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT, mCallbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[5U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evTimeout_InState_Idle )
{
   m_top = 0;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( evTimeout, nullptr );
   EXPECT_EQ( 2, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evIdle_InState_ActiveIdle )
{
   setState_ActiveIdle();

   m_top = 0;
   EXPECT_STREQ( "ActiveIdle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( evIdle, nullptr );
   EXPECT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evCheckRoutines_InState_TerminateRoutines_NoRoutinesActive )
{
   setState_TerminateRoutines();

   mIsNoRoutineActive                = true;
   mCurrentToBeRemovedRoutinesEmpty  = true;
   mCurrentToBeStartedRoutineDelayed = false;

   m_top = 0;
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( evCheckRoutines, nullptr );
   EXPECT_EQ( 5, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_REMOVED_ROUTINES_EMPTY, mCallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED, mCallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT, mCallbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[4U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evCheckRoutines_InState_TerminateRoutines_RoutinesActive )
{
   setState_TerminateRoutines();

   mIsNoRoutineActive = false;

   m_top = 0;
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( evCheckRoutines, nullptr );
   EXPECT_EQ( 2, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_NEXT_ROUTINE, mCallbackSequence[1U] );
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evNoRoutineActive_InState_TerminateRoutines )
{
   setState_TerminateRoutines();

   m_top = 0;
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( evNoRoutineActive, nullptr );
   EXPECT_EQ( 4, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_REMOVED_ROUTINES_EMPTY, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED, mCallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT, mCallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[3U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineActivated_InState_ActiveIdle )
{
   setState_ActiveIdle();

   m_top = 0;
   EXPECT_STREQ( "ActiveIdle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( evRoutineActivated, nullptr );
   EXPECT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_ADD_ROUTINE, mCallbackSequence[0U] );
   EXPECT_STREQ( "ActiveIdle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineDeactivated_InState_TerminateRoutines_RoutinesActive )
{
   setState_TerminateRoutines();

   mIsNoRoutineActive = false;

   m_top = 0;
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( evRoutineDeactivated, nullptr );
   ASSERT_EQ( 3, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_REMOVE_ROUTINE, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NO_ROUTINE_ACTIVE, mCallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_NEXT_ROUTINE, mCallbackSequence[2U] );
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evTerminateAllRoutines_InState_ActiveIdle )
{
   setState_ActiveIdle();

   m_top = 0;
   EXPECT_STREQ( "ActiveIdle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( evTerminateAllRoutines, nullptr );
   EXPECT_EQ( 2, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_COLLECT_ROUTINES, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_NEXT_ROUTINE, mCallbackSequence[1U] );
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evTimeout_InState_ActiveIdle )
{
   setState_ActiveIdle();

   m_top = 0;
   EXPECT_STREQ( "ActiveIdle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( evTimeout, nullptr );
   EXPECT_EQ( 2, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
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

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, call_setOnDeferEventCallback )
{
   setCallback();
   m_fsm_p->setOnDeferEventCallback( nullptr );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, createFSM_nullptrParameters )
{
   EXPECT_FALSE( dia_RoutineCtrlManagerFSM::Fsm::createFSM( nullptr, nullptr ) );
}

// ------------------------------------------------------------------------------------------------

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
// Test several functions of fsmBody
TEST_F( dia_UTRoutineCtrlManagerFSM, fsmBody_severalFunctions )
{
   FsmRoutineCtrlManagerBehaviourMock behaviour;

   dia_RoutineCtrlManagerFSM::FsmBody body( &behaviour );

   EXPECT_EQ( nullptr, body.getStateName() );
   body.reset(); // for coverage call

   dia_RoutineCtrlManagerFSM::FsmEvent event;
   void**                              arg { nullptr };

   EXPECT_FALSE( body.getEvent( event, arg ) );

   EXPECT_TRUE( body.addEvent( event, arg ) );

   dia_RoutineCtrlManagerFSM::IdleState fsmState;

   body.setState( &fsmState );

   // No event available yet
   body.processEvents();

   // Add an unknown event to process
   ASSERT_TRUE( body.addEvent( dia_RoutineCtrlManagerFSM::FsmEvent::evUnknown, nullptr ) );
   body.processEvents();

   ASSERT_TRUE( body.addEvent( dia_RoutineCtrlManagerFSM::FsmEvent::evUnknown, nullptr ) );
   // for coverage in processEvents set nullptr state
   body.setState( nullptr );
   body.processEvents();
}

// ------------------------------------------------------------------------------------------------

// Test some events on dia_RoutineCtrlManagerFSM::FsmState
TEST_F( dia_UTRoutineCtrlManagerFSM, callEvents_fsmState )
{
   FsmRoutineCtrlManagerBehaviourMock behaviour;

   dia_RoutineCtrlManagerFSM::FsmBody body( &behaviour );

   FsmRoutineCtrlManagerStateDerived fsmState;

   ASSERT_STREQ( fsmState.getStateName(), "" );
   ASSERT_EQ( fsmState.getParent(), nullptr );
   ASSERT_NO_THROW( fsmState.exit( body, behaviour, nullptr ) );
   ASSERT_NO_THROW( fsmState.reset() );
}
#endif

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, startRoutineInStateIdle )
{
   m_top = 0;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   EXPECT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_START_ROUTINE, mCallbackSequence[0U] );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, startRoutineInStateActiveIdle )
{
   setState_ActiveIdle();

   m_top = 0;
   EXPECT_STREQ( "ActiveIdle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   EXPECT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_START_ROUTINE, mCallbackSequence[0U] );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, stopRoutineInStateActiveIdle )
{
   setState_ActiveIdle();

   m_top = 0;
   EXPECT_STREQ( "ActiveIdle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( evStopRoutine, nullptr );
   EXPECT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_ROUTINE, mCallbackSequence[0U] );
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evInformListenerInStateIdle )
{
   m_top = 0;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( evInformListener, nullptr );
   EXPECT_EQ( 2, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_INFORM_LISTENERS, mCallbackSequence[1U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evInformListenerInStateIdle_CurrentToBeStartedRoutineDelayed )
{
   mCurrentToBeStartedRoutineDelayed = true;
   m_top = 0;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( evInformListener, nullptr );
   EXPECT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED, mCallbackSequence[0U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evInformListenerInStateActiveIdle )
{
   setState_ActiveIdle();

   m_top = 0;
   EXPECT_STREQ( "ActiveIdle", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( evInformListener, nullptr );
   EXPECT_EQ( 2, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_INFORM_LISTENERS, mCallbackSequence[1U] );
   EXPECT_STREQ( "ActiveIdle", m_fsm_p->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evInformListenerInStateActiveIdle_CurrentToBeStartedRoutineDelayed )
{
   setState_ActiveIdle();

   mCurrentToBeStartedRoutineDelayed = true;
   m_top = 0;
   EXPECT_STREQ( "ActiveIdle", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( evInformListener, nullptr );
   EXPECT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED, mCallbackSequence[0U] );
   EXPECT_STREQ( "ActiveIdle", m_fsm_p->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineUpdateInStateIdle )
{
   m_top = 0;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( evRoutineUpdate, nullptr );
   EXPECT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_ROUTINE_UPDATE, mCallbackSequence[0U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineUpdateInStateActiveIdle )
{
   setState_ActiveIdle();

   m_top = 0;
   EXPECT_STREQ( "ActiveIdle", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( evRoutineUpdate, nullptr );
   EXPECT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_ROUTINE_UPDATE, mCallbackSequence[0U] );
   EXPECT_STREQ( "ActiveIdle", m_fsm_p->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTRoutineCtrlManagerFSM, evNoRoutineActiveInStateTerminateRoutines )
{
   setState_TerminateRoutines();

   m_top = 0;

   mCurrentToBeRemovedRoutinesEmpty  = true;
   mCurrentToBeStartedRoutineDelayed = true;

   m_fsm_p->acceptEvent( evNoRoutineActive, nullptr );
   ASSERT_EQ( 4, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_REMOVED_ROUTINES_EMPTY, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED, mCallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED, mCallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_ROUTINE, mCallbackSequence[3U] );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evTimerExpiredInStateTerminateRoutines )
{
   setState_TerminateRoutines();

   m_top = 0;
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( evTimerExpired, nullptr );
   ASSERT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMER_EXPIRED, mCallbackSequence[0U] );
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evIdleInStateTerminateRoutines )
{
   setState_TerminateRoutines();

   m_top = 0;
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( evIdle, nullptr );
   ASSERT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evInformListenerInStateTerminateRoutinesStartRoutineNotDelayed )
{
   setState_TerminateRoutines();

   m_top = 0;
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );

   mCurrentToBeStartedRoutineDelayed = false;

   m_fsm_p->acceptEvent( evInformListener, nullptr );
   ASSERT_EQ( 2, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_INFORM_LISTENERS, mCallbackSequence[1U] );
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evInformListenerInStateTerminateRoutinesStartRoutineDelayed )
{
   setState_TerminateRoutines();

   m_top = 0;
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );

   mCurrentToBeStartedRoutineDelayed = true;

   m_fsm_p->acceptEvent( evInformListener, nullptr );
   ASSERT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED, mCallbackSequence[0U] );
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineUpdateInStateTerminateRoutines )
{
   setState_TerminateRoutines();

   m_top = 0;
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( evRoutineUpdate, nullptr );
   ASSERT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_ROUTINE_UPDATE, mCallbackSequence[0U] );
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evStartRoutineInStateTerminateRoutines )
{
   setState_TerminateRoutines();

   m_top = 0;
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   ASSERT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_START_ROUTINE, mCallbackSequence[0U] );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evTimeoutInStateTerminateRoutines )
{
   setState_TerminateRoutines();

   m_top = 0;
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( evTimeout, nullptr );
   ASSERT_EQ( 2, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineCanceledInStateStartRoutine )
{
   resetToInitialState();

   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );

   m_top = 0;
   m_fsm_p->acceptEvent( evRoutineCanceled, nullptr );
   ASSERT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ROUTINE_CANCELED, mCallbackSequence[0U] );
   EXPECT_STREQ( "ActiveIdle", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evIdleInStateStartRoutine )
{
   resetToInitialState();
   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
   m_top = 0;

   m_fsm_p->acceptEvent( evIdle, nullptr );
   ASSERT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evInformListenerInStateStartRoutine )
{
   resetToInitialState();
   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
   m_top = 0;

   m_fsm_p->acceptEvent( evInformListener, nullptr );
   ASSERT_EQ( 2, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_INFORM_LISTENERS, mCallbackSequence[1U] );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evInformListenerInStateStartRoutine_CurrentToBeStartedRoutineDelayed )
{
   resetToInitialState();
   mCurrentToBeStartedRoutineDelayed = true;
   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
   m_top = 0;

   m_fsm_p->acceptEvent( evInformListener, nullptr );
   ASSERT_EQ( 1, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_CURRENT_TO_BE_STARTED_ROUTINE_DELAYED, mCallbackSequence[0U] );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evTimeoutInStateStartRoutine )
{
   resetToInitialState();
   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
   m_top = 0;

   m_fsm_p->acceptEvent( evTimeout, nullptr );
   ASSERT_EQ( 2, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evTerminateAllRoutinesInStateStartRoutine )
{
   setCallback();
   resetToInitialState();
   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
   m_top = 0;

   m_fsm_p->acceptEvent( evTerminateAllRoutines, nullptr );
   ASSERT_EQ( 0, m_top ); // event will be deferred

   m_fsm_p->acceptEvent( evRoutineUpdate, nullptr );
   ASSERT_EQ( 3, m_top ); // event will be deferred
   EXPECT_EQ( DIA_FSM_ACTION_ROUTINE_UPDATE, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_COLLECT_ROUTINES, mCallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_NEXT_ROUTINE, mCallbackSequence[2U] );
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evTimeoutInStateStartRoutine_DeferredEventPresent )
{
   resetToInitialState();
   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
   m_top = 0;

   m_fsm_p->acceptEvent( evTerminateAllRoutines, nullptr );
   ASSERT_EQ( 0, m_top ); // event will be deferred

   m_fsm_p->acceptEvent( evTimeout, nullptr );
   ASSERT_EQ( 2, m_top ); // event will be deferred
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evRoutineCanceledInStateStartRoutine_DeferredEventPresent )
{
   resetToInitialState();
   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
   m_top = 0;

   m_fsm_p->acceptEvent( evTerminateAllRoutines, nullptr );
   ASSERT_EQ( 0, m_top ); // event will be deferred

   m_fsm_p->acceptEvent( evRoutineCanceled, nullptr );
   EXPECT_EQ( 3, m_top ); // event will be deferred
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ROUTINE_CANCELED, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_COLLECT_ROUTINES, mCallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_NEXT_ROUTINE, mCallbackSequence[2U] );
   EXPECT_STREQ( "TerminateRoutines", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evIdleInStateStartRoutine_DeferredEventPresent )
{
   resetToInitialState();
   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
   m_top = 0;

   m_fsm_p->acceptEvent( evTerminateAllRoutines, nullptr );
   ASSERT_EQ( 0, m_top ); // event will be deferred

   m_fsm_p->acceptEvent( evIdle, nullptr );
   EXPECT_EQ( 1, m_top ); // event will be deferred
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evStartRoutineInStateStartRoutine )
{
   resetToInitialState();
   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
   m_top = 0;

   m_fsm_p->acceptEvent( evStartRoutine, nullptr );
   ASSERT_EQ( 0, m_top ); // event will be deferred

   m_fsm_p->acceptEvent( evRoutineUpdate, nullptr );
   ASSERT_EQ( 2, m_top ); // event will be deferred
   EXPECT_EQ( DIA_FSM_ACTION_ROUTINE_UPDATE, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_ROUTINE, mCallbackSequence[1U] );
   EXPECT_STREQ( "StartRoutine", m_fsm_p->getStateName() );
}

TEST_F( dia_UTRoutineCtrlManagerFSM, evTerminateAllRoutinesInStateIdle )
{
   resetToInitialState();
   m_top = 0;

   m_fsm_p->acceptEvent( evTerminateAllRoutines, nullptr );
   ASSERT_EQ( 0, m_top ); // event will be deferred

   m_fsm_p->acceptEvent( evTerminateAllRoutines, nullptr );
   ASSERT_EQ( 0, m_top );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTRoutineCtrlManagerFSM, resetFsm )
{
   m_fsm_p->reset();
}

DIA_IMPL_TRACE_CONTEXT( "dia_RoutineCtrlManagerFSM" )

} // namespace dia_RoutineCtrlManagerFSM

} // namespace routines

} // namespace dia
