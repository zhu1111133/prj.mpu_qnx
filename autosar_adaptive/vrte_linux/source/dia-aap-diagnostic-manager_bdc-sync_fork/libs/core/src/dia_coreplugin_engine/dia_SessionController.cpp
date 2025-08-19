/*!
 * \file
 *
 * \brief      Handle different Sessions
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2019 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_core.h>

#include "dia_EngineServer.h"
#include "dia_EngineServerConfiguration.h"
#include "dia_SessionController.h"
#include "dia_ISessionListener.h"
#include "dia_ServiceHandler.h"
#include "dia_LookupKey.h"
#include "dia_MessageBuffer.h"
#include <algorithm>
#include "dia_EngineManager.h"

#include "dia_EngineUds.h"
#include "dia_InterfaceManager.h"
#include <dia_EngineFeatureToggle.h>
//#include "dia_IConversationListener.h"

#ifdef __ENABLE_FEATURE_SET_DIAGNOSIS_MODE_TO_SPM__

// #ifndef __INCLUDED_DIA_CMD_SET_DIAGNOSISMODE
// #include "common/framework/application/dia_CmdSetDiagnosisMode.h"
// #endif
//
// #ifndef __INCLUDED_DIA_PREDICATE_RUNLEVEL__
// #include "common/framework/application/dia_PredicateRunlevel.h"
// #endif
//
// #ifndef __INCLUDED_DIA_PREDICATE_SERVICE_REGISTRATION_CCA__
// #include "common/framework/platform/cca/dia_PredicateServiceRegistrationCCA.h"
// #endif
//
// #ifndef __INCLUDED_DIA_PREDICATE_SERVICE_STATE_CCA__
// #include "common/framework/platform/cca/dia_PredicateServiceStateCCA.h"
// #endif
//
// #ifndef __INCLUDED_DIA_COMMAND__
// #include "common/framework/application/dia_Command.h"
// #endif
//
// #ifndef __INCLUDED_DIA_COMMAND_CONTROLLER__
// #include "common/framework/application/dia_CommandController.h"
// #endif

#endif

namespace dia {

namespace engine {

using namespace engine::defsUds;

//-----------------------------------------------------------------------------

SessionController::SessionController( EngineServer& engine )
   : FsmBehaviour(),
     m_rEngine( engine ),
     m_pFSM( nullptr ),
     m_SuppressPositiveResponseMode( false ),
     m_DefaultSessionID( DIA_C_U8_UDS_SESSION_INVALID ),
     m_pActiveSession( nullptr ),
     m_pPreviousSession( nullptr ),
     m_pSessionToEnter( nullptr )
     //mConversation("TheOneAndOnlyConversationObject")
{
   DIA_TR_SCOPE();
   //assignNotifier<IConversationListener,IConversationNotifier>();
   const tDiaResult assignNoti { ukernel::assignNotifier<ISessionListener, ISessionNotifier>() };

   if( DIA_SUCCESS != assignNoti )
   {
      DIA_TR_WRN( "assignNotifier<ISessionListener,ISessionNotifier>(); failed!" );
   }
}

//-----------------------------------------------------------------------------

SessionController::~SessionController( void )
{
//   _BP_TRY_BEGIN
//   {
   delete m_pFSM;
   m_pFSM = nullptr;

   m_pActiveSession   = nullptr;
   m_pPreviousSession = nullptr;
   m_pSessionToEnter  = nullptr;
//   }
//   _BP_CATCH_ALL
//   {
//      DIA_TR_ERR("EXCEPTION CAUGHT: SessionController::~SessionController !!!");
//      DIA_ASSERT_ALWAYS();
//   }
//   _BP_CATCH_END
}

//-----------------------------------------------------------------------------

tDiaResult SessionController::setup( void )
{
   DIA_TR_SCOPE();

   vInitialize();

//   DIA_M_RETURNCODE_INTENTIONALLY_IGNORED(dia_getProperty(DIA_PROP_SESSION_CTRL_SUPPORT_SPR,mSuppressPositiveResponseMode));
//   DIA_M_RETURNCODE_INTENTIONALLY_IGNORED(dia_getProperty(DIA_PROP_DEFAULT_SESSION,m_DefaultSessionID));

   if( DIA_SUCCESS != loadSessions( m_rEngine.getServerConfiguration().getSessions(), m_rEngine.getServerConfiguration().getSessionTimingParameters() ) )
   {
      return DIA_E_SESSION_CONTROLLER_SETUP_LOAD_FAILED;
   }

   std::map<uint8_t, Session*>::iterator iter { m_pSessionRep.find( m_DefaultSessionID ) };

   if( iter == m_pSessionRep.end() || ( nullptr == iter->second ) )
   {
      return DIA_E_SESSION_CONTROLLER_SETUP_DEFAULT_SESSION_NOK;
   }

   m_pSessionToEnter = iter->second;

   if( nullptr != m_pFSM )
   {
      m_pFSM->acceptEvent( dia_SessionControlFSM::evChangeSession, m_pSessionToEnter );

      // install trace callbacks
      m_pFSM->setOnProcessEventCallback(
         []( const std::string& evName, const std::string& stateName )
            {
               DIA_TR_LAMBDA_INF( "SessionControl-FSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
            }
         );
      m_pFSM->setOnDeferEventCallback(
         []( const std::string& evName, const std::string& stateName )
            {
               DIA_TR_LAMBDA_INF( "SessionControl-FSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
            }
         );
      m_pFSM->setOnTriggerEventCallback(
         []( const std::string& evName, const std::string& stateName )
            {
               DIA_TR_LAMBDA_INF( "SessionControl-FSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
            }
         );
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult SessionController::shutdown()
{
   DIA_TR_SCOPE();

   for( auto itr = m_pSessionRep.begin(); itr != m_pSessionRep.end(); ++itr )
   {
      delete itr->second;
      itr->second = nullptr;
   }
   m_pSessionRep.clear();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

void SessionController::vInitialize( void )
{
   DIA_TR_SCOPE();

   if( !dia_SessionControlFSM::Fsm::createFSM( &m_pFSM, this ) )
   {
      DIA_TR_WRN( "m_pFSM is a nullptr" );
   }
}

//-----------------------------------------------------------------------------

tDiaResult SessionController::setSessionDefault( void ) const
{
   DIA_TR_SCOPE();

//   if ( isDefaultSession() == false )
//   {
//      static const uint8_t tempBuffer[] = { 3, DIA_C_U8_UDS_SID_SESSION_CONTROL, m_DefaultSessionID };
//
//      /*lint -save -e429 Custodial pointer 'pMsgBuff' (line 208) has not been freed or returned. --> lifetime is controlled by diagnostic session */
//
//      // Create an object containing the UDS msg. It is deleted by DiagSessionUds
//      MessageBufferUDS* pMsgBuff = new MessageBufferUDS (
//            &tempBuffer[0],
//            uint16_t(sizeof tempBuffer),
//            dia_Application::vNullResponse
//      );
//
////      if ( pMsgBuff )
////      {
////         getInstanceOfApplication()->postMessage(new DiagSession::EventReqRx(pMsgBuff));
////      }
//      /*lint -restore */
//   }

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

