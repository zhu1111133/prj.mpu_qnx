/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * This file contains UnitTests (UT) for the ConversationManagerFSM.
 * - The UT module contains a FSM class which is derived from dia_ConversationManagerFSM::FsmBehaviour.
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
// project headers
#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
#include <dia_ConversationManagerFSM.cpp>
#else
#include <dia_ConversationManagerFSM.h>
#endif

#include <dia_core.h>
// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>
// C++ standard headers
#include <limits.h>

using namespace ::testing;

using namespace dia::engine::dia_ConversationManagerFSM;

namespace dia {

namespace engine {

constexpr uint16_t DIA_FSM_ACTION_DEFAULT                              = 0x00U;
constexpr uint16_t DIA_FSM_ACTION_ASSIGN_CONVERSATION                  = 0x01U;
constexpr uint16_t DIA_FSM_ACTION_CHECK_CONVERSATIONS                  = 0x02U;
constexpr uint16_t DIA_FSM_ACTION_ESTABLISH_CONVERSATION               = 0x03U;
constexpr uint16_t DIA_FSM_ACTION_PRIORITIZE_CONVERSATION              = 0x04U;
constexpr uint16_t DIA_FSM_ACTION_PROCESS_REQUEST                      = 0x05U;
constexpr uint16_t DIA_FSM_ACTION_REJECT_REQUEST_DUE_TO_PRIORITIZATION = 0x06U;
constexpr uint16_t DIA_FSM_ACTION_REJECT_REQUEST_SILENTLY              = 0x07U;
constexpr uint16_t DIA_FSM_ACTION_REQUEST_CANCELLATION                 = 0x08U;
constexpr uint16_t DIA_FSM_ACTION_RESET_SESSION_TO_DEFAULT             = 0x09U;
constexpr uint16_t DIA_FSM_ACTION_RESET_TO_NEXT                        = 0x0AU;
constexpr uint16_t DIA_FSM_ACTION_CANCEL_DEFAULT_CONVERSATIONS         = 0x0BU;

constexpr uint16_t DIA_FSM_GUARD_ARE_NO_CONVERSATIONS_ACTIVE            = 0x20U;
constexpr uint16_t DIA_FSM_GUARD_ARE_NON_DEFAULT_CONVERSATIONS_ACTIVE   = 0x21U;
constexpr uint16_t DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED             = 0x22U;
constexpr uint16_t DIA_FSM_GUARD_IS_CONVERSATION_BUSY                   = 0x23U;
constexpr uint16_t DIA_FSM_GUARD_IS_CONVERSATION_REPLACEMENT_REQUIRED   = 0x24U;
constexpr uint16_t DIA_FSM_GUARD_IS_MAX_NUMBER_OF_CONVERSATIONS_REACHED = 0x25U;
constexpr uint16_t DIA_FSM_GUARD_IS_S3TIMER_REQUIRED                    = 0x26U;


#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
/// Subclass of the abstract dia_ConversationManagerFSM::FsmState class.
class FsmConversationManagerStateDerived
   : public dia_ConversationManagerFSM::FsmState
{
};


class FsmConversationManagerBehaviourMock
   : public dia_ConversationManagerFSM::FsmBehaviour
{
public:
   MOCK_METHOD( void, vFsmAssignConversation, ( void* ) );
   MOCK_METHOD( void, vFsmCancelDefaultConversations, ( void* ) );
   MOCK_METHOD( void, vFsmCheckConversations, ( void* ) );
   MOCK_METHOD( void, vFsmEstablishConversation, ( void* ) );
   MOCK_METHOD( void, vFsmPrioritizeConversation, ( void* ) );
   MOCK_METHOD( void, vFsmProcessRequest, ( void* ) );
   MOCK_METHOD( void, vFsmRejectRequestDueToPrioritization, ( void* ) );
   MOCK_METHOD( void, vFsmRejectRequestSilently, ( void* ) );
   MOCK_METHOD( void, vFsmRequestCancellation, ( void* ) );
   MOCK_METHOD( void, vFsmResetSessionToDefault, ( void* ) );
   MOCK_METHOD( void, vFsmResetToNext, ( void* ) );
   MOCK_METHOD( bool, areNoConversationsActive, ( void* ) );
   MOCK_METHOD( bool, areNonDefaultConversationsActive, ( void* ) );
   MOCK_METHOD( bool, isClientAlreadyAssigned, ( void* ) );
   MOCK_METHOD( bool, isConversationBusy, ( void* ) );
   MOCK_METHOD( bool, isConversationReplacementRequired, ( void* ) );
   MOCK_METHOD( bool, isMaxNumberOfConversationsReached, ( void* ) );
   MOCK_METHOD( bool, isS3TimerRequired, ( void* ) );
};
#endif


class dia_UTConversationManagerFSM
   : public ::testing::Test,
     public dia_ConversationManagerFSM::FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions
   virtual void vFsmAssignConversation( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_ASSIGN_CONVERSATION;
   }

   virtual void vFsmCheckConversations( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_CHECK_CONVERSATIONS;
   }

   virtual void vFsmEstablishConversation( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_ESTABLISH_CONVERSATION;
   }

   virtual void vFsmPrioritizeConversation( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_PRIORITIZE_CONVERSATION;
   }

