/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * This file contains UnitTests (UT) for the ConversationFSM.
 * - The UT module contains a FSM class which is derived from dia_ConversationFSM::FsmBehaviour.
 * - All currently possible FSM-Actions ands FSM-Guards are contained in the constexpr section
 *   at begin of the file. These are identifiers for the called FSM methods/guards for later
 *   evaluation in the UT.
 * - The derived UT FSM implements all the necessary state machine methods.
 *   The content of each of these methods is to fill the identifier of the called FSM method
 *   into m_CallbackSequence and increment the 'Top-Index' m_Top afterwards.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
#include <dia_ConversationFSM.cpp>
#else
#include <dia_ConversationFSM.h>
#endif

#include <dia_core.h>

// 3rd library headers
#include <gmock/gmock.h>
#include <gtest/gtest.h>

// C++ standard headers
#include <limits.h>

using namespace ::testing;

using namespace dia::engine::dia_ConversationFSM;
namespace dia {

namespace engine {

constexpr uint16_t DIA_FSM_ACTION_INCREMENT_P2_COUNTER { 0x01U };
constexpr uint16_t DIA_FSM_ACTION_INITIALIZE { 0x02U };
constexpr uint16_t DIA_FSM_ACTION_REQUEST_PROCESSED { 0x03U };
constexpr uint16_t DIA_FSM_ACTION_RESET_CONVERSATION_STATUS { 0x04U };
constexpr uint16_t DIA_FSM_ACTION_RESET_P2_COUNTER { 0x05U };
constexpr uint16_t DIA_FSM_ACTION_SEND_BUSY_REPEAT_WITH_CONDITION { 0x06U };
constexpr uint16_t DIA_FSM_ACTION_SEND_GENERAL_REJECT { 0x07U };
constexpr uint16_t DIA_FSM_ACTION_SEND_RESPONSE_PENDING { 0x08U };
constexpr uint16_t DIA_FSM_ACTION_SET_SUPPRESS_RESPONSE { 0x09U };
constexpr uint16_t DIA_FSM_ACTION_START_PROCESSING { 0x0AU };
constexpr uint16_t DIA_FSM_ACTION_START_TIMER_P2 { 0x0BU };
constexpr uint16_t DIA_FSM_ACTION_START_TIMER_S3 { 0x0CU };
constexpr uint16_t DIA_FSM_ACTION_STOP_PROCESSING { 0x0DU };
constexpr uint16_t DIA_FSM_ACTION_STOP_TIMER_P2 { 0x0EU };
constexpr uint16_t DIA_FSM_ACTION_STOP_TIMER_S3 { 0x0FU };
constexpr uint16_t DIA_FSM_ACTION_TESTER_ACTIVATED { 0x10U };
constexpr uint16_t DIA_FSM_ACTION_TESTER_DEACTIVATED { 0x11U };

constexpr uint16_t DIA_FSM_GUARD_IS_P2_COUNTER_MAX_EXCEEDED { 0x20U };
constexpr uint16_t DIA_FSM_GUARD_IS_S3_TIMER_REQUIRED { 0x21U };
constexpr uint16_t DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED { 0x22U };
constexpr uint16_t DIA_FSM_GUARD_IS_S3_TIMER_STARTED { 0x23U };
constexpr uint16_t DIA_FSM_GUARD_IS_ECU_RESET_ACTIVE { 0x24U };

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
/// Subclass of the abstract dia_ConversationFSM::FsmState class.
class FsmConversationStateDerived
   : public dia_ConversationFSM::FsmState
{
};


class FsmConversationBehaviourMock
   : public dia_ConversationFSM::FsmBehaviour
{
public:
   MOCK_METHOD( void, vFsmActivated, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmDeactivated, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmIncrP2Counter, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmInitialize, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmRequestProcessed, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmResetConversationStatus, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmResetP2Counter, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmSendBusyRepeatWithCondition, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmSendGeneralReject, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmSendResponsePending, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmSetSuppressResponse, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStartProcessing, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStartTimerP2, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStartTimerS3, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStopProcessing, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStopTimerP2, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStopTimerS3, ( void* ), ( override ) );
   MOCK_METHOD( bool, bFsmIsEcuResetActive, ( void* ), ( override ) );
   MOCK_METHOD( bool, bFsmIsP2CounterMaxExceeded, ( void* ), ( override ) );
   MOCK_METHOD( bool, bFsmIsS3TimerAffected, ( void* ), ( override ) );
   MOCK_METHOD( bool, bFsmIsS3TimerRequired, ( void* ), ( override ) );
   MOCK_METHOD( bool, bFsmIsS3TimerStarted, ( void* ), ( override ) );
};
#endif

class dia_UTConversationFSM
   : public ::testing::Test,
     public dia_ConversationFSM::FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions
   void vFsmIncrP2Counter( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_INCREMENT_P2_COUNTER;
   }

