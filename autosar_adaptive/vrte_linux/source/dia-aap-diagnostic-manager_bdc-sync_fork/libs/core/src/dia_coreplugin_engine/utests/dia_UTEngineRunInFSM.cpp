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
 * \copyright  (c) 2013-2019 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#if 0

#ifndef __INCLUDED_DIA_COMMON__
#include "common/framework/application/dia_common.h"
#endif

#include "common/framework/fsm/generated/dia_EngineRunInFSM.cpp"
#include "gtest/gtest.h"

#define DIA_FSM_ACTION_INITIALIZE                     0x01
#define DIA_FSM_ACTION_LOAD_REQUESTS                  0x02
#define DIA_FSM_ACTION_DIAGNOSIS_ACTIVE               0x03
#define DIA_FSM_ACTION_DIAGNOSIS_INACTIVE             0x04
#define DIA_FSM_ACTION_START_MONITORING               0x05
#define DIA_FSM_ACTION_STOP_MONITORING                0x06
#define DIA_FSM_ACTION_GET_REQUEST                    0x07
#define DIA_FSM_ACTION_LOG_ERROR                      0x08
#define DIA_FSM_ACTION_HANDLE_ERROR                   0x09
#define DIA_FSM_ACTION_START_TIMER                    0x0A
#define DIA_FSM_ACTION_STOP_TIMER                     0x0B
#define DIA_FSM_ACTION_SEND_REQUEST                   0x0C
#define DIA_FSM_ACTION_LOG_RESULT                     0x0D
#define DIA_FSM_ACTION_RELOAD_COMMANDS                0x12
#define DIA_FSM_ACTION_INITIALIZE_PROCESSING          0x13
#define DIA_FSM_ACTION_FINALIZE_PROCESSING            0x14
#define DIA_FSM_ACTION_EVALUATE_RESULT                0x15
#define DIA_FSM_ACTION_START_POLLING_TIMER            0x16
#define DIA_FSM_ACTION_STOP_POLLING_TIMER             0x17
#define DIA_FSM_ACTION_INITIALIZE_POLLING             0x18
#define DIA_FSM_ACTION_FINALIZE_POLLING               0x19
#define DIA_FSM_ACTION_SEND_REQUEST_RESULT            0x1A
#define DIA_FSM_ACTION_INITIALIZE_RUNIN               0x1D
#define DIA_FSM_ACTION_FINALIZE_RUNIN                 0x1E
#define DIA_FSM_ACTION_SEQUENCE_COMPLETE              0x1F

#define DIA_FSM_GUARD_IS_RUNIN_ACTIVATED              0x0E
#define DIA_FSM_GUARD_IS_VALID_REQUEST                0x0F
#define DIA_FSM_GUARD_CAN_PROCEED                     0x10
#define DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY           0x11
#define DIA_FSM_GUARD_WAS_COMPLETED                   0x1B
#define DIA_FSM_GUARD_NEED_TO_POLL_FOR_RESPONSE       0x1C

#define DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE      0x20
#define DIA_FSM_ACTION_FINALIZE                       0x21
#define DIA_FSM_ACTION_INITIALIZE_POSTPROCESSING      0x22
#define DIA_FSM_ACTION_LOAD_POSTPROCESSING_COMMANDS   0x23

//-----------------------------------------------------------------------------

