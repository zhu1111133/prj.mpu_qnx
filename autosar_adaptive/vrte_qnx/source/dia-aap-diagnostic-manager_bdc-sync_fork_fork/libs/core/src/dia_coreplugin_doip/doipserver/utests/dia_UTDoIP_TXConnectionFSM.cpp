/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * This file contains UnitTests (UT) for the TXConnectionFSM.
 * - The UT module contains an FSM class which is derived from TXConnectionFSM::FsmBehaviour.
 * - All currently possible FSM-Actions and FSM-Guards are contained in the constexpr section
 *   at begin of the file. These are identifiers for the called FSM methods/guards for later
 *   evaluation in the UT.
 * - The derived UT FSM implements all the necessary state machine methods.
 *   The content of each of these methods is to fill the identifier of the called FSM method
 *   into m_CallbackSequence and increment the 'Top-Index' m_Top afterwards.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
#include <DoIP_TXConnectionFSM.cpp>
#else
#include <DoIP_TXConnectionFSM.h>
#endif

#include <dia_core.h>

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

// C++ standard headers
#include <limits.h>

using namespace ::testing;

using namespace dia::doip::DoIP_TXConnectionFSM;
namespace dia {

namespace doip {

// Actions
constexpr uint16_t DIA_FSM_ACTION_HANDLE_ERROR { 0x01U };
constexpr uint16_t DIA_FSM_ACTION_HANDLE_MESSAGES { 0x02U };
constexpr uint16_t DIA_FSM_ACTION_PREPARE_TX_MESSAGE { 0x03U };

// Guards
constexpr uint16_t DIA_FSM_GUARD_IS_ERROR_OCCURRED { 0x20U };


#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
/// Subclass of the abstract DoIP_TXConnectionFSM::FsmState class.
class FsmDoipTxConnectionStateDerived
   : public DoIP_TXConnectionFSM::FsmState
{
};

class FsmDoipTxConnectionBehaviourMock
   : public DoIP_TXConnectionFSM::FsmBehaviour
{
public:
   MOCK_METHOD( void, vFsmHandleError, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmHandleMessages, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmPrepareTxMessage, ( void* ), ( override ) );

   MOCK_METHOD( bool, bFsmIsErrorOccurred, ( void* ), ( override ) );
};
#endif

// UT class
class UTTxConnectionFSM
   : public ::testing::Test,
     public DoIP_TXConnectionFSM::FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   void vFsmHandleError( void* /*pArg*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_HANDLE_ERROR;
   }

   void vFsmHandleMessages( void* /*pArg*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_HANDLE_MESSAGES;
   }

   void vFsmPrepareTxMessage( void* /*pArg*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_PREPARE_TX_MESSAGE;
   }

   // FSM guards
   bool bFsmIsErrorOccurred( void* /*pArg*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_IS_ERROR_OCCURRED;

      return m_isErrorOccurred;
   }

   void setState_ReadyToSend();

   void setCallbacks();

protected:
   DoIP_TXConnectionFSM::Fsm* m_pFSM { nullptr };

   bool m_isErrorOccurred { false };

   uint16_t m_Top { 0U };
   uint16_t m_CallbackSequence[100U];
};

// ------------------------------------------------------------------------------------------------

void UTTxConnectionFSM::SetUp()
{
   // create the state machine object
   m_Top            = 0U;
   m_isErrorOccurred = false;

   // create the state machine object
   if( !( DoIP_TXConnectionFSM::Fsm::createFSM( &m_pFSM, this ) ) )
   {
      DIA_TR_WRN( "### STATE MACHINE INITIALIZATION FAILED ###" );

      return;
   }
   ASSERT_NE( nullptr, m_pFSM );
}

// ------------------------------------------------------------------------------------------------

void UTTxConnectionFSM::setCallbacks()
{
   m_pFSM->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "UTTxConnectionFSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_pFSM->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "UTTxConnectionFSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_pFSM->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "UTTxConnectionFSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
}

// ------------------------------------------------------------------------------------------------

void UTTxConnectionFSM::TearDown()
{
   // destroy the state machine object
   delete m_pFSM;
   m_pFSM = nullptr;

   m_Top = 0U;
}

// ------------------------------------------------------------------------------------------------

void UTTxConnectionFSM::setState_ReadyToSend()
{
   m_Top = 0U;
   EXPECT_STREQ( "idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evLock, nullptr );
   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTTxConnectionFSM, Event_Lock_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evLock, nullptr );

   EXPECT_EQ( 1U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_TX_MESSAGE, m_CallbackSequence[0U] );

   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTTxConnectionFSM, Event_HandleMessages_InState_ReadyToSend_NoErrorOccurred )
{
   setState_ReadyToSend();

   m_Top            = 0U;
   m_isErrorOccurred = false;

   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evHandleMessages, nullptr );

   EXPECT_EQ( 2U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_MESSAGES, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ERROR_OCCURRED, m_CallbackSequence[1U] );

   EXPECT_STREQ( "idle", m_pFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTTxConnectionFSM, Event_HandleMessages_InState_ReadyToSend_ErrorOccurred )
{
   setCallbacks();
   setState_ReadyToSend();

   m_Top            = 0U;
   m_isErrorOccurred = true;

   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evHandleMessages, nullptr );

   EXPECT_EQ( 3U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_MESSAGES, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ERROR_OCCURRED, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, m_CallbackSequence[2U] );

   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTTxConnectionFSM, Event_HandleMessagesDone_InState_ReadyToSend_NoErrorOccurred )
{
   setCallbacks();
   setState_ReadyToSend();

   m_Top            = 0U;
   m_isErrorOccurred = false;

   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evHandleMessagesDone, nullptr );

   EXPECT_EQ( 1U, m_Top );
   EXPECT_STREQ( "idle", m_pFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTTxConnectionFSM, Event_HandleMessagesDone_InState_ReadyToSend_ErrorOccurred )
{
   setCallbacks();
   setState_ReadyToSend();

   m_Top            = 0U;
   m_isErrorOccurred = true;

   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evHandleMessagesDone, nullptr );

   EXPECT_EQ( 2U, m_Top );
   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTTxConnectionFSM, Event_evLock_InState_ReadyToSend )
{
   setState_ReadyToSend();

   m_Top = 0U;

   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evLock, nullptr );

   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTTxConnectionFSM, Event_evPrepareTxMessage_InState_ReadyToSend )
{
   setState_ReadyToSend();

   m_Top = 0U;

   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evPrepareTxMessage, nullptr );

   EXPECT_EQ( 0U, m_Top );
   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTTxConnectionFSM, createFSM_nullptrParameters )
{
   EXPECT_FALSE( DoIP_TXConnectionFSM::Fsm::createFSM( nullptr, nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTTxConnectionFSM, acceptEvent_unknownEvent )
{
   m_pFSM->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evUnknown, nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTTxConnectionFSM, resetFsm )
{
   m_pFSM->reset();
}

// ------------------------------------------------------------------------------------------------

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
// Test several functions of fsmBody
TEST_F( UTTxConnectionFSM, fsmBody_severalFunctions )
{
   FsmDoipTxConnectionBehaviourMock behaviour;

   DoIP_TXConnectionFSM::FsmBody body( &behaviour );

   EXPECT_EQ( nullptr, body.getStateName() );
   body.reset(); // for coverage call

   DoIP_TXConnectionFSM::FsmEvent event;
   void**                         arg { nullptr };

   EXPECT_FALSE( body.getEvent( event, arg ) );

   EXPECT_TRUE( body.addEvent( event, arg ) );

   DoIP_TXConnectionFSM::lockState fsmState;

   body.setState( &fsmState );

   // No event available yet
   body.processEvents();

   // Add an unknown event to process
   ASSERT_TRUE( body.addEvent( DoIP_TXConnectionFSM::FsmEvent::evUnknown, nullptr ) );
   body.processEvents();

   ASSERT_TRUE( body.addEvent( DoIP_TXConnectionFSM::FsmEvent::evUnknown, nullptr ) );
   // for coverage in processEvents set nullptr state
   body.setState( nullptr );
   body.processEvents();
}

// ------------------------------------------------------------------------------------------------

// Test some events on DoIP_TXConnectionFSM::FsmState
TEST_F( UTTxConnectionFSM, callEvents_fsmState )
{
   FsmDoipTxConnectionBehaviourMock behaviour;

   DoIP_TXConnectionFSM::FsmBody body( &behaviour );

   FsmDoipTxConnectionStateDerived fsmState;

   ASSERT_STREQ( fsmState.getStateName(), "" );
   ASSERT_EQ( fsmState.getParent(), nullptr );
   ASSERT_NO_THROW( fsmState.exit( body, behaviour, nullptr ) );
   ASSERT_NO_THROW( fsmState.reset() );
}
#endif

// ------------------------------------------------------------------------------------------------

} // namespace doip

} // namespace dia