tDiaResult SessionController::setSessionIsoConform( uint8_t newSession )
{
   DIA_TR_SCOPE();

   if( DIA_C_U8_UDS_SESSION_INVALID == newSession )
   {
      return DIA_FAILED;
   }

   tDiaResult retCode { DIA_FAILED };

   DIA_TR_INF( "##### Change Session from 0x%02X to 0x%02X #####",
               ( ( nullptr != m_pActiveSession ) ? m_pActiveSession->getID() : DIA_C_U8_UDS_SESSION_INVALID ), newSession );

   if( m_SuppressPositiveResponseMode )
   {
      newSession &= 0x7FU;
   }

   std::map<uint8_t, Session*>::iterator it1 { m_pSessionRep.find( newSession ) };

   if( it1 != m_pSessionRep.end() )
   {
      Session* session_p { it1->second };

      if( nullptr != session_p )
      {
         if( nullptr != m_pFSM )
         {
            m_pSessionToEnter = session_p;
            m_pFSM->acceptEvent( dia_SessionControlFSM::evChangeSession, m_pSessionToEnter );

            if( ( nullptr != m_pActiveSession ) && ( m_pActiveSession->getID() == newSession ) )
            {
               retCode = DIA_SUCCESS;
            }
         }
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult SessionController::setSessionNonIsoConform( uint8_t newSession )
{
   DIA_TR_SCOPE();

   if( DIA_C_U8_UDS_SESSION_INVALID == newSession )
   {
      return DIA_FAILED;
   }

   tDiaResult retCode { DIA_FAILED };

   DIA_TR_INF( "##### Change Session from 0x%02X to 0x%02X #####",
               ( ( nullptr != m_pActiveSession ) ? m_pActiveSession->getID() : DIA_C_U8_UDS_SESSION_INVALID ), newSession );

   if( m_SuppressPositiveResponseMode )
   {
      newSession &= 0x7FU;
   }

   std::map<uint8_t, Session*>::iterator it1 { m_pSessionRep.find( newSession ) };

   if( it1 != m_pSessionRep.end() )
   {
      Session* session_p { it1->second };

      if( nullptr != session_p )
      {
         bool needToTrigger { true };

         if( nullptr != m_pActiveSession )
         {
            // requested session is already active and is default session
            if( ( session_p->getID() == m_pActiveSession->getID() ) && ( m_pActiveSession->getID() == m_DefaultSessionID ) )
            {
               needToTrigger = false;
            }
         }

         if( needToTrigger )
         {
            if( nullptr != m_pFSM )
            {
               m_pSessionToEnter = session_p;
               m_pFSM->acceptEvent( dia_SessionControlFSM::evChangeSession, m_pSessionToEnter );

               if( ( nullptr != m_pActiveSession ) && ( m_pActiveSession->getID() == newSession ) )
               {
                  retCode = DIA_SUCCESS;
               }
            }
         }
         else
         {
            retCode = DIA_SUCCESS;
         }
      }
   }

   return retCode;
}

tDiaResult SessionController::setSession( uint8_t newSession )
{
   DIA_TR_SCOPE();

   if( engine::FeatureToggle::FEATURE_SESSIONCHANGE_SUPPRESS_DEFAULT2DEFAULT )
   {
      return setSessionNonIsoConform( newSession );
   }
   else
   {
      return setSessionIsoConform( newSession );
   }
}

//------------------------------------------------------------------------------

void SessionController::vOnSessionUpdate( Session& f_Session )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "RECEIVED SESSION UPDATE FOR SESSION 0x%02x !!", f_Session.getID() );

   if( nullptr != m_pFSM )
   {
      if( f_Session.isActive() )
      {
         DIA_TR_INF( "SESSION 0x%02x IS ACTIVE NOW !!", f_Session.getID() );
         m_pFSM->acceptEvent( dia_SessionControlFSM::evSessionActive, &f_Session );
         m_pActiveSession = &f_Session;
      }
      else
      {
         DIA_TR_INF( "SESSION 0x%02x IS INACTIVE NOW !!", f_Session.getID() );
         m_pFSM->acceptEvent( dia_SessionControlFSM::evSessionInactive, &f_Session );
      }
   }
   else
   {
      DIA_TR_WRN( "m_pFSM is a nullptr" );
   }
}

//------------------------------------------------------------------------------

uint8_t SessionController::getSessionID( void ) const
{
   uint8_t sessionID { ( nullptr != m_pActiveSession ) ? m_pActiveSession->getID() : DIA_C_U8_UDS_SESSION_INVALID };

   DIA_DBG_TR_INF( "SessionController::getSessionID returned 0x%02X", sessionID );

   return sessionID;
}

//------------------------------------------------------------------------------

tDiaResult SessionController::querySession( Session** ppSession, uint8_t sessionID )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   *ppSession = nullptr;

   std::map<uint8_t, Session*>::iterator iter { m_pSessionRep.find( sessionID ) };

   if( iter != m_pSessionRep.end() )
   {
      // could be a nullptr
      ( *ppSession ) = iter->second;
      retCode        = DIA_SUCCESS;
   }

   return retCode;
}

