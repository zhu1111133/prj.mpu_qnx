/*!
 * \file
 *
 * \brief     Mock to dia_ConversationManagerFSM::Fsm
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup   dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_ENGINE_DIA_MOCK_CONVERSATION_MANAGER_FSM_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_MOCK_CONVERSATION_MANAGER_FSM_H_INCLUDED
// project headers
#include "dia_ConversationManagerFSM.h"

// 3rd library headers
#include <gmock/gmock.h>

// C++ standard library headers


namespace dia {

namespace engine {

namespace dia_ConversationManagerFSM {

class MockFsmBehaviour
   : public FsmBehaviour
{
public:
   MockFsmBehaviour()
      : FsmBehaviour()
   {
   }

   ~MockFsmBehaviour() override
   {
   }

   MOCK_METHOD( void, vFsmAssignConversation, ( void* ) );
   MOCK_METHOD( void, vFsmCheckConversations, ( void* ) );
   MOCK_METHOD( void, vFsmEstablishConversation, ( void* ) );
   MOCK_METHOD( void, vFsmPrioritizeConversation, ( void* ) );
   MOCK_METHOD( void, vFsmProcessRequest, ( void* ) );
   MOCK_METHOD( void, vFsmRejectRequestDueToPrioritization, ( void* ) );
   MOCK_METHOD( void, vFsmRejectRequestSilently, ( void* ) );
   MOCK_METHOD( void, vFsmRequestCancellation, ( void* ) );
   MOCK_METHOD( void, vFsmResetSessionToDefault, ( void* ) );
   MOCK_METHOD( void, vFsmResetToNext, ( void* ) );
   MOCK_METHOD( void, vFsmCancelDefaultConversations, ( void* ) );
   MOCK_METHOD( bool, areNoConversationsActive, ( void* ) );
   MOCK_METHOD( bool, areNonDefaultConversationsActive, ( void* ) );
   MOCK_METHOD( bool, isClientAlreadyAssigned, ( void* ) );
   MOCK_METHOD( bool, isConversationBusy, ( void* ) );
   MOCK_METHOD( bool, isConversationReplacementRequired, ( void* ) );
   MOCK_METHOD( bool, isMaxNumberOfConversationsReached, ( void* ) );
   MOCK_METHOD( bool, isS3TimerRequired, ( void* ) );
};

class MockFsm
   : public Fsm
{
public:

   MockFsm( FsmBehaviour* f_behaviour_p )
      : Fsm( f_behaviour_p )
   {
   }

   ~MockFsm() override
   {
   }

   MOCK_METHOD( const char*, getStateName, ( ), ( const, override ) );
   MOCK_METHOD( bool, init, ( void* ) );
   MOCK_METHOD( void, acceptEvent, ( FsmEvent, void* ) );
   MOCK_METHOD( void, reset, ( ), ( override ) );
};

} // namespace dia_ConversationManagerFSM

} // namespace engine

} // namespace dia

#endif // DIA_COREPLUGIN_ENGINE_DIA_MOCK_CONVERSATION_MANAGER_FSM_H_INCLUDED