class dia_UTEngineRunInFSM
   : public ::testing::Test,
     public dia_EngineRunInFSM::FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions
   virtual void vFsmInitialize( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INITIALIZE;
   }

   virtual void vFsmLoadRequests( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_LOAD_REQUESTS;
   }

   virtual void vFsmDiagnosisActive( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_DIAGNOSIS_ACTIVE;
   }

   virtual void vFsmDiagnosisInactive( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_DIAGNOSIS_INACTIVE;
   }

   virtual void vFsmStartMonitoring( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_MONITORING;
   }

   virtual void vFsmStopMonitoring( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_STOP_MONITORING;
   }

   virtual void vFsmGetRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_GET_REQUEST;
   }

   virtual void vFsmLogError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_LOG_ERROR;
   }

   virtual void vFsmHandleError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_ERROR;
   }

   virtual void vFsmStartTimer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_TIMER;
   }

   virtual void vFsmStopTimer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_STOP_TIMER;
   }

   virtual void vFsmSendRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST;
   }

   virtual void vFsmLogResult( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_LOG_RESULT;
   }

   virtual void vFsmReloadCommands( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_RELOAD_COMMANDS;
   }

   virtual void vFsmInitializeProcessing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INITIALIZE_PROCESSING;
   }

   virtual void vFsmFinalizeProcessing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_FINALIZE_PROCESSING;
   }

   virtual void vFsmEvaluateResult( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_EVALUATE_RESULT;
   }

   virtual void vFsmStartPollingTimer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_POLLING_TIMER;
   }

   virtual void vFsmInitializePolling( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INITIALIZE_POLLING;
   }

   virtual void vFsmStopPollingTimer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_STOP_POLLING_TIMER;
   }

   virtual void vFsmFinalizePolling( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_FINALIZE_POLLING;
   }

   virtual void vFsmSendRequestResult( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_RESULT;
   }

   virtual void vFsmInitializeRunIn( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INITIALIZE_RUNIN;
   }

   virtual void vFsmFinalizeRunIn( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_FINALIZE_RUNIN;
   }

   virtual void vFsmSequenceComplete( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEQUENCE_COMPLETE;
   }

   virtual void vFsmFinalize( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_FINALIZE;
   }

   virtual void vFsmInitializePostProcessing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INITIALIZE_POSTPROCESSING;
   }

   virtual void vFsmLoadPostProcessingCommands( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_LOAD_POSTPROCESSING_COMMANDS;
   }

   // FSM guards
   virtual bool bFsmIsRunInActivated( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_RUNIN_ACTIVATED;return mIsRunInActivated;
   }

   virtual bool bFsmIsValidRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_VALID_REQUEST;return mIsValidRequest;
   }

   virtual bool bFsmCanProceed( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_CAN_PROCEED;return mCanProceed;
   }

   virtual bool bFsmWasSentSuccessfully( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY;return mWasSentSuccessfully;
   }

   virtual bool bWasCompleted( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_WAS_COMPLETED;return mWasCompleted;
   }

   virtual bool bFsmNeedToPollForResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_NEED_TO_POLL_FOR_RESPONSE;return mNeedToPollForResponse;
   }

   virtual bool bFsmIsPostProcessingComplete( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE;return mIsPostProcessingComplete;
   }

   void setState_ActiveIdle( void );
   void setState_GetRequest( void );
   void setState_ErrorHandling( void );
   void setState_SendRequest( void );
   void setState_WaitForResponse( void );
   void setState_PollForResponse( void );
   void setState_Final( void );


protected:
   dia_EngineRunInFSM::Fsm* mpFSM;

   bool mIsRunInActivated;
   bool mIsValidRequest;
   bool mCanProceed;
   bool mWasSentSuccessfully;
   bool mWasCompleted;
   bool mNeedToPollForResponse;
   bool mIsPostProcessingComplete;

   int mTop;
   int mCallbackSequence[100];
};

//-----------------------------------------------------------------------------

void dia_UTEngineRunInFSM::SetUp( void )
{
   // create the state machine object
   mTop                      = 0;
   mIsRunInActivated         = false;
   mIsValidRequest           = false;
   mCanProceed               = false;
   mWasSentSuccessfully      = false;
   mWasCompleted             = false;
   mNeedToPollForResponse    = false;
   mIsPostProcessingComplete = false;

   mpFSM = new dia_EngineRunInFSM::Fsm( this );
   mpFSM->init();
}

//-----------------------------------------------------------------------------

void dia_UTEngineRunInFSM::TearDown( void )
{
   // create the state machine object
   delete mpFSM;
   mpFSM = nullptr;
}

//-----------------------------------------------------------------------------

void dia_UTEngineRunInFSM::setState_ActiveIdle( void )
{
   setState_GetRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evDone, 0 );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
   mTop = 0;
}

void dia_UTEngineRunInFSM::setState_GetRequest( void )
{
   mIsRunInActivated = true;

   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineRunInFSM::evStart, 0 );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
   mTop = 0;
}

void dia_UTEngineRunInFSM::setState_ErrorHandling( void )
{
   setState_GetRequest();

   mIsValidRequest = false;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessRequest, 0 );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
   mTop = 0;
}

