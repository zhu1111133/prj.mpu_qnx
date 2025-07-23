/**
 * \file
 *
 * \brief      unit test for EcuResetImmediate FSM
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_core.h>

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
#include <dia_EcuResetImmediateFSM.cpp>
#else
#include <dia_EcuResetImmediateFSM.h>
#endif

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

// C++ standard headers

namespace dia {

namespace ecureset {

/*!
 * enum for checks of Fsm-Action calls
 */
enum tenFsmAction
{
   DIA_FSM_ACTION_CHECK_CONDITIONS                 = 1,
   DIA_FSM_ACTION_FINALIZE_PREPROCESSING           = 2,
   DIA_FSM_ACTION_FINALIZE_PROCESSING              = 3,
   DIA_FSM_ACTION_INITIALIZE                       = 4,
   DIA_FSM_ACTION_INITIALIZE_PREPROCESSING         = 5,
   DIA_FSM_ACTION_INITIALIZE_PROCESSING            = 6,
   DIA_FSM_ACTION_PREPROCESS_RESET                 = 7,
   DIA_FSM_ACTION_PROCESS_RESET                    = 8,
   DIA_FSM_ACTION_SEND_RESPONSE                    = 9,
   DIA_FSM_ACTION_SET_ERROR_CONDITIONS_NOT_MATCHED = 10,
   DIA_FSM_ACTION_CANCEL_PROCESSING                = 11,
   DIA_FSM_ACTION_SEND_CANCELLATION_CONFIRMED      = 12,
};

/*!
 * enum for check of Fsm-Guard calls
 */
enum tenFsmGuard
{
   DIA_FSM_GUARD_ARE_CONDITIONS_MATCHED      = 80,
   DIA_FSM_GUARD_IS_CONDITION_CHECK_REQUIRED = 81
};


#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
/// Subclass of the abstract dia_EcuResetImmediateFSM::FsmState class.
class FsmEcuResetImmediateStateDerived
   : public dia_EcuResetImmediateFSM::FsmState
{
};

class FsmEcuResetImmediateBehaviourMock
   : public dia_EcuResetImmediateFSM::FsmBehaviour
{
public:
   MOCK_METHOD( void, vFsmCancelProcessing, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmCheckConditions, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmFinalizePreProcessing, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmFinalizeProcessing, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmInitialize, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmInitializePreProcessing, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmInitializeProcessing, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmPreProcessReset, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmProcessReset, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmSendCancellationConfirmed, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmSendResponse, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmSetErrorConditionsNotMatched, ( void* ), ( override ) );

   MOCK_METHOD( bool, bFsmAreConditionsMatched, ( void* ), ( override ) );
   MOCK_METHOD( bool, bFsmIsConditionCheckRequired, ( void* ), ( override ) );
};
#endif

/*!
 * \class   UnitTestEcuResetImmediateFSM
 *
 * \brief   main class for unit test of EcuResetImmediate unit test
 *
 * \see     ::testing::Test, dia_EcuResetImmediateFSM::FsmBehaviour
 *
 * \ingroup dia_EcuReset
 *
 */
