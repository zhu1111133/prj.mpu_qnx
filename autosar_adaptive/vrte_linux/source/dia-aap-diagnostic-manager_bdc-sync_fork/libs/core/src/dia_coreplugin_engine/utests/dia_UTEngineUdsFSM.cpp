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
 * \copyright  (c) 2013-2019 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#include <dia_core.h>
#include <dia_EngineUdsFSM.h>
#include "gtest/gtest.h"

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

constexpr uint16_t DIA_FSM_ACTION_INIT_CONVERSATION  = 0x27U;
constexpr uint16_t DIA_FSM_ACTION_START_CONVERSATION = 0x28U;

constexpr uint16_t DIA_FSM_ACTION_CANCEL_VALIDATION = 0x29U;
constexpr uint16_t DIA_FSM_ACTION_NOP_ACTION        = 0x2AU;

constexpr uint16_t DIA_FSM_GUARD_IS_SERVICE_ACCEPTED    = 0x46U;
constexpr uint16_t DIA_FSM_GUARD_IS_SERVICE_INTERNAL    = 0x47U;
constexpr uint16_t DIA_FSM_GUARD_IS_VALIDATION_COMPLETE = 0x48U;
constexpr uint16_t DIA_FSM_GUARD_IS_CANCELED            = 0x49U;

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
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_ADOPT_REQUEST;
   }

   virtual void vFsmCancelProcessing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CANCEL_PROCESSING;
   }

   virtual void vFsmCleanupProcessing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CLEANUP_PROCESSING;
   }

   virtual void vFsmConfirmationFailed( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CONFIRMATION_FAILED;
   }

   virtual void vFsmConfirmationTimeout( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CONFIRMATION_TIMEOUT;
   }

   virtual void vFsmDispatchInternalMsg( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE;
   }

   virtual void vFsmIgnoreRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_IGNORE_REQUEST;
   }

   virtual void vFsmInitConversation( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INIT_CONVERSATION;
   }

   virtual void vFsmStartConversation( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_CONVERSATION;
   }

   virtual void vFsmInitRx( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INIT_RX;
   }

   virtual void vFsmPostProcessingTimeout( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_POSTPROCESSING_TIMEOUT;
   }

   virtual void vFsmPrepareProcessing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_PREPARE_PROCESSING;
   }

   virtual void vFsmProcessingTimeout( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_PROCESSING_TIMEOUT;
   }

   virtual void vFsmResetRx( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_RESET_RX;
   }

   virtual void vFsmSendResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_RESPONSE;
   }

   virtual void vFsmSetDiagActive( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_DIAGNOSIS_ACTIVE;
   }

   virtual void vFsmSetDiagInactive( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_DIAGNOSIS_INACTIVE;
   }

   virtual void vFsmStartConfirmationTimer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_CONFIRMATION_TIMER;
   }

   virtual void vFsmStartPostProcessing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_POSTPROCESSING;
   }

   virtual void vFsmStartPostProcessingTimer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_POSTPROCESSING_TIMER;
   }

   virtual void vFsmStartProcessing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_PROCESSING;
   }

   virtual void vFsmStartProcessingTimer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_PROCESSING_TIMER;
   }

   virtual void vFsmStartTests( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_TESTS;
   }

   virtual void vFsmStopConfirmationTimer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER;
   }

   virtual void vFsmStopPostProcessingTimer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_STOP_POSTPROCESSING_TIMER;
   }

   virtual void vFsmStopProcessingTimer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_STOP_PROCESSING_TIMER;
   }

   virtual void vFsmStartValidationTimer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_VALIDATION_TIMER;
   }

   virtual void vFsmStopValidationTimer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_STOP_VALIDATION_TIMER;
   }

   virtual void vFsmValidationTimeout( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_VALIDATION_TIMEOUT;
   }

   virtual void vFsmInitValidation( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INIT_VALIDATION;
   }

   virtual void vFsmStartNextValidation( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_NEXT_VALIDATION;
   }

   virtual void vFsmHandleValidationFailure( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_VALIDATION_FAILURE;
   }

   virtual void vFsmFinalizeValidation( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_FINALIZE_VALIDATION;
   }

   virtual void vFsmConfirmationReceived( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CONFIRMATION_RECEIVED;
   }

   virtual void vFsmValidationComplete( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_VALIDATION_COMPLETE;
   }

   virtual void vFsmCancelValidation( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CANCEL_VALIDATION;
   }

   virtual void vFsmNopAction( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_NOP_ACTION;
   }

   // FSM guards
   virtual bool bFsmIsServiceAccepted( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_SERVICE_ACCEPTED;

      return mIsServiceAccepted;
   }

   virtual bool bFsmIsServiceInternal( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_SERVICE_INTERNAL;

      return mIsServiceInternal;
   }

   virtual bool bFsmIsValidationComplete( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_VALIDATION_COMPLETE;

      return mIsRequestValidationComplete;
   }

   virtual bool bFsmIsCanceled( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_CANCELED;

      return mIsCanceled;
   }

   void setState_Processing( void );
   void setState_WaitConfTxAndQuit_via_Idle( void );
   void setState_WaitConfTxAndQuit_via_Active( void );
   void setState_ActiveValidate( void );
   void setState_IdleValidate( void );
   void setState_Active( void );
   void setState_WaitConfTx_via_Processing();
   void setState_PostProcessing();


