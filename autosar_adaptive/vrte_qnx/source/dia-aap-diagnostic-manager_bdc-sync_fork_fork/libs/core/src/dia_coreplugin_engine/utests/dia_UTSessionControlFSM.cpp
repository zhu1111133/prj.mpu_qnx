/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <dia_core.h>

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
#include <dia_SessionControlFSM.cpp>
#else
#include <dia_SessionControlFSM.h>
#endif

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

// C++ standard headers
#include <limits.h>

namespace dia {

namespace engine {

namespace dia_SessionControlFSM {

constexpr int DIA_FSM_ACTION_RESET                     = 0x01;
constexpr int DIA_FSM_ACTION_ENTER_SESSION             = 0x02;
constexpr int DIA_FSM_ACTION_SET_ACTIVE_SESSION        = 0x03;
constexpr int DIA_FSM_ACTION_NOTIFY_SESSION_CHANGE     = 0x04;
constexpr int DIA_FSM_ACTION_SET_LAST_SESSION          = 0x05;
constexpr int DIA_FSM_ACTION_LEAVE_SESSION             = 0x06;
constexpr int DIA_FSM_GUARD_IS_SESSION_CHANGE_REQUIRED = 0x07;


#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
/// Subclass of the abstract dia_SessionControlFSM::FsmState class.
class FsmSessionControlStateDerived
   : public dia_SessionControlFSM::FsmState
{
};

class FsmSessionControlBehaviourMock
   : public dia_SessionControlFSM::FsmBehaviour
{
public:
   MOCK_METHOD( void, vFsmEnterSession, ( void* ) );
   MOCK_METHOD( void, vFsmLeaveSession, ( void* ) );
   MOCK_METHOD( void, vFsmNotifySessionChange, ( void* ) );
   MOCK_METHOD( void, vFsmReset, ( void* ) );
   MOCK_METHOD( void, vFsmSetActiveSession, ( void* ) );
   MOCK_METHOD( void, vFsmSetLastSession, ( void* ) );

   MOCK_METHOD( bool, bIsSessionChangeRequired, ( void* ) );
};
#endif

class dia_UnitTestSessionControlFSM
   : public ::testing::Test,
     public FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions
   virtual void vFsmReset( void* pArg );
   virtual void vFsmEnterSession( void* pArg );
   virtual void vFsmSetActiveSession( void* pArg );
   virtual void vFsmNotifySessionChange( void* pArg );
   virtual void vFsmSetLastSession( void* pArg );
   virtual void vFsmLeaveSession( void* pArg );

   // FSM guards
   virtual bool bIsSessionChangeRequired( void* pArg );

   void resetToInitialState( void );
   void setState_EnteringSession( void );
   void setState_SessionActive( void );
   void setState_LeavingSession( void );

protected:
   dia_SessionControlFSM::Fsm* mpFSM;

   int mTop;
   int mCallbackSequence[100];