class UnitTestEcuResetImmediateFSM
   : public ::testing::Test,
     public dia_EcuResetImmediateFSM::FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   //! FSM actions
   virtual void vFsmCheckConditions( void* pArg );
   virtual void vFsmFinalizePreProcessing( void* pArg );
   virtual void vFsmFinalizeProcessing( void* pArg );
   virtual void vFsmInitialize( void* pArg );
   virtual void vFsmInitializePreProcessing( void* pArg );
   virtual void vFsmInitializeProcessing( void* pArg );
   virtual void vFsmPreProcessReset( void* pArg );
   virtual void vFsmProcessReset( void* pArg );
   virtual void vFsmSendResponse( void* pArg );
   virtual void vFsmSetErrorConditionsNotMatched( void* pArg );
   virtual void vFsmCancelProcessing( void* pArg );
   virtual void vFsmSendCancellationConfirmed( void* pArg );

   //! FSM guards
   virtual bool bFsmAreConditionsMatched( void* pArg );
   virtual bool bFsmIsConditionCheckRequired( void* pArg );

   //! helper
   void resetToInitialState();
   void setState_PreProcessReset();
   void setState_ProcessReset();
   void setState_CheckConditions( bool bConditionsMatched );

   void setOnProcessEventCallback( dia_EcuResetImmediateFSM::Fsm::CbFsmEventInfo cbFunc )
   {
      ASSERT_EQ( nullptr, mpFSM );
      mpFSM->setOnProcessEventCallback( cbFunc );
   }

   void setOnDeferEventCallback( dia_EcuResetImmediateFSM::Fsm::CbFsmEventInfo cbFunc )
   {
      ASSERT_EQ( nullptr, mpFSM );
      mpFSM->setOnDeferEventCallback( cbFunc );
   }

   void setOnTriggerEventCallback( dia_EcuResetImmediateFSM::Fsm::CbFsmEventInfo cbFunc )
   {
      ASSERT_EQ( nullptr, mpFSM );
      mpFSM->setOnTriggerEventCallback( cbFunc );
   }

   void setCallback();

protected:
   dia_EcuResetImmediateFSM::Fsm* mpFSM;

   int mTop;
   int mCallbackSequence[100];

   bool m_bFsmAreConditionsMatched     = false;
   bool m_bFsmIsConditionCheckRequired = false;
};

//! Implementation of Action method
void UnitTestEcuResetImmediateFSM::vFsmCheckConditions( void* pArg )
{
   (void) pArg;
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_CHECK_CONDITIONS;
}

//! Implementation of Action method
void UnitTestEcuResetImmediateFSM::vFsmFinalizePreProcessing( void* pArg )
{
   (void) pArg;
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_FINALIZE_PREPROCESSING;
}

//! Implementation of Action method
void UnitTestEcuResetImmediateFSM::vFsmFinalizeProcessing( void* pArg )
{
   (void) pArg;
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_FINALIZE_PROCESSING;
}

//! Implementation of Action method
void UnitTestEcuResetImmediateFSM::vFsmInitialize( void* pArg )
{
   (void) pArg;
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_INITIALIZE;
}

//! Implementation of Action method
void UnitTestEcuResetImmediateFSM::vFsmInitializePreProcessing( void* pArg )
{
   (void) pArg;
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_INITIALIZE_PREPROCESSING;
}

//! Implementation of Action method
void UnitTestEcuResetImmediateFSM::vFsmInitializeProcessing( void* pArg )
{
   (void) pArg;
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_INITIALIZE_PROCESSING;
}

//! Implementation of Action method
void UnitTestEcuResetImmediateFSM::vFsmPreProcessReset( void* pArg )
{
   (void) pArg;
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_PREPROCESS_RESET;
}

//! Implementation of Action method
void UnitTestEcuResetImmediateFSM::vFsmProcessReset( void* pArg )
{
   (void) pArg;
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_PROCESS_RESET;
}

//! Implementation of Action method
void UnitTestEcuResetImmediateFSM::vFsmSendResponse( void* pArg )
{
   (void) pArg;
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_RESPONSE;
}

//! Implementation of Action method
void UnitTestEcuResetImmediateFSM::vFsmSetErrorConditionsNotMatched( void* pArg )
{
   (void) pArg;
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_ERROR_CONDITIONS_NOT_MATCHED;
}

//! Implementation of Action method
void UnitTestEcuResetImmediateFSM::vFsmCancelProcessing( void* pArg )
{
   (void) pArg;
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_CANCEL_PROCESSING;
}

//! Implementation of Action method
void UnitTestEcuResetImmediateFSM::vFsmSendCancellationConfirmed( void* pArg )
{
   (void) pArg;
   mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_CANCELLATION_CONFIRMED;
}

