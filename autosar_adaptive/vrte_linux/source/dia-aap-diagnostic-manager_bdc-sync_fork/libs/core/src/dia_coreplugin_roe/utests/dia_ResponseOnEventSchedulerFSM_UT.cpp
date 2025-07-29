/*!
 * \file       dia_ResponseOnEventSchedulerFSM_UT.cpp
 *
 * \brief      ResponseOnEventSchedulerFSM UTs
 *
 * \details    UTs for the fsm of ResponseOnEventScheduler
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

// project headers
#include <dia_core.h>
#include <dia_ResponseOnEventSchedulerFSM.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <memory>

using namespace testing;

namespace dia {

namespace roe {

constexpr uint16_t DIA_FSM_ACTION_DEFAULT                      = 0x00U;
constexpr uint16_t DIA_FSM_ACTION_MARK_AS_PENDING_START        = 0x01U;
constexpr uint16_t DIA_FSM_ACTION_ON_CHANGE_OF_DID             = 0x02U;
constexpr uint16_t DIA_FSM_ACTION_ON_CLEAR                     = 0x03U;
constexpr uint16_t DIA_FSM_ACTION_START_SCHEDULER              = 0x04U;
constexpr uint16_t DIA_FSM_ACTION_STOP_SCHEDULER               = 0x05U;
constexpr uint16_t DIA_FSM_ACTION_UNMARK_AS_PENDING_START      = 0x06U;

constexpr uint16_t DIA_FSM_GUARD_HAS_ANY_EVENTS                = 0x07U;
constexpr uint16_t DIA_FSM_GUARD_IS_MARKED_AS_PENDING_START    = 0x08U;

class dia_UTResponseOnEventSchedulerFSM
   : public ::testing::Test,
     public dia_ResponseOnEventSchedulerFSM::FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions
   void vFsmMarkAsPendingStart ( void* /*f_arg_p*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_MARK_AS_PENDING_START;
   }

   void vFsmOnChangeOfDataIdentifier ( void* /*f_arg_p*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_ON_CHANGE_OF_DID;
   }

   void vFsmOnClear ( void* /*f_arg_p*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_ON_CLEAR;
   }

   void vFsmStartScheduler ( void* /*f_arg_p*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_START_SCHEDULER;
   }

   void vFsmStopScheduler ( void* /*f_arg_p*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_STOP_SCHEDULER;
   }

   void vFsmUnmarkAsPendingStart ( void* /*f_arg_p*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_UNMARK_AS_PENDING_START;
   }

   // FSM guards
   bool bHasAnyEvents ( void* /*f_arg_p*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_HAS_ANY_EVENTS;
      return m_HasAnyEvents;
   }

   bool bIsMarkedAsPendingStart ( void* /*f_arg_p*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_IS_MARKED_AS_PENDING_START;
      return m_IsMarkedAsPendingStart;
   }

   // Set state shortcuts
   void setState_Active_PendingStart();
   void setState_Active_Started();

   void setOnProcessEventCallback( dia_ResponseOnEventSchedulerFSM::Fsm::CbFsmEventInfo f_cbFunc )
   {
      ASSERT_EQ( nullptr, m_FSM_p );
      m_FSM_p->setOnProcessEventCallback( f_cbFunc );
   }

   void setOnDeferEventCallback( dia_ResponseOnEventSchedulerFSM::Fsm::CbFsmEventInfo f_cbFunc )
   {
      ASSERT_EQ( nullptr, m_FSM_p );
      m_FSM_p->setOnDeferEventCallback( f_cbFunc );
   }

   void setOnTriggerEventCallback( dia_ResponseOnEventSchedulerFSM::Fsm::CbFsmEventInfo f_cbFunc )
   {
      ASSERT_EQ( nullptr, m_FSM_p );
      m_FSM_p->setOnTriggerEventCallback( f_cbFunc );
   }

protected:
   dia_ResponseOnEventSchedulerFSM::Fsm* m_FSM_p = nullptr;

   bool m_HasAnyEvents { false };
   bool m_IsMarkedAsPendingStart { false };

   uint16_t m_Top { 0U };
   uint16_t m_CallbackSequence[100U];
};

//-----------------------------------------------------------------------------

void dia_UTResponseOnEventSchedulerFSM::SetUp( void )
{
   // initialize variables
   m_Top                    = 0U;
   m_HasAnyEvents           = false;
   m_IsMarkedAsPendingStart = false;

   // create the state machine object
   if( false == dia_ResponseOnEventSchedulerFSM::Fsm::createFSM( &m_FSM_p, this ) )
   {
      DIA_TR_WRN( "### STATE MACHINE INITIALIZATION FAILED ###" );

      return;
   }
   ASSERT_NE( nullptr, m_FSM_p );

   // install trace callbacks
   m_FSM_p->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "UTResponseOnEventSchedulerFSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_FSM_p->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "UTResponseOnEventSchedulerFSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_FSM_p->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "UTResponseOnEventSchedulerFSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
}

//-----------------------------------------------------------------------------

void dia_UTResponseOnEventSchedulerFSM::TearDown( void )
{
   // destroy the state machine object
   delete m_FSM_p;
   m_FSM_p = nullptr;
}

//-----------------------------------------------------------------------------

void dia_UTResponseOnEventSchedulerFSM::setState_Active_PendingStart()
{
   m_Top                    = 0U;
   m_HasAnyEvents           = false;
   m_IsMarkedAsPendingStart = true;

   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
   m_FSM_p->acceptEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evStart, nullptr );
   EXPECT_EQ( 2U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_HAS_ANY_EVENTS, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_MARK_AS_PENDING_START, m_CallbackSequence[1U] );
   EXPECT_STREQ( "Active", m_FSM_p->getStateName() );

   // reset for the specific UT to run from the top
   m_Top = 0U;
}

//-----------------------------------------------------------------------------

void dia_UTResponseOnEventSchedulerFSM::setState_Active_Started()
{
   m_Top                    = 0U;
   m_HasAnyEvents           = true;
   m_IsMarkedAsPendingStart = false;

   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
   m_FSM_p->acceptEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evStart, nullptr );
   EXPECT_EQ( 2U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_HAS_ANY_EVENTS, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_SCHEDULER, m_CallbackSequence[1U] );
   EXPECT_STREQ( "Active", m_FSM_p->getStateName() );

   // reset for the specific UT to run from the top
   m_Top = 0U;
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UTResponseOnEventSchedulerFSM, InitialState )
{
   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
   EXPECT_EQ( 0U, m_Top );
}

// tests that the evIdle in state Idle is correctly processed (for coverage)
TEST_F( dia_UTResponseOnEventSchedulerFSM, Event_idle_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
   m_FSM_p->acceptEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evIdle, nullptr );
   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
}

// tests that the evIdle in state Idle is correctly processed (for coverage)
TEST_F( dia_UTResponseOnEventSchedulerFSM, Event_idle_InState_Active )
{
   setState_Active_Started();

   EXPECT_STREQ( "Active", m_FSM_p->getStateName() );
   m_FSM_p->acceptEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evIdle, nullptr );
   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
}

// tests that the evStart in state Idle with no events configured is correctly processed
TEST_F( dia_UTResponseOnEventSchedulerFSM, Event_start_InState_Idle_NoEvents )
{
   m_Top                    = 0U;
   m_HasAnyEvents           = false;
   m_IsMarkedAsPendingStart = false;

   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
   m_FSM_p->acceptEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evStart, nullptr );
   EXPECT_EQ( 2U, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_HAS_ANY_EVENTS, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_MARK_AS_PENDING_START, m_CallbackSequence[1U] );

   EXPECT_STREQ( "Active", m_FSM_p->getStateName() );
}

// tests that the evStart in state Idle with at least one event configured is correctly processed
TEST_F( dia_UTResponseOnEventSchedulerFSM, Event_start_InState_Idle_WithEvents )
{
   m_Top                    = 0U;
   m_HasAnyEvents           = true;
   m_IsMarkedAsPendingStart = false;

   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
   m_FSM_p->acceptEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evStart, nullptr );
   EXPECT_EQ( 2U, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_HAS_ANY_EVENTS, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_SCHEDULER, m_CallbackSequence[1U] );

   EXPECT_STREQ( "Active", m_FSM_p->getStateName() );
}

// tests that the evStop in state Idle is correctly processed
TEST_F( dia_UTResponseOnEventSchedulerFSM, Event_stop_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
   m_FSM_p->acceptEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evStop, nullptr );
   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
}

// tests that the evOnChangeOfDataIdentifier in state Idle is correctly processed
TEST_F( dia_UTResponseOnEventSchedulerFSM, Event_onChangeOfDataIdentifier_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
   m_FSM_p->acceptEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evOnChangeOfDataIdentifier, nullptr );
   EXPECT_EQ( 1U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_ON_CHANGE_OF_DID, m_CallbackSequence[0U] );
   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
}

// tests that the evClear in state Idle is correctly processed
TEST_F( dia_UTResponseOnEventSchedulerFSM, Event_clear_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
   m_FSM_p->acceptEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evClear, nullptr );
   EXPECT_EQ( 1U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_ON_CLEAR, m_CallbackSequence[0U] );
   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
}

// tests that the evStart in state Active is correctly processed
TEST_F( dia_UTResponseOnEventSchedulerFSM, Event_start_InState_Active )
{
   setState_Active_Started();

   EXPECT_STREQ( "Active", m_FSM_p->getStateName() );
   m_FSM_p->acceptEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evStart, nullptr );
   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "Active", m_FSM_p->getStateName() );
}

// tests that the evStop in state Active is correctly processed
TEST_F( dia_UTResponseOnEventSchedulerFSM, Event_stop_InState_Active )
{
   setState_Active_Started();

   EXPECT_STREQ( "Active", m_FSM_p->getStateName() );
   m_FSM_p->acceptEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evStop, nullptr );
   EXPECT_EQ( 1U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_SCHEDULER, m_CallbackSequence[0U] );
   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
}

// tests that the evClear in state Active is correctly processed
TEST_F( dia_UTResponseOnEventSchedulerFSM, Event_clear_InState_Active )
{
   setState_Active_Started();

   EXPECT_STREQ( "Active", m_FSM_p->getStateName() );
   m_FSM_p->acceptEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evClear, nullptr );
   EXPECT_EQ( 2U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_ON_CLEAR, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_SCHEDULER, m_CallbackSequence[1U] );
   EXPECT_STREQ( "Idle", m_FSM_p->getStateName() );
}

// tests that the evOnChangeOfDataIdentifier in state Active, while marked as PendingStart, is correctly processed
TEST_F( dia_UTResponseOnEventSchedulerFSM, Event_onChangeOfDataIdentifier_InState_Active_PendingStart )
{
   setState_Active_PendingStart();

   EXPECT_STREQ( "Active", m_FSM_p->getStateName() );
   m_FSM_p->acceptEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evOnChangeOfDataIdentifier, nullptr );
   EXPECT_EQ( 4U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_MARKED_AS_PENDING_START, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_SCHEDULER, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_UNMARK_AS_PENDING_START, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_ON_CHANGE_OF_DID, m_CallbackSequence[3U] );
   EXPECT_STREQ( "Active", m_FSM_p->getStateName() );
}

// tests that the evOnChangeOfDataIdentifier in state Active and Started is correctly processed
TEST_F( dia_UTResponseOnEventSchedulerFSM, Event_onChangeOfDataIdentifier_InState_Active_Started )
{
   setState_Active_Started();

   EXPECT_STREQ( "Active", m_FSM_p->getStateName() );
   m_FSM_p->acceptEvent( dia_ResponseOnEventSchedulerFSM::FsmEvent::evOnChangeOfDataIdentifier, nullptr );
   EXPECT_EQ( 2U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_MARKED_AS_PENDING_START, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ON_CHANGE_OF_DID, m_CallbackSequence[1U] );
   EXPECT_STREQ( "Active", m_FSM_p->getStateName() );
}

} // namespace roe

} // namespace dia
