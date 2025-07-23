/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * This file contains UnitTests (UT) for the EngineUDSFSM.
 * - The UT module contains a FSM class which is derived from dia_EngineUdsFSM::FsmBehaviour.
 * - All currently possible FSM-Actions ands FSM-Guards are contained in the constexpr section
 *   at begin of the file. These are identifiers for the called FSM methods/guards for later
 *   evaluation in the UT.
 * - The derived UT FSM implements all the necessary state machine methods.
 *   The content of each of these methods is to fill the identifier of the called FSM method
 *   into m_CallbackSequence and increment the 'Top-Index' m_Top afterwards.
 *
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
#include <dia_EngineUdsFSM.cpp>
#else
#include <dia_EngineUdsFSM.h>
#endif

#include <dia_core.h>

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

// C++ standard headers
#include <limits.h>


namespace dia {

namespace engine {

constexpr uint16_t DIA_FSM_ACTION_IGNORE_REQUEST            = 0x01U;
constexpr uint16_t DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE = 0x02U;
constexpr uint16_t DIA_FSM_ACTION_INIT_RX                   = 0x03U;
constexpr uint16_t DIA_FSM_ACTION_RESET_RX                  = 0x04U;
constexpr uint16_t DIA_FSM_ACTION_CANCEL_PROCESSING         = 0x05U;
constexpr uint16_t DIA_FSM_ACTION_ADOPT_REQUEST             = 0x06U;
constexpr uint16_t DIA_FSM_ACTION_CONFIRMATION_RECEIVED     = 0x07U;
constexpr uint16_t DIA_FSM_ACTION_SET_DIAGNOSIS_ACTIVE      = 0x08U;
constexpr uint16_t DIA_FSM_ACTION_START_TESTS               = 0x09U;
constexpr uint16_t DIA_FSM_ACTION_START_PROCESSING          = 0x0AU;
constexpr uint16_t DIA_FSM_ACTION_CLEANUP_PROCESSING        = 0x0BU;
constexpr uint16_t DIA_FSM_ACTION_SET_DIAGNOSIS_INACTIVE    = 0x0CU;
constexpr uint16_t DIA_FSM_ACTION_PREPARE_PROCESSING        = 0x0DU;
constexpr uint16_t DIA_FSM_ACTION_START_PROCESSING_TIMER    = 0x0EU;
constexpr uint16_t DIA_FSM_ACTION_STOP_PROCESSING_TIMER     = 0x0FU;
constexpr uint16_t DIA_FSM_ACTION_PROCESSING_TIMEOUT        = 0x10U;
constexpr uint16_t DIA_FSM_ACTION_START_CONFIRMATION_TIMER  = 0x11U;
constexpr uint16_t DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER   = 0x12U;
constexpr uint16_t DIA_FSM_ACTION_SEND_RESPONSE             = 0x13U;
constexpr uint16_t DIA_FSM_ACTION_CONFIRMATION_TIMEOUT      = 0x14U;

constexpr uint16_t DIA_FSM_ACTION_START_POSTPROCESSING_TIMER = 0x15U;
constexpr uint16_t DIA_FSM_ACTION_STOP_POSTPROCESSING_TIMER  = 0x16U;
constexpr uint16_t DIA_FSM_ACTION_START_POSTPROCESSING       = 0x17U;
constexpr uint16_t DIA_FSM_ACTION_POSTPROCESSING_TIMEOUT     = 0x18U;

constexpr uint16_t DIA_FSM_ACTION_START_VALIDATION_TIMER    = 0x19U;
constexpr uint16_t DIA_FSM_ACTION_STOP_VALIDATION_TIMER     = 0x1AU;
constexpr uint16_t DIA_FSM_ACTION_VALIDATION_TIMEOUT        = 0x20U;
constexpr uint16_t DIA_FSM_ACTION_INIT_VALIDATION           = 0x21U;
constexpr uint16_t DIA_FSM_ACTION_START_NEXT_VALIDATION     = 0x22U;
constexpr uint16_t DIA_FSM_ACTION_HANDLE_VALIDATION_FAILURE = 0x23U;
constexpr uint16_t DIA_FSM_ACTION_FINALIZE_VALIDATION       = 0x24U;
constexpr uint16_t DIA_FSM_ACTION_VALIDATION_COMPLETE       = 0x25U;
constexpr uint16_t DIA_FSM_ACTION_CONFIRMATION_FAILED       = 0x26U;

constexpr uint16_t DIA_FSM_ACTION_CANCEL_VALIDATION = 0x27U;
constexpr uint16_t DIA_FSM_ACTION_NOP_ACTION        = 0x28U;

constexpr uint16_t DIA_FSM_GUARD_IS_SERVICE_ACCEPTED    = 0x46U;
constexpr uint16_t DIA_FSM_GUARD_IS_SERVICE_INTERNAL    = 0x47U;
constexpr uint16_t DIA_FSM_GUARD_IS_VALIDATION_COMPLETE = 0x48U;
constexpr uint16_t DIA_FSM_GUARD_IS_CANCELED            = 0x49U;
constexpr uint16_t DIA_FSM_GUARD_IS_CONVERSATION_VALID  = 0x50U;


#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
/// Subclass of the abstract dia_EngineUdsFSM::FsmState class.
class FsmEngineUdsStateDerived
   : public dia_EngineUdsFSM::FsmState
{
};


class FsmEngineUdsBehaviourMock
   : public dia_EngineUdsFSM::FsmBehaviour
{
public:
   MOCK_METHOD( void, vFsmAdoptRequest, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmCancelProcessing, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmCancelValidation, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmCleanupProcessing, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmConfirmationFailed, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmConfirmationReceived, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmConfirmationTimeout, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmDispatchInternalMsg, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmFinalizeValidation, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmHandleValidationFailure, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmIgnoreRequest, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmInitRx, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmInitValidation, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmNopAction, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmPostProcessingTimeout, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmPrepareProcessing, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmProcessingTimeout, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmResetRx, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmSendResponse, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmSetDiagActive, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmSetDiagInactive, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStartConfirmationTimer, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStartNextValidation, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStartPostProcessing, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStartPostProcessingTimer, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStartProcessing, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStartProcessingTimer, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStartTests, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStartValidationTimer, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStopConfirmationTimer, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStopPostProcessingTimer, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStopProcessingTimer, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStopValidationTimer, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmValidationComplete, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmValidationTimeout, ( void* ), ( override ) );

   MOCK_METHOD( bool, bFsmIsCanceled, ( void* ), ( override ) );
   MOCK_METHOD( bool, bFsmIsConversationValid, ( void* ), ( override ) );
   MOCK_METHOD( bool, bFsmIsServiceAccepted, ( void* ), ( override ) );
   MOCK_METHOD( bool, bFsmIsServiceInternal, ( void* ), ( override ) );
   MOCK_METHOD( bool, bFsmIsValidationComplete, ( void* ), ( override ) );
};
#endif

class dia_UTEngineUdsFSM
   : public ::testing::Test,
     public dia_EngineUdsFSM::FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions
   virtual void vFsmAdoptRequest( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_ADOPT_REQUEST;
   }