/*!
 *
 * Implementation of Guard method
 *
 * \param[in]   pArg
 *              not used
 *
 * \return      content of m_bFsmAreConditionsMatched
 *
 */
bool UnitTestEcuResetImmediateFSM::bFsmAreConditionsMatched( void* /*pArg*/ )
{
   mCallbackSequence[mTop++] = DIA_FSM_GUARD_ARE_CONDITIONS_MATCHED;

   return m_bFsmAreConditionsMatched;
}

/*!
 *
 * Implementation of Guard method
 *
 * \param[in]   pArg
 *              not used
 *
 * \return      content of m_bFsmIsConditionCheckRequired
 *
 */
bool UnitTestEcuResetImmediateFSM::bFsmIsConditionCheckRequired( void* /*pArg*/ )
{
   mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_CONDITION_CHECK_REQUIRED;

   return m_bFsmIsConditionCheckRequired;
}

/*!
 *
 * SetUp method
 *
 *    - create the state machine
 *    - initialize the member variables
 *
 */
void UnitTestEcuResetImmediateFSM::SetUp()
{
   mTop = 0;
   (void) dia_EcuResetImmediateFSM::Fsm::createFSM( &mpFSM, this );

   ASSERT_NE( nullptr, mpFSM );

   m_bFsmAreConditionsMatched     = false;
   m_bFsmIsConditionCheckRequired = false;
}

void UnitTestEcuResetImmediateFSM::setCallback()
{
   // install trace callbacks
   mpFSM->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "UTEcuResetImmediateFSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   mpFSM->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "UTEcuResetImmediateFSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   mpFSM->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "UTEcuResetImmediateFSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
}

/*!
 *
 * TearDown method
 *
 *    - destroys the state machine
 */
void UnitTestEcuResetImmediateFSM::TearDown()
{
   delete mpFSM;
   mpFSM = nullptr;
}

/*!
 *
 * reset the state machine to Idle state
 *
 */
void UnitTestEcuResetImmediateFSM::resetToInitialState()
{
   m_bFsmAreConditionsMatched     = false;
   m_bFsmIsConditionCheckRequired = false;

   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evIdle, nullptr );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

/*!
 *
 * sets the state machine to state 'PreProcessReset'
 *
 */
void UnitTestEcuResetImmediateFSM::setState_PreProcessReset()
{
   resetToInitialState();
   mTop                           = 0;
   m_bFsmAreConditionsMatched     = false;
   m_bFsmIsConditionCheckRequired = false;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evResetRequested, nullptr );
   EXPECT_STREQ( "PreProcessReset", mpFSM->getStateName() );
}

/*!
 *
 * sets the state machine to state 'ProcessReset'
 *
 */
void UnitTestEcuResetImmediateFSM::setState_ProcessReset()
{
   setState_PreProcessReset();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evTxConfirmation, nullptr );
   EXPECT_STREQ( "ProcessReset", mpFSM->getStateName() );
}

/*!
 *
 * sets the state machine to state 'CheckConditions'
 *
 */
void UnitTestEcuResetImmediateFSM::setState_CheckConditions( bool bConditionsMatched )
{
   resetToInitialState();
   m_bFsmIsConditionCheckRequired = true;
   m_bFsmAreConditionsMatched     = bConditionsMatched;
   mTop                           = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evResetRequested, nullptr );
   EXPECT_STREQ( "CheckConditions", mpFSM->getStateName() );
}