//------------------------------------------------------------------------------

bool SessionController::isSessionSupported( uint8_t newSession ) const
{
   DIA_TR_SCOPE();
   bool retCode { false };

   if( newSession != DIA_C_U8_UDS_SESSION_INVALID )
   {
      if( m_SuppressPositiveResponseMode )
      {
         newSession &= 0x7FU;
      }

      std::map<uint8_t, Session*>::const_iterator it { m_pSessionRep.find( newSession ) };

      if( it != m_pSessionRep.end() )
      {
         retCode = true;
      }
   }

   DIA_DBG_TR_INF( "isSessionSupported for Session ID %d will return %s", newSession, ( retCode ? "true" : "false" ) );

   return retCode;
}

//------------------------------------------------------------------------------

bool SessionController::isDefaultSession( void ) const
{
   bool retVal { ( ( nullptr != m_pActiveSession ) && ( m_pActiveSession->getID() == m_DefaultSessionID ) ) };

   DIA_DBG_TR_INF( "SessionController::isDefaultSession returned %s", retVal ? "true" : "false" );

   return retVal;
}

//------------------------------------------------------------------------------

bool SessionController::isDefaultSession( const Session* pSession ) const
{
   bool retVal { ( ( nullptr != pSession ) && ( pSession->getID() == m_DefaultSessionID ) ) };

   DIA_DBG_TR_INF( "SessionController::isDefaultSession(pSession=0x%08X) returned %s", pSession, retVal ? "true" : "false" );

   return retVal;
}