void dia_UTEngineRunInFSM::setState_SendRequest( void )
{
   setState_GetRequest();

   mIsValidRequest = true;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessRequest, 0 );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
   mTop = 0;
}

void dia_UTEngineRunInFSM::setState_WaitForResponse( void )
{
   setState_SendRequest();

   mWasSentSuccessfully = true;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evRequestSent, 0 );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
   mTop = 0;
}

void dia_UTEngineRunInFSM::setState_PollForResponse( void )
{
   setState_SendRequest();

   mWasSentSuccessfully   = true;
   mNeedToPollForResponse = true;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evRequestSent, 0 );
   EXPECT_STREQ( "PollForResponse", mpFSM->getStateName() );

   mTop = 0;
}

void dia_UTEngineRunInFSM::setState_Final( void )
{
   setState_GetRequest();

   mIsPostProcessingComplete = true;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evDone, 0 );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );

   mTop = 0;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, InitialState )
{
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[0] );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE IDLE
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineRunInFSM, evUnknown_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineRunInFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStart_Idle_RunInNotActivated )
{
   mTop              = 0;
   mIsRunInActivated = false;

   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineRunInFSM::evStart, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_RUNIN_ACTIVATED, mCallbackSequence[0] );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStart_Idle_RunInActivated )
{
   mTop              = 0;
   mIsRunInActivated = true;

   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineRunInFSM::evStart, 0 );
   EXPECT_EQ( 6, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_RUNIN_ACTIVATED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_RUNIN, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_REQUESTS, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_ACTIVE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_START_MONITORING, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[5] );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evDone_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineRunInFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTerminate_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineRunInFSM::evTerminate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStop_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineRunInFSM::evStop, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evResponseReceived_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineRunInFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evPollingTimeout_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineRunInFSM::evPollingTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessRequest_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessRequest, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evErrorHandled_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineRunInFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessingFailed_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTimeout_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineRunInFSM::evTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evRequestSent_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineRunInFSM::evRequestSent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessed_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE GetRequest
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineRunInFSM, evUnknown_GetRequest )
{
   setState_GetRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStart_GetRequest )
{
   setState_GetRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStop_GetRequest )
{
   setState_GetRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evStop, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evDone_GetRequest_PostProcessingComplete )
{
   setState_GetRequest();

   mIsPostProcessingComplete = true;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evDone, 0 );
   EXPECT_EQ( 6, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_SEQUENCE_COMPLETE, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[5] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evDone_GetRequest_PostProcessingNotComplete )
{
   setState_GetRequest();

   mIsPostProcessingComplete = false;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evDone, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0] );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTerminate_GetRequest )
{
   setState_GetRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evTerminate, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_POSTPROCESSING, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_POSTPROCESSING_COMMANDS, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[2] );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessRequest_GetRequest_RequestIsValid )
{
   setState_GetRequest();

   mIsValidRequest = true;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessRequest, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALID_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_PROCESSING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST, mCallbackSequence[3] );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessRequest_GetRequest_RequestIsNotValid )
{
   setState_GetRequest();

   mIsValidRequest = false;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessRequest, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALID_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[2] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evErrorHandled_GetRequest )
{
   setState_GetRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessingFailed_GetRequest )
{
   setState_GetRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTimeout_GetRequest )
{
   setState_GetRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evRequestSent_GetRequest )
{
   setState_GetRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evRequestSent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessed_GetRequest )
{
   setState_GetRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evResponseReceived_GetRequest )
{
   setState_GetRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evPollingTimeout_GetRequest )
{
   setState_GetRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evPollingTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE ErrorHandling
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineRunInFSM, evUnknown_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStart_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStop_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evStop, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessRequest_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessRequest, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evErrorHandled_ErrorHandling_CanProceed )
{
   setState_ErrorHandling();

   mCanProceed = true;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evErrorHandled, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_CAN_PROCEED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[1] );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evErrorHandled_ErrorHandling_CannotProceed )
{
   setState_ErrorHandling();

   mCanProceed = false;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evErrorHandled, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_CAN_PROCEED, mCallbackSequence[0] );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessingFailed_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTimeout_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evRequestSent_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evRequestSent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessed_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evDone_ErrorHandling_PostProcessingComplete )
{
   setState_ErrorHandling();

   mIsPostProcessingComplete = true;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evDone, 0 );
   EXPECT_EQ( 6, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_SEQUENCE_COMPLETE, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[5] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evDone_ErrorHandling_PostProcessingNotComplete )
{
   setState_ErrorHandling();

   mIsPostProcessingComplete = false;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evDone, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0] );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTerminate_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evTerminate, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_POSTPROCESSING, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_POSTPROCESSING_COMMANDS, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[2] );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evResponseReceived_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evPollingTimeout_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evPollingTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE SendRequest
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineRunInFSM, evUnknown_SendRequest )
{
   setState_SendRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStart_SendRequest )
{
   setState_SendRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStop_SendRequest )
{
   setState_SendRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evStop, 0 );
   EXPECT_EQ( 6, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[5] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evDone_SendRequest_PostProcessingComplete )
{
   setState_SendRequest();

   mIsPostProcessingComplete = true;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evDone, 0 );
   EXPECT_EQ( 8, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_SEQUENCE_COMPLETE, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[7] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evDone_SendRequest_PostProcessingNotComplete )
{
   setState_SendRequest();

   mIsPostProcessingComplete = false;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evDone, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[2] );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTerminate_SendRequest )
{
   setState_SendRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evTerminate, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_POSTPROCESSING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_POSTPROCESSING_COMMANDS, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[4] );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessRequest_SendRequest )
{
   setState_SendRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessRequest, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evErrorHandled_SendRequest )
{
   setState_SendRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessingFailed_SendRequest )
{
   setState_SendRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[3] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTimeout_SendRequest )
{
   setState_SendRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evTimeout, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[3] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evRequestSent_SendRequest_WasSuccessFullySent_NoNeedToPollForResponse )
{
   setState_SendRequest();

   mWasSentSuccessfully   = true;
   mNeedToPollForResponse = false;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evRequestSent, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_NEED_TO_POLL_FOR_RESPONSE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY, mCallbackSequence[2] );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evRequestSent_SendRequest_WasSuccessFullySent_NeedToPollForResponse )
{
   setState_SendRequest();

   mWasSentSuccessfully   = true;
   mNeedToPollForResponse = true;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evRequestSent, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_NEED_TO_POLL_FOR_RESPONSE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_START_POLLING_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_POLLING, mCallbackSequence[3] );
   EXPECT_STREQ( "PollForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evRequestSent_SendRequest_WasNotSuccessFullySent )
{
   setState_SendRequest();

   mWasSentSuccessfully = false;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evRequestSent, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY, mCallbackSequence[1] );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessed_SendRequest )
{
   setState_SendRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evResponseReceived_SendRequest )
{
   setState_SendRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evPollingTimeout_SendRequest )
{
   setState_SendRequest();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evPollingTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE WaitForResponse
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineRunInFSM, evUnknown_WaitForResponse )
{
   setState_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStart_WaitForResponse )
{
   setState_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStop_WaitForResponse )
{
   setState_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evStop, 0 );
   EXPECT_EQ( 6, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[5] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evDone_WaitForResponse_PostProcessingComplete )
{
   setState_WaitForResponse();

   mIsPostProcessingComplete = true;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evDone, 0 );
   EXPECT_EQ( 8, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_SEQUENCE_COMPLETE, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[7] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evDone_WaitForResponse_PostProcessingNotComplete )
{
   setState_WaitForResponse();

   mIsPostProcessingComplete = false;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evDone, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[2] );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessRequest_WaitForResponse )
{
   setState_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessRequest, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTerminate_WaitForResponse )
{
   setState_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evTerminate, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_POSTPROCESSING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_POSTPROCESSING_COMMANDS, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[4] );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evErrorHandled_WaitForResponse )
{
   setState_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessingFailed_WaitForResponse )
{
   setState_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[3] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTimeout_WaitForResponse )
{
   setState_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evTimeout, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[3] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evRequestSent_WaitForResponse )
{
   setState_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evRequestSent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessed_WaitForResponse_WasCompleted )
{
   setState_WaitForResponse();

   mWasCompleted = true;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessed, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_COMPLETED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_RESULT, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[4] );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessed_WaitForResponse_WasNotCompleted )
{
   setState_WaitForResponse();

   mWasCompleted = false;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessed, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_COMPLETED, mCallbackSequence[0] );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evPollingTimeout_WaitForResponse )
{
   setState_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evPollingTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evResponseReceived_WaitForResponse )
{
   setState_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evResponseReceived, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_RESULT, mCallbackSequence[0] );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE PollForResponse
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineRunInFSM, evUnknown_PollForResponse )
{
   setState_PollForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "PollForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStart_PollForResponse )
{
   setState_PollForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "PollForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStop_PollForResponse )
{
   setState_PollForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evStop, 0 );
   EXPECT_EQ( 8, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POLLING_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_POLLING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[7] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evDone_PollForResponse_PostProcessingComplete )
{
   setState_PollForResponse();

   mIsPostProcessingComplete = true;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evDone, 0 );
   EXPECT_EQ( 10, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POLLING_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_POLLING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_SEQUENCE_COMPLETE, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[9] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evDone_PollForResponse_PostProcessingNotComplete )
{
   setState_PollForResponse();

   mIsPostProcessingComplete = false;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evDone, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POLLING_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_POLLING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[4] );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}


//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessRequest_PollForResponse )
{
   setState_PollForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessRequest, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "PollForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTerminate_PollForResponse )
{
   setState_PollForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evTerminate, 0 );
   EXPECT_EQ( 7, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POLLING_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_POLLING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_POSTPROCESSING, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_POSTPROCESSING_COMMANDS, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[6] );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evErrorHandled_PollForResponse )
{
   setState_PollForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "PollForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessingFailed_PollForResponse )
{
   setState_PollForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 6, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POLLING_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_POLLING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[5] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTimeout_PollForResponse )
{
   setState_PollForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evTimeout, 0 );
   EXPECT_EQ( 6, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POLLING_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_POLLING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[5] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evRequestSent_PollForResponse )
{
   setState_PollForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evRequestSent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "PollForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessed_PollForResponse_WasCompleted )
{
   setState_PollForResponse();

   mWasCompleted = true;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessed, 0 );
   EXPECT_EQ( 7, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_COMPLETED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_POLLING_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_POLLING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_RESULT, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[6] );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessed_PollForResponse_WasNotCompleted )
{
   setState_PollForResponse();

   mWasCompleted = false;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessed, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_COMPLETED, mCallbackSequence[0] );
   EXPECT_STREQ( "PollForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evPollingTimeout_PollForResponse )
{
   setState_PollForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evPollingTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_RESULT, mCallbackSequence[0] );
   EXPECT_STREQ( "PollForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evResponseReceived_PollForResponse )
{
   setState_PollForResponse();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evResponseReceived, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_RESULT, mCallbackSequence[0] );
   EXPECT_STREQ( "PollForResponse", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE ActiveIdle
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineRunInFSM, evUnknown_ActiveIdle )
{
   setState_ActiveIdle();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStart_ActiveIdle )
{
   setState_ActiveIdle();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStop_ActiveIdle )
{
   setState_ActiveIdle();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evStop, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evDone_ActiveIdle )
{
   setState_ActiveIdle();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessRequest_ActiveIdle )
{
   setState_ActiveIdle();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessRequest, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTeminate_ActiveIdle )
{
   setState_ActiveIdle();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evTerminate, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_POSTPROCESSING, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_POSTPROCESSING_COMMANDS, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[2] );
   EXPECT_STREQ( "GetRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evErrorHandled_ActiveIdle )
{
   setState_ActiveIdle();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessingFailed_ActiveIdle )
{
   setState_ActiveIdle();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTimeout_ActiveIdle )
{
   setState_ActiveIdle();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evRequestSent_ActiveIdle )
{
   setState_ActiveIdle();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evRequestSent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessed_ActiveIdle )
{
   setState_ActiveIdle();

   mWasCompleted = true;

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evPollingTimeout_ActiveIdle )
{
   setState_ActiveIdle();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evPollingTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evResponseReceived_ActiveIdle )
{
   setState_ActiveIdle();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ActiveIdle", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE Final
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineRunInFSM, evUnknown_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStart_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evStop_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evStop, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evDone_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessRequest_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessRequest, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTerminate_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evTerminate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evErrorHandled_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessingFailed_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evTimeout_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evRequestSent_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evRequestSent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evProcessed_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evPollingTimeout_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evPollingTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineRunInFSM, evResponseReceived_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineRunInFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}
#endif