   virtual void vFsmCancelProcessing( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_CANCEL_PROCESSING;
   }

   virtual void vFsmCleanupProcessing( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_CLEANUP_PROCESSING;
   }

   virtual void vFsmConfirmationFailed( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_CONFIRMATION_FAILED;
   }

   virtual void vFsmConfirmationTimeout( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_CONFIRMATION_TIMEOUT;
   }

   virtual void vFsmDispatchInternalMsg( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE;
   }

   virtual void vFsmIgnoreRequest( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_IGNORE_REQUEST;
   }

   virtual void vFsmInitRx( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_INIT_RX;
   }

   virtual void vFsmPostProcessingTimeout( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_POSTPROCESSING_TIMEOUT;
   }

   virtual void vFsmPrepareProcessing( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_PREPARE_PROCESSING;
   }

   virtual void vFsmProcessingTimeout( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_PROCESSING_TIMEOUT;
   }

   virtual void vFsmResetRx( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_RESET_RX;
   }

   virtual void vFsmSendResponse( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_SEND_RESPONSE;
   }

   virtual void vFsmSetDiagActive( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_SET_DIAGNOSIS_ACTIVE;
   }

   virtual void vFsmSetDiagInactive( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_SET_DIAGNOSIS_INACTIVE;
   }

   virtual void vFsmStartConfirmationTimer( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_START_CONFIRMATION_TIMER;
   }

   virtual void vFsmStartPostProcessing( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_START_POSTPROCESSING;
   }

   virtual void vFsmStartPostProcessingTimer( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_START_POSTPROCESSING_TIMER;
   }

   virtual void vFsmStartProcessing( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_START_PROCESSING;
   }

   virtual void vFsmStartProcessingTimer( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_START_PROCESSING_TIMER;
   }

   virtual void vFsmStartTests( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_START_TESTS;
   }

   virtual void vFsmStopConfirmationTimer( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER;
   }

   virtual void vFsmStopPostProcessingTimer( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_STOP_POSTPROCESSING_TIMER;
   }

   virtual void vFsmStopProcessingTimer( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_STOP_PROCESSING_TIMER;
   }

   virtual void vFsmStartValidationTimer( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_START_VALIDATION_TIMER;
   }

   virtual void vFsmStopValidationTimer( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_STOP_VALIDATION_TIMER;
   }

   virtual void vFsmValidationTimeout( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_VALIDATION_TIMEOUT;
   }

   virtual void vFsmInitValidation( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_INIT_VALIDATION;
   }

   virtual void vFsmStartNextValidation( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_START_NEXT_VALIDATION;
   }

   virtual void vFsmHandleValidationFailure( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_HANDLE_VALIDATION_FAILURE;
   }

   virtual void vFsmFinalizeValidation( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_FINALIZE_VALIDATION;
   }

   virtual void vFsmConfirmationReceived( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_CONFIRMATION_RECEIVED;
   }

   virtual void vFsmValidationComplete( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_VALIDATION_COMPLETE;
   }

   virtual void vFsmCancelValidation( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_CANCEL_VALIDATION;
   }

   virtual void vFsmNopAction( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_ACTION_NOP_ACTION;
   }

   // FSM guards
   virtual bool bFsmIsServiceAccepted( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_GUARD_IS_SERVICE_ACCEPTED;

      return m_isServiceAccepted;
   }

   virtual bool bFsmIsServiceInternal( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_GUARD_IS_SERVICE_INTERNAL;

      return m_isServiceInternal;
   }

   virtual bool bFsmIsValidationComplete( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_GUARD_IS_VALIDATION_COMPLETE;

      return m_isRequestValidationComplete;
   }

   virtual bool bFsmIsCanceled( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_GUARD_IS_CANCELED;

      return m_isCanceled;
   }

   virtual bool bFsmIsConversationValid( void* )
   {
      m_callbackSequence[m_top++] = DIA_FSM_GUARD_IS_CONVERSATION_VALID;

      return m_isConversationValid;
   }

   void setState_Processing( void );
   void setState_WaitConfTxAndQuit_via_Idle( void );
   void setState_WaitConfTxAndQuit_via_Active( void );
   void setState_ActiveValidate( void );
   void setState_IdleValidate( void );
   void setState_Active( void );
   void setState_WaitConfTx_via_Processing();
   void setState_PostProcessing();

