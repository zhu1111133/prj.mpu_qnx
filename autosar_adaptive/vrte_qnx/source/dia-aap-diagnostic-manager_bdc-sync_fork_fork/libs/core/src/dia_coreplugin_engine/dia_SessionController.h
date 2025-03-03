/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_ENGINE_SESSION_CONTROLLER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_SESSION_CONTROLLER_H_INCLUDED

// project headers
#include <dia_core.h>
#include "dia_EngineServerConfiguration.h"
#include "dia_Session.h"
#include "dia_SessionControlFSM.h"
#include <dia_GetterDefaultSession.h>

// 3rd library headers

// C++ standard library headers
#include <list>


namespace dia {

namespace engine {

class ServiceHandler;
class Session;
class ISessionListener;
class EngineServer;

class SessionController
   : protected dia_SessionControlFSM::FsmBehaviour,
   public GetterDefaultSession
{
   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( SessionController );

public:
   //! class constructor
   SessionController( EngineServer& engine );

   //! class dectructor
   ~SessionController() override;

   //! We use a two level construction and destruction process.
   //! We will load sessions from configuration and register FSM callbacks.
   virtual tDiaResult setup();

   //! we use a two level construction and destruction process
   virtual tDiaResult shutdown();

   //! enable/disable suppress positive response bit
   virtual void vSuppressPositiveResponseMode( bool mode )
   {
      m_SuppressPositiveResponseMode = mode;
   }

   //! request fallback to default session (asynchronous)
   virtual tDiaResult setSessionDefault( void ) const;

   //! set the specified session as new active session (calls the Iso conform or non Iso conform version dependent on feature toggle)
   virtual tDiaResult setSession( uint8_t newSession );

   //! does not send a notification when changing from DefaultSession to DefaultSession
   tDiaResult setSessionNonIsoConform( uint8_t newSession );

   //! This function calls the evSessionChange event of the FSM.
   tDiaResult changeSession( dia::engine::Session* f_session_p, uint8_t f_newSession );

   //! This function supports the non-ISO conform session change.
   //! The session change call is only done, if it was really a relevant change
   tDiaResult changeSessionWithRelevanceCheck( dia::engine::Session* f_session_p, uint8_t f_newSession );

   //! the Iso conform version (sends also a notification when changing from DefaultSession to DefaultSession)
   tDiaResult setSessionIsoConform( uint8_t newSession );

   //! timeout during setSession
   virtual void onSetSessionTimeout( void );

   //! return the active session
   virtual uint8_t getSessionID( void ) const;

   //! query for a pointer to the specified session. If no pointer is specified the default session will be returned
   virtual tDiaResult querySession( Session** ppSession, uint8_t sessionID = defsUds::DIA_C_U8_UDS_SESSION_INVALID );

   //! check if the given session is supported by the diagnosis component
   virtual bool isSessionSupported( uint8_t newSession ) const;

   //! check if the given session is supported by the diagnosis component
   virtual bool isDefaultSession( void ) const;

   //! check if the given session is supported by the diagnosis component
   virtual bool isDefaultSession( const Session* pSession ) const;

   //! Get all supported Sessions
   virtual std::map<uint8_t, Session*> const getSupportedSession() const
   {
      return m_pSessionRep;
   }

   //! return the identifier of the currently activated session
   virtual Session* getActiveSession( void )
   {
      return m_pActiveSession;
   }

   //! register a session listener
   virtual tDiaResult addListener( ISessionListener* f_pListener );

   //! unregister a session listener
   virtual tDiaResult removeListener( ISessionListener* f_pListener );

   //! load supported sessions
   virtual tDiaResult loadSessions( const std::vector<uint8_t>& supportedSessions, t_SessionTimingParameterMap const& sessionTimingParametersMap );

   virtual tDiaResult updateSessions( std::vector<Session*>& f_NewSessions );

   //! Add/Replace new Session
   //!
   //! \param[in] f_pSession -- Session which will be added (replace if session already exists)
   virtual tDiaResult updateSession( Session* f_pSession );

   //! method used to populate the engine with service handlers
   virtual tDiaResult bAddServiceHandler( ServiceHandler* pHandler );

   //! method used to populate the engine with service handlers
   virtual tDiaResult bAddServiceHandler( ServiceHandler* pHandler, const std::vector<tArgsType>& vecArgs );

   //! method used to populate the engine with service handlers
   virtual tDiaResult bAddServiceHandler( ServiceHandler* pHandler, const std::vector<uint8_t>& vecSessions, const std::vector<tArgsType>& vecArgs );

   //! method used to populate the engine with service handlers
   //! service-handler will get all allowed request for its sid
   //! in all sessions regardless of the key.
   tDiaResult bAddGenericServiceHandler( ServiceHandler* pHandler );

   //! notification about an update on the given session object
   virtual void vOnSessionUpdate( Session& f_Session );

   //! class constructor
   SessionController( void ) = delete;

protected:
   virtual void vInitialize( void );

   //! method adds keys to the dispatchers of their supported sessions.
   //! The method returns DIA_SUCCESS, if at least one element has been added. Otherwise DIA_FAILED is returned.
   tDiaResult addKeysToDispatcherOfSupportedSessions( ServiceHandler* pHandler, const std::vector<tArgsType>& vecArgs );

   //! method adds keys to the dispatchers of their supported sessions for all sessions which are included in vecSessions
   //! The method returns DIA_SUCCESS, if at least one element has been added. Otherwise DIA_FAILED is returned.
   tDiaResult addKeysToDispatcherOfSupportedSessions( ServiceHandler* pHandler, const std::vector<uint8_t>& vecSessions, const std::vector<tArgsType>& vecArgs );

   // FSM actions
   void vFsmReset( void* pArg ) override;
   void vFsmEnterSession( void* pArg ) override;
   void vFsmSetActiveSession( void* pArg ) override;
   void vFsmNotifySessionChange( void* pArg ) override;
   void vFsmSetLastSession( void* pArg ) override;
   void vFsmLeaveSession( void* pArg ) override;

   // FSM guards
   bool bIsSessionChangeRequired( void* pArg ) override;

protected:

   EngineServer&               m_rEngine;                                     //!< reference to the associated engine
   dia_SessionControlFSM::Fsm* m_pFSM { nullptr };                            //!< pointer to the FSM object
   bool                        m_SuppressPositiveResponseMode { false };      //!< suppress positive response mode
   uint8_t                     m_defaultSessionId { getDefaultSessionId() };  //!< id of the default session
   Session*                    m_pActiveSession { nullptr };                  //!< active session
   Session*                    m_pPreviousSession { nullptr };                //!< previous session used notify listeners about the old and the new session
   Session*                    m_pSessionToEnter { nullptr };                 //!< session to enter
   std::map<uint8_t, Session*> m_pSessionRep;                                 //!< map of supported sessions
};

} // namespace engine

} // namespace dia
#endif // DIA_PLUGIN_ENGINE_SESSION_CONTROLLER_H_INCLUDED
