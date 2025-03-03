/*!
 * \file
 *
 * \brief      Mock for the SessionController class
 *
 * \details    Mock for the SessionController class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2013-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_MOCKSESSIONCONTROLLER_H_
#define DIA_MOCKSESSIONCONTROLLER_H_

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_SessionController.h>

namespace dia {

namespace engine {

class ISessionListener;

class dia_MockSessionController
   : public SessionController
{
public:
   dia_MockSessionController( EngineServer& engine )
      : SessionController( engine )
   {
      // set default behavior
      ON_CALL( *this, querySession ).WillByDefault( [this]( Session** ppSession, uint8_t sessionID ) -> tDiaResult
            {
               return mock_call_nonmock_querySession( ppSession, sessionID );
            } );
   }

   ~dia_MockSessionController() override
   {
   }

   MOCK_METHOD0( setup, tDiaResult() );
   MOCK_METHOD0( shutdown, tDiaResult() );
   MOCK_METHOD1( vSuppressPositiveResponseMode, void ( bool mode ) );
   MOCK_CONST_METHOD0( setSessionDefault, tDiaResult() );
   MOCK_METHOD1( setSession, tDiaResult( uint8_t newSession ) );
   MOCK_CONST_METHOD0( getSessionID, uint8_t() );
   MOCK_CONST_METHOD1( isSessionSupported, bool ( uint8_t newSession ) );
   MOCK_CONST_METHOD0( isDefaultSession, bool() );
   MOCK_METHOD1( addListener, tDiaResult( ISessionListener * pListener ) );
   MOCK_METHOD1( removeListener, tDiaResult( ISessionListener * pListener ) );
   MOCK_METHOD0( onSetSessionTimeout, void ( void ) );
   MOCK_METHOD2( querySession, tDiaResult( Session * *ppSession, uint8_t sessionID ) );

   tDiaResult mock_call_nonmock_querySession( Session** ppSession, uint8_t sessionID )
   {
      return SessionController::querySession( ppSession, sessionID );
   }

   EngineServer* mock_getEngine( void ) const
   {
      return &m_rEngine;
   }

   dia_SessionControlFSM::Fsm* mock_getFSM( void ) const
   {
      return m_pFSM;
   }

   uint8_t mock_getDefaultSessionID( void )
   {
      return m_defaultSessionId;
   }

   Session* mock_getActiveSession( void ) const
   {
      return m_pActiveSession;
   }

   void mock_setActiveSession( Session* pSession )
   {
      m_pActiveSession = pSession;
   }

   Session* mock_getPreviousSession( void ) const
   {
      return m_pPreviousSession;
   }

   Session* mock_getSessionToEnter( void ) const
   {
      return m_pSessionToEnter;
   }

   std::map<uint8_t, Session*>& mock_getSessionRep( void )
   {
      return m_pSessionRep;
   }

   bool testIsSessionSupported( uint8_t newSession ) const
   {
      return SessionController::isSessionSupported( newSession );
   }

   tDiaResult testSetSession( uint8_t newSession )
   {
      return SessionController::setSession( newSession );
   }

   void vFsmReset( void* pArg ) override
   {
      return SessionController::vFsmReset( pArg );
   }

   void vFsmEnterSession( void* pArg ) override
   {
      return SessionController::vFsmEnterSession( pArg );
   }

   void vFsmSetActiveSession( void* pArg ) override
   {
      return SessionController::vFsmSetActiveSession( pArg );
   }

   void vFsmNotifySessionChange( void* pArg ) override
   {
      return SessionController::vFsmNotifySessionChange( pArg );
   }

   void vFsmSetLastSession( void* pArg ) override
   {
      return SessionController::vFsmSetLastSession( pArg );
   }

   void vFsmLeaveSession( void* pArg ) override
   {
      return SessionController::vFsmLeaveSession( pArg );
   }

   bool bIsSessionChangeRequired( void* pArg ) override
   {
      return SessionController::bIsSessionChangeRequired( pArg );
   }

   void vInitialize( void )
   {
      return SessionController::vInitialize();
   }

   tDiaResult addKeysToDispatcherOfSupportedSessions( ServiceHandler* pHandler, const std::vector<tArgsType>& vecArgs )
   {
      return SessionController::addKeysToDispatcherOfSupportedSessions( pHandler, vecArgs );
   }

   tDiaResult addKeysToDispatcherOfSupportedSessions( ServiceHandler* pHandler, const std::vector<uint8_t>& vecSessions,
                                                      const std::vector<tArgsType>& vecArgs )
   {
      return SessionController::addKeysToDispatcherOfSupportedSessions( pHandler, vecSessions, vecArgs );
   }

   // const std::list<ISessionListener*>& mock_getListenerRep ( void ) const { return mListenerRep; }
};

} // namespace engine

} // namespace dia
#endif /* DIA_MOCKSESSIONCONTROLLER_H_ */