   void setCallback();

protected:
   dia_EngineUdsFSM::Fsm* m_fsm_p;

   bool m_isServiceAccepted;
   bool m_isServiceInternal;
   bool m_isRequestValidationComplete;
   bool m_isCanceled;
   bool m_isConversationValid;

   uint16_t m_top;
   uint16_t m_callbackSequence[100];
};

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::SetUp( void )
{
   // create the state machine object
   m_top                 = 0U;
   m_isServiceAccepted   = false;
   m_isServiceInternal   = false;
   m_isCanceled          = false;
   m_isConversationValid = true;

   //   m_fsm_p = new dia_EngineUdsFSM::Fsm(this);
   //   m_fsm_p->init();
   // create the state machine object
   if( !( dia_EngineUdsFSM::Fsm::createFSM( &m_fsm_p, this ) ) )
   {
      DIA_TR_WRN( "### STATE MACHINE INITIALIZATION FAILED ###" );

      return;
   }
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setCallback()
{
   // install trace callbacks
   m_fsm_p->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "dia_UTEngineUdsFSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_fsm_p->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "dia_UTEngineUdsFSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_fsm_p->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "dia_UTEngineUdsFSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::TearDown( void )
{
   // destroy the state machine object
   delete m_fsm_p;
   m_fsm_p = nullptr;
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_Processing( void )
{
   m_isServiceAccepted = true;
   m_isServiceInternal = false;

   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_WaitConfTxAndQuit_via_Idle( void )
{
   m_isServiceAccepted = false;
   m_isServiceInternal = false;

   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_WaitConfTxAndQuit_via_Active( void )
{
   setState_Active();

   m_isServiceAccepted = true;
   m_isServiceInternal = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_WaitConfTx_via_Processing()
{
   setState_Processing();

   m_top = 0U;
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReady, nullptr );
   EXPECT_STREQ( "WaitConfTx", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReady, nullptr );
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_PostProcessing()
{
   setState_WaitConfTx_via_Processing();

   m_top = 0U;
   EXPECT_STREQ( "WaitConfTx", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_STREQ( "PostProcessing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_ActiveValidate( void )
{
   setState_Active();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_STREQ( "ActiveValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_IdleValidate( void )
{
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_STREQ( "IdleValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_Active( void )
{
   m_isServiceAccepted = true;
   m_isServiceInternal = false;

   // after a request was processed and the tester is still connected we return to the Active state
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UTEngineUdsFSM, InitialState )
{
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   EXPECT_EQ( 1U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[0U] );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_AcceptInternalRequest )
{
   m_isServiceAccepted = true;
   m_isServiceInternal = true;

   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );

   EXPECT_EQ( 8U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[7U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = true;
   // Trigger Validation ok , Validation complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 20U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, m_callbackSequence[9U] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_COMPLETE, m_callbackSequence[10U] );
   // assume we have received an external request that is accepted. It can be executed immediately
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[11U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[12U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_INTERNAL, m_callbackSequence[13U] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[14U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[15U] );

   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[16U] );
   // enter superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, m_callbackSequence[17U] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, m_callbackSequence[18U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[19U] );

   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_conversationIsInvalid )
{
   m_isConversationValid = false;

   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 2U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_IGNORE_REQUEST, m_callbackSequence[1U] );

   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_AcceptExternalRequest )
{
   m_isServiceAccepted = true;
   m_isServiceInternal = false;

   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );

   EXPECT_EQ( 8U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[7U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = true;
   // Trigger Validation ok , Validation complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 25U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, m_callbackSequence[9U] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_COMPLETE, m_callbackSequence[10U] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[11U] );

   // 1st guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[12U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_INTERNAL, m_callbackSequence[13U] );
   // 2nd guard succeeds
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[14U] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[15U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[16U] );

   // signal diagnosis activity and trigger associated tests
   EXPECT_EQ( DIA_FSM_ACTION_SET_DIAGNOSIS_ACTIVE, m_callbackSequence[17U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TESTS, m_callbackSequence[18U] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[19U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[20U] );

   // change to Active substate and initiate transition to Busy. History will ensure that we return to the Active state
   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[21U] );
   // enter superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, m_callbackSequence[22U] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, m_callbackSequence[23U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[24U] );

   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_RejectExternalRequest )
{
   m_isServiceAccepted = false;
   m_isServiceInternal = false;

   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );

   EXPECT_EQ( 8U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[7U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = true;
   // Trigger Validation ok , Validation complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 21U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, m_callbackSequence[9U] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_COMPLETE, m_callbackSequence[10U] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[11U] );

   // 1st guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[12U] );
   // 2nd guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[13U] );

   // Leave State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[14U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[15U] );

   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[16U] );
   // at this point we know that service was instantiated by the diagnosis framework that will fabricate a negative response
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[17U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[18U] );
   // change to WaitConfTxAndQuit state and send the response
   // enter state WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, m_callbackSequence[19U] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, m_callbackSequence[20U] );

   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_CanelExternalRequest )
{
   m_isServiceAccepted = true;
   m_isServiceInternal = false;

   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   // Trigger Cancel
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 6U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, m_callbackSequence[5U] );

   m_isCanceled = true;

   // Trigger CancelConfirmed
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 12U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_NOP_ACTION, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[7U] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[9U] );

   // Leave ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[10U] );

   // Enter ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[11U] );

   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_CanelExternalRequest_ValidationCheckOk )
{
   m_isServiceAccepted = true;
   m_isServiceInternal = false;

   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   // Trigger Cancel
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 6U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, m_callbackSequence[5U] );

   m_isCanceled = true;

   // Trigger Validation ok , Validation complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 12U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[7U] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[9U] );

   // Leave Active
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[10U] );

   // Enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[11U] );

   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_CanelExternalRequest_ValidationCheckNok )
{
   m_isServiceAccepted = true;
   m_isServiceInternal = false;

   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   // Trigger Cancel
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 6U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, m_callbackSequence[5U] );

   m_isCanceled = true;

   // Trigger Validation NOT ok , Validation failed
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckNok, nullptr );
   EXPECT_EQ( 12U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_VALIDATION_FAILURE, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[7U] );
   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[9U] );

   // Leave Active
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[10U] );

   // Enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[11U] );

   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_CanelExternalRequest_ValidationTimeout )
{
   m_isServiceAccepted = true;
   m_isServiceInternal = false;

   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   // Trigger Cancel
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 6U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, m_callbackSequence[5U] );

   m_isCanceled = true;

   // Trigger Validation timeout
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 12U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[7U] );
   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[9U] );

   // Leave Active
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[10U] );

   // Enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[11U] );

   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIntMsgRxInState_Idle )
{
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );
   EXPECT_EQ( 1U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE, m_callbackSequence[0U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqCheckedInState_Idle )
{
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxOkInState_Idle )
{
   // event evReqRxOk is a trigger event that has no associated action in state Idle
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRxOk, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIdleInState_Idle )
{
   // event evIdle is triggered if the tester has been disconnected. There is no associated action in state Idle
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventResReadyAndQuitInState_Idle )
{
   // event evResReadyAndQuit is used to indicate that a request was processed. There is no associated action in state Idle
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventTimeoutInState_Idle )
{
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_Idle )
{
   // event evIdle is triggered if the tester has been disconnected. There is no associated action in state Idle
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxNotOkInState_Idle )
{
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxNotOk, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventCancelInState_Idle )
{
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIntMsgRxInState_Idle_case_1 )
{
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );
   EXPECT_EQ( 1U, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle )
{
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   EXPECT_STREQ( "IdleValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventResetInState_Idle )
{
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReset, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventCancellationConfirmedInState_Idle )
{
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventStartValidationInState_Idle )
{
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evStartValidation, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventValidationCheckNokInState_Idle )
{
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckNok, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventValidationCheckOkInState_Idle )
{
   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}
///////////////////////////////////////////////////////////////////////////////
//
// State Active
//
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_conversationIsInvalid )
{
   setState_Active();

   m_isConversationValid = false;

   m_top = 0U;
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 2U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_IGNORE_REQUEST, m_callbackSequence[1U] );

   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_AcceptExternalRequest )
{
   setState_Active();

   m_isServiceAccepted = true;
   m_isServiceInternal = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );

   EXPECT_EQ( 8U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[7U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = true;
   // Trigger Validation ok , Validation complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 19U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, m_callbackSequence[9U] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_COMPLETE, m_callbackSequence[10U] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[11U] );

   // guard succeeds
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[12U] );

   // Leave State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[13U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[14U] );

   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[15U] );
   // enter superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, m_callbackSequence[16U] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, m_callbackSequence[17U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[18U] );

   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_AcceptInternalRequest )
{
   setState_Active();

   m_isServiceAccepted = true;
   m_isServiceInternal = true;

   // there should be no difference between handling of internal and external requests in state Active

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );

   EXPECT_EQ( 8U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[7U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = true;
   // Trigger Validation ok , Validation complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 19U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, m_callbackSequence[9U] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_COMPLETE, m_callbackSequence[10U] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[11U] );

   // guard succeeds
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[12U] );
   // Leave State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[13U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[14U] );
   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[15U] );
   // enter superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, m_callbackSequence[16U] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, m_callbackSequence[17U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[18U] );

   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_CancelExternalRequest )
{
   setState_Active();

   m_isServiceAccepted = true;
   m_isServiceInternal = false;


   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 6U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, m_callbackSequence[5U] );

   m_isCanceled = true;

   // Trigger CancelConfirmed
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 12U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_NOP_ACTION, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[7U] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[9U] );

   // Leave ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[10U] );

   // Enter ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[11U] );

   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_CancelExternalRequest_ValidationCheckOk )
{
   setState_Active();

   m_isServiceAccepted = true;
   m_isServiceInternal = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 6U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, m_callbackSequence[5U] );

   m_isCanceled = true;

   // Trigger Validation ok , Validation complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 12U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[7U] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[9U] );

   // Leave ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[10U] );

   // Enter ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[11U] );

   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_CancelExternalRequest_ValidationCheckNok )
{
   setState_Active();

   m_isServiceAccepted = true;
   m_isServiceInternal = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 6U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, m_callbackSequence[5U] );

