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
 * \copyright  (c) 2015-2019 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#if 0

#ifndef __INCLUDED_DIA_COMMON__
#include <common/framework/application/dia_common.h>
#endif

#include <common/framework/fsm/generated/dia_EngineInternalTesterFSM.h>
#include "gtest/gtest.h"

#define DIA_FSM_ACTION_EVALUATE_RESULT             0x01
#define DIA_FSM_ACTION_FINALIZE_PROCESSING         0x02
#define DIA_FSM_ACTION_HANDLE_ERROR                0x03
#define DIA_FSM_ACTION_INITIALIZE_PROCESSING       0x04
#define DIA_FSM_ACTION_LOG_ERROR                   0x05
#define DIA_FSM_ACTION_LOG_RESULT                  0x06
#define DIA_FSM_ACTION_REJECT_REQUEST              0x07
#define DIA_FSM_ACTION_RESET                       0x08
#define DIA_FSM_ACTION_SEND_ERROR                  0x09
#define DIA_FSM_ACTION_SEND_REQUEST                0x0A
#define DIA_FSM_ACTION_SEND_RESPONSE               0x0B
#define DIA_FSM_ACTION_SET_ERR_INVALID_REQUEST     0x0C
#define DIA_FSM_ACTION_SET_ERR_PROCESSING_FAILED   0x0D
#define DIA_FSM_ACTION_SET_ERR_TIMEOUT             0x0E
#define DIA_FSM_ACTION_START_TIMER                 0x0F
#define DIA_FSM_ACTION_STOP_TIMER                  0x10

#define DIA_FSM_ACTION_CREATE_RESPONSE             0x17
#define DIA_FSM_ACTION_CREATE_SESSION_REQUEST      0x18
#define DIA_FSM_ACTION_RESTORE_REQUEST             0x19
#define DIA_FSM_ACTION_RESTORE_SESSION             0x20
#define DIA_FSM_ACTION_STORE_REQUEST               0x21
#define DIA_FSM_ACTION_STORE_SESSION               0x22

#define DIA_FSM_ACTION_CLEAR_RESPONSE_PENDING      0x23

#define DIA_FSM_GUARD_IS_VALID_REQUEST             0x11
#define DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY        0x12

#define DIA_FSM_GUARD_IS_ACCEPTED                  0x13
#define DIA_FSM_GUARD_NEED_SESSION_CHANGE          0x14
#define DIA_FSM_GUARD_NO_SESSION_CHANGE            0x15
#define DIA_FSM_GUARD_IS_RESPONSE_PENDING          0x16

//-----------------------------------------------------------------------------

class dia_UTEngineInternalTesterFSM
   : public ::testing::Test,
     public dia_EngineInternalTesterFSM::FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions
   virtual void vFsmCreateResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CREATE_RESPONSE;
   }

   virtual void vFsmCreateSessionRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CREATE_SESSION_REQUEST;
   }

   virtual void vFsmEvaluateResult( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_EVALUATE_RESULT;
   }

   virtual void vFsmFinalizeProcessing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_FINALIZE_PROCESSING;
   }

   virtual void vFsmHandleError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_ERROR;
   }

   virtual void vFsmInitializeProcessing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INITIALIZE_PROCESSING;
   }

   virtual void vFsmLogError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_LOG_ERROR;
   }

   virtual void vFsmLogResult( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_LOG_RESULT;
   }

   virtual void vFsmRejectRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_REJECT_REQUEST;
   }

   virtual void vFsmReset( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_RESET;
   }

   virtual void vFsmRestoreRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_RESTORE_REQUEST;
   }

   virtual void vFsmRestoreSession( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_RESTORE_SESSION;
   }

   virtual void vFsmSendError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERROR;
   }

   virtual void vFsmSendRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST;
   }

   virtual void vFsmSendResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_RESPONSE;
   }

   virtual void vFsmSetErrorInvalidRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_ERR_INVALID_REQUEST;
   }

   virtual void vFsmSetErrorProcessingFailed( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_ERR_PROCESSING_FAILED;
   }

   virtual void vFsmSetErrorTimeout( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_ERR_TIMEOUT;
   }

   virtual void vFsmStartTimer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_TIMER;
   }

   virtual void vFsmStopTimer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_STOP_TIMER;
   }

   virtual void vFsmStoreRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_STORE_REQUEST;
   }

   virtual void vFsmStoreSession( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_STORE_SESSION;
   }

   virtual void vFsmClearResponsePending( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CLEAR_RESPONSE_PENDING;
   }

   // FSM guards
   virtual bool bFsmIsAccepted( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_ACCEPTED;return mIsAccepted;
   }

   virtual bool bFsmIsValidRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_VALID_REQUEST;return mIsValidRequest;
   }

   virtual bool bFsmNeedSessionChange( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_NEED_SESSION_CHANGE;return mNeedSessionChange;
   }

   virtual bool bFsmNoSessionChangeRequired( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_NO_SESSION_CHANGE;return mNoSessionChangeRequired;
   }

   virtual bool bFsmWasSentSuccessfully( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY;return mWasSentSuccessfully;
   }

   virtual bool bFsmIsResponsePending( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_RESPONSE_PENDING;return mIsResponsePending;
   }

   void setState_No_Session_Switch_Idle( void );
   void setState_No_Session_Switch_SendRequest( void );
   void setState_No_Session_Switch_WaitForResponse( void );
   void setState_No_Session_Switch_ErrorHandling( void );