   bool mIsSessionChangeRequired;
};

//-----------------------------------------------------------------------------

void dia_UnitTestSessionControlFSM::vFsmReset( void* /*pArg*/ )
{
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_RESET;
}

//-----------------------------------------------------------------------------

void dia_UnitTestSessionControlFSM::vFsmEnterSession( void* /*pArg*/ )
{
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_ENTER_SESSION;
}

//-----------------------------------------------------------------------------

void dia_UnitTestSessionControlFSM::vFsmSetActiveSession( void* /*pArg*/ )
{
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_ACTIVE_SESSION;
}

//-----------------------------------------------------------------------------

void dia_UnitTestSessionControlFSM::vFsmNotifySessionChange( void* /*pArg*/ )
{
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_NOTIFY_SESSION_CHANGE;
}

//-----------------------------------------------------------------------------

void dia_UnitTestSessionControlFSM::vFsmSetLastSession( void* /*pArg*/ )
{
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_LAST_SESSION;
}

//-----------------------------------------------------------------------------

void dia_UnitTestSessionControlFSM::vFsmLeaveSession( void* /*pArg*/ )
{
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_LEAVE_SESSION;
}

//-----------------------------------------------------------------------------

bool dia_UnitTestSessionControlFSM::bIsSessionChangeRequired( void* /*pArg*/ )
{
   mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_SESSION_CHANGE_REQUIRED;

   return mIsSessionChangeRequired;
}

//-----------------------------------------------------------------------------

void dia_UnitTestSessionControlFSM::SetUp( void )
{
   // create the state machine object
   mTop = 0;
   dia_SessionControlFSM::Fsm::createFSM( &mpFSM, this );
   mIsSessionChangeRequired = false;
}

//-----------------------------------------------------------------------------

void dia_UnitTestSessionControlFSM::TearDown( void )
{
   // create the state machine object
   delete mpFSM;
   mpFSM = nullptr;
}

//-----------------------------------------------------------------------------

void dia_UnitTestSessionControlFSM::resetToInitialState( void )
{
   mIsSessionChangeRequired = false;
   mpFSM->acceptEvent( dia_SessionControlFSM::evTimeout, 0 );
   EXPECT_STREQ( "NoSessionActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UnitTestSessionControlFSM::setState_EnteringSession( void )
{
   resetToInitialState();
   mpFSM->acceptEvent( dia_SessionControlFSM::evChangeSession, 0 );
   EXPECT_STREQ( "EnteringSession", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UnitTestSessionControlFSM::setState_SessionActive( void )
{
   setState_EnteringSession();
   mpFSM->acceptEvent( dia_SessionControlFSM::evSessionActive, 0 );
   EXPECT_STREQ( "SessionActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UnitTestSessionControlFSM::setState_LeavingSession( void )
{
   setState_SessionActive();

   mIsSessionChangeRequired = true;

   mpFSM->acceptEvent( dia_SessionControlFSM::evChangeSession, 0 );
   EXPECT_STREQ( "LeavingSession", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, InitialState )
{
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NoSessionActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventTimeoutInState_NoSessionActive )
{
   mTop = 0;
   EXPECT_STREQ( "NoSessionActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_SessionControlFSM::evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NoSessionActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventChangeSessionInState_NoSessionActive )
{
   resetToInitialState();

   mTop = 0;
   mpFSM->acceptEvent( dia_SessionControlFSM::evChangeSession, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_ENTER_SESSION, mCallbackSequence[0] );
   EXPECT_STREQ( "EnteringSession", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UnitTestSessionControlFSM, createFsmWithNullptrBehaviour )
{
   dia_SessionControlFSM::Fsm* fsm_p { nullptr };

   EXPECT_FALSE( dia_SessionControlFSM::Fsm::createFSM( &fsm_p, nullptr ) );
   EXPECT_EQ( nullptr, fsm_p );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventSessionActiveInState_NoSessionActive )
{
   resetToInitialState();

   mTop = 0;
   mpFSM->acceptEvent( dia_SessionControlFSM::evSessionActive, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "NoSessionActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventSessionInactiveInState_NoSessionActive )
{
   resetToInitialState();

   mTop = 0;
   mpFSM->acceptEvent( dia_SessionControlFSM::evSessionInactive, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "NoSessionActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventChangeSessionInState_EnteringSession )
{
   setState_EnteringSession();

   mTop = 0;
   mpFSM->acceptEvent( dia_SessionControlFSM::evChangeSession, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnteringSession", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestSessionControlFSM, EventUnknownInState_EnteringSession )
{
   setState_EnteringSession();
   mTop = 0;
   mpFSM->acceptEvent( dia_SessionControlFSM::evUnknown, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnteringSession", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventSessionInactiveInState_EnteringSession )
{
   setState_EnteringSession();

   mTop = 0;
   mpFSM->acceptEvent( dia_SessionControlFSM::evSessionInactive, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnteringSession", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventTimeoutInState_EnteringSession )
{
   setState_EnteringSession();

   mTop = 0;
   mpFSM->acceptEvent( dia_SessionControlFSM::evTimeout, 0 );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NoSessionActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventSessionActiveInState_EnteringSession )
{
   setState_EnteringSession();

   mTop = 0;
   mpFSM->acceptEvent( dia_SessionControlFSM::evSessionActive, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ACTIVE_SESSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_NOTIFY_SESSION_CHANGE, mCallbackSequence[1] );
   EXPECT_STREQ( "SessionActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventSessionActiveInState_SessionActive )
{
   setState_SessionActive();

   mTop = 0;
   mpFSM->acceptEvent( dia_SessionControlFSM::evSessionActive, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SessionActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventSessionInactiveInState_SessionActive )
{
   setState_SessionActive();

   mTop = 0;
   mpFSM->acceptEvent( dia_SessionControlFSM::evSessionInactive, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SessionActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventTimeoutInState_SessionActive )
{
   setState_SessionActive();

   mTop = 0;
   mpFSM->acceptEvent( dia_SessionControlFSM::evTimeout, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SET_LAST_SESSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NoSessionActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventChangeSessionInState_SessionActive_SameSessionRequested )
{
   setState_SessionActive();

   mIsSessionChangeRequired = false;
   mTop                     = 0;

   // in this scenario we will perform an external self transition (exit and entry action will be called)
   mpFSM->acceptEvent( dia_SessionControlFSM::evChangeSession, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SESSION_CHANGE_REQUIRED, mCallbackSequence[0] ); // guard
   EXPECT_EQ( DIA_FSM_ACTION_SET_LAST_SESSION, mCallbackSequence[1] );          // exit
   EXPECT_EQ( DIA_FSM_ACTION_SET_ACTIVE_SESSION, mCallbackSequence[2] );        // entry 1
   EXPECT_EQ( DIA_FSM_ACTION_NOTIFY_SESSION_CHANGE, mCallbackSequence[3] );     // entry 2
   EXPECT_STREQ( "SessionActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventChangeSessionInState_SessionActive_OtherSessionRequested )
{
   setState_SessionActive();

   mIsSessionChangeRequired = true;
   mTop                     = 0;

   // in this scenario we will perform an external self transition (exit and entry action will be called)
   mpFSM->acceptEvent( dia_SessionControlFSM::evChangeSession, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SESSION_CHANGE_REQUIRED, mCallbackSequence[0] ); // guard
   EXPECT_EQ( DIA_FSM_ACTION_SET_LAST_SESSION, mCallbackSequence[1] );          // exit
   EXPECT_EQ( DIA_FSM_ACTION_LEAVE_SESSION, mCallbackSequence[2] );             // entry
   EXPECT_STREQ( "LeavingSession", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventTimeoutInState_LeavingSession )
{
   setState_LeavingSession();

   mTop = 0;

   // in this scenario we will perform an external self transition (exit and entry action will be called)
   mpFSM->acceptEvent( dia_SessionControlFSM::evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] ); // entry
   EXPECT_STREQ( "NoSessionActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventChangeSessionInState_LeavingSession )
{
   setState_LeavingSession();

   mTop = 0;

   // in this scenario we will perform an external self transition (exit and entry action will be called)
   mpFSM->acceptEvent( dia_SessionControlFSM::evChangeSession, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "LeavingSession", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventSessionActiveInState_LeavingSession )
{
   setState_LeavingSession();

   mTop = 0;

   // in this scenario we will perform an external self transition (exit and entry action will be called)
   mpFSM->acceptEvent( dia_SessionControlFSM::evSessionActive, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "LeavingSession", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UnitTestSessionControlFSM, EventSessionInactiveInState_LeavingSession )
{
   setState_LeavingSession();

   mTop = 0;

   // in this scenario we will perform an external self transition (exit and entry action will be called)
   mpFSM->acceptEvent( dia_SessionControlFSM::evSessionInactive, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_ENTER_SESSION, mCallbackSequence[0] ); // entry
   EXPECT_STREQ( "EnteringSession", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UnitTestSessionControlFSM, createFSM_nullptrParameters )
{
   EXPECT_FALSE( dia_SessionControlFSM::Fsm::createFSM( nullptr, nullptr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestSessionControlFSM, resetFsm )
{
   mpFSM->reset();
}

// ------------------------------------------------------------------------------------------------

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
// Test several functions of fsmBody
TEST_F( dia_UnitTestSessionControlFSM, fsmBody_severalFunctions )
{
   FsmSessionControlBehaviourMock behaviour;

   dia_SessionControlFSM::FsmBody body( &behaviour );

   EXPECT_EQ( nullptr, body.getStateName() );
   body.reset(); // for coverage call

   dia_SessionControlFSM::FsmEvent event;
   void**                          arg { nullptr };

   EXPECT_FALSE( body.getEvent( event, arg ) );

   EXPECT_TRUE( body.addEvent( event, arg ) );

   dia_SessionControlFSM::SessionActiveState fsmState;

   body.setState( &fsmState );

   // No event available yet
   body.processEvents();

   // Add an unknown event to process
   ASSERT_TRUE( body.addEvent( dia_SessionControlFSM::FsmEvent::evUnknown, nullptr ) );
   body.processEvents();

   ASSERT_TRUE( body.addEvent( dia_SessionControlFSM::FsmEvent::evUnknown, nullptr ) );
   // for coverage in processEvents set nullptr state
   body.setState( nullptr );
   body.processEvents();
}

// ------------------------------------------------------------------------------------------------

// Test some events on dia_SessionControlFSM::FsmState
TEST_F( dia_UnitTestSessionControlFSM, callEvents_fsmState )
{
   FsmSessionControlBehaviourMock behaviour;

   dia_SessionControlFSM::FsmBody body( &behaviour );

   FsmSessionControlStateDerived fsmState;

   ASSERT_STREQ( fsmState.getStateName(), "" );
   ASSERT_EQ( fsmState.getParent(), nullptr );
   ASSERT_NO_THROW( fsmState.exit( body, behaviour, nullptr ) );
   ASSERT_NO_THROW( fsmState.reset() );
}
#endif

} // namespace dia_SessionControlFSM

} // namespace engine

} // namespace dia