   virtual void vFsmProcessRequest( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_PROCESS_REQUEST;
   }

   virtual void vFsmRejectRequestDueToPrioritization( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_REJECT_REQUEST_DUE_TO_PRIORITIZATION;
   }

   virtual void vFsmRejectRequestSilently( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_REJECT_REQUEST_SILENTLY;
   }

   virtual void vFsmRequestCancellation( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_REQUEST_CANCELLATION;
   }

   virtual void vFsmResetSessionToDefault( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_RESET_SESSION_TO_DEFAULT;
   }

   virtual void vFsmResetToNext( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_RESET_TO_NEXT;
   }

   virtual void vFsmCancelDefaultConversations( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_ACTION_CANCEL_DEFAULT_CONVERSATIONS;
   }

   // FSM guards
   virtual bool areNoConversationsActive( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_ARE_NO_CONVERSATIONS_ACTIVE;

      return m_AreNoConversationsActive;
   }

   virtual bool areNonDefaultConversationsActive( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_ARE_NON_DEFAULT_CONVERSATIONS_ACTIVE;

      return m_AreNonDefaultConversationsActive;
   }

   virtual bool isClientAlreadyAssigned( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED;

      return m_IsClientAlreadyAssigned;
   }

   virtual bool isConversationBusy( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_IS_CONVERSATION_BUSY;

      return m_IsConversationBusy;
   }

   virtual bool isConversationReplacementRequired( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_IS_CONVERSATION_REPLACEMENT_REQUIRED;

      return m_IsConversationReplacementRequired;
   }

   virtual bool isMaxNumberOfConversationsReached( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_IS_MAX_NUMBER_OF_CONVERSATIONS_REACHED;

      return m_IsMaxNumberOfConversationsReached;
   }

   virtual bool isS3TimerRequired( void* )
   {
      m_CallbackSequence[m_Top++] = DIA_FSM_GUARD_IS_S3TIMER_REQUIRED;

      return m_IsS3TimerRequired;
   }

   // Set state shortcuts
   void setState_DefaultConversationsActive();
   void setState_NonDefaultConversationActive();
   void setState_ReplaceConversation();

   void setOnProcessEventCallback( dia_ConversationManagerFSM::Fsm::CbFsmEventInfo f_cbFunc )
   {
      ASSERT_EQ( nullptr, m_pFSM );
      m_pFSM->setOnProcessEventCallback( f_cbFunc );
   }

   void setOnDeferEventCallback( dia_ConversationManagerFSM::Fsm::CbFsmEventInfo f_cbFunc )
   {
      ASSERT_EQ( nullptr, m_pFSM );
      m_pFSM->setOnDeferEventCallback( f_cbFunc );
   }

   void setOnTriggerEventCallback( dia_ConversationManagerFSM::Fsm::CbFsmEventInfo f_cbFunc )
   {
      ASSERT_EQ( nullptr, m_pFSM );
      m_pFSM->setOnTriggerEventCallback( f_cbFunc );
   }

   void setCallback();

protected:
   dia_ConversationManagerFSM::Fsm* m_pFSM = nullptr;

   bool m_AreNoConversationsActive;
   bool m_AreNonDefaultConversationsActive;
   bool m_IsClientAlreadyAssigned;
   bool m_IsConversationBusy;
   bool m_IsConversationReplacementRequired;
   bool m_IsMaxNumberOfConversationsReached;
   bool m_IsS3TimerRequired;

   uint16_t m_Top;
   uint16_t m_CallbackSequence[100];
};

//-----------------------------------------------------------------------------

void dia_UTConversationManagerFSM::SetUp( void )
{
   // create the state machine object
   m_Top = 0U;

   m_AreNoConversationsActive          = false;
   m_AreNonDefaultConversationsActive  = false;
   m_IsClientAlreadyAssigned           = false;
   m_IsConversationBusy                = false;
   m_IsConversationReplacementRequired = false;
   m_IsMaxNumberOfConversationsReached = false;
   m_IsS3TimerRequired                 = false;

   // create the state machine object
   if( !( dia_ConversationManagerFSM::Fsm::createFSM( &m_pFSM, this ) ) )
   {
      DIA_TR_WRN( "### STATE MACHINE INITIALIZATION FAILED ###" );

      return;
   }
   ASSERT_NE( nullptr, m_pFSM );
}

void dia_UTConversationManagerFSM::setCallback()
{
   // install trace callbacks
   m_pFSM->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "UTConversationManagerFSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_pFSM->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "UTConversationManagerFSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_pFSM->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "UTConversationManagerFSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
}

//-----------------------------------------------------------------------------

void dia_UTConversationManagerFSM::TearDown( void )
{
   // destroy the state machine object
   delete m_pFSM;
   m_pFSM = nullptr;
}

//-----------------------------------------------------------------------------

void dia_UTConversationManagerFSM::setState_DefaultConversationsActive()
{
   m_Top                               = 0U;
   m_IsMaxNumberOfConversationsReached = false;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 5, m_Top );

