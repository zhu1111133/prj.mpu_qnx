/*!
 * \file
 *
 * \brief      Contains the class dia::Conversation
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_core.h>

#include "dia_ConversationSessionListener.h"
#include "dia_IConversationListener.h"
#include "dia_InterfaceManager.h"
#include "dia_SessionController.h"
#include "dia_EngineManager.h"
#include "dia_EngineServer.h"

namespace dia {

namespace engine {

/*!
 *
 * will be called if a session has changed
 *
 * \param[in]  uint8_t newSession
 *                new session id
 *             uint8_t oldSession
 *                old session id
 *
 * \param[out] n/a
 *
 * \return     n/a
 *
 * \ingroup    dia_Conversation
 *
 */
void ConversationSessionListener::vOnSessionChanged( uint8_t const f_newSessionId, uint8_t const f_oldSessionId )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "newSessionId: %d / oldSessionId: %d", f_newSessionId, f_oldSessionId );
   m_diagnosticSessionId = f_newSessionId;

   EngineServer* pEngineServer { nullptr };

   if( ( DIA_SUCCESS == getInstanceOfEngineManager()->queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, &pEngineServer ) ) && ( nullptr != pEngineServer ) )
   {
      SessionController* pSessionMgr = pEngineServer->getSessionController();

      if( nullptr != pSessionMgr )
      {
         Session* pNewSession { nullptr };
         Session* pOldSession { nullptr };

         (void) pSessionMgr->querySession( &pOldSession, f_oldSessionId );
         (void) pSessionMgr->querySession( &pNewSession, f_newSessionId );

         IConversationListener* pListener { nullptr };

         if( ( DIA_SUCCESS == ukernel::queryListener<IConversationListener>( &pListener ) ) && ( nullptr != pListener ) )
         {
            pListener->vOnConversationSessionUpdate( *this, pNewSession, pOldSession );
         }
      }
   }
}

} // namespace engine

} // namespace dia