protected:
   dia_EngineInternalTesterFSM::Fsm* mpFSM;

   bool mIsValidRequest;
   bool mWasSentSuccessfully;
   bool mIsAccepted;
   bool mNoSessionChangeRequired;
   bool mNeedSessionChange;
   bool mIsResponsePending;

   int mTop;
   int mCallbackSequence[100];
};

//-----------------------------------------------------------------------------

void dia_UTEngineInternalTesterFSM::SetUp( void )
{
   // create the state machine object
   mTop                     = 0;
   mIsValidRequest          = false;
   mWasSentSuccessfully     = false;
   mIsAccepted              = false;
   mNoSessionChangeRequired = false;
   mNeedSessionChange       = false;
   mIsResponsePending       = false;

   for( int i = 0; i < 100; i++ )
   {
      mCallbackSequence[i] = 0;
   }
   (void) dia_EngineInternalTesterFSM::Fsm::createFSM( &mpFSM, this );
}

//-----------------------------------------------------------------------------

void dia_UTEngineInternalTesterFSM::TearDown( void )
{
   // create the state machine object
   delete mpFSM;
   mpFSM = nullptr;
}

//-----------------------------------------------------------------------------

void dia_UTEngineInternalTesterFSM::setState_No_Session_Switch_Idle( void )
{
   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evIdle, 0 );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mTop = 0;
}

void dia_UTEngineInternalTesterFSM::setState_No_Session_Switch_ErrorHandling( void )
{
   setState_No_Session_Switch_SendRequest();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evTimeout, 0 );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
   mTop = 0;
}

void dia_UTEngineInternalTesterFSM::setState_No_Session_Switch_SendRequest( void )
{
   setState_No_Session_Switch_Idle();

   mIsValidRequest = true;

   //mIsValidRequest = true;
   mIsAccepted              = true;
   mNoSessionChangeRequired = true;
   //mNeedSessionChange = true;
   mIsResponsePending = false;
   //mWasSentSuccessfully = false;

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evProcessRequest, 0 );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
   mTop = 0;
}

void dia_UTEngineInternalTesterFSM::setState_No_Session_Switch_WaitForResponse( void )
{
   setState_No_Session_Switch_SendRequest();

   mWasSentSuccessfully = true;

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evRequestSent, 0 );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, InitialState )
{
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   EXPECT_EQ( 0, mTop );
   //EXPECT_EQ(DIA_FSM_ACTION_RESET, mCallbackSequence[0]);
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE IDLE
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineInternalTesterFSM, evUnknown_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evErrorHandled_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evIdle_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evIdle, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evProcessed_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evProcessingFailed_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evProcessRequest_Idle_No_Session_Switch_Request_NotAccepted )
{
   //mIsValidRequest = true;
   mIsAccepted = false;
   //mNoSessionChangeRequired = true;
   //mNeedSessionChange = true;
   mIsResponsePending = false;
   //mWasSentSuccessfully = false;

   for( int i = 0; i < 100; i++ )
   {
      mCallbackSequence[i] = 0;
   }

   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evProcessRequest, 0 );
   EXPECT_EQ( 6, mTop );

   //EXPECT_EQ(DIA_FSM_GUARD_IS_VALID_REQUEST, mCallbackSequence[0]);


   EXPECT_EQ( DIA_FSM_GUARD_IS_RESPONSE_PENDING, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ACCEPTED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ACCEPTED, mCallbackSequence[2] );

   EXPECT_EQ( DIA_FSM_ACTION_SET_ERR_INVALID_REQUEST, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[5] );
   //EXPECT_EQ(DIA_FSM_ACTION_SEND_ERROR, mCallbackSequence[6]);
   //EXPECT_EQ(DIA_FSM_GUARD_IS_VALID_REQUEST, mCallbackSequence[2]);
   //EXPECT_EQ(DIA_FSM_GUARD_NO_SESSION_CHANGE, mCallbackSequence[3]);

   //EXPECT_EQ(DIA_FSM_ACTION_RESET, mCallbackSequence[4]);
   //EXPECT_EQ(DIA_FSM_ACTION_STORE_SESSION, mCallbackSequence[8]);
   //EXPECT_EQ(DIA_FSM_ACTION_STORE_REQUEST, mCallbackSequence[5]);
   //EXPECT_EQ(DIA_FSM_ACTION_CREATE_SESSION_REQUEST, mCallbackSequence[10]);

   //EXPECT_EQ(DIA_FSM_ACTION_START_TIMER, mCallbackSequence[6]);
   //EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE_PROCESSING, mCallbackSequence[7]);
   //EXPECT_EQ(DIA_FSM_ACTION_SEND_REQUEST, mCallbackSequence[8]);

   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evProcessRequest_Idle_No_Session_Switch_Request_Accepted_But_Invalid )
{
   mIsValidRequest = false;

   mIsAccepted = true;
   //mNoSessionChangeRequired = true;
   //mNeedSessionChange = true;
   mIsResponsePending = false;
   //mWasSentSuccessfully = false;

   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evProcessRequest, 0 );
   EXPECT_EQ( 8, mTop );

   EXPECT_EQ( DIA_FSM_GUARD_IS_RESPONSE_PENDING, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ACCEPTED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALID_REQUEST, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ACCEPTED, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALID_REQUEST, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERR_INVALID_REQUEST, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[7] );

   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}