   EXPECT_EQ( DIA_FSM_ACTION_CHECK_CONVERSATIONS, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_MAX_NUMBER_OF_CONVERSATIONS_REACHED, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_ESTABLISH_CONVERSATION, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_ASSIGN_CONVERSATION, m_CallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_PROCESS_REQUEST, m_CallbackSequence[4] );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTConversationManagerFSM::setState_NonDefaultConversationActive()
{
   setState_DefaultConversationsActive();

   m_Top                              = 0U;
   m_AreNonDefaultConversationsActive = true;

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationUpdate, 0 );
   EXPECT_EQ( 2, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_ARE_NON_DEFAULT_CONVERSATIONS_ACTIVE, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_DEFAULT_CONVERSATIONS, m_CallbackSequence[1] );

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void dia_UTConversationManagerFSM::setState_ReplaceConversation()
{
   setCallback();
   setState_DefaultConversationsActive();

   m_Top                               = 0U;
   m_IsClientAlreadyAssigned           = false;
   m_IsConversationBusy                = false;
   m_IsMaxNumberOfConversationsReached = true;
   m_IsConversationReplacementRequired = true;

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 7, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_CONVERSATIONS, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_MAX_NUMBER_OF_CONVERSATIONS_REACHED, m_CallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_PRIORITIZE_CONVERSATION, m_CallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_REPLACEMENT_REQUIRED, m_CallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_REQUEST_CANCELLATION, m_CallbackSequence[6] );

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
}

//-----------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( dia_UTConversationManagerFSM, InitialState )
{
   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   EXPECT_EQ( 0, m_Top );
}

// Idle                 : evReceivedRequest      : -
// NoConversationActive : evNoConversationActive : -
TEST_F( dia_UTConversationManagerFSM, Event_ReceivedRequest_InState_Idle )
{
   m_Top                               = 0U;
   m_IsMaxNumberOfConversationsReached = false;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 5, m_Top );

   EXPECT_EQ( DIA_FSM_ACTION_CHECK_CONVERSATIONS, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_MAX_NUMBER_OF_CONVERSATIONS_REACHED, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_ESTABLISH_CONVERSATION, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_ASSIGN_CONVERSATION, m_CallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_PROCESS_REQUEST, m_CallbackSequence[4] );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

// Subsequent tests ensure that the state is unaffected by unhandled events.