   m_isCanceled = true;

   // Trigger Validation NOT ok , Validation failed
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckNok, nullptr );
   EXPECT_EQ( 12U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_VALIDATION_FAILURE, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[7U] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[9U] );

   // Leave ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[10U] );

   // Enter ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[11U] );

   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_CancelExternalRequest_ValidationTimeout )
{
   setState_Active();

   m_isServiceAccepted = true;
   m_isServiceInternal = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 6U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, m_callbackSequence[5U] );

   m_isCanceled = true;

   // Trigger Validation NOT ok , Validation failed
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 12U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[7U] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[9U] );

   // Leave ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[10U] );

   // Enter ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[11U] );

   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIntMsgRxInState_Active )
{
   setState_Active();

   m_top = 0U;
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );
   EXPECT_EQ( 1U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE, m_callbackSequence[0U] );
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqCheckedInState_Active )
{
   setState_Active();

   m_isServiceAccepted = true;
   m_isServiceInternal = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   EXPECT_EQ( 0U, m_top );

   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxOkInState_Active )
{
   setState_Active();

   m_isServiceAccepted = true;
   m_isServiceInternal = true;

   // request was validated in Idle state. This event is a trigger event to start processing via the Active state. When processing is done we return
   // to the Active state, because history is enabled

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRxOk, nullptr );
   EXPECT_EQ( 4U, m_top );
   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[0U] );
   // enter superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, m_callbackSequence[1U] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[3U] );

   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIdleInState_Active )
{
   setState_Active();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   EXPECT_EQ( 1U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_SET_DIAGNOSIS_INACTIVE, m_callbackSequence[0U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventResReadyAndQuitInState_Active )
{
   setState_Active();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventTimeoutInState_Active )
{
   setState_Active();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_Active )
{
   setState_Active();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// State Processing
//
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, DeferEventReqRxInState_Processing )
{
   setCallback();
   setState_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );

   m_isCanceled = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 5U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, m_callbackSequence[4U] );
   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 8U, m_top );
   // leave WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, m_callbackSequence[1U] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[2U] );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[4U] );

   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[7U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );

   EXPECT_EQ( 11U, m_top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, m_callbackSequence[9U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[10U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = true;
   // Trigger Validation ok , Validation complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 22U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[11U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, m_callbackSequence[12U] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_COMPLETE, m_callbackSequence[13U] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[14U] );

   // guard succeeds
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[15U] );
   // Leave State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[16U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[17U] );

   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[18U] );
   // enter superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, m_callbackSequence[19U] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, m_callbackSequence[20U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[21U] );

   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIntMsgRxInState_Processing )
{
   setState_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );
   EXPECT_EQ( 1U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE, m_callbackSequence[0U] );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqCheckedInState_Processing )
{
   setState_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxOkInState_Processing )
{
   setState_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRxOk, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIdleInState_Processing )
{
   setState_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, evResReadyAndQuitInState_Processing )
{
   setState_Processing();

   m_isCanceled = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 5U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, m_callbackSequence[4U] );
   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, evResReadyInState_Processing )
{
   setState_Processing();

   m_isCanceled = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReady, nullptr );
   EXPECT_EQ( 4U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, m_callbackSequence[3U] );
   EXPECT_STREQ( "WaitConfTx", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, evTimeoutInState_Processing )
{
   setState_Processing();

   // TBD: currently the action will trigger an evResReadyAndQuit event. In future this event should be triggered by the state machine itself

   m_isCanceled = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 2U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_PROCESSING_TIMEOUT, m_callbackSequence[1U] );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_Processing )
{
   setState_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventCancelInState_Processing )
{
   setState_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 1U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, m_callbackSequence[0U] );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 4U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[3U] );
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventCancelInState_Processing_ResReady )
{
   setState_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 1U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, m_callbackSequence[0U] );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );

   m_isCanceled = true;

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReady, nullptr );
   EXPECT_EQ( 5U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[4U] );
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventCancelInState_Processing_ResReadyAndQuit )
{
   setState_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 1U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, m_callbackSequence[0U] );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );

   m_isCanceled = true;

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 5U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[4U] );
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventCancelInState_Processing_Timeout )
{
   setState_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 1U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, m_callbackSequence[0U] );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );

   m_isCanceled = true;

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 5U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[4U] );
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, DeferEventReqRxInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Active();

   m_isServiceAccepted = true;
   m_isServiceInternal = true;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 8U, m_top );
   // leave WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, m_callbackSequence[1U] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[2U] );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[7U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );

   EXPECT_EQ( 11U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, m_callbackSequence[9U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[10U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = true;
   // Trigger Validation ok , Validation complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 22U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[11U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, m_callbackSequence[12U] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_COMPLETE, m_callbackSequence[13U] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[14U] );
   // 1st guard succeeds
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[15U] );

   // Leave State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[16U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[17U] );

   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[18U] );
   // enter superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, m_callbackSequence[19U] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, m_callbackSequence[20U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[21U] );

   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );
}