protected:
   dia_EngineUdsFSM::Fsm* mpFSM;

   bool mIsServiceAccepted;
   bool mIsServiceInternal;
   bool mIsRequestValidationComplete;
   bool mIsCanceled;

   uint16_t mTop;
   uint16_t mCallbackSequence[100];
};

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::SetUp( void )
{
   // create the state machine object
   mTop               = 0U;
   mIsServiceAccepted = false;
   mIsServiceInternal = false;
   mIsCanceled        = false;

   //   mpFSM = new dia_EngineUdsFSM::Fsm(this);
   //   mpFSM->init();
   // create the state machine object
   if( !( dia_EngineUdsFSM::Fsm::createFSM( &mpFSM, this ) ) )
   {
      DIA_TR_WRN( "### STATE MACHINE INITIALIZATION FAILED ###" );

      return;
   }
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::TearDown( void )
{
   // destroy the state machine object
   delete mpFSM;
   mpFSM = nullptr;
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_Processing( void )
{
   mIsServiceAccepted = true;
   mIsServiceInternal = false;

   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_WaitConfTxAndQuit_via_Idle( void )
{
   mIsServiceAccepted = false;
   mIsServiceInternal = false;

   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_WaitConfTxAndQuit_via_Active( void )
{
   setState_Active();

   mIsServiceAccepted = true;
   mIsServiceInternal = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_WaitConfTx_via_Processing()
{
   setState_Processing();

   mTop = 0U;
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReady, nullptr );
   EXPECT_STREQ( "WaitConfTx", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReady, nullptr );
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_PostProcessing()
{
   setState_WaitConfTx_via_Processing();

   mTop = 0U;
   EXPECT_STREQ( "WaitConfTx", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_STREQ( "PostProcessing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_ActiveValidate( void )
{
   setState_Active();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_STREQ( "ActiveValidate", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_IdleValidate( void )
{
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_STREQ( "IdleValidate", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTEngineUdsFSM::setState_Active( void )
{
   mIsServiceAccepted = true;
   mIsServiceInternal = false;

   // after a request was processed and the tester is still connected we return to the Active state
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UTEngineUdsFSM, InitialState )
{
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   EXPECT_EQ( 2U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[1] );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_AcceptInternalRequest )
{
   mIsServiceAccepted = true;
   mIsServiceInternal = true;

   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );

   EXPECT_EQ( 7U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[6] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = true;
   // Trigger Validation ok , Validation complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 20U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_COMPLETE, mCallbackSequence[9] );
   // assume we have received an external request that is accepted. It can be executed immediately
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[11] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_INTERNAL, mCallbackSequence[12] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[13] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[14] );

   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[15] );
   // enter superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, mCallbackSequence[16] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_START_CONVERSATION, mCallbackSequence[17] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, mCallbackSequence[18] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[19] );

   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_AcceptExternalRequest )
{
   mIsServiceAccepted = true;
   mIsServiceInternal = false;

   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );

   EXPECT_EQ( 7U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[6] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = true;
   // Trigger Validation ok , Validation complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 25U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_COMPLETE, mCallbackSequence[9] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[10] );

   // 1st guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[11] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_INTERNAL, mCallbackSequence[12] );
   // 2nd guard succeeds
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[13] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[14] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[15] );

   // signal diagnosis activity and trigger associated tests
   EXPECT_EQ( DIA_FSM_ACTION_SET_DIAGNOSIS_ACTIVE, mCallbackSequence[16] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TESTS, mCallbackSequence[17] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[18] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[19] );

   // change to Active substate and initiate transition to Busy. History will ensure that we return to the Active state
   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[20] );
   // enter superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, mCallbackSequence[21] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_START_CONVERSATION, mCallbackSequence[22] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, mCallbackSequence[23] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[24] );

   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_RejectExternalRequest )
{
   mIsServiceAccepted = false;
   mIsServiceInternal = false;

   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );

   EXPECT_EQ( 7U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[6] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = true;
   // Trigger Validation ok , Validation complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 20U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_COMPLETE, mCallbackSequence[9] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[10] );

   // 1st guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[11] );
   // 2nd guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[12] );

   // Leave State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[13] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[14] );

   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[15] );
   // at this point we know that service was instantiated by the diagnosis framework that will fabricate a negative response
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[16] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[17] );
   // change to WaitConfTxAndQuit state and send the response
   // enter state WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, mCallbackSequence[18] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, mCallbackSequence[19] );

   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_CanelExternalRequest )
{
   mIsServiceAccepted = true;
   mIsServiceInternal = false;

   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   // Trigger Cancel
   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 5U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, mCallbackSequence[4] );

   mIsCanceled = true;

   // Trigger CancelConfirmed
   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 12U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_NOP_ACTION, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[6] );
   //EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[7] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[8] );

   // Leave ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[9] );

   // Enter ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[11] );

   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_CanelExternalRequest_ValidationCheckOk )
{
   mIsServiceAccepted = true;
   mIsServiceInternal = false;

   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   // Trigger Cancel
   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 5U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, mCallbackSequence[4] );

   mIsCanceled = true;

   // Trigger Validation ok , Validation complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 12U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[6] );
   //EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[7] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[8] );

   // Leave Active
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[9] );

   // Enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[11] );

   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_CanelExternalRequest_ValidationCheckNok )
{
   mIsServiceAccepted = true;
   mIsServiceInternal = false;

   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   // Trigger Cancel
   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 5U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, mCallbackSequence[4] );

   mIsCanceled = true;

   // Trigger Validation NOT ok , Validation failed
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckNok, nullptr );
   EXPECT_EQ( 12U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_VALIDATION_FAILURE, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[6] );
   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[8] );

   // Leave Active
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[9] );

   // Enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[11] );

   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_CanelExternalRequest_ValidationTimeout )
{
   mIsServiceAccepted = true;
   mIsServiceInternal = false;

   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   // Trigger Cancel
   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 5U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, mCallbackSequence[4] );

   mIsCanceled = true;

   // Trigger Validation timeout
   mpFSM->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 12U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[6] );
   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[8] );

   // Leave Active
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[9] );

   // Enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[11] );

   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIntMsgRxInState_Idle )
{
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );
   EXPECT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqCheckedInState_Idle )
{
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxOkInState_Idle )
{
   // event evReqRxOk is a trigger event that has no associated action in state Idle
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRxOk, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIdleInState_Idle )
{
   // event evIdle is triggered if the tester has been disconnected. There is no associated action in state Idle
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventResReadyAndQuitInState_Idle )
{
   // event evResReadyAndQuit is used to indicate that a request was processed. There is no associated action in state Idle
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventTimeoutInState_Idle )
{
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_Idle )
{
   // event evIdle is triggered if the tester has been disconnected. There is no associated action in state Idle
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxNotOkInState_Idle )
{
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxNotOk, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventCancelInState_Idle )
{
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIntMsgRxInState_Idle_case_1 )
{
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );
   EXPECT_EQ( 1U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle )
{
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   EXPECT_STREQ( "IdleValidate", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventResetInState_Idle )
{
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReset, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventCancellationConfirmedInState_Idle )
{
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventStartValidationInState_Idle )
{
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evStartValidation, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventValidationCheckNokInState_Idle )
{
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckNok, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventValidationCheckOkInState_Idle )
{
   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}
///////////////////////////////////////////////////////////////////////////////
//
// State Active
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_AcceptExternalRequest )
{
   setState_Active();

   mIsServiceAccepted = true;
   mIsServiceInternal = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );

   EXPECT_EQ( 7U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[6] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = true;
   // Trigger Validation ok , Validation complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 19U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_COMPLETE, mCallbackSequence[9] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[10] );

   // guard succeeds
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[11] );

   // Leave State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[12] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[13] );

   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[14] );
   // enter superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, mCallbackSequence[15] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_START_CONVERSATION, mCallbackSequence[16] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, mCallbackSequence[17] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[18] );

   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_AcceptInternalRequest )
{
   setState_Active();

   mIsServiceAccepted = true;
   mIsServiceInternal = true;

   // there should be no difference between handling of internal and external requests in state Active

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );

   EXPECT_EQ( 7U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[6] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = true;
   // Trigger Validation ok , Validation complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 19U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_COMPLETE, mCallbackSequence[9] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[10] );

   // guard succeeds
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[11] );
   // Leave State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[12] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[13] );
   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[14] );
   // enter superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, mCallbackSequence[15] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_START_CONVERSATION, mCallbackSequence[16] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, mCallbackSequence[17] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[18] );

   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_CancelExternalRequest )
{
   setState_Active();

   mIsServiceAccepted = true;
   mIsServiceInternal = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 5U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, mCallbackSequence[4] );

   mIsCanceled = true;

   // Trigger CancelConfirmed
   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 12U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_NOP_ACTION, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[6] );
   //EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[7] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[8] );

   // Leave ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[9] );

   // Enter ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[11] );

   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_CancelExternalRequest_ValidationCheckOk )
{
   setState_Active();

   mIsServiceAccepted = true;
   mIsServiceInternal = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 5U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, mCallbackSequence[4] );

   mIsCanceled = true;

   // Trigger Validation ok , Validation complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 12U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[6] );
   //EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[7] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[8] );

   // Leave ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[9] );

   // Enter ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[11] );

   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_CancelExternalRequest_ValidationCheckNok )
{
   setState_Active();

   mIsServiceAccepted = true;
   mIsServiceInternal = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 5U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, mCallbackSequence[4] );

   mIsCanceled = true;

   // Trigger Validation NOT ok , Validation failed
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckNok, nullptr );
   EXPECT_EQ( 12U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_VALIDATION_FAILURE, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[6] );
   //EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[7] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[8] );

   // Leave ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[9] );

   // Enter ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[11] );

   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_CancelExternalRequest_ValidationTimeout )
{
   setState_Active();

   mIsServiceAccepted = true;
   mIsServiceInternal = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 5U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_VALIDATION, mCallbackSequence[4] );

   mIsCanceled = true;

   // Trigger Validation NOT ok , Validation failed
   mpFSM->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 12U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[6] );
   //EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[7] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[8] );

   // Leave ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[9] );

   // Enter ReadyForReqRx State
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[11] );

   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIntMsgRxInState_Active )
{
   setState_Active();

   mTop = 0U;
   EXPECT_STREQ( "Active", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );
   EXPECT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE, mCallbackSequence[0] );
   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqCheckedInState_Active )
{
   setState_Active();

   mIsServiceAccepted = true;
   mIsServiceInternal = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   EXPECT_EQ( 0U, mTop );

   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxOkInState_Active )
{
   setState_Active();

   mIsServiceAccepted = true;
   mIsServiceInternal = true;

   // request was validated in Idle state. This event is a trigger event to start processing via the Active state. When processing is done we return
   // to the Active state, because history is enabled

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRxOk, nullptr );
   EXPECT_EQ( 5U, mTop );
   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[0] );
   // enter superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, mCallbackSequence[1] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_START_CONVERSATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[4] );

   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIdleInState_Active )
{
   setState_Active();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   EXPECT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SET_DIAGNOSIS_INACTIVE, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventResReadyAndQuitInState_Active )
{
   setState_Active();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventTimeoutInState_Active )
{
   setState_Active();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_Active )
{
   setState_Active();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// State Processing
//
///////////////////////////////////////////////////////////////////////////////

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, DeferEventReqRxInState_Processing )
{
   setState_Processing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );

   mIsCanceled = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 5U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, mCallbackSequence[4] );
   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 8U, mTop );
   // leave WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, mCallbackSequence[1] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[3] );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[4] );

   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[7] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );

   EXPECT_EQ( 11U, mTop );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, mCallbackSequence[9] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[10] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = true;
   // Trigger Validation ok , Validation complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 23U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[11] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, mCallbackSequence[12] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_COMPLETE, mCallbackSequence[13] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[14] );

   // guard succeeds
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[15] );
   // Leave State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[16] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[17] );

   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[18] );
   // enter superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, mCallbackSequence[19] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_START_CONVERSATION, mCallbackSequence[20] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, mCallbackSequence[21] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[22] );

   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIntMsgRxInState_Processing )
{
   setState_Processing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );
   EXPECT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE, mCallbackSequence[0] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqCheckedInState_Processing )
{
   setState_Processing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxOkInState_Processing )
{
   setState_Processing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRxOk, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIdleInState_Processing )
{
   setState_Processing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, evResReadyAndQuitInState_Processing )
{
   setState_Processing();

   mIsCanceled = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 5U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, mCallbackSequence[4] );
   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, evResReadyInState_Processing )
{
   setState_Processing();

   mIsCanceled = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReady, nullptr );
   EXPECT_EQ( 4U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, mCallbackSequence[3] );
   EXPECT_STREQ( "WaitConfTx", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, evTimeoutInState_Processing )
{
   setState_Processing();

   // TBD: currently the action will trigger an evResReadyAndQuit event. In future this event should be triggered by the state machine itself

   mIsCanceled = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 2U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_PROCESSING_TIMEOUT, mCallbackSequence[1] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_Processing )
{
   setState_Processing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventCancelInState_Processing )
{
   setState_Processing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, mCallbackSequence[0] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 5U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[4] );
   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventCancelInState_Processing_ResReady )
{
   setState_Processing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, mCallbackSequence[0] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );

   mIsCanceled = true;

   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReady, nullptr );
   EXPECT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[5] );
   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventCancelInState_Processing_ResReadyAndQuit )
{
   setState_Processing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, mCallbackSequence[0] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );

   mIsCanceled = true;

   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[5] );
   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventCancelInState_Processing_Timeout )
{
   setState_Processing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, mCallbackSequence[0] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );

   mIsCanceled = true;

   mpFSM->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[5] );
   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, DeferEventReqRxInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Active();

   mIsServiceAccepted = true;
   mIsServiceInternal = true;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 8U, mTop );
   // leave WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, mCallbackSequence[1] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[3] );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[7] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );

   EXPECT_EQ( 11U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, mCallbackSequence[9] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[10] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = true;
   // Trigger Validation ok , Validation complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckOk, nullptr );
   EXPECT_EQ( 23U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[11] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALIDATION_COMPLETE, mCallbackSequence[12] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_COMPLETE, mCallbackSequence[13] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[14] );
   // 1st guard succeeds
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[15] );

   // Leave State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[16] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[17] );

   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[18] );
   // enter superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, mCallbackSequence[19] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_START_CONVERSATION, mCallbackSequence[20] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, mCallbackSequence[21] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[22] );

   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineUdsFSM, EventResReadyInState_Processing_DefferedEventReqRx )
{
   setState_Processing();

   mIsCanceled = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReady, nullptr );

   EXPECT_EQ( 4U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   // leave state Processing
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, mCallbackSequence[1] );
   // enter state WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, mCallbackSequence[3] );
   EXPECT_STREQ( "WaitConfTx", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxNotOk, nullptr );

   EXPECT_EQ( 13U, mTop );
   // leave state WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[4] );
   // leave superstate busy
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[5] );
   // action for event evConfTxNotOk
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_FAILED, mCallbackSequence[6] );
   // enter state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[8] );
   // now we process deffered event evReqRx
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[9] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[11] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[12] );
   EXPECT_STREQ( "ActiveValidate", mpFSM->getStateName() );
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

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqCheckedInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Idle();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxOkInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Idle();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRxOk, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventIdleInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Idle();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, evResReadyAndQuitInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Idle();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, evTimeoutInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Idle();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_TIMEOUT, mCallbackSequence[0] );
   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxNotOk, nullptr );
   EXPECT_EQ( 5U, mTop );
   // leave WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_FAILED, mCallbackSequence[2] );
   // enter Idle as per History
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[4] );

   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Active();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 4U, mTop );
   // leave WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, mCallbackSequence[1] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[3] );
   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxNotOkInState_WaitConfTxAndQuit )
{
   setState_WaitConfTxAndQuit_via_Active();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxNotOk, nullptr );
   EXPECT_EQ( 4U, mTop );
   // leave WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_FAILED, mCallbackSequence[1] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[3] );
   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}
//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, SignalDiagnosisActivityOff_State_Processing )
{
   setState_Processing();

   mIsCanceled = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );            // shall be deferred
   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr ); // shall be deferred
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 10U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_DIAGNOSIS_INACTIVE, mCallbackSequence[9] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_AcceptExternalRequest_ValidationFail )
{
   mIsServiceAccepted = false; // Service is accepted only when all checks are successful
   mIsServiceInternal = false;

   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );

   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = false;
   // Trigger Validation not ok , Validation not complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckNok, nullptr );

   EXPECT_EQ( 15U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_VALIDATION_FAILURE, mCallbackSequence[4] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[5] );
   // 1st guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[6] );
   // 2nd guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[7] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[9] );

   // change to Active substate and initiate transition to Busy. History will ensure that we return to the Active state
   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[10] );

   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[11] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[12] );
   // enter state WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, mCallbackSequence[13] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, mCallbackSequence[14] );

   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_AcceptExternalRequest_ValidationFail )
{
   setState_Active();

   mIsServiceAccepted = false; // Service is accepted only when all checks are successful;
   mIsServiceInternal = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = false;
   // Trigger Validation ok , Validation not complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evValidationCheckNok, nullptr );

   EXPECT_EQ( 14U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_VALIDATION_FAILURE, mCallbackSequence[4] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[5] );
   // 1st guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[6] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[8] );

   // change to Active substate and initiate transition to Busy. History will ensure that we return to the Active state
   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[9] );

   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[11] );
   // enter state WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, mCallbackSequence[12] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, mCallbackSequence[13] );

   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Idle_AcceptExternalRequest_ValidationTimeout )
{
   mIsServiceAccepted = false; // Service is accepted only when all checks are successful
   mIsServiceInternal = false;

   mTop = 0U;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );

   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = false;
   // Trigger Validation timeout , Validation not complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );

   EXPECT_EQ( 16U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_TIMEOUT, mCallbackSequence[5] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[6] );
   // 1st guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[7] );
   // 2nd guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[8] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[9] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[10] );

   // change to Active substate and initiate transition to Busy. History will ensure that we return to the Active state
   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[11] );

   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[12] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[13] );
   // enter state WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, mCallbackSequence[14] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, mCallbackSequence[15] );

   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventReqRxInState_Active_AcceptExternalRequest_ValidationTimeout )
{
   setState_Active();

   mIsServiceAccepted = false; // Service is accepted only when all checks are successful;
   mIsServiceInternal = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   EXPECT_EQ( 4U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[3] );

   mIsCanceled                  = false;
   mIsRequestValidationComplete = false;
   // Trigger Validation timeout , Validation not complete
   mpFSM->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );

   EXPECT_EQ( 15U, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATION_TIMEOUT, mCallbackSequence[5] );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[6] );
   // 1st guard fails
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[7] );

   // Leave IdleValidate State
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[9] );

   // change to Active substate and initiate transition to Busy. History will ensure that we return to the Active state
   // leave state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[10] );

   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[11] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[12] );
   // enter state WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, mCallbackSequence[13] );
   // enter state Processing
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, mCallbackSequence[14] );

   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxNotOkInState_WaitConfTxAndQuit_DefferedEventIdle )
{
   setState_WaitConfTxAndQuit_via_Active();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxNotOk, nullptr );
   EXPECT_EQ( 5U, mTop );
   // leave WaitConfTxAndQuit
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_FAILED, mCallbackSequence[1] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_DIAGNOSIS_INACTIVE, mCallbackSequence[4] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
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

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_TIMEOUT, mCallbackSequence[0] );
   EXPECT_STREQ( "WaitConfTx", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxNotOk, nullptr );
   EXPECT_EQ( 6U, mTop );
   // leave WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_FAILED, mCallbackSequence[3] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[5] );
   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_WaitConfTx )
{
   setState_WaitConfTx_via_Processing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 4U, mTop );
   // leave WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, mCallbackSequence[1] );
   // enter PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING, mCallbackSequence[3] );
   EXPECT_STREQ( "PostProcessing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_WaitConfTx_DeferredEventReqRx )
{
   setState_WaitConfTx_via_Processing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 4U, mTop );
   // leave WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, mCallbackSequence[1] );
   // enter PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING, mCallbackSequence[3] );
   EXPECT_STREQ( "PostProcessing", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 12U, mTop );
   // leave state PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POSTPROCESSING_TIMER, mCallbackSequence[4] );
   // leave superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[5] );
   // enter state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[7] );
   // now we process deferred event evReqRx
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[9] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[11] );
   EXPECT_STREQ( "ActiveValidate", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_WaitConfTx_DeferredEventIdle )
{
   setState_WaitConfTx_via_Processing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 4U, mTop );
   // leave WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, mCallbackSequence[1] );
   // enter PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING, mCallbackSequence[3] );
   EXPECT_STREQ( "PostProcessing", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 9U, mTop );
   // leave state PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POSTPROCESSING_TIMER, mCallbackSequence[4] );
   // leave superstate Busy
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[5] );
   // enter state ReadyForReqRx
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[7] );
   // now we process deferred event evIdle
   EXPECT_EQ( DIA_FSM_ACTION_SET_DIAGNOSIS_INACTIVE, mCallbackSequence[8] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineUdsFSM, EventConfTxOkInState_WaitConfTx_DeferredEventIntMsgRx )
{
   setState_WaitConfTx_via_Processing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 5U, mTop );
   // leave WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, mCallbackSequence[1] );
   // enter PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_POSTPROCESSING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE, mCallbackSequence[4] );
   EXPECT_STREQ( "PostProcessing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineUdsFSM, EventConfTxNotOkInState_WaitConfTx )
{
   setState_WaitConfTx_via_Processing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxNotOk, nullptr );
   EXPECT_EQ( 5U, mTop );
   // leave WaitConfTx
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_FAILED, mCallbackSequence[2] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[4] );
   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// State PostProcessing