// Idle : evCheckConversations : -
TEST_F( dia_UTConversationManagerFSM, Event_CheckConversations_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evCheckConversations, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

// Idle : evPrioritizationDone : -
TEST_F( dia_UTConversationManagerFSM, Event_PrioritizationDone_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evPrioritizationDone, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

// Idle : evConversationUpdate : -
TEST_F( dia_UTConversationManagerFSM, Event_ConversationUpdate_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationUpdate, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

// Idle : evDeactivateConversation : -
TEST_F( dia_UTConversationManagerFSM, Event_DeactivateConversation_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evDeactivateConversation, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

// Idle : evConversationCancelled : -
TEST_F( dia_UTConversationManagerFSM, Event_ConversationCancelled_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationCancelled, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

// Idle : evNoConversationsActive : -
TEST_F( dia_UTConversationManagerFSM, Event_NoConversationsActive_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evNoConversationsActive, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

// Idle : evUnknown : -
TEST_F( dia_UTConversationManagerFSM, Event_Unknown_InState_Idle )
{
   m_Top = 0U;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evUnknown, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

// For InState DefaultConversationsActive

// DefaultConversationsActive : evReceiveRequest : isClientAlreadyAssigned, isConversationBusy
TEST_F( dia_UTConversationManagerFSM, Event_ReceivedRequest_InState_DefaultConversationsActive_ClientAlreadyAssigned_ConversationBusy )
{
   setState_DefaultConversationsActive();

   m_Top                     = 0U;
   m_IsClientAlreadyAssigned = true;
   m_IsConversationBusy      = true;

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 3, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_BUSY, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_REJECT_REQUEST_SILENTLY, m_CallbackSequence[2] );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

// DefaultConversationsActive : evReceiveRequest : isClientAlreadyAssigned
TEST_F( dia_UTConversationManagerFSM, Event_ReceivedRequest_InState_DefaultConversationsActiveClientAlreadyAssigned )
{
   setState_DefaultConversationsActive();

   m_Top                     = 0U;
   m_IsClientAlreadyAssigned = true;
   m_IsConversationBusy      = false;

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 4, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_BUSY, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_PROCESS_REQUEST, m_CallbackSequence[3] );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

// Cancel Sequence inState DefaultConversationsActive
// DefaultConversationsActive : evReceiveRequest     : -
// DefaultConversationsActive : evCheckConversations : isMaxNumberOfConversationsReached
// DefaultConversationsActive : evPrioritizationDone : isConversationReplacementRequired
TEST_F( dia_UTConversationManagerFSM, Event_ReceivedRequest_InState_DefaultConversationsActive_MaxNumberOfConversationsReached_ConversationReplacementRequired )
{
   setState_DefaultConversationsActive();

   m_Top                               = 0U;
   m_IsClientAlreadyAssigned           = false;
   m_IsConversationBusy                = false;
   m_IsMaxNumberOfConversationsReached = true;
   m_IsConversationReplacementRequired = true;

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 7, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_CONVERSATIONS, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_MAX_NUMBER_OF_CONVERSATIONS_REACHED, m_CallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_PRIORITIZE_CONVERSATION, m_CallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_REPLACEMENT_REQUIRED, m_CallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_REQUEST_CANCELLATION, m_CallbackSequence[6] );

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
}

// Refuse Sequence inState DefaultConversationsActive
// DefaultConversationsActive : evReceiveRequest     : -
// DefaultConversationsActive : evCheckConversations : isMaxNumberOfConversationsReached
// DefaultConversationsActive : evPrioritizationDone : -
TEST_F( dia_UTConversationManagerFSM, Event_ReceivedRequest_InState_DefaultConversationsActive_MaxNumberOfConversationsReached )
{
   setState_DefaultConversationsActive();

   m_Top                               = 0U;
   m_IsClientAlreadyAssigned           = false;
   m_IsConversationBusy                = false;
   m_IsMaxNumberOfConversationsReached = true;
   m_IsConversationReplacementRequired = false;

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 7, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_CONVERSATIONS, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_MAX_NUMBER_OF_CONVERSATIONS_REACHED, m_CallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_PRIORITIZE_CONVERSATION, m_CallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_REPLACEMENT_REQUIRED, m_CallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_REJECT_REQUEST_DUE_TO_PRIORITIZATION, m_CallbackSequence[6] );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

// INCONSIST ConversationBusy=false in DefaultConversation
// DefaultConversationsActive : evReceiveRequest     : -
// DefaultConversationsActive : evCheckConversations : -
TEST_F( dia_UTConversationManagerFSM, Event_ReceivedRequest_InState_DefaultConversationsActive )
{
   setState_DefaultConversationsActive();

   m_Top                               = 0U;
   m_IsClientAlreadyAssigned           = false;
   m_IsConversationBusy                = false;
   m_IsMaxNumberOfConversationsReached = false;

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 7, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_CONVERSATIONS, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_MAX_NUMBER_OF_CONVERSATIONS_REACHED, m_CallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_ESTABLISH_CONVERSATION, m_CallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_ASSIGN_CONVERSATION, m_CallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_PROCESS_REQUEST, m_CallbackSequence[6] );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

// DefaultConversationsActive : evDeactivateConversation : isS3TimerRequired
TEST_F( dia_UTConversationManagerFSM, Event_DeactivateConversation_InState_DefaultConversationsActive_S3TimerRequired )
{
   setState_DefaultConversationsActive();

   m_Top               = 0U;
   m_IsS3TimerRequired = true;

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evDeactivateConversation, 0 );
   EXPECT_EQ( 2, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_S3TIMER_REQUIRED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_SESSION_TO_DEFAULT, m_CallbackSequence[1] );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

// DefaultConversationsActive : evDeactivateConversation : -
TEST_F( dia_UTConversationManagerFSM, Event_DeactivateConversation_InState_DefaultConversationsActive )
{
   setState_DefaultConversationsActive();

   m_Top                              = 0U;
   m_IsS3TimerRequired                = false;
   m_AreNonDefaultConversationsActive = false;
   m_AreNoConversationsActive         = false;

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evDeactivateConversation, 0 );
   EXPECT_EQ( 3, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_S3TIMER_REQUIRED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_NON_DEFAULT_CONVERSATIONS_ACTIVE, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_NO_CONVERSATIONS_ACTIVE, m_CallbackSequence[2] );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

// DefaultConversationsActive : evDeactivateConversation : areNoConversationsActive
TEST_F( dia_UTConversationManagerFSM, Event_DeactivateConversation_InState_DefaultConversationsActive_NoConversationsActive )
{
   setState_DefaultConversationsActive();

   m_Top                              = 0U;
   m_IsS3TimerRequired                = false;
   m_AreNonDefaultConversationsActive = false;
   m_AreNoConversationsActive         = true;

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evDeactivateConversation, 0 );
   EXPECT_EQ( 3, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_S3TIMER_REQUIRED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_NON_DEFAULT_CONVERSATIONS_ACTIVE, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_NO_CONVERSATIONS_ACTIVE, m_CallbackSequence[2] );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

// DefaultConversationsActive : evConversationUpdate : areNonDefaultConversationsActive
TEST_F( dia_UTConversationManagerFSM, Event_ConversationUpdate_InState_DefaultConversationsActive_NonDefaultConversationsActive )
{
   setState_DefaultConversationsActive();

   m_Top                              = 0U;
   m_AreNonDefaultConversationsActive = true;

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationUpdate, 0 );
   EXPECT_EQ( 2, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_ARE_NON_DEFAULT_CONVERSATIONS_ACTIVE, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_DEFAULT_CONVERSATIONS, m_CallbackSequence[1] );

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
}

// DefaultConversationsActive : evConversationUpdate : -
TEST_F( dia_UTConversationManagerFSM, Event_ConversationUpdate_InState_DefaultConversationsActive )
{
   setState_DefaultConversationsActive();

   m_Top                              = 0U;
   m_AreNonDefaultConversationsActive = false;
   m_AreNoConversationsActive         = false;

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationUpdate, 0 );
   EXPECT_EQ( 2, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_ARE_NON_DEFAULT_CONVERSATIONS_ACTIVE, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_NO_CONVERSATIONS_ACTIVE, m_CallbackSequence[1] );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

// DefaultConversationsActive : evNoConversationsActive
TEST_F( dia_UTConversationManagerFSM, Event_NoConversationsActive_InState_DefaultConversationsActive )
{
   setState_DefaultConversationsActive();

   m_Top = 0U;

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evNoConversationsActive, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

// DefaultConversationsActive : history shallow
// DefaultConversationsActive : evReceiveRequest : -
TEST_F( dia_UTConversationManagerFSM, History_InState_DefaultConversationsActive )
{
   setState_DefaultConversationsActive();

   m_Top = 0U;

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evNoConversationsActive, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );

   m_Top                               = 0U;
   m_IsMaxNumberOfConversationsReached = false;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 5, m_Top );

   EXPECT_EQ( DIA_FSM_ACTION_CHECK_CONVERSATIONS, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_MAX_NUMBER_OF_CONVERSATIONS_REACHED, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_ESTABLISH_CONVERSATION, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_ASSIGN_CONVERSATION, m_CallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_PROCESS_REQUEST, m_CallbackSequence[4] );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

// Subsequent tests ensure that the state is unaffected by unhandled events.

// DefaultConversationsActive : evConversationCancelled : -
TEST_F( dia_UTConversationManagerFSM, Event_ConversationCancelleds_InState_DefaultConversationsActive )
{
   setState_DefaultConversationsActive();

   m_Top = 0U;

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationCancelled, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

// For InState NonDefaultConversationActive

// NonDefaultConversationActive : evReceiveRequest : isClientAlreadyAssigned, isConversationBusy
TEST_F( dia_UTConversationManagerFSM, Event_ReceivedRequest_InState_NonDefaultConversationActive_ClientAlreadyAssigned_ConversationBusy )
{
   setState_NonDefaultConversationActive();

   m_Top                     = 0U;
   m_IsClientAlreadyAssigned = true;
   m_IsConversationBusy      = true;

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 3, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_BUSY, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_REJECT_REQUEST_SILENTLY, m_CallbackSequence[2] );

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
}

// NonDefaultConversationActive : evReceiveRequest : isClientAlreadyAssigned
TEST_F( dia_UTConversationManagerFSM, Event_ReceivedRequest_InState_NonDefaultConversationActive_ClientAlreadyAssigned )
{
   setState_NonDefaultConversationActive();

   m_Top                     = 0U;
   m_IsClientAlreadyAssigned = true;
   m_IsConversationBusy      = false;

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 4, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_BUSY, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_PROCESS_REQUEST, m_CallbackSequence[3] );

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
}

// Cancel Sequence inState NonDefaultConversationActive
// NonDefaultConversationActive : evReceiveRequest     : -
// NonDefaultConversationActive : evCheckConversations : -
// NonDefaultConversationActive : evPrioritizationDone : isConversationReplacementRequired
TEST_F( dia_UTConversationManagerFSM, Event_ReceivedRequest_InState_NonDefaultConversationActive_MaxNumberOfConversationsReached_ConversationReplacementRequired )
{
   setState_NonDefaultConversationActive();

   m_Top                               = 0U;
   m_IsClientAlreadyAssigned           = false;
   m_IsConversationBusy                = false;
   m_IsConversationReplacementRequired = true;

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 6, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_CONVERSATIONS, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_PRIORITIZE_CONVERSATION, m_CallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_REPLACEMENT_REQUIRED, m_CallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_REQUEST_CANCELLATION, m_CallbackSequence[5] );

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
}

// Refuse Sequence inState NonDefaultConversationActive
// NonDefaultConversationActive : evReceiveRequest     : -
// NonDefaultConversationActive : evCheckConversations : -
// NonDefaultConversationActive : evPrioritizationDone : -
TEST_F( dia_UTConversationManagerFSM, Event_ReceivedRequest_InState_NonDefaultConversationActive_MaxNumberOfConversationsReached )
{
   setState_NonDefaultConversationActive();

   m_Top                               = 0U;
   m_IsClientAlreadyAssigned           = false;
   m_IsConversationBusy                = false;
   m_IsConversationReplacementRequired = false;

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 6, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_CONVERSATIONS, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_PRIORITIZE_CONVERSATION, m_CallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_REPLACEMENT_REQUIRED, m_CallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_REJECT_REQUEST_DUE_TO_PRIORITIZATION, m_CallbackSequence[5] );

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
}

// NonDefaultConversationActive : evDeactivateConversation : isS3TimerRequired
TEST_F( dia_UTConversationManagerFSM, Event_DeactivateConversation_InState_NonDefaultConversationActive_S3TimerRequired )
{
   setState_NonDefaultConversationActive();

   m_Top               = 0U;
   m_IsS3TimerRequired = true;

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evDeactivateConversation, 0 );
   EXPECT_EQ( 2, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_S3TIMER_REQUIRED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_SESSION_TO_DEFAULT, m_CallbackSequence[1] );

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
}

// NonDefaultConversationActive : evDeactivateConversation : -
TEST_F( dia_UTConversationManagerFSM, Event_DeactivateConversation_InState_NonDefaultConversationActive )
{
   setState_NonDefaultConversationActive();

   m_Top                              = 0U;
   m_IsS3TimerRequired                = false;
   m_AreNonDefaultConversationsActive = false;
   m_AreNoConversationsActive         = false;

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evDeactivateConversation, 0 );
   EXPECT_EQ( 4, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_S3TIMER_REQUIRED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_NON_DEFAULT_CONVERSATIONS_ACTIVE, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_NON_DEFAULT_CONVERSATIONS_ACTIVE, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_NO_CONVERSATIONS_ACTIVE, m_CallbackSequence[3] );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

// NonDefaultConversationActive : evConversationUpdate : AreNonDefaultConversationsActive
TEST_F( dia_UTConversationManagerFSM, Event_ConversationUpdate_InState_NonDefaultConversationActive_NonDefaultConversationsActive )
{
   setState_NonDefaultConversationActive();

   m_Top                              = 0U;
   m_AreNonDefaultConversationsActive = true;

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationUpdate, 0 );
   EXPECT_EQ( 1, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_ARE_NON_DEFAULT_CONVERSATIONS_ACTIVE, m_CallbackSequence[0] );

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
}