TEST_F( dia_UTEngineUdsFSM, EventResReadyInState_Processing_DefferedEventReqRx )
{
   setState_Processing();

   m_isCanceled = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReady, nullptr );

   EXPECT_EQ( 4U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[0U] );
   // leave state Processing
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[1U] );
   // enter state WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, m_callbackSequence[3U] );
   EXPECT_STREQ( "WaitConfTx", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxNotOk, nullptr );

   EXPECT_EQ( 13U, m_top );
   // leave state WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[4U] );
   // leave superstate busy
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[5U] );
   // action for event evConfTxNotOk
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_FAILED, m_callbackSequence[6U] );
   // enter state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[7U] );
   // now we process deffered event evReqRx
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[9U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[10U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[11U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[12U] );
   EXPECT_STREQ( "ActiveValidate", m_fsm_p->getStateName() );
}

TEST_F( dia_UTEngineUdsFSM, EventResReadyAndQuitInState_Processing_DefferedEventReqRx )
{
   setState_Processing();

   m_isCanceled = true;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );

   EXPECT_EQ( 9U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[0U] );
   // leave state Processing
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[1U] );
   // enter state WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION , m_callbackSequence[8U] );
   EXPECT_STREQ( "ActiveValidate", m_fsm_p->getStateName() );
}