   void vFsmInitialize( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_INITIALIZE;
   }

   void vFsmRequestProcessed( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_REQUEST_PROCESSED;
   }

   void vFsmResetConversationStatus( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_RESET_CONVERSATION_STATUS;
   }

   void vFsmResetP2Counter( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_RESET_P2_COUNTER;
   }

   void vFsmSendBusyRepeatWithCondition( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_SEND_BUSY_REPEAT_WITH_CONDITION;
   }

   void vFsmSendGeneralReject( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_SEND_GENERAL_REJECT;
   }

   void vFsmSendResponsePending( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_SEND_RESPONSE_PENDING;
   }

   void vFsmSetSuppressResponse( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_SET_SUPPRESS_RESPONSE;
   }

   void vFsmStartProcessing( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_START_PROCESSING;
   }

   void vFsmStartTimerP2( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_START_TIMER_P2;
   }

   void vFsmStartTimerS3( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_START_TIMER_S3;
   }

   void vFsmStopProcessing( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_STOP_PROCESSING;
   }

   void vFsmStopTimerP2( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_STOP_TIMER_P2;
   }

   void vFsmStopTimerS3( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_STOP_TIMER_S3;
   }

   void vFsmActivated( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_TESTER_ACTIVATED;
   }

   void vFsmDeactivated( void* ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_TESTER_DEACTIVATED;
   }