// NonDefaultConversationActive : evConversationUpdate : -
TEST_F( dia_UTConversationManagerFSM, Event_ConversationUpdate_InState_NonDefaultConversationActive )
{
   setState_NonDefaultConversationActive();

   m_Top                              = 0U;
   m_AreNonDefaultConversationsActive = false;
   m_AreNoConversationsActive         = false;

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationUpdate, 0 );
   EXPECT_EQ( 3, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_ARE_NON_DEFAULT_CONVERSATIONS_ACTIVE, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_NON_DEFAULT_CONVERSATIONS_ACTIVE, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_NO_CONVERSATIONS_ACTIVE, m_CallbackSequence[2] );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

// NonDefaultConversationActive : evNoConversationsActive
TEST_F( dia_UTConversationManagerFSM, Event_NoConversationsActive_InState_NonDefaultConversationActive )
{
   setState_NonDefaultConversationActive();

   m_Top = 0U;

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evNoConversationsActive, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

// NonDefaultConversationActive : history shallow
// NonDefaultConversationActive : evReceiveRequest : -
TEST_F( dia_UTConversationManagerFSM, History_InState_NonDefaultConversationActive )
{
   setState_NonDefaultConversationActive();

   m_Top = 0U;

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evNoConversationsActive, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );

   m_Top                               = 0U;
   m_IsClientAlreadyAssigned           = false;
   m_IsConversationBusy                = false;
   m_IsMaxNumberOfConversationsReached = false;

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 4, m_Top );

   EXPECT_EQ( DIA_FSM_ACTION_CHECK_CONVERSATIONS, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_PRIORITIZE_CONVERSATION, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_REPLACEMENT_REQUIRED, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_REJECT_REQUEST_DUE_TO_PRIORITIZATION, m_CallbackSequence[3] );

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
}

