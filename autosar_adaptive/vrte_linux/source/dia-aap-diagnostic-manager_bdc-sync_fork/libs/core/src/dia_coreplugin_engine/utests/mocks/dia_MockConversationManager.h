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
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_CONVERSATION_MANGER_UTESTS_MOCKS_MOCK_CONVERSATION_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_CONVERSATION_MANGER_UTESTS_MOCKS_MOCK_CONVERSATION_MANAGER_H_INCLUDED

#include "gmock/gmock.h" // Brings in Google Mock.
#define protected   public
#include "../../dia_ConversationManager.h"
#undef protected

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
      return ConversationManager::postEvent( f_pEvent );
   }

   void mock_setConversation( std::shared_ptr<Conversation> f_pConversation )
   {
      m_pConversation = f_pConversation;
   }

   void mock_clearConversation()
   {
      m_pConversation.reset();
   }

   void mock_setup()
   {
      ConversationManager::setup();
   }

   void mock_setConversationSessionListener( std::shared_ptr<ConversationSessionListener> f_pConversationSessionListener )
   {
      m_pConversationSessionListener = f_pConversationSessionListener;
   }

   void mock_set_m_IsResponseOnSecondDeclinedRequest( bool f_value )
   {
      m_IsResponseOnSecondDeclinedRequest = f_value;
   }

   void mock_setNonDefaultSession( bool f_value )
   {
      ConversationManager::setNonDefaultSession( f_value );
   }

   void mock_setIsResponseOnSecondDeclinedRequest( bool f_value )
   {
      m_IsResponseOnSecondDeclinedRequest = f_value;
   }

   void mock_resetIsSetupDone()
   {
      m_isSetupDone = false;
   }

   void mock_reset_fsm()
   {
      m_pFSM = nullptr;
   }

   void setFsm( dia_ConversationManagerFSM::Fsm* f_pFsm )
   {
      m_pFSM = f_pFsm;
   }

   dia_ConversationManagerFSM::Fsm* getFsm()
   {
      return m_pFSM;
   }
};

} // namespace engine

} // namespace dia
#endif // DIA_COREPLUGIN_CONVERSATION_MANGER_UTESTS_MOCKS_MOCK_CONVERSATION_MANAGER_H_INCLUDED