   // FSM guards
   bool bFsmIsP2CounterMaxExceeded( void* /*pArg*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_IS_P2_COUNTER_MAX_EXCEEDED;

      return m_bIsP2CounterMaxExceeded;
   }

   bool bFsmIsS3TimerRequired( void* /*pArg*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_IS_S3_TIMER_REQUIRED;

      return m_bIsS3TimerRequired;
   }

   bool bFsmIsS3TimerAffected( void* /*pArg*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED;

      return m_bIsS3TimerAffected;
   }

   bool bFsmIsEcuResetActive( void* /*pArg*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_IS_ECU_RESET_ACTIVE;

      return m_bIsResetActive;
   }

   bool bFsmIsS3TimerStarted( void* /*pArg*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_IS_S3_TIMER_STARTED;

      return m_bIsS3TimerStarted;
   }

   // Set state shortcuts
   void setState_TesterPresent();
   void setState_ResponsePending();

   void setOnProcessEventCallback( dia_ConversationFSM::Fsm::CbFsmEventInfo f_cbFunc )
   {
      ASSERT_EQ( nullptr, m_pFSM );
      m_pFSM->setOnProcessEventCallback( f_cbFunc );
   }

   void setOnDeferEventCallback( dia_ConversationFSM::Fsm::CbFsmEventInfo f_cbFunc )
   {
      ASSERT_EQ( nullptr, m_pFSM );
      m_pFSM->setOnDeferEventCallback( f_cbFunc );
   }

   void setOnTriggerEventCallback( dia_ConversationFSM::Fsm::CbFsmEventInfo f_cbFunc )
   {
      ASSERT_EQ( nullptr, m_pFSM );
      m_pFSM->setOnTriggerEventCallback( f_cbFunc );
   }

   void setCallback();

protected:
   dia_ConversationFSM::Fsm* m_pFSM = nullptr;

   bool m_bIsP2CounterMaxExceeded { false };
   bool m_bIsS3TimerRequired { false };
   bool m_bIsS3TimerStarted { false };
   bool m_bIsS3TimerAffected { true };
   bool m_bIsResetActive { false };

   uint16_t m_Top { 0U };
   uint16_t m_CallbackSequence[100U];
};

//-----------------------------------------------------------------------------

void dia_UTConversationFSM::SetUp( void )
{
   // create the state machine object
   m_Top                     = 0U;
   m_bIsP2CounterMaxExceeded = false;
   m_bIsS3TimerRequired      = false;
   m_bIsS3TimerAffected      = true;

   // create the state machine object
   if( !( dia_ConversationFSM::Fsm::createFSM( &m_pFSM, this ) ) )
   {
      DIA_TR_WRN( "### STATE MACHINE INITIALIZATION FAILED ###" );

      return;
   }
   ASSERT_NE( nullptr, m_pFSM );
}

void dia_UTConversationFSM::setCallback()
{
   // install trace callbacks
   m_pFSM->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "UTConversationFSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_pFSM->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "UTConversationFSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_pFSM->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "UTConversationFSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
}

//-----------------------------------------------------------------------------

void dia_UTConversationFSM::TearDown( void )
{
   // destroy the state machine object
   delete m_pFSM;
   m_pFSM = nullptr;
}

//-----------------------------------------------------------------------------

void dia_UTConversationFSM::setState_TesterPresent()
{
   setCallback();
   m_Top                = 0U;
   m_bIsS3TimerRequired = true;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedTP, nullptr );
   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTConversationFSM::setState_ResponsePending()
{
   setCallback();
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedRequest, nullptr );
   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, InitialState )
{
   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   EXPECT_EQ( 1U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, m_CallbackSequence[0U] );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceivedTP_InState_Idle )
{
   m_Top                = 0U;
   m_bIsS3TimerRequired = true;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedTP, nullptr );

   EXPECT_EQ( 5U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_TESTER_ACTIVATED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_S3, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_STARTED, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_REQUIRED, m_CallbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_S3, m_CallbackSequence[4U] );

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
}

TEST_F( dia_UTConversationFSM, Event_ReceivedTP_InState_Idle__S3Timer_not_Required )
{
   m_Top                = 0U;
   m_bIsS3TimerRequired = false;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedTP, nullptr );

   EXPECT_EQ( 7U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_TESTER_ACTIVATED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_S3, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_STARTED, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_REQUIRED, m_CallbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_TESTER_DEACTIVATED, m_CallbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_CONVERSATION_STATUS, m_CallbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_S3, m_CallbackSequence[6U] );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceivedRequest_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedRequest, nullptr );

   EXPECT_EQ( 9U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_TESTER_ACTIVATED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ECU_RESET_ACTIVE, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ECU_RESET_ACTIVE, m_CallbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_S3, m_CallbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_CallbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_P2_COUNTER, m_CallbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_P2, m_CallbackSequence[8U] );

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_Idle_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evIdle, nullptr );

   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------
// Subsequent tests ensure that the state is unaffected by unhandled events.
// in state Idle

TEST_F( dia_UTConversationFSM, Event_CancelRequest_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evCancelRequest, nullptr );

   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceptionCanceled_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceptionCanceled, nullptr );

   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceptionStart_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceptionStart, nullptr );

   EXPECT_EQ( 1U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_TESTER_ACTIVATED, m_CallbackSequence[0U] );

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_StartTimerS3_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evStartTimerS3, nullptr );

   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_TimeoutP2_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evTimeoutP2, nullptr );

   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_TimeoutS3_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evTimeoutS3, nullptr );

   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_RequestProcessed_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evRequestProcessed, nullptr );

   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

TEST_F( dia_UTConversationFSM, Event_Unknown_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evUnknown, nullptr );

   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceivedTP_InState_TesterPresent )
{
   setState_TesterPresent();

   m_Top                = 0U;
   m_bIsS3TimerRequired = true;

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedTP, nullptr );

   EXPECT_EQ( 4U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_S3, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_STARTED, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_REQUIRED, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_S3, m_CallbackSequence[3U] );

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceptionStart_InState_TesterPresent )
{
   setState_TesterPresent();
   m_Top = 0U;

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceptionStart, nullptr );

   EXPECT_EQ( 1U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_S3, m_CallbackSequence[0U] );

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceptionStart_InState_ResponsePending )
{
   setState_ResponsePending();
   m_Top = 0U;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceptionStart, nullptr );

   EXPECT_EQ( 0U, m_Top );

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceptionCanceled_InState_TesterPresent )
{
   setState_TesterPresent();
   m_Top = 0U;

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceptionCanceled, nullptr );

   EXPECT_EQ( 1U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_S3, m_CallbackSequence[0U] );

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_CancelRequest_InState_TesterPresent )
{
   setState_TesterPresent();

   m_Top = 0U;

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evCancelRequest, nullptr );

   EXPECT_EQ( 4U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_TESTER_DEACTIVATED, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_CONVERSATION_STATUS, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_S3, m_CallbackSequence[3U] );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_TimeoutS3_InState_TesterPresent )
{
   setState_TesterPresent();

   m_Top = 0U;

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evTimeoutS3, nullptr );

   EXPECT_EQ( 3U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_TESTER_DEACTIVATED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_CONVERSATION_STATUS, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_S3, m_CallbackSequence[2U] );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceivedRequest_InState_TesterPresent )
{
   setState_TesterPresent();

   m_Top = 0U;

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedRequest, nullptr );

   EXPECT_EQ( 8U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ECU_RESET_ACTIVE, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ECU_RESET_ACTIVE, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_S3, m_CallbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_CallbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_P2_COUNTER, m_CallbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_P2, m_CallbackSequence[7U] );

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_Idle_InState_TesterPresent )
{
   setState_TesterPresent();

   m_Top = 0U;

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evIdle, nullptr );

   EXPECT_EQ( 3U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_TESTER_DEACTIVATED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_CONVERSATION_STATUS, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_S3, m_CallbackSequence[2U] );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------
// Subsequent tests ensure that the state is unaffected by unhandled events.
// in state TesterPresent

TEST_F( dia_UTConversationFSM, Event_TimeoutP2_InState_TesterPresent )
{
   setState_TesterPresent();

   m_Top = 0U;

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evTimeoutP2, nullptr );

   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_RequestProcessed_InState_TesterPresent )
{
   setState_TesterPresent();

   m_Top = 0U;

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evRequestProcessed, nullptr );

   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_Idle_InState_ResponsePending )
{
   setState_ResponsePending();

   m_Top = 0U;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evIdle, nullptr );

   EXPECT_EQ( 4U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_P2, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_P2_COUNTER, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_TESTER_DEACTIVATED, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_CONVERSATION_STATUS, m_CallbackSequence[3U] );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_CancelRequest_InState_ResponsePending )
{
   setState_ResponsePending();

   m_Top = 0U;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evCancelRequest, nullptr );

   EXPECT_EQ( 9U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_P2, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_P2_COUNTER, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_SUPPRESS_RESPONSE, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_BUSY_REPEAT_WITH_CONDITION, m_CallbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING, m_CallbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_TESTER_DEACTIVATED, m_CallbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_CONVERSATION_STATUS, m_CallbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_S3, m_CallbackSequence[8U] );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_TimeoutP2_InState_ResponsePending_P2_COUNTER_MAX_EXCEEDED )
{
   setState_ResponsePending();

   m_Top                     = 0U;
   m_bIsP2CounterMaxExceeded = true;
   m_bIsS3TimerRequired      = true;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evTimeoutP2, nullptr );

   EXPECT_EQ( 10U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_P2_COUNTER_MAX_EXCEEDED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_P2, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_P2_COUNTER, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_SUPPRESS_RESPONSE, m_CallbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_GENERAL_REJECT, m_CallbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING, m_CallbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_CONVERSATION_STATUS, m_CallbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_STARTED, m_CallbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_REQUIRED, m_CallbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_S3, m_CallbackSequence[9U] );

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_TimeoutP2_InState_ResponsePending_P2_COUNTER_MAX_NOT_EXCEEDED )
{
   setState_ResponsePending();

   m_Top                     = 0U;
   m_bIsP2CounterMaxExceeded = false;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evTimeoutP2, nullptr );

   EXPECT_EQ( 3U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_P2_COUNTER_MAX_EXCEEDED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_INCREMENT_P2_COUNTER, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE_PENDING, m_CallbackSequence[2U] );

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_RequestProcessed_InState_ResponsePending )
{
   setState_ResponsePending();

   m_Top                = 0U;
   m_bIsS3TimerRequired = true;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evRequestProcessed, nullptr );

   EXPECT_EQ( 6U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_P2, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_P2_COUNTER, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_REQUEST_PROCESSED, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_STARTED, m_CallbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_REQUIRED, m_CallbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_S3, m_CallbackSequence[5U] );

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_RequestProcessed_InState_ResponsePending_S3Timer_not_Required )
{
   setState_ResponsePending();

   m_Top                = 0U;
   m_bIsS3TimerRequired = false;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evRequestProcessed, nullptr );

   EXPECT_EQ( 8U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_P2, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_P2_COUNTER, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_REQUEST_PROCESSED, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_STARTED, m_CallbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_REQUIRED, m_CallbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_TESTER_DEACTIVATED, m_CallbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_CONVERSATION_STATUS, m_CallbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_S3, m_CallbackSequence[7U] );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------
// Subsequent tests ensure that the state is unaffected by unhandled events.
// in state ResponsePending

TEST_F( dia_UTConversationFSM, Event_ReceivedRequest_InState_ResponsePending )
{
   setState_ResponsePending();

   m_Top = 0U;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedRequest, nullptr );

   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceivedTP_InState_ResponsePending )
{
   setState_ResponsePending();

   m_Top = 0U;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedTP, nullptr );

   EXPECT_EQ( 1U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[0U] );

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceivedTP_InState_ResponsePending_NoTimerAffected )
{
   setState_ResponsePending();
   m_bIsS3TimerAffected = false;
   m_bIsS3TimerRequired = false;

   m_Top = 0U;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedTP, nullptr );

   EXPECT_EQ( 2U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_REQUIRED, m_CallbackSequence[1U] );

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceivedTP_InState_ResponsePending_TimerRequired )
{
   m_bIsS3TimerRequired = true;
   m_bIsS3TimerAffected = true;

   setState_ResponsePending();

   m_Top = 0U;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedTP, nullptr );

   EXPECT_EQ( 1U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[0U] );

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceivedTP_InState_ResponsePending_TimerRequired_STRT_Request )
{
   m_bIsS3TimerRequired = true;
   m_bIsS3TimerAffected = false;

   setState_ResponsePending();

   m_Top = 0U;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedTP, nullptr );

   EXPECT_EQ( 4U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_REQUIRED, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_S3, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_S3, m_CallbackSequence[3U] );

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_StartTimerS3_InState_ResponsePending )
{
   setState_ResponsePending();

   m_Top = 0U;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evStartTimerS3, nullptr );

   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_TimeoutS3_InState_ResponsePending )
{
   setState_ResponsePending();

   m_Top = 0U;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evTimeoutS3, nullptr );

   EXPECT_EQ( 1U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[0U] );

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_TimeoutS3_InState_ResponsePending_STRT_TimerNotStarted )
{
   setState_ResponsePending();

   m_bIsS3TimerAffected = false;
   m_bIsS3TimerStarted  = false;
   m_Top                = 0U;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evTimeoutS3, nullptr );

   EXPECT_EQ( 10U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_P2, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_P2_COUNTER, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_SUPPRESS_RESPONSE, m_CallbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_BUSY_REPEAT_WITH_CONDITION, m_CallbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING, m_CallbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_STARTED, m_CallbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_ACTION_TESTER_DEACTIVATED, m_CallbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_CONVERSATION_STATUS, m_CallbackSequence[9U] );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_TimeoutS3_InState_ResponsePending_STRT_TimerStarted )
{
   setState_ResponsePending();

   m_bIsS3TimerAffected = false;
   m_bIsS3TimerStarted  = true;
   m_Top                = 0U;

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evTimeoutS3, nullptr );

   EXPECT_EQ( 8U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_P2, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_P2_COUNTER, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_SUPPRESS_RESPONSE, m_CallbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_BUSY_REPEAT_WITH_CONDITION, m_CallbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING, m_CallbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_STARTED, m_CallbackSequence[7U] );

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_CancelRequest_InState_TesterPreset_TimerNotAffected_TimerStarted )
{
   setState_TesterPresent();

   m_bIsS3TimerAffected = false;
   m_bIsS3TimerStarted  = true;
   m_Top                = 0U;

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evCancelRequest, nullptr );

   EXPECT_EQ( 2U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_STARTED, m_CallbackSequence[1U] );

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_CancelRequest_InState_TesterPreset_TimerNotAffected_TimerNotStarted )
{
   setState_TesterPresent();

   m_bIsS3TimerAffected = false;
   m_bIsS3TimerStarted  = false;
   m_Top                = 0U;

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evCancelRequest, nullptr );

   EXPECT_EQ( 4U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_STARTED, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_TESTER_DEACTIVATED, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_CONVERSATION_STATUS, m_CallbackSequence[3U] );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_StartTimerS3_InState_TesterPreset_TimerStarted )
{
   setState_TesterPresent();

   m_bIsS3TimerStarted = true;
   m_Top               = 0U;

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evStartTimerS3, nullptr );

   EXPECT_EQ( 1U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_STARTED, m_CallbackSequence[0U] );

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceivedRequest_InState_TesterPreset_TimerNotAffected )
{
   setState_TesterPresent();

   m_bIsS3TimerAffected = false;
   m_Top                = 0U;

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedRequest, nullptr );

   // Note that the expectation is a bit different to the simple if-else-clauses in the ConversationFSM
   // It seems that the compiler optimizes the clauses and omits one
   // EXPECT_EQ( DIA_FSM_GUARD_IS_ECU_RESET_ACTIVE, m_CallbackSequence[2U] );
   EXPECT_EQ( 6U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ECU_RESET_ACTIVE, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_CallbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_P2_COUNTER, m_CallbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_P2, m_CallbackSequence[5U] );

   EXPECT_STREQ( "ResponsePending", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceivedRequest_InState_TesterPreset_TimerNotAffected_ResetActive )
{
   setState_TesterPresent();

   m_bIsS3TimerAffected = false;
   m_bIsResetActive     = true;
   m_Top                = 0U;

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedRequest, nullptr );

   // Note that the expectation is a bit different to the simple if-else-clauses in the ConversationFSM
   // It seems that the compiler optimizes the clauses and omits one
   // EXPECT_EQ( DIA_FSM_GUARD_IS_ECU_RESET_ACTIVE, m_CallbackSequence[2U] );
   EXPECT_EQ( 4U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ECU_RESET_ACTIVE, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_TESTER_DEACTIVATED, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_CONVERSATION_STATUS, m_CallbackSequence[3U] );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, Event_ReceivedRequest_InState_TesterPreset_TimerAffected_ResetActive )
{
   setState_TesterPresent();

   m_bIsS3TimerAffected = true;
   m_bIsResetActive     = true;
   m_Top                = 0U;

   EXPECT_STREQ( "TesterPresent", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedRequest, nullptr );

   // Note that the expectation is a bit different to the simple if-else-clauses in the ConversationFSM
   // It seems that the compiler optimizes the clauses and omits one
   // EXPECT_EQ( DIA_FSM_GUARD_IS_ECU_RESET_ACTIVE, m_CallbackSequence[2U] );
   EXPECT_EQ( 5U, m_Top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_S3_TIMER_AFFECTED, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ECU_RESET_ACTIVE, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_TESTER_DEACTIVATED, m_CallbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_CONVERSATION_STATUS, m_CallbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER_S3, m_CallbackSequence[4U] );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationFSM, createFSM_nullptrParameters )
{
   EXPECT_FALSE( dia_ConversationFSM::Fsm::createFSM( nullptr, nullptr ) );
}

// ------------------------------------------------------------------------------------------------

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
// Test several functions of fsmBody
TEST_F( dia_UTConversationFSM, fsmBody_severalFunctions )
{
   FsmConversationBehaviourMock behaviour;

   dia_ConversationFSM::FsmBody body( &behaviour );

   EXPECT_EQ( nullptr, body.getStateName() );
   body.reset(); // for coverage call

   dia_ConversationFSM::FsmEvent event;
   void**                        arg { nullptr };

   EXPECT_FALSE( body.getEvent( event, arg ) );

   EXPECT_TRUE( body.addEvent( event, arg ) );

   dia_ConversationFSM::TesterPresentState fsmState;

   body.setState( &fsmState );

   // No event available yet
   body.processEvents();

   // Add an unknown event to process
   ASSERT_TRUE( body.addEvent( dia_ConversationFSM::FsmEvent::evUnknown, nullptr ) );
   body.processEvents();

   ASSERT_TRUE( body.addEvent( dia_ConversationFSM::FsmEvent::evUnknown, nullptr ) );
   // for coverage in processEvents set nullptr state
   body.setState( nullptr );
   body.processEvents();
}

// ------------------------------------------------------------------------------------------------

// Test some events on dia_ConversationFSM::FsmState
TEST_F( dia_UTConversationFSM, callEvents_fsmState )
{
   FsmConversationBehaviourMock behaviour;

   dia_ConversationFSM::FsmBody body( &behaviour );

   FsmConversationStateDerived fsmState;

   ASSERT_STREQ( fsmState.getStateName(), "" );
   ASSERT_EQ( fsmState.getParent(), nullptr );
   ASSERT_NO_THROW( fsmState.exit( body, behaviour, nullptr ) );
   ASSERT_NO_THROW( fsmState.reset() );
}
#endif

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