// Subsequent tests ensure that the state is unaffected by unhandled events.

// NonDefaultConversationActive : evConversationCancelled : -
TEST_F( dia_UTConversationManagerFSM, Event_ConversationCancelled_InState_NonDefaultConversationActive )
{
   setState_NonDefaultConversationActive();

   m_Top = 0U;

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationCancelled, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "NonDefaultConversationActive", m_pFSM->getStateName() );
}

// For InState ReplaceConversation
// when evConversationUpdate we should issue evConversationCanceled
//    we can move the evConversationCanceled to FSM

// ReplaceConversation : evConversationUpdate : -
TEST_F( dia_UTConversationManagerFSM, Event_ConversationUpdate_InState_ReplaceConversation )
{
   setState_ReplaceConversation();

   m_Top = 0U;

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationUpdate, 0 );
   EXPECT_EQ( 1, m_Top );

   EXPECT_EQ( DIA_FSM_ACTION_RESET_TO_NEXT, m_CallbackSequence[0] );

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
}

// ReplaceConversation        : evConversationCancelled    : -
TEST_F( dia_UTConversationManagerFSM, Event_ConversationUpdate_InState_ReplaceConversation_NonDefaultConversationsActive )
{
   setState_ReplaceConversation();

   m_Top = 0U;

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationCancelled, 0 );
   EXPECT_EQ( 3, m_Top );

   EXPECT_EQ( DIA_FSM_ACTION_ESTABLISH_CONVERSATION, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_ASSIGN_CONVERSATION, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_PROCESS_REQUEST, m_CallbackSequence[2] );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

// ReplaceConversation : evDeactivateConversation : isS3TimerRequired
TEST_F( dia_UTConversationManagerFSM, Event_DeactivateConversation_InState_ReplaceConversation_S3TimerRequired )
{
   setState_ReplaceConversation();

   m_Top               = 0U;
   m_IsS3TimerRequired = true;

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evDeactivateConversation, 0 );
   EXPECT_EQ( 2, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_S3TIMER_REQUIRED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_SESSION_TO_DEFAULT, m_CallbackSequence[1] );

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
}

// ReplaceConversation : evDeactivateConversation : -
TEST_F( dia_UTConversationManagerFSM, Event_DeactivateConversation_InState_ReplaceConversation )
{
   setState_ReplaceConversation();

   m_Top               = 0U;
   m_IsS3TimerRequired = false;

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evDeactivateConversation, 0 );
   EXPECT_EQ( 2, m_Top );

   EXPECT_EQ( DIA_FSM_GUARD_IS_S3TIMER_REQUIRED, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_TO_NEXT, m_CallbackSequence[1] );

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
}

