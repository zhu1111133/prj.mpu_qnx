/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_CONVERSATION_MANAGER_UTESTS_MOCKS_MOCK_CONVERSATION_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_CONVERSATION_MANAGER_UTESTS_MOCKS_MOCK_CONVERSATION_MANAGER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#define private     public
#define protected   public
#include "../../dia_ConversationManager.h"
#undef protected
#undef private

namespace dia {

namespace engine {

class Conversation;

class MockConversationManager
   : public ConversationManager
{
public:
   MockConversationManager()
      : ConversationManager( 0x123U, "MockConversationManager" )
   {
      // Set default behavior
      //ON_CALL( *this, postEvent ).WillByDefault( [ this ]( std::shared_ptr<ukernel::Event>& f_pEvent ) -> tDiaResult {
      //   return mock_call_nonmock_postEvent( f_pEvent );
      //} );
   }

   ~MockConversationManager() override
   {
   }

   //MOCK_METHOD( tDiaResult, postEvent, ( std::shared_ptr<ukernel::Event> & f_pEvent ), ( override ) );

   tDiaResult mock_call_nonmock_postEvent( std::shared_ptr<ukernel::Event>& f_pEvent )
   {
      return ConversationManager::postEvent( 0U, f_pEvent );
   }

   void mock_setConversation( std::shared_ptr<engine::Conversation> f_conversation_sp )
   {
      m_conversationsRepo[0] = f_conversation_sp;
   }

   std::shared_ptr<engine::Conversation> mock_getConversation() const
   {
      return m_conversationsRepo[0];
   }

   void mock_clearConversation()
   {
      m_conversationsRepo[0].reset();
   }

   void mock_setup()
   {
      ConversationManager::setup();
   }

   void mock_tearDown()
   {
      ConversationManager::tearDown();
   }

   void mock_setConversationSessionListener( std::shared_ptr<ConversationSessionListener> f_conversationSessionListener_sp )
   {
      m_conversationSessionListener_sp = f_conversationSessionListener_sp;
   }

   void mock_set_m_isResponseOnSecondDeclinedRequest( bool f_value )
   {
      m_isResponseOnSecondDeclinedRequest = f_value;
   }

   void mock_setNonDefaultSession( bool f_value )
   {
      ConversationManager::setNonDefaultSession( f_value );
   }

   void mock_setIsResponseOnSecondDeclinedRequest( bool f_value )
   {
      m_isResponseOnSecondDeclinedRequest = f_value;
   }

   void mock_resetIsSetupDone()
   {
      m_isSetupDone = false;
   }

   void mock_reset_fsm()
   {
      m_fsm_p = nullptr;
   }

   void setFsm( dia_ConversationManagerFSM::Fsm* f_pFsm )
   {
      m_fsm_p = f_pFsm;
   }

   dia_ConversationManagerFSM::Fsm* getFsm()
   {
      return m_fsm_p;
   }
};

} // namespace engine

} // namespace dia
#endif /* DIA_COREPLUGIN_CONVERSATION_MANAGER_UTESTS_MOCKS_MOCK_CONVERSATION_MANAGER_H_INCLUDED */