//! test evUnknown received in Idle state. Expect state 'Idle'
TEST_F( UnitTestEcuResetImmediateFSM, test_evUnknown_InState_Idle )
{
   resetToInitialState();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evUnknown, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//! test evConditionsChecked received in Idle state. Expect state 'Idle'
TEST_F( UnitTestEcuResetImmediateFSM, test_evConditionsChecked_InState_Idle )
{
   resetToInitialState();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evConditionsChecked, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//! test evIdle received in Idle state. Expect state 'Idle'
TEST_F( UnitTestEcuResetImmediateFSM, test_evIdle_InState_Idle )
{
   resetToInitialState();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evIdle, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//! test evPreProcessingFailed received in Idle state. Expect state 'Idle'
TEST_F( UnitTestEcuResetImmediateFSM, test_evPreProcessingFailed_InState_Idle )
{
   resetToInitialState();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evPreProcessingFailed, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//! test evPreProcessingDone received in Idle state. Expect state 'Idle'
TEST_F( UnitTestEcuResetImmediateFSM, test_evPreProcessingDone_InState_Idle )
{
   resetToInitialState();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evPreProcessingDone, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//! test evProcessingDone received in Idle state. Expect state 'Idle'
TEST_F( UnitTestEcuResetImmediateFSM, test_evProcessingDone_InState_Idle )
{
   resetToInitialState();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evProcessingDone, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//! test evProcessingFailed received in Idle state. Expect state 'Idle'
TEST_F( UnitTestEcuResetImmediateFSM, test_evProcessingFailed_InState_Idle )
{
   setCallback();
   resetToInitialState();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evProcessingFailed, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//! test evResetRequested received in Idle state. Expect state 'ProcessReset'
TEST_F( UnitTestEcuResetImmediateFSM, test_evResetRequested_InState_Idle )
{
   setCallback();
   setState_ProcessReset();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evResetRequested, nullptr );
   EXPECT_EQ( 0U, mTop );
   EXPECT_STREQ( "ProcessReset", mpFSM->getStateName() );
}

/*!
 *
 * test evResetRequested received in Idle state.
 * - Condition check is disabled
 * Expect final state 'PreProcessReset'
 *
 */
TEST_F( UnitTestEcuResetImmediateFSM, test_evResetRequested_InState_Idle_NotCheckedConditions )
{
   resetToInitialState();
   mTop                           = 0;
   m_bFsmAreConditionsMatched     = false;
   m_bFsmIsConditionCheckRequired = false;

   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evResetRequested, nullptr );
   ASSERT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONDITION_CHECK_REQUIRED, mCallbackSequence[0] ); // Guard
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_PREPROCESSING, mCallbackSequence[1] );   // Exit
   EXPECT_EQ( DIA_FSM_ACTION_PREPROCESS_RESET, mCallbackSequence[2] );           // Entry

   EXPECT_STREQ( "PreProcessReset", mpFSM->getStateName() );
}

/*!
 *
 * test evResetRequested received in Idle state.
 * - Condition check is enabled
 * Expect final state 'CheckConditions'
 *
 */
TEST_F( UnitTestEcuResetImmediateFSM, test_evResetRequested_InState_CheckConditions )
{
   resetToInitialState();
   mTop                           = 0;
   m_bFsmAreConditionsMatched     = false;
   m_bFsmIsConditionCheckRequired = true;

   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evResetRequested, nullptr );
   ASSERT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONDITION_CHECK_REQUIRED, mCallbackSequence[0] ); // Guard
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_CONDITIONS, mCallbackSequence[1] );           // Exit

   EXPECT_STREQ( "CheckConditions", mpFSM->getStateName() );
}

/*!
 *
 * test evConditionsChecked received in 'CheckConditions' state.
 * - Condition check is enabled
 * - Conditions NOT matching
 * Expect Error because conditions not matching
 * Expect final state 'Idle'
 *
 */
TEST_F( UnitTestEcuResetImmediateFSM, test_evConditionsChecked_InState_CheckConditions_ConditionsNotMatched )
{
   setState_CheckConditions( false );

   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evConditionsChecked, nullptr );
   ASSERT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_CONDITIONS_MATCHED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERROR_CONDITIONS_NOT_MATCHED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[3] );

   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