//------------------------------------------------------------------------------

//tDiaResult
//SessionController::getSessionEventStatus( OSAL_tEventMask* pMask ) const
//{
//   tDiaResult retCode = DIA_FAILED;
//
//   if (m_pActiveSession)
//   {
//      *pMask = m_pActiveSession->getEvent();
//      retCode = DIA_SUCCESS;
//   }
//
//   return retCode;
//}
//
////------------------------------------------------------------------------------
//
//tDiaResult
//SessionController::setSessionEvent( OSAL_tEventMask mask, OSAL_tenEventMaskFlag enFlags )
//{
//   tDiaResult retCode = DIA_FAILED;
//
//   if (m_pActiveSession)
//   {
//      switch (enFlags)
//      {
//         case OSAL_EN_EVENTMASK_AND:
//            m_pActiveSession->mEventMask &= mask;
//            break;
//         case OSAL_EN_EVENTMASK_OR:
//            m_pActiveSession->mEventMask |= mask;
//            break;
//         case OSAL_EN_EVENTMASK_XOR:
//            m_pActiveSession->mEventMask ^= mask;
//            break;
//         case OSAL_EN_EVENTMASK_REPLACE:
//            m_pActiveSession->mEventMask = mask;
//            break;
//      }
//
//      std::list<ISessionListener*> listenersToNotify = mListenerRep;
//
//      // notify all listeners
//      std::list<ISessionListener*>::iterator iter;
//      for ( iter=listenersToNotify.begin(); iter != listenersToNotify.end(); iter++ )
//      {
//         (*iter)->vOnSessionEvent(m_pActiveSession->getID(),m_pActiveSession->getEvent());
//      }
//
//      retCode = DIA_SUCCESS;
//   }
//
//   if (DIA_FAILED==retCode)
//   {
//      DIA_TR_ERR("##### returned false (m_pActiveSession=0x%08X)", m_pActiveSession);
//   }
//
//   return retCode;
//}

//------------------------------------------------------------------------------