// ReplaceConversation : evNoConversationsActive
TEST_F( dia_UTConversationManagerFSM, Event_NoConversationsActive_InState_ReplaceConversation )
{
   setState_ReplaceConversation();

   m_Top = 0U;

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evNoConversationsActive, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "Idle", m_pFSM->getStateName() );
}

// SilentReject Sequence inState ReplaceConversation
// ReplaceConversation        : evReceivedRequest(Defer)   : -
// ReplaceConversation        : evConversationCancelled    : -
// DefaultConversationsActive : evReceivedRequest          : isClientAlreadyAssigned, isConversationBusy
TEST_F( dia_UTConversationManagerFSM, DeferEvent_ReceivedRequest_Event_ConversationCancelled_InState_ReplaceConversation_ClientAlreadyAssigned_ConversationBusy )
{
   setState_ReplaceConversation();

   m_Top = 0U;
   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );

   m_Top                     = 0U;
   m_IsClientAlreadyAssigned = true;
   m_IsConversationBusy      = true;

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationCancelled, 0 );
   EXPECT_EQ( 6, m_Top );

   EXPECT_EQ( DIA_FSM_ACTION_ESTABLISH_CONVERSATION, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_ASSIGN_CONVERSATION, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_PROCESS_REQUEST, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_BUSY, m_CallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_REJECT_REQUEST_SILENTLY, m_CallbackSequence[5] );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

// Refuse Sequence inState ReplaceConversation
// ReplaceConversation        : evReceivedRequest(Defer)   : -
// ReplaceConversation        : evConversationCancelled    : -
// DefaultConversationsActive : evReceivedRequest          : MaxNumberOfConversationsReached
TEST_F( dia_UTConversationManagerFSM, DeferEvent_ReceivedRequest_Event_ConversationCancelled_InState_ReplaceConversation_MaxNumberOfConversationsReached )
{
   setState_ReplaceConversation();

   m_Top = 0U;
   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );

   m_Top                               = 0U;
   m_IsClientAlreadyAssigned           = false;
   m_IsConversationBusy                = false;
   m_IsMaxNumberOfConversationsReached = true;
   m_IsConversationReplacementRequired = false;

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationCancelled, 0 );
   EXPECT_EQ( 10, m_Top );

   EXPECT_EQ( DIA_FSM_ACTION_ESTABLISH_CONVERSATION, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_ASSIGN_CONVERSATION, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_PROCESS_REQUEST, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_CONVERSATIONS, m_CallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_MAX_NUMBER_OF_CONVERSATIONS_REACHED, m_CallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_PRIORITIZE_CONVERSATION, m_CallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_REPLACEMENT_REQUIRED, m_CallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_REJECT_REQUEST_DUE_TO_PRIORITIZATION, m_CallbackSequence[9] );

   EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
}

// Cancel Sequence inState ReplaceConversation
// ReplaceConversation        : evReceivedRequest(Defer)   : -
// ReplaceConversation        : evConversationCancelled    : -
// DefaultConversationsActive : evReceivedRequest          : isMaxNumberOfConversationsReached, isConversationReplacementRequired
TEST_F( dia_UTConversationManagerFSM, DeferEvent_ReceivedRequest_Event_ConversationCancelled_InState_ReplaceConversation_MaxNumberOfConversationsReached_ConversationReplacementRequired )
{
   setState_ReplaceConversation();

   m_Top = 0U;
   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );

   m_Top                               = 0U;
   m_IsClientAlreadyAssigned           = false;
   m_IsConversationBusy                = false;
   m_IsMaxNumberOfConversationsReached = true;
   m_IsConversationReplacementRequired = true;

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationCancelled, 0 );
   EXPECT_EQ( 10, m_Top );

   EXPECT_EQ( DIA_FSM_ACTION_ESTABLISH_CONVERSATION, m_CallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_ASSIGN_CONVERSATION, m_CallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_PROCESS_REQUEST, m_CallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_CONVERSATIONS, m_CallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_MAX_NUMBER_OF_CONVERSATIONS_REACHED, m_CallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_PRIORITIZE_CONVERSATION, m_CallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_REPLACEMENT_REQUIRED, m_CallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_REQUEST_CANCELLATION, m_CallbackSequence[9] );

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
}

// // MAX_DEFERRED_EVENTS (25), MAX_TRIGGER_EVENTS(20)
// // ReplaceConversation        : evReceivedRequest(Defer)   : -
// // ReplaceConversation        : evConversationCancelled    : -
// // DefaultConversationsActive : evReceivedRequest          : isClientAlreadyAssigned, isConversationBusy
// TEST_F( dia_UTConversationManagerFSM, DeferEvent_ReceivedRequest_MaximumCount_InState_ReplaceConversation_ClientAlreadyAssigned_ConversationBusy )
// {
//    setState_ReplaceConversation();
//    uint16_t testCount     = 25U + 1U; // 25 = MAX_DEFERRED_EVENTS
//    uint16_t sequenceIndex = 0U;

//    m_Top = 0U;
//    EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );

//    for( uint16_t i = 0U; i < testCount; i++ )
//    {
//       m_pFSM->acceptEvent( dia_ConversationManagerFSM::evReceivedRequest, 0 );
//    }
//    EXPECT_EQ( 0, m_Top );

