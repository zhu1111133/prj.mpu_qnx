/**
 * \file
 *
 * \brief      unit test for ContextManager FSM
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ukernel_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 *
 */
#include <dia_core.h>

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
#include <dia_ContextManagerFSM.cpp>
#else
#include <dia_ContextManagerFSM.h>
#endif

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

// C++ standard headers

using namespace ::testing;

namespace dia {

namespace ukernel {

//! FSM actions
constexpr uint16_t DIA_FSM_ACTION_INSTALL { 1U };
constexpr uint16_t DIA_FSM_ACTION_ACTIVATE { 2U };
constexpr uint16_t DIA_FSM_ACTION_DEACTIVATE { 3U };
constexpr uint16_t DIA_FSM_ACTION_DEINSTALL { 4U };
constexpr uint16_t DIA_FSM_ACTION_HANDLE_ERROR { 5U };
constexpr uint16_t DIA_FSM_ACTION_RESET_ERROR_CODE { 6U };

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
/// Subclass of the abstract dia_ContextManagerFSM::FsmState class.
class FsmContextManagerStateDerived
   : public dia_ContextManagerFSM::FsmState
{
};

class FsmContextManagerBehaviourMock
   : public dia_ContextManagerFSM::FsmBehaviour
{
public:
   MOCK_METHOD( void, vFsmActivate, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmDeactivate, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmDeinstall, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmHandleError, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmInstall, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmResetErrorCode, ( void* ), ( override ) );
};
#endif

class dia_UTContextManagerFSM
   : public ::testing::Test,
     public dia_ContextManagerFSM::FsmBehaviour
{
public:
   static void processEventCallback( const std::string& evName, const std::string& stateName )
   {
      DIA_TR_INF( "%s(%s)", evName, stateName );
   }

protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions

   void vFsmInstall( void* ) override
   {
      DIA_TR_SCOPE();
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INSTALL;
   }

   void vFsmActivate( void* ) override
   {
      DIA_TR_SCOPE();
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_ACTIVATE;
   }

   void vFsmDeactivate( void* ) override
   {
      DIA_TR_SCOPE();
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_DEACTIVATE;
   }

   void vFsmDeinstall( void* ) override
   {
      DIA_TR_SCOPE();
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_DEINSTALL;
   }

   void vFsmHandleError( void* ) override
   {
      DIA_TR_SCOPE();
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_ERROR;
   }

   void vFsmResetErrorCode( void* ) override
   {
      DIA_TR_SCOPE();
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_RESET_ERROR_CODE;
   }

   void setState_Install();
   void setState_Activate();
   void setState_Deactivate();
   void setState_Deinstall();

   void setOnProcessEventCallback( dia_ContextManagerFSM::Fsm::CbFsmEventInfo cbFunc )
   {
      ASSERT_EQ( nullptr, mpFSM );
      mpFSM->setOnProcessEventCallback( cbFunc );
   }

   void setOnDeferEventCallback( dia_ContextManagerFSM::Fsm::CbFsmEventInfo cbFunc )
   {
      ASSERT_EQ( nullptr, mpFSM );
      mpFSM->setOnDeferEventCallback( cbFunc );
   }

   void setOnTriggerEventCallback( dia_ContextManagerFSM::Fsm::CbFsmEventInfo cbFunc )
   {
      ASSERT_EQ( nullptr, mpFSM );
      mpFSM->setOnTriggerEventCallback( cbFunc );
   }

   void setCallback();

protected:
   std::unique_ptr<dia_ContextManagerFSM::Fsm> mpFSM { nullptr };

   uint16_t mTop;
   uint16_t mCallbackSequence[100];
};

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTContextManagerFSM::SetUp( void )
{
   mTop = 0U;

   // create the state machine object
   mpFSM = dia_ContextManagerFSM::Fsm::createFSM( this );

   if( nullptr == mpFSM )
   {
      DIA_TR_WRN( "### STATE MACHINE INITIALIZATION FAILED ###" );

      return;
   }
   ASSERT_NE( nullptr, mpFSM );
}

void dia_UTContextManagerFSM::setCallback()
{
   // install trace callbacks
   mpFSM->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "UTContextManagerFSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   mpFSM->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "UTContextManagerFSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   mpFSM->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "UTContextManagerFSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
}

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTContextManagerFSM::TearDown( void )
{
   // destroy the state machine object
   mpFSM.reset();
}

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTContextManagerFSM::setState_Install()
{
   setCallback();
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evInstall, nullptr );
   EXPECT_STREQ( "Install", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTContextManagerFSM::setState_Activate()
{
   setCallback();
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evActivate, nullptr );
   EXPECT_STREQ( "Activate", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTContextManagerFSM::setState_Deinstall()
{
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evDeinstall, nullptr );
   EXPECT_STREQ( "Deinstall", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTContextManagerFSM::setState_Deactivate()
{
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evDeactivate, nullptr );
   EXPECT_STREQ( "Deactivate", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTContextManagerFSM, test_evInstall_InState_Idle )
{
   setCallback();
   mTop = 0U;
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evInstall, nullptr );
   ASSERT_EQ( 2U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_ERROR_CODE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INSTALL, mCallbackSequence[1] );
   EXPECT_STREQ( "Install", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTContextManagerFSM, test_evInstallFinished_InState_Install )
{
   setCallback();
   setState_Install();
   mTop = 0U;
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evInstallFinished, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTContextManagerFSM, test_evError_InState_Install )
{
   setState_Install();
   mTop = 0U;
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTContextManagerFSM, test_evActivate_InState_Idle )
{
   mTop = 0U;
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evActivate, nullptr );
   ASSERT_EQ( 2U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_ERROR_CODE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_ACTIVATE, mCallbackSequence[1] );
   EXPECT_STREQ( "Activate", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTContextManagerFSM, test_evActivateFinished_InState_Activate )
{
   setState_Activate();
   mTop = 0U;
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evActivateFinished, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTContextManagerFSM, test_evError_InState_Activate )
{
   setState_Activate();
   mTop = 0U;
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTContextManagerFSM, test_evDeactivate_InState_Idle )
{
   mTop = 0U;
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evDeactivate, nullptr );
   ASSERT_EQ( 2U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_ERROR_CODE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE, mCallbackSequence[1] );
   EXPECT_STREQ( "Deactivate", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTContextManagerFSM, test_evDeactivateFinished_InState_Deactivate )
{
   setState_Deactivate();
   mTop = 0U;
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evDeactivateFinished, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTContextManagerFSM, test_evError_InState_Deactivate )
{
   setState_Deactivate();
   mTop = 0U;
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTContextManagerFSM, test_evDeinstall_InState_Idle )
{
   mTop = 0U;
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evDeinstall, nullptr );
   ASSERT_EQ( 2U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_ERROR_CODE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL, mCallbackSequence[1] );
   EXPECT_STREQ( "Deinstall", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTContextManagerFSM, test_evDeinstallFinished_InState_Deinstall )
{
   setState_Deinstall();
   mTop = 0U;
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evDeinstallFinished, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTContextManagerFSM, test_evError_InState_Deinstall )
{
   setState_Deinstall();
   mTop = 0U;
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTContextManagerFSM, createFSM_nullptrParameters )
{
   EXPECT_FALSE( dia_ContextManagerFSM::Fsm::createFSM( nullptr, nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTContextManagerFSM, acceptEvent_unknownEvent )
{
   mpFSM->acceptEvent( dia_ContextManagerFSM::FsmEvent::evUnknown, nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTContextManagerFSM, resetFsm )
{
   mpFSM->reset();
}

// ------------------------------------------------------------------------------------------------

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
// Test several functions of fsmBody
TEST_F( dia_UTContextManagerFSM, fsmBody_severalFunctions )
{
   FsmContextManagerBehaviourMock behaviour;

   dia_ContextManagerFSM::FsmBody body( &behaviour );

   EXPECT_EQ( nullptr, body.getStateName() );
   body.reset(); // for coverage call

   dia_ContextManagerFSM::FsmEvent event;
   void**                          arg { nullptr };

   EXPECT_FALSE( body.getEvent( event, arg ) );

   EXPECT_TRUE( body.addEvent( event, arg ) );

   dia_ContextManagerFSM::ActivateState fsmState;

   body.setState( &fsmState );

   // No event available yet
   body.processEvents();

   // Add an unknown event to process
   ASSERT_TRUE( body.addEvent( dia_ContextManagerFSM::FsmEvent::evUnknown, nullptr ) );
   body.processEvents();

   ASSERT_TRUE( body.addEvent( dia_ContextManagerFSM::FsmEvent::evUnknown, nullptr ) );
   // for coverage in processEvents set nullptr state
   body.setState( nullptr );
   body.processEvents();
}

// ------------------------------------------------------------------------------------------------

// Test some events on dia_ContextManagerFSM::FsmState
TEST_F( dia_UTContextManagerFSM, callEvents_fsmState )
{
   FsmContextManagerBehaviourMock behaviour;

   dia_ContextManagerFSM::FsmBody body( &behaviour );

   FsmContextManagerStateDerived fsmState;

   ASSERT_STREQ( fsmState.getStateName(), "" );
   ASSERT_EQ( fsmState.getParent(), nullptr );
   ASSERT_NO_THROW( fsmState.exit( body, behaviour, nullptr ) );
   ASSERT_NO_THROW( fsmState.reset() );
}
#endif

} // namespace ukernel

} // namespace dia
