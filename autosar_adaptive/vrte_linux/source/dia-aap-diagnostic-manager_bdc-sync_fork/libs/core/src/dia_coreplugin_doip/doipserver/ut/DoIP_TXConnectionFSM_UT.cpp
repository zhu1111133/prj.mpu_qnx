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
 * \copyright  (c) 2023 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <DoIP_TXConnectionFSM.h>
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
constexpr uint16_t DIA_FSM_ACTION_HANDLE_ERROR       = 0x01U;
constexpr uint16_t DIA_FSM_ACTION_HANDLE_MESSAGES    = 0x02U;
constexpr uint16_t DIA_FSM_ACTION_PREPARE_TX_MESSAGE = 0x03U;

// Guards
constexpr uint16_t DIA_FSM_GUARD_IS_ERROR_OCCURED = 0x20U;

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
   bool bFsmIsErrorOccured( void* /*pArg*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_IS_ERROR_OCCURED;

      return m_isErrorOccured;
   }

   void setState_ReadyToSend();

protected:
   DoIP_TXConnectionFSM::Fsm* m_pFSM { nullptr };

   bool m_isErrorOccured { false };

   uint16_t m_Top { 0U };
   uint16_t m_CallbackSequence[100U];
};

//-----------------------------------------------------------------------------

void UTTxConnectionFSM::SetUp()
{
   // create the state machine object
   m_Top            = 0U;
   m_isErrorOccured = false;

   // create the state machine object
   if( !( DoIP_TXConnectionFSM::Fsm::createFSM( &m_pFSM, this ) ) )
   {
      DIA_TR_WRN( "### STATE MACHINE INITIALIZATION FAILED ###" );

      return;
   }
   ASSERT_NE( nullptr, m_pFSM );

   // install trace callbacks
   m_pFSM->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "UTTxConnectionFSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_pFSM->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "UTTxConnectionFSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_pFSM->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "UTTxConnectionFSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
}

//-----------------------------------------------------------------------------

void UTTxConnectionFSM::TearDown()
{
   // destroy the state machine object
   delete m_pFSM;
   m_pFSM = nullptr;
}

//-----------------------------------------------------------------------------

void UTTxConnectionFSM::setState_ReadyToSend()
{
   m_Top = 0U;
   EXPECT_STREQ( "idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evLock, nullptr );
   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTTxConnectionFSM, Event_Lock_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evLock, nullptr );

   EXPECT_EQ( 1U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_TX_MESSAGE, m_CallbackSequence[0U] );

   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTTxConnectionFSM, Event_HandleMessages_InState_ReadyToSend_NoErrorOccured )
{
   setState_ReadyToSend();

   m_Top            = 0U;
   m_isErrorOccured = false;

   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evHandleMessages, nullptr );

   EXPECT_EQ( 2U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_MESSAGES, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ERROR_OCCURED, m_CallbackSequence[1U] );

   EXPECT_STREQ( "idle", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTTxConnectionFSM, Event_HandleMessages_InState_ReadyToSend_ErrorOccured )
{
   setState_ReadyToSend();

   m_Top            = 0U;
   m_isErrorOccured = true;

   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evHandleMessages, nullptr );

   EXPECT_EQ( 3U, m_Top );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_MESSAGES, m_CallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_ERROR_OCCURED, m_CallbackSequence[1U] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, m_CallbackSequence[2U] );

   EXPECT_STREQ( "readyToSend", m_pFSM->getStateName() );
}

} // namespace doip

} // namespace dia