//-----------------------------------------------------------------------------

/*TEST_F(dia_UTEngineInternalTesterFSM, evProcessRequest_Idle_RequestIsValid)
   {
   mIsValidRequest = true;
   mTop  = 0;
   mIsAccepted = true;
   mNoSessionChangeRequired = true;
   mNeedSessionChange = false;
   mIsResponsePending = false;

   EXPECT_STREQ("Idle",mpFSM->getStateName());
   mpFSM->acceptEvent(dia_EngineInternalTesterFSM::evProcessRequest,0);
   EXPECT_EQ(4, mTop);

   EXPECT_EQ(DIA_FSM_GUARD_IS_VALID_REQUEST, mCallbackSequence[0]);
   EXPECT_EQ(DIA_FSM_ACTION_START_TIMER, mCallbackSequence[1]);
   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE_PROCESSING, mCallbackSequence[2]);
   EXPECT_EQ(DIA_FSM_ACTION_SEND_REQUEST, mCallbackSequence[3]);

   EXPECT_EQ(DIA_FSM_GUARD_IS_RESPONSE_PENDING, mCallbackSequence[0]);
   EXPECT_EQ(DIA_FSM_GUARD_IS_ACCEPTED, mCallbackSequence[1]);
   EXPECT_EQ(DIA_FSM_GUARD_IS_VALID_REQUEST, mCallbackSequence[2]);
   EXPECT_EQ(DIA_FSM_GUARD_NO_SESSION_CHANGE, mCallbackSequence[3]);

   EXPECT_EQ(DIA_FSM_ACTION_RESET, mCallbackSequence[7]);
   EXPECT_EQ(DIA_FSM_ACTION_STORE_SESSION, mCallbackSequence[8]);
   EXPECT_EQ(DIA_FSM_ACTION_STORE_REQUEST, mCallbackSequence[9]);
   EXPECT_EQ(DIA_FSM_ACTION_CREATE_SESSION_REQUEST, mCallbackSequence[10]);

   EXPECT_EQ(DIA_FSM_ACTION_START_TIMER, mCallbackSequence[11]);
   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE_PROCESSING, mCallbackSequence[12]);
   EXPECT_EQ(DIA_FSM_ACTION_SEND_REQUEST, mCallbackSequence[13]);

   EXPECT_STREQ("SendRequest",mpFSM->getStateName());
   }*/

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evProcessRequest_Idle_No_Session_Switch_RequestIsValid_And_Accepted )
{
   mIsValidRequest          = true;
   mTop                     = 0;
   mIsAccepted              = true;
   mNoSessionChangeRequired = true;
   //mNeedSessionChange = false;
   mIsResponsePending = false;

   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evProcessRequest, 0 );
   EXPECT_EQ( 9, mTop );

   EXPECT_EQ( DIA_FSM_GUARD_IS_RESPONSE_PENDING, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ACCEPTED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_VALID_REQUEST, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_NO_SESSION_CHANGE, mCallbackSequence[3] );

   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[4] );
   //EXPECT_EQ(DIA_FSM_ACTION_STORE_SESSION, mCallbackSequence[8]);
   EXPECT_EQ( DIA_FSM_ACTION_STORE_REQUEST, mCallbackSequence[5] );
   //EXPECT_EQ(DIA_FSM_ACTION_CREATE_SESSION_REQUEST, mCallbackSequence[10]);

   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_PROCESSING, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST, mCallbackSequence[8] );

   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evRequestSent_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evRequestSent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evResponseReceived_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evTimeout_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE SENDREQUEST
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineInternalTesterFSM, evUnknown_SendRequest )
{
   setState_No_Session_Switch_SendRequest();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evErrorHandled_SendRequest )
{
   setState_No_Session_Switch_SendRequest();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evIdle_SendRequest )
{
   setState_No_Session_Switch_SendRequest();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evIdle, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1] );
   //EXPECT_EQ(DIA_FSM_ACTION_RESET, mCallbackSequence[2]);

   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evProcessed_SendRequest )
{
   setState_No_Session_Switch_SendRequest();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evProcessingFailed_SendRequest )
{
   setState_No_Session_Switch_SendRequest();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERR_PROCESSING_FAILED, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[4] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evProcessRequest_SendRequest )
{
   setState_No_Session_Switch_SendRequest();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evProcessRequest, 0 ); // will be deferred
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evRequestSent_SendRequest_ok )
{
   setState_No_Session_Switch_SendRequest();

   mWasSentSuccessfully = true;

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evRequestSent, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY, mCallbackSequence[0] );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evRequestSent_SendRequest_nok )
{
   setState_No_Session_Switch_SendRequest();

   mWasSentSuccessfully = false;

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evRequestSent, 0 );
   EXPECT_EQ( 6, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERR_PROCESSING_FAILED, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[5] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evResponseReceived_SendRequest )
{
   setState_No_Session_Switch_SendRequest();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SendRequest", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evTimeout_SendRequest )
{
   setState_No_Session_Switch_SendRequest();

   mWasSentSuccessfully = false;

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evTimeout, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERR_TIMEOUT, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[4] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE WAITING_FOR_RESPONSE
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineInternalTesterFSM, evUnknown_WaitForResponse )
{
   setState_No_Session_Switch_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evErrorHandled_WaitForResponse )
{
   setState_No_Session_Switch_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evIdle_WaitForResponse )
{
   setState_No_Session_Switch_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evIdle, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1] );
   //EXPECT_EQ(DIA_FSM_ACTION_RESET, mCallbackSequence[2]);

   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evProcessed_WaitForResponse )
{
   setState_No_Session_Switch_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evProcessed, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_RESULT, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, mCallbackSequence[3] );
   //EXPECT_EQ(DIA_FSM_ACTION_RESET, mCallbackSequence[4]);
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evProcessingFailed_WaitForResponse )
{
   setState_No_Session_Switch_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERR_PROCESSING_FAILED, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[4] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evProcessRequest_WaitForResponse )
{
   setState_No_Session_Switch_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evProcessRequest, 0 ); // will be deferred
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evRequestSent_WaitForResponse )
{
   setState_No_Session_Switch_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evRequestSent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evResponseReceived_WaitForResponse )
{
   setState_No_Session_Switch_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evResponseReceived, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_RESULT, mCallbackSequence[0] );
   EXPECT_STREQ( "WaitForResponse", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evTimeout_WaitForResponse )
{
   setState_No_Session_Switch_WaitForResponse();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evTimeout, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERR_TIMEOUT, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[4] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE ERROR_HANDLING
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineInternalTesterFSM, evUnknown_ErrorHandling )
{
   setState_No_Session_Switch_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evErrorHandled_ErrorHandling )
{
   setState_No_Session_Switch_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evErrorHandled, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERROR, mCallbackSequence[0] );
   //EXPECT_EQ(DIA_FSM_ACTION_RESET, mCallbackSequence[1]);
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evIdle_ErrorHandling )
{
   setState_No_Session_Switch_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evIdle, 0 );
   EXPECT_EQ( 0, mTop );
   //EXPECT_EQ(DIA_FSM_ACTION_RESET, mCallbackSequence[0]);
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evProcessed_ErrorHandling )
{
   setState_No_Session_Switch_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evProcessingFailed_ErrorHandling )
{
   setState_No_Session_Switch_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evProcessRequest_ErrorHandling )
{
   setState_No_Session_Switch_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evProcessRequest, 0 ); // will be deferred
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_REJECT_REQUEST, mCallbackSequence[0] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evRequestSent_ErrorHandling )
{
   setState_No_Session_Switch_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evRequestSent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evResponseReceived_ErrorHandling )
{
   setState_No_Session_Switch_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineInternalTesterFSM, evTimeout_ErrorHandling )
{
   setState_No_Session_Switch_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineInternalTesterFSM::evTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

//enum FsmEvent
//{
//   evUnknown = 0,
//   evErrorHandled,
//   evIdle,
//   evProcessed,
//   evProcessingFailed,
//   evProcessRequest,
//   evRequestSent,
//   evResponseReceived,
//   evTimeout,
//   evCount
//};
//
//#define DIA_FSM_ACTION_EVALUATE_RESULT                               0x01
//#define DIA_FSM_ACTION_HANDLE_ERROR                                  0x02
//#define DIA_FSM_ACTION_INITIALIZE_PROCESSING                         0x03
//#define DIA_FSM_ACTION_LOG_ERROR                                     0x04
//#define DIA_FSM_ACTION_LOG_RESULT                                    0x05
//#define DIA_FSM_ACTION_REJECT_REQUEST                                0x06
//#define DIA_FSM_ACTION_RESET                                         0x07
//#define DIA_FSM_ACTION_SEND_ERROR                                    0x08
//#define DIA_FSM_ACTION_SEND_REQUEST                                  0x09
//#define DIA_FSM_ACTION_SEND_RESPONSE                                 0x0A
//#define DIA_FSM_ACTION_SET_ERR_INVALID_REQUEST                       0x0B
//#define DIA_FSM_ACTION_SET_ERR_PROCESSING_FAILED                     0x0C
//#define DIA_FSM_ACTION_SET_ERR_TIMEOUT                               0x0D
//#define DIA_FSM_ACTION_START_TIMER                                   0x0E
//#define DIA_FSM_ACTION_STOP_TIMER                                    0x0F
//
//#define DIA_FSM_GUARD_IS_VALID_REQUEST                               0x10
//#define DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY                          0x11
//
//(TopLevel)
//[
//   Default                 Idle                    {}
//]
//{
//   evIdle                  Idle                    {}                                  {}                   {}
//}
//
//Idle : TopLevel
//[
//   entry                   vFsmReset
//]
//{
//   evProcessRequest        ProcessRequest          {bFsmIsValidRequest}                {}                   {}
//   evProcessRequest        ErrorHandling           {}                                  {}                   vFsmSetErrorInvalidRequest
//}
//
//(ProcessRequest) : TopLevel
//[
//   Default                 SendRequest             {}
//   entry                   { vFsmStartTimer vFsmInitializeProcessing }
//   exit                    { vFsmStopTimer  vFsmFinalizeProcessing }
//   defer                   evProcessRequest
//]
//{
//   evProcessingFailed      ErrorHandling           {}                                  {}                   vFsmSetErrorProcessingFailed
//   evTimeout               ErrorHandling           {}                                  {}                   vFsmSetErrorTimeout
//   evProcessed             Idle                    {}                                  {}                   {vFsmLogResult vFsmSendResponse}
//   evResponseReceived      *                       {}                                  {}                   vFsmEvaluateResult
//}
//
//SendRequest : ProcessRequest
//[
//   entry                   { vFsmSendRequest }
//   defer                   evResponseReceived
//]
//{
//   evRequestSent           WaitForResponse         {bFsmWasSentSuccessfully}           {}                   {}
//   evRequestSent           *                       {}                                  evProcessingFailed   {}
//   evProcessed             *                       {}                                  {}                   {}
//}
//
//WaitForResponse : ProcessRequest
//{
//}
//
//ErrorHandling : TopLevel
//[
//   entry                   { vFsmLogError vFsmHandleError }
//]
//{
//   evProcessRequest        *                       {}                                   {}                  vFsmRejectRequest
//   evErrorHandled          Idle                    {}                                   {}                  vFsmSendError
//}
//}

/////////////////////////////////////////////////////////////////////////////////
////
//// STATE GetRequest
////
/////////////////////////////////////////////////////////////////////////////////
//
//TEST_F(dia_UTEngineRunInFSM, evUnknown_GetRequest)
//{
//   setState_GetRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evUnknown,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evStart_GetRequest)
//{
//   setState_GetRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evStart,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evStop_GetRequest)
//{
//   setState_GetRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evStop,0);
//   EXPECT_EQ(4, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[3]);
//   EXPECT_STREQ("Idle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evDone_GetRequest_PostProcessingComplete)
//{
//   setState_GetRequest();
//
//   mIsPostProcessingComplete = true;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evDone,0);
//   EXPECT_EQ(6, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_SEQUENCE_COMPLETE, mCallbackSequence[4]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE, mCallbackSequence[5]);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evDone_GetRequest_PostProcessingNotComplete)
//{
//   setState_GetRequest();
//
//   mIsPostProcessingComplete = false;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evDone,0);
//   EXPECT_EQ(1, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0]);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evTerminate_GetRequest)
//{
//   setState_GetRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evTerminate,0);
//   EXPECT_EQ(3, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE_POSTPROCESSING, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_LOAD_POSTPROCESSING_COMMANDS, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[2]);
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessRequest_GetRequest_RequestIsValid)
//{
//   setState_GetRequest();
//
//   mIsValidRequest = true;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessRequest,0);
//   EXPECT_EQ(4, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_IS_VALID_REQUEST, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_START_TIMER, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE_PROCESSING, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_SEND_REQUEST, mCallbackSequence[3]);
//   EXPECT_STREQ("SendRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessRequest_GetRequest_RequestIsNotValid)
//{
//   setState_GetRequest();
//
//   mIsValidRequest = false;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessRequest,0);
//   EXPECT_EQ(3, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_IS_VALID_REQUEST, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[2]);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evErrorHandled_GetRequest)
//{
//   setState_GetRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evErrorHandled,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessingFailed_GetRequest)
//{
//   setState_GetRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessingFailed,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evTimeout_GetRequest)
//{
//   setState_GetRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evTimeout,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evRequestSent_GetRequest)
//{
//   setState_GetRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evRequestSent,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessed_GetRequest)
//{
//   setState_GetRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessed,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evResponseReceived_GetRequest)
//{
//   setState_GetRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evResponseReceived,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evPollingTimeout_GetRequest)
//{
//   setState_GetRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evPollingTimeout,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
/////////////////////////////////////////////////////////////////////////////////
////
//// STATE ErrorHandling
////
/////////////////////////////////////////////////////////////////////////////////
//
//TEST_F(dia_UTEngineRunInFSM, evUnknown_ErrorHandling)
//{
//   setState_ErrorHandling();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evUnknown,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evStart_ErrorHandling)
//{
//   setState_ErrorHandling();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evStart,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evStop_ErrorHandling)
//{
//   setState_ErrorHandling();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evStop,0);
//   EXPECT_EQ(4, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[3]);
//   EXPECT_STREQ("Idle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessRequest_ErrorHandling)
//{
//   setState_ErrorHandling();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessRequest,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evErrorHandled_ErrorHandling_CanProceed)
//{
//   setState_ErrorHandling();
//
//   mCanProceed = true;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evErrorHandled,0);
//   EXPECT_EQ(2, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_CAN_PROCEED, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[1]);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evErrorHandled_ErrorHandling_CannotProceed)
//{
//   setState_ErrorHandling();
//
//   mCanProceed = false;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evErrorHandled,0);
//   EXPECT_EQ(1, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_CAN_PROCEED, mCallbackSequence[0]);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessingFailed_ErrorHandling)
//{
//   setState_ErrorHandling();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessingFailed,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evTimeout_ErrorHandling)
//{
//   setState_ErrorHandling();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evTimeout,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evRequestSent_ErrorHandling)
//{
//   setState_ErrorHandling();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evRequestSent,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessed_ErrorHandling)
//{
//   setState_ErrorHandling();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessed,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evDone_ErrorHandling_PostProcessingComplete)
//{
//   setState_ErrorHandling();
//
//   mIsPostProcessingComplete = true;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evDone,0);
//   EXPECT_EQ(6, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_SEQUENCE_COMPLETE, mCallbackSequence[4]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE, mCallbackSequence[5]);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evDone_ErrorHandling_PostProcessingNotComplete)
//{
//   setState_ErrorHandling();
//
//   mIsPostProcessingComplete = false;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evDone,0);
//   EXPECT_EQ(1, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0]);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evTerminate_ErrorHandling)
//{
//   setState_ErrorHandling();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evTerminate,0);
//   EXPECT_EQ(3, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE_POSTPROCESSING, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_LOAD_POSTPROCESSING_COMMANDS, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[2]);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evResponseReceived_ErrorHandling)
//{
//   setState_ErrorHandling();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evResponseReceived,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evPollingTimeout_ErrorHandling)
//{
//   setState_ErrorHandling();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evPollingTimeout,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
/////////////////////////////////////////////////////////////////////////////////
////
//// STATE SendRequest
////
/////////////////////////////////////////////////////////////////////////////////
//
//TEST_F(dia_UTEngineRunInFSM, evUnknown_SendRequest)
//{
//   setState_SendRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evUnknown,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("SendRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evStart_SendRequest)
//{
//   setState_SendRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evStart,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("SendRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evStop_SendRequest)
//{
//   setState_SendRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evStop,0);
//   EXPECT_EQ(6, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[4]);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[5]);
//   EXPECT_STREQ("Idle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evDone_SendRequest_PostProcessingComplete)
//{
//   setState_SendRequest();
//
//   mIsPostProcessingComplete = true;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evDone,0);
//   EXPECT_EQ(8, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[4]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[5]);
//   EXPECT_EQ(DIA_FSM_ACTION_SEQUENCE_COMPLETE, mCallbackSequence[6]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE, mCallbackSequence[7]);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evDone_SendRequest_PostProcessingNotComplete)
//{
//   setState_SendRequest();
//
//   mIsPostProcessingComplete = false;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evDone,0);
//   EXPECT_EQ(3, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[2]);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evTerminate_SendRequest)
//{
//   setState_SendRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evTerminate,0);
//   EXPECT_EQ(5, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE_POSTPROCESSING, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_LOAD_POSTPROCESSING_COMMANDS, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[4]);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessRequest_SendRequest)
//{
//   setState_SendRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessRequest,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("SendRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evErrorHandled_SendRequest)
//{
//   setState_SendRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evErrorHandled,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("SendRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessingFailed_SendRequest)
//{
//   setState_SendRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessingFailed,0);
//   EXPECT_EQ(4, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[3]);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evTimeout_SendRequest)
//{
//   setState_SendRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evTimeout,0);
//   EXPECT_EQ(4, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[3]);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evRequestSent_SendRequest_WasSuccessFullySent_NoNeedToPollForResponse)
//{
//   setState_SendRequest();
//
//   mWasSentSuccessfully   = true;
//   mNeedToPollForResponse = false;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evRequestSent,0);
//   EXPECT_EQ(3, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_GUARD_NEED_TO_POLL_FOR_RESPONSE, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY, mCallbackSequence[2]);
//   EXPECT_STREQ("WaitForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evRequestSent_SendRequest_WasSuccessFullySent_NeedToPollForResponse)
//{
//   setState_SendRequest();
//
//   mWasSentSuccessfully = true;
//   mNeedToPollForResponse = true;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evRequestSent,0);
//   EXPECT_EQ(4, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_GUARD_NEED_TO_POLL_FOR_RESPONSE, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_START_POLLING_TIMER, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE_POLLING, mCallbackSequence[3]);
//   EXPECT_STREQ("PollForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evRequestSent_SendRequest_WasNotSuccessFullySent)
//{
//   setState_SendRequest();
//
//   mWasSentSuccessfully = false;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evRequestSent,0);
//   EXPECT_EQ(2, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY, mCallbackSequence[1]);
//   EXPECT_STREQ("SendRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessed_SendRequest)
//{
//   setState_SendRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessed,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("SendRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evResponseReceived_SendRequest)
//{
//   setState_SendRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evResponseReceived,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("SendRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evPollingTimeout_SendRequest)
//{
//   setState_SendRequest();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evPollingTimeout,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("SendRequest",mpFSM->getStateName());
//}
//
/////////////////////////////////////////////////////////////////////////////////
////
//// STATE WaitForResponse
////
/////////////////////////////////////////////////////////////////////////////////
//
//TEST_F(dia_UTEngineRunInFSM, evUnknown_WaitForResponse)
//{
//   setState_WaitForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evUnknown,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("WaitForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evStart_WaitForResponse)
//{
//   setState_WaitForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evStart,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("WaitForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evStop_WaitForResponse)
//{
//   setState_WaitForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evStop,0);
//   EXPECT_EQ(6, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[4]);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[5]);
//   EXPECT_STREQ("Idle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evDone_WaitForResponse_PostProcessingComplete)
//{
//   setState_WaitForResponse();
//
//   mIsPostProcessingComplete = true;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evDone,0);
//   EXPECT_EQ(8, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[4]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[5]);
//   EXPECT_EQ(DIA_FSM_ACTION_SEQUENCE_COMPLETE, mCallbackSequence[6]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE, mCallbackSequence[7]);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evDone_WaitForResponse_PostProcessingNotComplete)
//{
//   setState_WaitForResponse();
//
//   mIsPostProcessingComplete = false;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evDone,0);
//   EXPECT_EQ(3, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[2]);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessRequest_WaitForResponse)
//{
//   setState_WaitForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessRequest,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("WaitForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evTerminate_WaitForResponse)
//{
//   setState_WaitForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evTerminate,0);
//   EXPECT_EQ(5, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE_POSTPROCESSING, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_LOAD_POSTPROCESSING_COMMANDS, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[4]);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evErrorHandled_WaitForResponse)
//{
//   setState_WaitForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evErrorHandled,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("WaitForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessingFailed_WaitForResponse)
//{
//   setState_WaitForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessingFailed,0);
//   EXPECT_EQ(4, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[3]);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evTimeout_WaitForResponse)
//{
//   setState_WaitForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evTimeout,0);
//   EXPECT_EQ(4, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[3]);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evRequestSent_WaitForResponse)
//{
//   setState_WaitForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evRequestSent,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("WaitForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessed_WaitForResponse_WasCompleted)
//{
//   setState_WaitForResponse();
//
//   mWasCompleted = true;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessed,0);
//   EXPECT_EQ(5, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_WAS_COMPLETED, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_LOG_RESULT, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[4]);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessed_WaitForResponse_WasNotCompleted)
//{
//   setState_WaitForResponse();
//
//   mWasCompleted = false;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessed,0);
//   EXPECT_EQ(1, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_WAS_COMPLETED, mCallbackSequence[0]);
//   EXPECT_STREQ("WaitForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evPollingTimeout_WaitForResponse)
//{
//   setState_WaitForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evPollingTimeout,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("WaitForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evResponseReceived_WaitForResponse)
//{
//   setState_WaitForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evResponseReceived,0);
//   EXPECT_EQ(1, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_EVALUATE_RESULT, mCallbackSequence[0]);
//   EXPECT_STREQ("WaitForResponse",mpFSM->getStateName());
//}
//
/////////////////////////////////////////////////////////////////////////////////
////
//// STATE PollForResponse
////
/////////////////////////////////////////////////////////////////////////////////
//
//TEST_F(dia_UTEngineRunInFSM, evUnknown_PollForResponse)
//{
//   setState_PollForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evUnknown,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("PollForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evStart_PollForResponse)
//{
//   setState_PollForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evStart,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("PollForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evStop_PollForResponse)
//{
//   setState_PollForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evStop,0);
//   EXPECT_EQ(8, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_POLLING_TIMER, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_POLLING, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[4]);
//   EXPECT_EQ(DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[5]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[6]);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[7]);
//   EXPECT_STREQ("Idle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evDone_PollForResponse_PostProcessingComplete)
//{
//   setState_PollForResponse();
//
//   mIsPostProcessingComplete = true;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evDone,0);
//   EXPECT_EQ(10, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_POLLING_TIMER, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_POLLING, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[4]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[5]);
//   EXPECT_EQ(DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[6]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[7]);
//   EXPECT_EQ(DIA_FSM_ACTION_SEQUENCE_COMPLETE, mCallbackSequence[8]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE, mCallbackSequence[9]);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evDone_PollForResponse_PostProcessingNotComplete)
//{
//   setState_PollForResponse();
//
//   mIsPostProcessingComplete = false;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evDone,0);
//   EXPECT_EQ(5, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_IS_POSTPROCESSING_COMPLETE, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_POLLING_TIMER, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_POLLING, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[4]);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessRequest_PollForResponse)
//{
//   setState_PollForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessRequest,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("PollForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evTerminate_PollForResponse)
//{
//   setState_PollForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evTerminate,0);
//   EXPECT_EQ(7, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_POLLING_TIMER, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_POLLING, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE_POSTPROCESSING, mCallbackSequence[4]);
//   EXPECT_EQ(DIA_FSM_ACTION_LOAD_POSTPROCESSING_COMMANDS, mCallbackSequence[5]);
//   EXPECT_EQ(DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[6]);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evErrorHandled_PollForResponse)
//{
//   setState_PollForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evErrorHandled,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("PollForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessingFailed_PollForResponse)
//{
//   setState_PollForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessingFailed,0);
//   EXPECT_EQ(6, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_POLLING_TIMER, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_POLLING, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[4]);
//   EXPECT_EQ(DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[5]);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evTimeout_PollForResponse)
//{
//   setState_PollForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evTimeout,0);
//   EXPECT_EQ(6, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_POLLING_TIMER, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_POLLING, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[4]);
//   EXPECT_EQ(DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[5]);
//   EXPECT_STREQ("ErrorHandling",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evRequestSent_PollForResponse)
//{
//   setState_PollForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evRequestSent,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("PollForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessed_PollForResponse_WasCompleted)
//{
//   setState_PollForResponse();
//
//   mWasCompleted = true;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessed,0);
//   EXPECT_EQ(7, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_WAS_COMPLETED, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_POLLING_TIMER, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_POLLING, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[3]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[4]);
//   EXPECT_EQ(DIA_FSM_ACTION_LOG_RESULT, mCallbackSequence[5]);
//   EXPECT_EQ(DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[6]);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessed_PollForResponse_WasNotCompleted)
//{
//   setState_PollForResponse();
//
//   mWasCompleted = false;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessed,0);
//   EXPECT_EQ(1, mTop);
//   EXPECT_EQ(DIA_FSM_GUARD_WAS_COMPLETED, mCallbackSequence[0]);
//   EXPECT_STREQ("PollForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evPollingTimeout_PollForResponse)
//{
//   setState_PollForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evPollingTimeout,0);
//   EXPECT_EQ(1, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_SEND_REQUEST_RESULT, mCallbackSequence[0]);
//   EXPECT_STREQ("PollForResponse",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evResponseReceived_PollForResponse)
//{
//   setState_PollForResponse();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evResponseReceived,0);
//   EXPECT_EQ(1, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_EVALUATE_RESULT, mCallbackSequence[0]);
//   EXPECT_STREQ("PollForResponse",mpFSM->getStateName());
//}
//
/////////////////////////////////////////////////////////////////////////////////
////
//// STATE ActiveIdle
////
/////////////////////////////////////////////////////////////////////////////////
//
//TEST_F(dia_UTEngineRunInFSM, evUnknown_ActiveIdle)
//{
//   setState_ActiveIdle();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evUnknown,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evStart_ActiveIdle)
//{
//   setState_ActiveIdle();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evStart,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evStop_ActiveIdle)
//{
//   setState_ActiveIdle();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evStop,0);
//   EXPECT_EQ(4, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_RUNIN, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_MONITORING, mCallbackSequence[2]);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[3]);
//   EXPECT_STREQ("Idle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evDone_ActiveIdle)
//{
//   setState_ActiveIdle();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evDone,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessRequest_ActiveIdle)
//{
//   setState_ActiveIdle();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessRequest,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evTeminate_ActiveIdle)
//{
//   setState_ActiveIdle();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evTerminate,0);
//   EXPECT_EQ(3, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE_POSTPROCESSING, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_LOAD_POSTPROCESSING_COMMANDS, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_GET_REQUEST, mCallbackSequence[2]);
//   EXPECT_STREQ("GetRequest",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evErrorHandled_ActiveIdle)
//{
//   setState_ActiveIdle();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evErrorHandled,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessingFailed_ActiveIdle)
//{
//   setState_ActiveIdle();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessingFailed,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evTimeout_ActiveIdle)
//{
//   setState_ActiveIdle();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evTimeout,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evRequestSent_ActiveIdle)
//{
//   setState_ActiveIdle();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evRequestSent,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessed_ActiveIdle)
//{
//   setState_ActiveIdle();
//
//   mWasCompleted = true;
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessed,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evPollingTimeout_ActiveIdle)
//{
//   setState_ActiveIdle();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evPollingTimeout,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evResponseReceived_ActiveIdle)
//{
//   setState_ActiveIdle();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evResponseReceived,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("ActiveIdle",mpFSM->getStateName());
//}
//
/////////////////////////////////////////////////////////////////////////////////
////
//// STATE Final
////
/////////////////////////////////////////////////////////////////////////////////
//
//TEST_F(dia_UTEngineRunInFSM, evUnknown_Final)
//{
//   setState_Final();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evUnknown,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evStart_Final)
//{
//   setState_Final();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evStart,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evStop_Final)
//{
//   setState_Final();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evStop,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evDone_Final)
//{
//   setState_Final();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evDone,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessRequest_Final)
//{
//   setState_Final();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessRequest,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evTerminate_Final)
//{
//   setState_Final();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evTerminate,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evErrorHandled_Final)
//{
//   setState_Final();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evErrorHandled,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessingFailed_Final)
//{
//   setState_Final();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessingFailed,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evTimeout_Final)
//{
//   setState_Final();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evTimeout,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evRequestSent_Final)
//{
//   setState_Final();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evRequestSent,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evProcessed_Final)
//{
//   setState_Final();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evProcessed,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evPollingTimeout_Final)
//{
//   setState_Final();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evPollingTimeout,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTEngineRunInFSM, evResponseReceived_Final)
//{
//   setState_Final();
//
//   mpFSM->acceptEvent(dia_EngineRunInFSM::evResponseReceived,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("Final",mpFSM->getStateName());
//}
//
//
//
//
#endif