/*!
 *
 * test evConditionsChecked received in 'CheckConditions' state.
 * - Condition check is enabled
 * - Conditions are matching
 * Expect final state 'PreProcessReset'
 *
 */
TEST_F( UnitTestEcuResetImmediateFSM, test_evConditionsChecked_InState_CheckConditions_ConditionsMatched )
{
   setState_CheckConditions( true );

   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evConditionsChecked, nullptr );
   ASSERT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_CONDITIONS_MATCHED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_PREPROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPROCESS_RESET, mCallbackSequence[2] );

   EXPECT_STREQ( "PreProcessReset", mpFSM->getStateName() );
}

//! test evTxConfirmation received in Idle state. Expect state 'Idle'
TEST_F( UnitTestEcuResetImmediateFSM, test_evTxConfirmation_InState_Idle )
{
   resetToInitialState();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evTxConfirmation, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//! test evTxConfirmation received in state 'PreProcessReset'. Expect state 'ProcessReset'
TEST_F( UnitTestEcuResetImmediateFSM, test_evTxConfirmation_InState_PreProcessReset )
{
   setState_PreProcessReset();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evTxConfirmation, nullptr );
   ASSERT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PREPROCESSING, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_PROCESSING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_PROCESS_RESET, mCallbackSequence[2] );
   EXPECT_STREQ( "ProcessReset", mpFSM->getStateName() );
}

/// Description:
///    test evPreProcessingFailed received in state 'PreProcessReset'
///
/// Expected result:
///    Expect state 'Idle'.
TEST_F( UnitTestEcuResetImmediateFSM, test_evPreProcessingFailed_InState_PreProcessReset )
{
   setState_PreProcessReset();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evPreProcessingFailed, nullptr );
   ASSERT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PREPROCESSING, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERROR_CONDITIONS_NOT_MATCHED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_RESPONSE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

//! test evProcessingDone received in state 'ProcessReset'. Expect state 'Idle'
TEST_F( UnitTestEcuResetImmediateFSM, test_evProcessingDone_InState_ProcessReset )
{
   setState_ProcessReset();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evProcessingDone, nullptr );
   ASSERT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

/// Description:
///    test evProcessingFailed received in state 'ProcessReset'
///
/// Expected result:
///    Expect state 'Idle'.
TEST_F( UnitTestEcuResetImmediateFSM, test_evProcessingFailed_InState_ProcessReset )
{
   setState_ProcessReset();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evProcessingFailed, nullptr );
   ASSERT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PROCESSING, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

/// Description:
///    test evCancel received in Idle state
///
/// Expected result:
///    Expect state 'Idle'.
TEST_F( UnitTestEcuResetImmediateFSM, test_evCancel_InState_Idle )
{
   resetToInitialState();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evCancel, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

/// Description:
///    test evCancel received in state 'CheckConditions' state
///    - Condition check is enabled
///    - Conditions are matching
/// Expected result:
///    Expect state 'Idle'.
TEST_F( UnitTestEcuResetImmediateFSM, test_evCancel_InState_CheckConditions_ConditionsMatched )
{
   setState_CheckConditions( true );
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evCancel, nullptr );
   ASSERT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_CANCELLATION_CONFIRMED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

/// Description:
///    test evCancel received in state 'CheckConditions' state
///    - Condition check is enabled
///    - Conditions NOT matching
/// Expected result:
///    Expect state 'Idle'.
TEST_F( UnitTestEcuResetImmediateFSM, test_evCancel_InState_CheckConditions_ConditionsNotMatched )
{
   setState_CheckConditions( false );
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evCancel, nullptr );
   ASSERT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_CANCELLATION_CONFIRMED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

/// Description:
///    test evCancel received in state 'PreProcessReset'
///
/// Expected result:
///    Expect state 'PreProcessReset'.
TEST_F( UnitTestEcuResetImmediateFSM, test_evCancel_InState_PreProcessReset )
{
   setState_PreProcessReset();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evCancel, nullptr );
   ASSERT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, mCallbackSequence[0] );
   EXPECT_STREQ( "PreProcessReset", mpFSM->getStateName() );
}