TEST_F( dia_UTEngineUdsFSM, EventTimeoutInState_Processing_DefferedEventReqRx )
{
   setState_Processing();

   m_isCanceled = true;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );

   EXPECT_EQ( 9U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[0U] );
   // leave state Processing
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[1U] );
   // enter state WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION , m_callbackSequence[8U] );
   EXPECT_STREQ( "ActiveValidate", m_fsm_p->getStateName() );
}

TEST_F( dia_UTEngineUdsFSM, EventResReadyInState_Processing_DefferedEventReqRx_FsmIsCanceled )
{
   setState_Processing();

   m_isCanceled = true;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReady, nullptr );

   EXPECT_EQ( 9U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[0U] );
   // leave state Processing
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[1U] );
   // enter state WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION , m_callbackSequence[8U] );
   EXPECT_STREQ( "ActiveValidate", m_fsm_p->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// State WaitConfTxAndQuit
//
///////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIntMsgRxInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Idle();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqCheckedInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Idle();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxOkInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Idle();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRxOk, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIdleInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Idle();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, evResReadyAndQuitInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Idle();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, evTimeoutInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Idle();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 1U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_TIMEOUT, m_callbackSequence[0U] );
   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxNotOk, nullptr );
   EXPECT_EQ( 4U, m_top );
   // leave WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_FAILED, m_callbackSequence[2U] );
   // enter Idle as per History
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[3U] );

   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Active();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 3U, m_top );
   // leave WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, m_callbackSequence[1U] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[2U] );
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxNotOkInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Active();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxNotOk, nullptr );
   EXPECT_EQ( 3U, m_top );
   // leave WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_FAILED, m_callbackSequence[1U] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[2U] );
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}
//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, SignalDiagnosisActivityOff_State_Processing )
{
   setState_Processing();

   m_isCanceled = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );            // shall be deferred
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr ); // shall be deferred
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 9U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, m_callbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_DIAGNOSIS_INACTIVE, m_callbackSequence[8U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_AcceptExternalRequest_ValidationFail )
{
   m_isServiceAccepted = false;   // Service is accepted only when all checks are successful
   m_isServiceInternal = false;

   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );

   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = false;
   // Trigger Validation not ok , Validation not complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckNok, nullptr );

   EXPECT_EQ( 16U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_VALIDATION_FAILURE, m_callbackSequence[5U] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[6U] );
   // 1st guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[7U] );
   // 2nd guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[8U] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[9U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[10U] );

   // change to Active substate and initiate transition to Busy. History will ensure that we return to the Active state
   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[11U] );

   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[12U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[13U] );
   // enter state WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, m_callbackSequence[14U] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, m_callbackSequence[15U] );

   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_AcceptExternalRequest_ValidationFail )
{
   setState_Active();

   m_isServiceAccepted = false;   // Service is accepted only when all checks are successful;
   m_isServiceInternal = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evValidationCheckNok, nullptr );

   EXPECT_EQ( 15U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_VALIDATION_FAILURE, m_callbackSequence[5U] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[6U] );
   // 1st guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[7U] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[9U] );

   // change to Active substate and initiate transition to Busy. History will ensure that we return to the Active state
   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[10U] );

   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[11U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[12U] );
   // enter state WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, m_callbackSequence[13U] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, m_callbackSequence[14U] );

   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_AcceptExternalRequest_ValidationTimeout )
{
   m_isServiceAccepted = false;   // Service is accepted only when all checks are successful
   m_isServiceInternal = false;

   m_top = 0U;
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );

   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = false;
   // Trigger Validation timeout , Validation not complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );

   EXPECT_EQ( 17U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_TIMEOUT, m_callbackSequence[6U] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[7U] );
   // 1st guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[8U] );
   // 2nd guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[9U] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[10U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[11U] );

   // change to Active substate and initiate transition to Busy. History will ensure that we return to the Active state
   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[12U] );

   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[13U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[14U] );
   // enter state WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, m_callbackSequence[15U] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, m_callbackSequence[16U] );

   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_AcceptExternalRequest_ValidationTimeout )
{
   setState_Active();

   m_isServiceAccepted = false;   // Service is accepted only when all checks are successful;
   m_isServiceInternal = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 5U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[4U] );

   m_isCanceled                  = false;
   m_isRequestValidationComplete = false;
   // Trigger Validation timeout , Validation not complete
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );

   EXPECT_EQ( 16U, m_top );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_TIMEOUT, m_callbackSequence[6U] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[7U] );
   // 1st guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[8U] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[9U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[10U] );

   // change to Active substate and initiate transition to Busy. History will ensure that we return to the Active state
   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[11U] );

   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[12U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[13U] );
   // enter state WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, m_callbackSequence[14U] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, m_callbackSequence[15U] );

   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxNotOkInState_WaitConfTxAndQuit_DefferedEventIdle )
{
   setState_WaitConfTxAndQuit_via_Active();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxNotOk, nullptr );
   EXPECT_EQ( 4U, m_top );
   // leave WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_FAILED, m_callbackSequence[1U] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_DIAGNOSIS_INACTIVE, m_callbackSequence[3U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// State WaitConfTx