tDiaResult SessionController::loadSessions( const std::vector<uint8_t>&        supportedSessions,
                                            const t_SessionTimingParameterMap& sessionTimingParametersMap )
{
   DIA_TR_SCOPE();
   tDiaResult retCode { DIA_FAILED };

   if( !supportedSessions.empty() )
   {
      DIA_TR_INF( "##### Number of supported sessions: %d", supportedSessions.size() );

      for( std::size_t sessionIndex { 0U }; sessionIndex < supportedSessions.size(); sessionIndex++ )
      {
         uint8_t id { supportedSessions[sessionIndex] };

         // init with default values
         SessionTimingParameter sessionTimingParameters;
         sessionTimingParameters.setP2Value( Session::p2TimingDefaultValue );
         sessionTimingParameters.setP2ExtValue( Session::p2ExtTimingDefaultValue );

         // overwrite with values from sessionTimingParamaters if available
         if( sessionTimingParametersMap.end() != sessionTimingParametersMap.find( id ) )
         {
            sessionTimingParameters = sessionTimingParametersMap.at( id );
         }

         std::map<uint8_t, Session*>::const_iterator it { m_pSessionRep.find( id ) };

         if( it != m_pSessionRep.end() )
         {
            delete m_pSessionRep[id];
            m_pSessionRep[id] = nullptr;
         }

         m_pSessionRep[id] = new Session( id, m_rEngine, sessionTimingParameters );
      }

      m_DefaultSessionID = supportedSessions[0];
      m_pActiveSession   = m_pSessionRep[m_DefaultSessionID];

      auto               engineMgr_p = engine::getInstanceOfEngineManager();
      engine::EngineUds* engineUds_p { nullptr };

      if( ( nullptr != engineMgr_p ) && ( DIA_SUCCESS == engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineUds_p ) ) && ( nullptr != engineUds_p ) )
      {
         if( nullptr != engineUds_p->getConversationSession() )
         {
            engineUds_p->getConversationSession()->vOnSessionChanged( m_DefaultSessionID, 0U );
         }
         else
         {
            DIA_TR_WRN( "engineUds_p->getConversationSession() is a nullptr" );
         }
      }
      else
      {
         DIA_TR_WRN( "engineUds_p is a nullptr" );
      }
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult SessionController::updateSessions( std::vector<Session*>& f_NewSessions )
{
   DIA_TR_SCOPE();
   tDiaResult retVal { DIA_SUCCESS };

   if( !f_NewSessions.empty() )
   {
      DIA_TR_INF( "##### Number of new sessions to be installed: %d", f_NewSessions.size() );

      for( auto const pSession : f_NewSessions )
      {
         tDiaResult currRetVal { updateSession( pSession ) };

         if( currRetVal != DIA_SUCCESS )
         {
            // If any of the sessions is not updated correctly, this failure result is returned.
            retVal = currRetVal;
         }
      }
   }

   return retVal;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult SessionController::updateSession( Session* f_pSession )
{
   DIA_TR_SCOPE();

   if( nullptr == f_pSession )
   {
      DIA_TR_WRN( "Session which shall be updated is nullptr" );

      return DIA_E_INVALID_POINTER;
   }

   uint8_t const                               id { f_pSession->getID() };
   std::map<uint8_t, Session*>::const_iterator it { m_pSessionRep.find( id ) };

   // if session exists remove them
   if( it != m_pSessionRep.end() )
   {
      delete m_pSessionRep[id];
      m_pSessionRep[id] = nullptr;
   }

   m_pSessionRep[id] = f_pSession;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult SessionController::addListener( ISessionListener* f_pListener )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   if( nullptr != f_pListener )
   {
      retCode = ukernel::setInterfaceListener<ISessionListener>( f_pListener );

      if( DIA_SUCCESS != retCode )
      {
         if( DIA_E_ALREADY_EXISTS == retCode )
         {
            DIA_TR_INF( "##### setInterfaceListener<ISessionListener> ( f_pListener ) failed because the listener is already present in the repo. (f_pListener=0x%08X)", f_pListener );
         }
         else
         {
            DIA_TR_ERR( "##### setInterfaceListener<ISessionListener> ( f_pListener ) failed with %u. (f_pListener=0x%08X)", retCode, f_pListener );
         }
      }
   }
   else
   {
      DIA_TR_WRN( "f_pListener is not initialized!!!" );
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult SessionController::removeListener( ISessionListener* f_pListener )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   if( nullptr != f_pListener )
   {
      retCode = ukernel::unsetInterfaceListener<ISessionListener>( f_pListener );

      if( DIA_SUCCESS != retCode )
      {
         // Depending on the dynamic sequence, the listener might have been removed already in a previous function.
         // Therefore we give an INF trace and no ERR trace
         DIA_TR_INF( "##### unsetInterfaceListener<ISessionListener> ( f_pListener ) failed with %u. (f_pListener=0x%08X)", retCode, f_pListener );
      }
   }
   else
   {
      DIA_TR_WRN( "f_pListener is not initialized!!!" );
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult SessionController::bAddGenericServiceHandler( ServiceHandler* pHandler )
{
   DIA_TR_SCOPE();

   if( nullptr == pHandler )
   {
      DIA_TR_ERR( "SessionController::bAddGenericServiceHandler: pHandler is nullptr." );

      return DIA_FAILED;
   }

   uint8_t const genericSid { pHandler->getGenericSid() };

   if( 0U == genericSid )
   {
      DIA_TR_ERR( "no generic sid." );

      return DIA_FAILED;
   }

   tDiaResult retCode { DIA_SUCCESS };
   bool       atLeastOneHandlerAdded { false };
   // retrieve vector of all supported sessions
   const std::vector<uint8_t> sessions { m_rEngine.getServerConfiguration().getSessions() };

   for( auto sessionId : sessions )
   {
      std::map<uint8_t, Session*>::const_iterator it { m_pSessionRep.find( sessionId ) };

      if( it != m_pSessionRep.end() )
      {
         Session* pSession { it->second };

         if( nullptr != pSession )
         {
            ServiceDispatcher* serviceDispatcher { pSession->getDispatcher() };

            if( nullptr != serviceDispatcher )
            {
               if( DIA_SUCCESS != serviceDispatcher->bAddServiceHandler( pHandler ) )
               {
                  retCode = DIA_FAILED;
               }
               else
               {
                  atLeastOneHandlerAdded = true;
               }
            }
            else
            {
               DIA_TR_ERR( "could not retrieve serviceDispatcher of session 0x%02x", sessionId );
               retCode = DIA_FAILED;
            }
         }
         else
         {
            DIA_TR_ERR( "could not retrieve session 0x%02x", sessionId );
            retCode = DIA_FAILED;
         }
      }
   }

   if( !atLeastOneHandlerAdded )
   {
      retCode = DIA_FAILED;
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult SessionController::bAddServiceHandler( ServiceHandler* pHandler )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   if( nullptr == pHandler )
   {
      DIA_TR_ERR( "pHandler is nullptr." );

      return DIA_FAILED;
   }

   if( 0U != pHandler->getGenericSid() )
   {
      return bAddGenericServiceHandler( pHandler );
   }

   // retrieve vector of all supported sessions.
   // TODO: This is not used anywhere. Is it needed???
   // const std::vector<uint8_t> sessions = m_rEngine.getServerConfiguration().getSessions();

   const std::vector<tArgsType> vecArgs {};

   retCode = addKeysToDispatcherOfSupportedSessions( pHandler, vecArgs );

   if( DIA_SUCCESS != retCode )
   {
      DIA_TR_INF( "returned 0x%08X", retCode );
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult SessionController::bAddServiceHandler( ServiceHandler* pHandler, const std::vector<tArgsType>& vecArgs )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   if( nullptr == pHandler )
   {
      DIA_TR_ERR( "returned DIA_FAILED. pHandler is NULL." );

      return DIA_FAILED;
   }

   // retrieve vector of all supported sessions
   // TODO: This is not used anywhere. Is it needed???
   // const std::vector<uint8_t> sessions = m_rEngine.getServerConfiguration().getSessions();

   retCode = addKeysToDispatcherOfSupportedSessions( pHandler, vecArgs );

   if( DIA_SUCCESS != retCode )
   {
      DIA_TR_INF( "returned 0x%08X", retCode );
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult SessionController::bAddServiceHandler( ServiceHandler* pHandler, const std::vector<uint8_t>& vecSessions,
                                                  const std::vector<tArgsType>& vecArgs )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   if( nullptr == pHandler )
   {
      DIA_TR_ERR( "returned DIA_FAILED. pHandler is NULL." );

      return DIA_FAILED;
   }

   // retrieve vector of all supported sessions
   // TODO: This is not used anywhere. Is it needed???
   // const std::vector<uint8_t> sessions = m_rEngine.getServerConfiguration().getSessions();

   retCode = addKeysToDispatcherOfSupportedSessions( pHandler, vecSessions, vecArgs );

   if( DIA_SUCCESS != retCode )
   {
      DIA_TR_INF( "returned 0x%08X", retCode );
   }

   return retCode;
}

tDiaResult SessionController::addKeysToDispatcherOfSupportedSessions( ServiceHandler* pHandler, const std::vector<uint8_t>& vecSessions, const std::vector<tArgsType>& vecArgs )
{
   tDiaResult retCode { DIA_FAILED };

   if( nullptr == pHandler )
   {
      return retCode;
   }

   // create the lookup keys for the given service handler
   std::vector<LookupKey*> keys {};

   if( DIA_SUCCESS != pHandler->makeLookupKeys( keys ) )
   {
      return retCode;
   }

   DIA_DBG_TR_INF( "ADDING KEYS TO LOOKUP TABLE FOR DISPATCHING INCOMING REQUESTS TO THE RIGHT SERVICE HANDLER ..." );

   if( vecSessions.empty() )
   {
      DIA_TR_INF( "vecSessions is empty, i.e. none of the supportedSessions will be found as being relevant. Function is left!" );

      return retCode;
   }

   for( std::size_t keyIndex { 0U }; keyIndex < keys.size(); ++keyIndex )
   {
      // retrieve the supported sessions for the given key
      std::vector<uint8_t> supportedSessions;

      if( DIA_SUCCESS == m_rEngine.getServerConfiguration().querySessions( *( keys[keyIndex] ), supportedSessions ) )
      {
         // in principle the key is supported
         // iterate over all supported sessions and add the key to their dispatcher if the session is specified in the input parameters
         for( std::size_t sessionIndex { 0U }; sessionIndex < supportedSessions.size(); ++sessionIndex )
         {
            uint8_t const currSessionId { supportedSessions[sessionIndex] };
            DIA_DBG_TR_INF( "configured session: 0x%02x", currSessionId );

            if( std::find( vecSessions.begin(), vecSessions.end(), currSessionId ) != vecSessions.end() )
            {
               // session has matched, so add the key to the session's dispatcher
               DIA_DBG_TR_INF( "ADDING KEYS TO LOOKUP TABLE FOR SESSION 0x%0x", currSessionId );

               std::map<uint8_t, Session*>::const_iterator it { m_pSessionRep.find( currSessionId ) };

               if( it != m_pSessionRep.end() )
               {
                  Session* pSession { it->second };

                  if( ( nullptr != pSession ) && ( nullptr != pSession->getDispatcher() ) )
                  {
                     DIA_DBG_TR_INF( "SUBFUNCTION SUPPORTED IN SESSION 0x%0x => ADDING KEY TO LOOKUP TABLE !!!", currSessionId );
                     retCode = pSession->getDispatcher()->bAddServiceHandler( keys[keyIndex], pHandler, /*vecSessions,*/ vecArgs );
                  }
               }
            }
         }
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

void SessionController::vFsmReset( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr != m_pSessionToEnter )
   {
      DIA_TR_INF( "FSM RESET WHILE ENTERING SESSION 0x%02x (0x%p) !!", m_pSessionToEnter->getID(), m_pSessionToEnter );

      (void) m_pSessionToEnter->onResetSession();
      m_pSessionToEnter = nullptr;
   }
}

//------------------------------------------------------------------------------

void SessionController::vFsmEnterSession( void* pArg )
{
   DIA_TR_SCOPE();

   if( ( nullptr == pArg ) || ( nullptr == m_pSessionToEnter ) )
   {
      DIA_TR_INF( "NO SESSION POINTER RECEIVED !! pArg=0x%08X m_pSessionToEnter=0x%08X", pArg, m_pSessionToEnter );
   }
   else
   {
      DIA_TR_INF( "ENTER SESSION 0x%02x (0x%p) !!", m_pSessionToEnter->getID(), m_pSessionToEnter );
      (void) m_pSessionToEnter->onEnterSession();
   }
}

//------------------------------------------------------------------------------

void SessionController::vFsmSetActiveSession( void* pArg )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "Function not yet implemented" );

   if( nullptr == pArg )
   {
      DIA_TR_ERR( "NO SESSION POINTER RECEIVED !!" );

      return;
   }

   m_pActiveSession = static_cast<Session*>( pArg );

#ifdef __ENABLE_FEATURE_SET_DIAGNOSIS_MODE_TO_SPM__
   // m_pActiveSession already checked
   if( nullptr != m_pPreviousSession )
   {
      if( ( m_pActiveSession->getID() ) != ( m_pPreviousSession->getID() ) )
      {
         if( isDefaultSession( m_pActiveSession ) )
         {
            // Transition from non default to default session
            dia_CmdSetDiagnosisMode* pCmd { OSAL_NEW dia_CmdSetDiagnosisMode( false ) };

            if( nullptr != pCmd )
            {
               (void) pCmd->addPredicate( OSAL_NEW dia_PredicateRunlevel( DIA_EN_RUNLEVEL_1 ) );
               (void) pCmd->addPredicate( OSAL_NEW dia_PredicateServiceRegistrationCCA( CCA_C_U16_SRV_SPM, CCA_C_U16_APP_SPM ) );
               (void) pCmd->addPredicate( OSAL_NEW dia_PredicateServiceStateCCA( CCA_C_U16_SRV_SPM, CCA_C_U16_APP_SPM, true ) );

               getInstanceOfCommandController()->addCommand( pCmd );
               DIA_TR_INF( "SUCCESSFULLY TRIGGERED." );
            }
            else
            {
               DIA_TR_ERR( "TRIGGER FAILED!" );
            }
            pCmd = nullptr;  //lint !e423 Warning: Creation of memory leak in assignment to 'pCmd'. --> lifetime is controlled by command controller
         }
         else
         {
            if( isDefaultSession( m_pPreviousSession ) )
            {
               // Transition from default to non default session
               dia_CmdSetDiagnosisMode* pCmd { OSAL_NEW dia_CmdSetDiagnosisMode( true ) };

               if( nullptr != pCmd )
               {
                  (void) pCmd->addPredicate( OSAL_NEW dia_PredicateRunlevel( DIA_EN_RUNLEVEL_1 ) );
                  (void) pCmd->addPredicate( OSAL_NEW dia_PredicateServiceRegistrationCCA( CCA_C_U16_SRV_SPM, CCA_C_U16_APP_SPM ) );
                  (void) pCmd->addPredicate( OSAL_NEW dia_PredicateServiceStateCCA( CCA_C_U16_SRV_SPM, CCA_C_U16_APP_SPM, true ) );

                  getInstanceOfCommandController()->addCommand( pCmd );
                  DIA_TR_INF( "SUCCESSFULLY TRIGGERED." );
               }
               else
               {
                  DIA_TR_ERR( "TRIGGER FAILED!" );
               }
               pCmd = nullptr;  //lint !e423 Warning: Creation of memory leak in assignment to 'pCmd'. --> lifetime is controlled by command controller
            }
         }
      }
   }
#endif

   m_pSessionToEnter = nullptr;
}  //lint !e438 Warning: last value assigned to variable not used

//------------------------------------------------------------------------------

void SessionController::vFsmNotifySessionChange( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   uint8_t prevID { ( nullptr != m_pPreviousSession ) ? m_pPreviousSession->getID() : DIA_C_U8_UDS_SESSION_INVALID };
   uint8_t curID { 0U };

   if( nullptr != m_pActiveSession )
   {
      curID = m_pActiveSession->getID();
      DIA_TR_INF( "curID = %u  prevID = %u", curID, prevID );

      ISessionListener* pListener { nullptr };

      if( ( DIA_SUCCESS == ukernel::queryListener<ISessionListener>( &pListener ) ) && ( nullptr != pListener ) )
      {
         DIA_TR_INF( "Calling listener" );
         pListener->vOnSessionChanged( curID, prevID );
      }
      else
      {
         DIA_TR_WRN( "No listener found" );
      }
   }
   else
   {
      DIA_TR_INF( "No active Session" );
   }
}

//------------------------------------------------------------------------------

void SessionController::vFsmSetLastSession( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   m_pPreviousSession = m_pActiveSession;
}

//------------------------------------------------------------------------------

void SessionController::vFsmLeaveSession( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr != m_pPreviousSession )
   {
      DIA_TR_INF( "LEAVE SESSION 0x%02x !!", m_pPreviousSession->getID() );
      (void) m_pPreviousSession->onLeaveSession();
   }
   else
   {
      DIA_TR_WRN( "m_pPreviousSession is a nullptr" );
   }
}

//------------------------------------------------------------------------------

bool SessionController::bIsSessionChangeRequired( void* pArg )
{
   DIA_TR_SCOPE();

   if( nullptr == pArg )
   {
      DIA_TR_INF( "NO SESSION POINTER RECEIVED !!" );

      return false;
   }

   Session* pSession { static_cast<Session*>( pArg ) };

   if( engine::FeatureToggle::FEATURE_SESSIONCHANGE_SUPPRESS_DEFAULT2DEFAULT )
   {
      if( ( nullptr != m_pActiveSession ) && ( m_pActiveSession->getID() == pSession->getID() ) )
      {
         return false;
      }
   }
   m_pSessionToEnter = pSession;

   return true;
}

//------------------------------------------------------------------------------

void SessionController::onSetSessionTimeout( void )
{
   DIA_TR_SCOPE();

   if( nullptr != m_pFSM )
   {
      m_pFSM->acceptEvent( dia_SessionControlFSM::evTimeout, nullptr );
   }
}

//------------------------------------------------------------------------------

tDiaResult SessionController::addKeysToDispatcherOfSupportedSessions( ServiceHandler* pHandler, const std::vector<tArgsType>& vecArgs )
{
   tDiaResult retCode { DIA_FAILED };

   if( nullptr == pHandler )
   {
      return retCode;
   }

   // create the lookup keys for the given service handler
   std::vector<LookupKey*> keys;

   if( DIA_SUCCESS != pHandler->makeLookupKeys( keys ) )
   {
      return retCode;
   }

   DIA_DBG_TR_INF( "ADDING KEYS TO LOOKUP TABLE FOR DISPATCHING INCOMING REQUESTS TO THE RIGHT SERVICE HANDLER ..." );

   for( std::size_t keyIndex { 0U }; keyIndex < keys.size(); ++keyIndex )
   {
      // retrieve the supported sessions for the given key
      std::vector<uint8_t> supportedSessions;

      if( DIA_SUCCESS == m_rEngine.getServerConfiguration().querySessions( *( keys[keyIndex] ), supportedSessions ) )
      {
         // in principle the key is supported
         // iterate over all supported sessions and add the key to their dispatcher
         for( std::size_t sessionIndex { 0U }; sessionIndex < supportedSessions.size(); ++sessionIndex )
         {
            uint8_t const currSessionId { supportedSessions[sessionIndex] };
            DIA_DBG_TR_INF( "ADDING KEYS TO LOOKUP TABLE FOR SESSION 0x%0x", currSessionId );

            std::map<uint8_t, Session*>::const_iterator it { m_pSessionRep.find( currSessionId ) };

            if( it != m_pSessionRep.end() )
            {
               Session* pSession { it->second };

               if( ( nullptr != pSession ) && ( nullptr != pSession->getDispatcher() ) )
               {
                  DIA_DBG_TR_INF( "SUBFUNCTION SUPPORTED IN SESSION 0x%0x => ADDING KEY TO LOOKUP TABLE !!!", currSessionId );
                  retCode = pSession->getDispatcher()->bAddServiceHandler( keys[keyIndex], pHandler, vecArgs );
               }
            }
         }
      }
   }

   return retCode;
}

} // namespace engine

} // namespace dia