/// Description:
///    test evCancel received in state 'ProcessReset'
///
/// Expected result:
///    Expect state 'ProcessReset'.
TEST_F( UnitTestEcuResetImmediateFSM, test_evCancel_InState_ProcessReset )
{
   setState_ProcessReset();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evCancel, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessReset", mpFSM->getStateName() );
}

/// Description:
///    test evProcessingCanceled received in Idle state
///
/// Expected result:
///    Expect state 'Idle'.
TEST_F( UnitTestEcuResetImmediateFSM, test_evProcessingCanceled_InState_Idle )
{
   resetToInitialState();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evProcessingCanceled, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

/// Description:
///    test evProcessingCanceled received in state 'PreProcessReset'
///
/// Expected result:
///    Expect state 'Idle'.
TEST_F( UnitTestEcuResetImmediateFSM, test_evProcessingCanceled_InState_PreProcessReset )
{
   setState_PreProcessReset();
   mTop = 0;
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evProcessingCanceled, nullptr );
   ASSERT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_PREPROCESSING, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_CANCELLATION_CONFIRMED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[2] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( UnitTestEcuResetImmediateFSM, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   setState_CheckConditions( true );
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evIdle, nullptr );
   setState_ProcessReset();
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evIdle, nullptr );
   setState_PreProcessReset();
   mpFSM->acceptEvent( dia_EcuResetImmediateFSM::evIdle, nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UnitTestEcuResetImmediateFSM, createFSM_nullptrParameters )
{
   EXPECT_FALSE( dia_EcuResetImmediateFSM::Fsm::createFSM( nullptr, nullptr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UnitTestEcuResetImmediateFSM, call_reset_toIncreaseCoverage )
{
   mpFSM->reset();
}

// ------------------------------------------------------------------------------------------------

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
// Test several functions of fsmBody
TEST_F( UnitTestEcuResetImmediateFSM, fsmBody_severalFunctions )
{
   FsmEcuResetImmediateBehaviourMock behaviour;

   dia_EcuResetImmediateFSM::FsmBody body( &behaviour );

   EXPECT_EQ( nullptr, body.getStateName() );
   body.reset(); // for coverage call

   dia_EcuResetImmediateFSM::FsmEvent event;
   void**                             arg { nullptr };

   EXPECT_FALSE( body.getEvent( event, arg ) );

   EXPECT_TRUE( body.addEvent( event, arg ) );

   dia_EcuResetImmediateFSM::IdleState fsmState;

   body.setState( &fsmState );

   // No event available yet
   body.processEvents();

   // Add an unknown event to process
   ASSERT_TRUE( body.addEvent( dia_EcuResetImmediateFSM::FsmEvent::evUnknown, nullptr ) );
   body.processEvents();

   ASSERT_TRUE( body.addEvent( dia_EcuResetImmediateFSM::FsmEvent::evUnknown, nullptr ) );
   // for coverage in processEvents set nullptr state
   body.setState( nullptr );
   body.processEvents();
}

// ------------------------------------------------------------------------------------------------

// Test some events on dia_EcuResetImmediateFSM::FsmState
TEST_F( UnitTestEcuResetImmediateFSM, callEvents_fsmState )
{
   FsmEcuResetImmediateBehaviourMock behaviour;

   dia_EcuResetImmediateFSM::FsmBody body( &behaviour );

   FsmEcuResetImmediateStateDerived fsmState;

   ASSERT_STREQ( fsmState.getStateName(), "" );
   ASSERT_EQ( fsmState.getParent(), nullptr );
   ASSERT_NO_THROW( fsmState.exit( body, behaviour, nullptr ) );
   ASSERT_NO_THROW( fsmState.reset() );
}
#endif

} // namespace ecureset

} // namespace dia