//
///////////////////////////////////////////////////////////////////////////////
//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, evTimeoutInState_WaitConfTx )
{
   setState_WaitConfTx_via_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 1U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_TIMEOUT, m_callbackSequence[0U] );
   EXPECT_STREQ( "WaitConfTx", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxNotOk, nullptr );
   EXPECT_EQ( 5U, m_top );
   // leave WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_FAILED, m_callbackSequence[3U] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[4U] );
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_WaitConfTx )
{
   setState_WaitConfTx_via_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 4U, m_top );
   // leave WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, m_callbackSequence[1U] );
   // enter PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING, m_callbackSequence[3U] );
   EXPECT_STREQ( "PostProcessing", m_fsm_p->getStateName() );
}

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_WaitConfTx_DeferredEventReqRx )
{
   setState_WaitConfTx_via_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 4U, m_top );
   // leave WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, m_callbackSequence[1U] );
   // enter PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING, m_callbackSequence[3U] );
   EXPECT_STREQ( "PostProcessing", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 12U, m_top );
   // leave state PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POSTPROCESSING_TIMER, m_callbackSequence[4U] );
   // leave superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[5U] );
   // enter state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[6U] );
   // now we process deferred event evReqRx
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[9U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[10U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[11U] );
   EXPECT_STREQ( "ActiveValidate", m_fsm_p->getStateName() );
}

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_WaitConfTx_DeferredEventIdle )
{
   setState_WaitConfTx_via_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 4U, m_top );
   // leave WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, m_callbackSequence[1U] );
   // enter PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING, m_callbackSequence[3U] );
   EXPECT_STREQ( "PostProcessing", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 8U, m_top );
   // leave state PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POSTPROCESSING_TIMER, m_callbackSequence[4U] );
   // leave superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[5U] );
   // enter state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[6U] );
   // now we process deferred event evIdle
   EXPECT_EQ( DIA_FSM_ACTION_SET_DIAGNOSIS_INACTIVE, m_callbackSequence[7U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_WaitConfTx_DeferredEventIntMsgRx )
{
   setState_WaitConfTx_via_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 5U, m_top );
   // leave WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, m_callbackSequence[1U] );
   // enter PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE, m_callbackSequence[4U] );
   EXPECT_STREQ( "PostProcessing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxNotOkInState_WaitConfTx )
{
   setState_WaitConfTx_via_Processing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxNotOk, nullptr );
   EXPECT_EQ( 4U, m_top );
   // leave WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_FAILED, m_callbackSequence[2U] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[3U] );
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// State PostProcessing
//
///////////////////////////////////////////////////////////////////////////////
TEST_F( dia_UTEngineUdsFSM, evTimeoutInState_PostProcessing )
{
   setState_PostProcessing();
   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 1U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESSING_TIMEOUT, m_callbackSequence[0U] );
   EXPECT_STREQ( "PostProcessing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, evResReadyAndQuitInState_PostProcessing )
{
   setState_PostProcessing();
   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 3U, m_top );
   // leave PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POSTPROCESSING_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[1U] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[2U] );
   EXPECT_STREQ( "Active", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventIntMsgRx_InState_PostProcessing )
{
   setState_PostProcessing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );

   EXPECT_EQ( 1U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE, m_callbackSequence[0U] );
   EXPECT_STREQ( "PostProcessing", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqChecked_InState_PostProcessing_DefferedEventReqRx )
{
   setState_PostProcessing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );

   EXPECT_EQ( 8U, m_top );
   // leave PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POSTPROCESSING_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[1U] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[2U] );
   // now we process deferred event evReqRx
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[7U] );
   EXPECT_STREQ( "ActiveValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqChecked_InState_PostProcessing_DefferedEventIdle )
{
   setState_PostProcessing();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );

   EXPECT_EQ( 4U, m_top );
   // leave PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POSTPROCESSING_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[1U] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[2U] );
   // now we process deferred event evIdle
   EXPECT_EQ( DIA_FSM_ACTION_SET_DIAGNOSIS_INACTIVE, m_callbackSequence[3U] );
   EXPECT_STREQ( "Idle", m_fsm_p->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// State ActiveValidate
//
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventIdleInState_ActiveValidate )
{
   setState_ActiveValidate();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );

   // event evIdle is deferred
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "ActiveValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventIdleInState_ActiveValidate_WithDeferredEvent )
{
   setState_ActiveValidate();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );

   // event evIdle and evReqRx are deferred
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "ActiveValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventIntMsgRxInState_ActiveValidate )
{
   setState_ActiveValidate();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );

   EXPECT_EQ( 1U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE, m_callbackSequence[0U] );
   EXPECT_STREQ( "ActiveValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqCheckedInState_ActiveValidate_ServiceAccepted_WithDeferredEvent )
{
   setState_ActiveValidate();

   m_isServiceAccepted = true;
   m_isCanceled        = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );

   EXPECT_EQ( 8U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[7U] );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 9U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, m_callbackSequence[8U] );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );

   m_isCanceled = true;

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 17U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[9U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[10U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[11U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[12U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[13U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[14U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[15U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[16U] );
   EXPECT_STREQ( "ActiveValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqCheckedInState_ActiveValidate_ServiceNotAccepted_WithDeferredEvent )
{
   setState_ActiveValidate();

   m_isServiceAccepted = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );

   EXPECT_EQ( 9U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, m_callbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, m_callbackSequence[8U] );
   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 17U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[9U] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, m_callbackSequence[10U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[11U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[12U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[13U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[14U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[15U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[16U] );
   EXPECT_STREQ( "ActiveValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqRxOkInState_ActiveValidate_WithDeferredEvent )
{
   setCallback();
   setState_ActiveValidate();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRxOk, nullptr );

   EXPECT_EQ( 6U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, m_callbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[5U] );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 7U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, m_callbackSequence[6U] );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 15U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[9U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[10U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[11U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[12U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[13U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[14U] );
   EXPECT_STREQ( "ActiveValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventResetInState_ActiveValidate_WithDeferredEvent )
{
   setCallback();
   setState_ActiveValidate();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReset, nullptr );

   EXPECT_EQ( 9U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION , m_callbackSequence[8U] );
   EXPECT_STREQ( "ActiveValidate", m_fsm_p->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// State IdleValidate
//
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventIntMsgRx_InState_IdleValidate )
{
   setState_IdleValidate();

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );

   EXPECT_EQ( 1U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE, m_callbackSequence[0U] );
   EXPECT_STREQ( "IdleValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqChecked_InState_IdleValidate_DefferedEvent_ServiceAcceptedInternal )
{
   setState_IdleValidate();

   m_isServiceAccepted = true;
   m_isServiceInternal = true;
   m_isCanceled        = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );

   EXPECT_EQ( 9U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_INTERNAL, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, m_callbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[8U] );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 10U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, m_callbackSequence[9U] );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );

   m_isCanceled = true;

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 18U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[10U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[11U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[12U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[13U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[14U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[15U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[16U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[17U] );
   EXPECT_STREQ( "IdleValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqChecked_InState_IdleValidate_DefferedEvent_ServiceAccepted )
{
   setState_IdleValidate();

   m_isServiceAccepted = true;
   m_isServiceInternal = false;
   m_isCanceled        = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );

   EXPECT_EQ( 14U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_INTERNAL, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_DIAGNOSIS_ACTIVE, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TESTS, m_callbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[9U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[10U] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, m_callbackSequence[11U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, m_callbackSequence[12U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[13U] );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 15U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, m_callbackSequence[14U] );
   EXPECT_STREQ( "Processing", m_fsm_p->getStateName() );

   m_isCanceled = true;

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 23U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, m_callbackSequence[15U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[16U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[17U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[18U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[19U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[20U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[21U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[22U] );
   EXPECT_STREQ( "ActiveValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqChecked_InState_IdleValidate_DefferedEvent )
{
   setState_IdleValidate();

   m_isServiceAccepted = false;
   m_isServiceInternal = false;
   m_isCanceled        = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );

   EXPECT_EQ( 10U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, m_callbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, m_callbackSequence[8U] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, m_callbackSequence[9U] );
   EXPECT_STREQ( "WaitConfTxAndQuit", m_fsm_p->getStateName() );

   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 18U, m_top );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, m_callbackSequence[10U] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, m_callbackSequence[11U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[12U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[13U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[14U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[15U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[16U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, m_callbackSequence[17U] );
   EXPECT_STREQ( "IdleValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReset_InState_IdleValidate_DefferedEvent )
{
   setState_IdleValidate();

   m_isServiceAccepted = false;
   m_isServiceInternal = false;
   m_isCanceled        = false;

   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evReset, nullptr );

   EXPECT_EQ( 9U, m_top );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, m_callbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, m_callbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, m_callbackSequence[2U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, m_callbackSequence[3U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_VALID, m_callbackSequence[4U] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, m_callbackSequence[5U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, m_callbackSequence[6U] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, m_callbackSequence[7U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION , m_callbackSequence[8U] );
   EXPECT_STREQ( "IdleValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventIdle_InState_IdleValidate_DefferedEvent )
{
   setState_IdleValidate();
   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "IdleValidate", m_fsm_p->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventUnknown_InState_IdleValidate_DefferedEvent )
{
   setState_IdleValidate();
   m_top = 0U;
   m_fsm_p->acceptEvent( dia_EngineUdsFSM::evUnknown, nullptr );
   EXPECT_EQ( 0U, m_top );
   EXPECT_STREQ( "IdleValidate", m_fsm_p->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, createFSM_nullptrParameters )
{
   EXPECT_FALSE( dia_EngineUdsFSM::Fsm::createFSM( nullptr, nullptr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTEngineUdsFSM, resetFsm )
{
   m_fsm_p->reset();
}

// ------------------------------------------------------------------------------------------------

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
// Test several functions of fsmBody
TEST_F( dia_UTEngineUdsFSM, fsmBody_severalFunctions )
{
   FsmEngineUdsBehaviourMock behaviour;

   dia_EngineUdsFSM::FsmBody body( &behaviour );

   EXPECT_EQ( nullptr, body.getStateName() );
   body.reset(); // for coverage call

   dia_EngineUdsFSM::FsmEvent event;
   void**                     arg { nullptr };

   EXPECT_FALSE( body.getEvent( event, arg ) );
   EXPECT_FALSE( body.getDeferredEvent( event, arg ) );

   EXPECT_TRUE( body.addEvent( event, arg ) );
   EXPECT_TRUE( body.addDeferredEvent( event, arg ) );

   dia_EngineUdsFSM::PostProcessingState fsmState;

   body.setState( &fsmState );

   // No event available yet
   body.processEvents();

   // Add an unknown event to process
   ASSERT_TRUE( body.addEvent( dia_EngineUdsFSM::FsmEvent::evUnknown, nullptr ) );
   body.processEvents();

   ASSERT_TRUE( body.addEvent( dia_EngineUdsFSM::FsmEvent::evUnknown, nullptr ) );
   // for coverage in processEvents set nullptr state
   body.setState( nullptr );
   body.processEvents();
}

// ------------------------------------------------------------------------------------------------

// Test some events on dia_EngineUdsFSM::FsmState
TEST_F( dia_UTEngineUdsFSM, callEvents_fsmState )
{
   FsmEngineUdsBehaviourMock behaviour;

   dia_EngineUdsFSM::FsmBody body( &behaviour );

   FsmEngineUdsStateDerived fsmState;

   ASSERT_STREQ( fsmState.getStateName(), "" );
   ASSERT_EQ( fsmState.getParent(), nullptr );
   ASSERT_NO_THROW( fsmState.exit( body, behaviour, nullptr ) );
   ASSERT_NO_THROW( fsmState.reset() );
}
#endif

} // namespace engine

} // namespace dia