//    EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );

//    m_Top                     = 0U;
//    m_IsClientAlreadyAssigned = true;
//    m_IsConversationBusy      = true;

//    EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
//    m_pFSM->acceptEvent( dia_ConversationManagerFSM::evConversationCancelled, 0 );
//    EXPECT_EQ( 3U + ( 20U * 3U ), m_Top ); // 20 = MAX_TRIGGER_EVENTS

//    EXPECT_EQ( DIA_FSM_ACTION_ESTABLISH_CONVERSATION, m_CallbackSequence[0] );
//    EXPECT_EQ( DIA_FSM_ACTION_ASSIGN_CONVERSATION, m_CallbackSequence[1] );
//    EXPECT_EQ( DIA_FSM_ACTION_PROCESS_REQUEST, m_CallbackSequence[2] );
//    sequenceIndex = 3U;

//    for( uint16_t i = 0U; i < 20U; i++ )   // 20 = MAX_TRIGGER_EVENTS
//    {
//       EXPECT_EQ( DIA_FSM_GUARD_IS_CLIENT_ALREADY_ASSIGNED, m_CallbackSequence[sequenceIndex] );
//       EXPECT_EQ( DIA_FSM_GUARD_IS_CONVERSATION_BUSY, m_CallbackSequence[sequenceIndex + 1U] );
//       EXPECT_EQ( DIA_FSM_ACTION_REJECT_REQUEST_SILENTLY, m_CallbackSequence[sequenceIndex + 2U] );
//       sequenceIndex += 3U;
//    }
//    // EXPECT_EQ( DIA_FSM_GUARD_ARE_NON_DEFAULT_CONVERSATIONS_ACTIVE, m_CallbackSequence[sequenceIndex] );

//    EXPECT_STREQ( "DefaultConversationsActive", m_pFSM->getStateName() );
// }

// Subsequent tests ensure that the state is unaffected by unhandled events.

// ReplaceConversation : evCheckConversations : -
TEST_F( dia_UTConversationManagerFSM, Event_CheckConversation_InState_ReplaceConversation )
{
   setState_ReplaceConversation();

   m_Top = 0U;

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evCheckConversations, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
}

#if 0  // TBD : ReplaceConversation state should not handle evNoConversationActive
// ReplaceConversation : evNoConversationsActive : -
TEST_F( dia_UTConversationManagerFSM, Event_NoConversationsActive_InState_ReplaceConversation )
{
   setState_ReplaceConversation();

   m_Top = 0;

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
   m_pFSM->acceptEvent( dia_ConversationManagerFSM::evNoConversationsActive, 0 );
   EXPECT_EQ( 0, m_Top );

   EXPECT_STREQ( "ReplaceConversation", m_pFSM->getStateName() );
}
#endif

//-----------------------------------------------------------------------------

TEST_F( dia_UTConversationManagerFSM, createFSM_nullptrParameters )
{
   EXPECT_FALSE( dia_ConversationManagerFSM::Fsm::createFSM( nullptr, nullptr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTConversationManagerFSM, resetFsm )
{
   m_pFSM->reset();
}

// ------------------------------------------------------------------------------------------------

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
// Test several functions of fsmBody
TEST_F( dia_UTConversationManagerFSM, fsmBody_severalFunctions )
{
   FsmConversationManagerBehaviourMock behaviour;

   dia_ConversationManagerFSM::FsmBody body( &behaviour );

   EXPECT_EQ( nullptr, body.getStateName() );
   body.reset(); // for coverage call

   dia_ConversationManagerFSM::FsmEvent event;
   void**                               arg { nullptr };

   EXPECT_FALSE( body.getEvent( event, arg ) );
   EXPECT_FALSE( body.getDeferredEvent( event, arg ) );

   EXPECT_TRUE( body.addEvent( event, arg ) );
   EXPECT_TRUE( body.addDeferredEvent( event, arg ) );

   dia_ConversationManagerFSM::ReplaceConversationState fsmState;

   body.setState( &fsmState );

   // No event available yet
   body.processEvents();

   // Add an unknown event to process
   ASSERT_TRUE( body.addEvent( dia_ConversationManagerFSM::FsmEvent::evUnknown, nullptr ) );
   body.processEvents();

   ASSERT_TRUE( body.addEvent( dia_ConversationManagerFSM::FsmEvent::evUnknown, nullptr ) );
   // for coverage in processEvents set nullptr state
   body.setState( nullptr );
   body.processEvents();
}

// ------------------------------------------------------------------------------------------------

// Test some events on dia_ConversationManagerFSM::FsmState
TEST_F( dia_UTConversationManagerFSM, callEvents_fsmState )
{
   FsmConversationManagerBehaviourMock behaviour;

   dia_ConversationManagerFSM::FsmBody body( &behaviour );

   FsmConversationManagerStateDerived fsmState;

   ASSERT_STREQ( fsmState.getStateName(), "" );
   ASSERT_EQ( fsmState.getParent(), nullptr );
   ASSERT_NO_THROW( fsmState.exit( body, behaviour, nullptr ) );
   ASSERT_NO_THROW( fsmState.reset() );
}
#endif

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