//
///////////////////////////////////////////////////////////////////////////////
TEST_F( dia_UTEngineUdsFSM, evTimeoutInState_PostProcessing )
{
   setState_PostProcessing();
   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evTimeout, nullptr );
   EXPECT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESSING_TIMEOUT, mCallbackSequence[0] );
   EXPECT_STREQ( "PostProcessing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, evResReadyAndQuitInState_PostProcessing )
{
   setState_PostProcessing();
   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );
   EXPECT_EQ( 4U, mTop );
   // leave PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POSTPROCESSING_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[1] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[3] );
   EXPECT_STREQ( "Active", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventIntMsgRx_InState_PostProcessing )
{
   setState_PostProcessing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );

   EXPECT_EQ( 1U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE, mCallbackSequence[0] );
   EXPECT_STREQ( "PostProcessing", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqChecked_InState_PostProcessing_DefferedEventReqRx )
{
   setState_PostProcessing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );

   EXPECT_EQ( 8U, mTop );
   // leave PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POSTPROCESSING_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[1] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[3] );
   // now we process deferred event evReqRx
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[7] );
   EXPECT_STREQ( "ActiveValidate", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqChecked_InState_PostProcessing_DefferedEventIdle )
{
   setState_PostProcessing();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evResReadyAndQuit, nullptr );

   EXPECT_EQ( 5U, mTop );
   // leave PostProcessing
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POSTPROCESSING_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[1] );
   // enter Active
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[3] );
   // now we process deferred event evIdle
   EXPECT_EQ( DIA_FSM_ACTION_SET_DIAGNOSIS_INACTIVE, mCallbackSequence[4] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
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

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );

   // event evIdle is deferred
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "ActiveValidate", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventIdleInState_ActiveValidate_WithDeferredEvent )
{
   setState_ActiveValidate();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );

   // event evIdle and evReqRx are deferred
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "ActiveValidate", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventIntMsgRxInState_ActiveValidate )
{
   setState_ActiveValidate();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );

   EXPECT_EQ( 1U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE, mCallbackSequence[0] );
   EXPECT_STREQ( "ActiveValidate", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqCheckedInState_ActiveValidate_ServiceAccepted_WithDeferredEvent )
{
   setState_ActiveValidate();

   mIsServiceAccepted = true;
   mIsCanceled        = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );

   EXPECT_EQ( 9U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONVERSATION, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[8] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 10U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, mCallbackSequence[9] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );

   mIsCanceled = true;

   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 18U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[11] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[12] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[13] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[14] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[15] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[16] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[17] );
   EXPECT_STREQ( "ActiveValidate", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqCheckedInState_ActiveValidate_ServiceNotAccepted_WithDeferredEvent )
{
   setState_ActiveValidate();

   mIsServiceAccepted = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );

   EXPECT_EQ( 9U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, mCallbackSequence[8] );
   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 17U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[9] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[11] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[12] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[13] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[14] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[15] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[16] );
   EXPECT_STREQ( "ActiveValidate", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqRxOkInState_ActiveValidate_WithDeferredEvent )
{
   setState_ActiveValidate();

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRxOk, nullptr );

   EXPECT_EQ( 7U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONVERSATION, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[6] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 8U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, mCallbackSequence[7] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 16U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[9] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[11] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[12] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[13] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[14] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[15] );
   EXPECT_STREQ( "ActiveValidate", mpFSM->getStateName() );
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

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIntMsgRx, nullptr );

   EXPECT_EQ( 1U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_ACTION_DISPATCH_INTERNAL_MESSAGE, mCallbackSequence[0] );
   EXPECT_STREQ( "IdleValidate", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqChecked_InState_IdleValidate_DefferedEvent_ServiceAcceptedInternal )
{
   setState_IdleValidate();

   mIsServiceAccepted = true;
   mIsServiceInternal = true;
   mIsCanceled        = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );

   EXPECT_EQ( 10U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_INTERNAL, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONVERSATION, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[9] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 11U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, mCallbackSequence[10] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );

   mIsCanceled = true;

   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 19U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, mCallbackSequence[11] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[12] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[13] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[14] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[15] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[16] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[17] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[18] );
   EXPECT_STREQ( "IdleValidate", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqChecked_InState_IdleValidate_DefferedEvent_ServiceAccepted )
{
   setState_IdleValidate();

   mIsServiceAccepted = true;
   mIsServiceInternal = false;
   mIsCanceled        = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );

   EXPECT_EQ( 15U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_INTERNAL, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_DIAGNOSIS_ACTIVE, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TESTS, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[9] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_PROCESSING, mCallbackSequence[11] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONVERSATION, mCallbackSequence[12] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING_TIMER, mCallbackSequence[13] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[14] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancel, nullptr );
   EXPECT_EQ( 16U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, mCallbackSequence[15] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );

   mIsCanceled = true;

   mpFSM->acceptEvent( dia_EngineUdsFSM::evCancellationConfirmed, nullptr );
   EXPECT_EQ( 24U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_PROCESSING_TIMER, mCallbackSequence[16] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[17] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[18] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[19] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[20] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[21] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[22] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[23] );
   EXPECT_STREQ( "ActiveValidate", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventReqChecked_InState_IdleValidate_DefferedEvent )
{
   setState_IdleValidate();

   mIsServiceAccepted = false;
   mIsServiceInternal = false;
   mIsCanceled        = false;

   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqRx, nullptr );
   mpFSM->acceptEvent( dia_EngineUdsFSM::evReqChecked, nullptr );

   EXPECT_EQ( 10U, mTop );
   // get and validate the incoming request
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SERVICE_ACCEPTED, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_VALIDATION_TIMER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_VALIDATION, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_RX, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_START_PROCESSING, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_CLEANUP_PROCESSING, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_START_CONFIRMATION_TIMER, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, mCallbackSequence[9] );
   EXPECT_STREQ( "WaitConfTxAndQuit", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_EngineUdsFSM::evConfTxOk, nullptr );
   EXPECT_EQ( 18U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_CONFIRMATION_TIMER, mCallbackSequence[10] );
   EXPECT_EQ( DIA_FSM_ACTION_CONFIRMATION_RECEIVED, mCallbackSequence[11] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_CONVERSATION, mCallbackSequence[12] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_RX, mCallbackSequence[13] );
   EXPECT_EQ( DIA_FSM_ACTION_ADOPT_REQUEST, mCallbackSequence[14] );
   EXPECT_EQ( DIA_FSM_ACTION_START_VALIDATION_TIMER, mCallbackSequence[15] );
   EXPECT_EQ( DIA_FSM_ACTION_INIT_VALIDATION, mCallbackSequence[16] );
   EXPECT_EQ( DIA_FSM_ACTION_START_NEXT_VALIDATION, mCallbackSequence[17] );
   EXPECT_STREQ( "IdleValidate", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventIdle_InState_IdleValidate_DefferedEvent )
{
   setState_IdleValidate();
   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evIdle, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "IdleValidate", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTEngineUdsFSM, EventUnknown_InState_IdleValidate_DefferedEvent )
{
   setState_IdleValidate();
   mTop = 0U;
   mpFSM->acceptEvent( dia_EngineUdsFSM::evUnknown, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "IdleValidate", mpFSM->getStateName() );
}

} // namespace engine

} // namespace dia
