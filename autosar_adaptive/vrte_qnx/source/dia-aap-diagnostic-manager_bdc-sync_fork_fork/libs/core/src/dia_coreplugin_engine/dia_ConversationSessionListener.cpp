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
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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

   EngineServer* engineServer_p { nullptr };

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto engineManager_p = getInstanceOfEngineManager();

   if( nullptr == engineManager_p )
   {
      DIA_TR_WRN( "engineManager_p is nullptr" );

      return;
   }

   if( ( DIA_SUCCESS != engineManager_p->queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, &engineServer_p ) ) || ( nullptr == engineServer_p ) )
   {
      DIA_TR_WRN( "Could not get the engine server" );

      return;
   }

   SessionController* sessionMgr_p = engineServer_p->getSessionController();

   if( nullptr == sessionMgr_p )
   {
      DIA_TR_WRN( "sessionMgr_p is nullptr" );

      return;
   }

   Session* newSession_p { nullptr };
   Session* oldSession_p { nullptr };

   (void) sessionMgr_p->querySession( &oldSession_p, f_oldSessionId );
   (void) sessionMgr_p->querySession( &newSession_p, f_newSessionId );

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto conversation_p = getConversation();

   if( nullptr == conversation_p )
   {
      return;
   }

   IConversationListener* listener_p { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryListener<IConversationListener>( &listener_p ) ) && ( nullptr != listener_p ) )
   {
      listener_p->vOnConversationSessionUpdate( *conversation_p, newSession_p, oldSession_p );
   }
}

uint64_t ConversationSessionListener::getActiveTesterAddress( EngineUds* f_engineUds_p ) const
{
   DIA_TR_SCOPE();

   if( nullptr == f_engineUds_p )
   {
      DIA_TR_WRN( "f_engineUds_p is nullptr" );

      return 0U;
   }

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto diagnosisMessageBuffer_p = f_engineUds_p->getDiagnosisMessageBuffer();

   if( nullptr == diagnosisMessageBuffer_p )
   {
      DIA_TR_WRN( "diagnosisMessageBuffer_p is nullptr" );

      return 0U;
   }

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto message_sp = diagnosisMessageBuffer_p->getMessage();

   if( nullptr == message_sp )
   {
      DIA_TR_WRN( "message_sp is nullptr" );

      return 0U;
   }

   uint64_t testerAddress { 0U };

   if( DIA_SUCCESS != message_sp.get()->getPropertyUInt64( static_cast<std::string>( "TesterAddress" ), testerAddress ) )
   {
      DIA_TR_WRN( "Cannot get TesterAddress from Message" );

      return 0U;
   }

   return testerAddress;
}

Conversation* ConversationSessionListener::getConversation() const
{
   DIA_TR_SCOPE();

   EngineUds* engineUds_p { nullptr };

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto engineManager_p = getInstanceOfEngineManager();

   if( nullptr == engineManager_p )
   {
      DIA_TR_WRN( "engineManager_p is nullptr" );

      return nullptr;
   }

   if( DIA_SUCCESS != engineManager_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineUds_p ) || ( nullptr == engineUds_p ) )
   {
      DIA_TR_WRN( "engineUds_p is nullptr" );

      return nullptr;
   }

   uint64_t testerAddress { getActiveTesterAddress( engineUds_p ) };

   if( 0U == testerAddress )
   {
      return nullptr;
   }

   if( nullptr == engineUds_p->getConversationManager() )
   {
      DIA_TR_WRN( "ConversationManager is nullptr" );

      return nullptr;
   }

   // coverity[autosar_cpp14_a8_5_2_violation:FALSE] -> False positive - PWI #52378
   auto conversation_p = engineUds_p->getConversationManager()->getConversation( testerAddress ).get();

   if( nullptr == conversation_p )
   {
      DIA_TR_WRN( "conversation_p nullptr - update for tester address 0x%x could not be sent", testerAddress );
   }

   return conversation_p;
}

} // namespace engine

} // namespace dia
