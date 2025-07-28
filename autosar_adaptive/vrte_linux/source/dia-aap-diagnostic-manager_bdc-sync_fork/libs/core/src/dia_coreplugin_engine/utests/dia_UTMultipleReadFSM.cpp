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
 * \copyright  (c) 2015-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_core.h>
#include <dia_MultipleReadFSM.h>
#include "gtest/gtest.h"

#include <array>

class dia_UnitTestMultipleReadFSM
   : public ::testing::Test,
     public dia_MultipleReadFSM::FsmBehaviour
{
protected:
   enum class FSM_STATES : int
   {
      FSM_ACTION_EVALUATE_RESPONSE      = 0x01,
      FSM_ACTION_PREPARE_PROCESSING     = 0x02,
      FSM_ACTION_PROCESS_DID            = 0x03,
      FSM_ACTION_RESET                  = 0x04,
      FSM_ACTION_SEND_RESPONSE          = 0x05,
      FSM_ACTION_SET_ERROR_CODE_TIMEOUT = 0x06,
      FSM_ACTION_SET_NEXT_DID           = 0x07,
      FSM_ACTION_START_PROCESSING_TIMER = 0x08,
      FSM_ACTION_STOP_PROCESSING_TIMER  = 0x09,
      FSM_ACTION_CANCEL_PROCESSING      = 0x0A,

      FSM_GUARD_IS_PROCESSING_COMPLETE  = 0x20,
   };

   void SetUp() override;
   void TearDown() override;

   // FSM actions
   virtual void vFsmEvaluateResponse( void* /*pArg*/ )
   {
      mCallbackSequence[mTop++] = static_cast<int>( FSM_STATES::FSM_ACTION_EVALUATE_RESPONSE );
   }

   virtual void vFsmPrepareProcessing( void* /*pArg*/ )
   {
      mCallbackSequence[mTop++] = static_cast<int>( FSM_STATES::FSM_ACTION_PREPARE_PROCESSING );
      ;
   }

   virtual void vFsmProcessDID( void* /*pArg*/ )
   {
      mCallbackSequence[mTop++] = static_cast<int>( FSM_STATES::FSM_ACTION_PROCESS_DID );
   }

   virtual void vFsmReset( void* /*pArg*/ )
   {
      mCallbackSequence[mTop++] = static_cast<int>( FSM_STATES::FSM_ACTION_RESET );
   }

   virtual void vFsmSendResponse( void* /*pArg*/ )
   {
      mCallbackSequence[mTop++] = static_cast<int>( FSM_STATES::FSM_ACTION_SEND_RESPONSE );
   }

   virtual void vFsmSetErrCode_Timeout( void* /*pArg*/ )
   {
      mCallbackSequence[mTop++] = static_cast<int>( FSM_STATES::FSM_ACTION_SET_ERROR_CODE_TIMEOUT );
   }

   virtual void vFsmSetNextDID( void* /*pArg*/ )
   {
      mCallbackSequence[mTop++] = static_cast<int>( FSM_STATES::FSM_ACTION_SET_NEXT_DID );
   }

   virtual void vFsmStartProcessingTimer( void* /*pArg*/ )
   {
      mCallbackSequence[mTop++] = static_cast<int>( FSM_STATES::FSM_ACTION_START_PROCESSING_TIMER );
   }

   virtual void vFsmStopProcessingTimer( void* /*pArg*/ )
   {
      mCallbackSequence[mTop++] = static_cast<int>( FSM_STATES::FSM_ACTION_STOP_PROCESSING_TIMER );
   }

   virtual void vFsmCancelProcessing( void* /*pArg*/ )
   {
      mCallbackSequence[mTop++] = static_cast<int>( FSM_STATES::FSM_ACTION_CANCEL_PROCESSING );
   }

   // FSM guards
   virtual bool bIsProcessingComplete( void* /*pArg*/ )
   {
      mCallbackSequence[mTop++] = static_cast<int>( FSM_STATES::FSM_GUARD_IS_PROCESSING_COMPLETE );

      return mIsProcessingComplete;
   }

   void resetToInitialState();
   void setState_Processing();

protected:
   dia_MultipleReadFSM::Fsm* mpFSM;

   int mTop;
   //int                  mCallbackSequence[100] = { 0 };
   std::array<int, 100> mCallbackSequence;

   bool mIsProcessingComplete;
};

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UnitTestMultipleReadFSM::SetUp()
{
   mTop = 0;
   mCallbackSequence.fill( 0 );

   // create the state machine object
   dia_MultipleReadFSM::Fsm::createFSM( &mpFSM, this );

   mIsProcessingComplete = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UnitTestMultipleReadFSM::TearDown()
{
   // create the state machine object
   delete mpFSM;
   mpFSM = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UnitTestMultipleReadFSM::resetToInitialState()
{
   mIsProcessingComplete = false;
   mpFSM->acceptEvent( dia_MultipleReadFSM::evIdle, nullptr );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UnitTestMultipleReadFSM::setState_Processing()
{
   resetToInitialState();
   mTop = 0;
   mpFSM->acceptEvent( dia_MultipleReadFSM::evStartProcessing, nullptr );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
   mTop = 0;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, InitialState )
{
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_RESET ), mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evUnknownInState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_MultipleReadFSM::evUnknown, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evCheckCompletionInState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_MultipleReadFSM::evCheckCompletion, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evIdleInState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_MultipleReadFSM::evIdle, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evResponseReceivedInState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_MultipleReadFSM::evResponseReceived, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evStartProcessingInState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_MultipleReadFSM::evStartProcessing, nullptr );
   EXPECT_EQ( 3, mTop );

   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_PREPARE_PROCESSING ), mCallbackSequence[0] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_START_PROCESSING_TIMER ), mCallbackSequence[1] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_PROCESS_DID ), mCallbackSequence[2] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evTimeoutInState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_MultipleReadFSM::evTimeout, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evCancelInState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_MultipleReadFSM::evCancel, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evUnknownInState_Processing )
{
   setState_Processing();

   mpFSM->acceptEvent( dia_MultipleReadFSM::evUnknown, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evCheckCompletionInState_Processing_Complete )
{
   setState_Processing();

   mIsProcessingComplete = true;
   mpFSM->acceptEvent( dia_MultipleReadFSM::evCheckCompletion, nullptr );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_GUARD_IS_PROCESSING_COMPLETE ), mCallbackSequence[0] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_STOP_PROCESSING_TIMER ), mCallbackSequence[1] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_SEND_RESPONSE ), mCallbackSequence[2] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_RESET ), mCallbackSequence[3] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evCheckCompletionInState_Processing_NotComplete )
{
   setState_Processing();

   mIsProcessingComplete = false;
   mpFSM->acceptEvent( dia_MultipleReadFSM::evCheckCompletion, nullptr );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_GUARD_IS_PROCESSING_COMPLETE ), mCallbackSequence[0] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_SET_NEXT_DID ), mCallbackSequence[1] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_PROCESS_DID ), mCallbackSequence[2] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evIdleInState_Processing )
{
   setState_Processing();
   mpFSM->acceptEvent( dia_MultipleReadFSM::evIdle, nullptr );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_STOP_PROCESSING_TIMER ), mCallbackSequence[0] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_RESET ), mCallbackSequence[1] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evResponseReceivedInState_Processing_Complete )
{
   setState_Processing();
   mIsProcessingComplete = true;

   mpFSM->acceptEvent( dia_MultipleReadFSM::evResponseReceived, nullptr );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_EVALUATE_RESPONSE ), mCallbackSequence[0] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_GUARD_IS_PROCESSING_COMPLETE ), mCallbackSequence[1] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_STOP_PROCESSING_TIMER ), mCallbackSequence[2] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_SEND_RESPONSE ), mCallbackSequence[3] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_RESET ), mCallbackSequence[4] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evResponseReceivedInState_Processing_NotComplete )
{
   setState_Processing();

   mIsProcessingComplete = false;
   mpFSM->acceptEvent( dia_MultipleReadFSM::evResponseReceived, nullptr );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_EVALUATE_RESPONSE ), mCallbackSequence[0] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_GUARD_IS_PROCESSING_COMPLETE ), mCallbackSequence[1] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_SET_NEXT_DID ), mCallbackSequence[2] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_PROCESS_DID ), mCallbackSequence[3] );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evStartProcessingInState_Processing )
{
   setState_Processing();
   mpFSM->acceptEvent( dia_MultipleReadFSM::evStartProcessing, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Processing", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evTimeoutInState_Processing )
{
   setState_Processing();
   mpFSM->acceptEvent( dia_MultipleReadFSM::evTimeout, nullptr );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_STOP_PROCESSING_TIMER ), mCallbackSequence[0] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_SET_ERROR_CODE_TIMEOUT ), mCallbackSequence[1] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_SEND_RESPONSE ), mCallbackSequence[2] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_RESET ), mCallbackSequence[3] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UnitTestMultipleReadFSM, evCancelInState_Processing )
{
   setState_Processing();
   mpFSM->acceptEvent( dia_MultipleReadFSM::evCancel, nullptr );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_STOP_PROCESSING_TIMER ), mCallbackSequence[0] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_CANCEL_PROCESSING ), mCallbackSequence[1] );
   EXPECT_EQ( static_cast<int>( FSM_STATES::FSM_ACTION_RESET ), mCallbackSequence[2] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //
