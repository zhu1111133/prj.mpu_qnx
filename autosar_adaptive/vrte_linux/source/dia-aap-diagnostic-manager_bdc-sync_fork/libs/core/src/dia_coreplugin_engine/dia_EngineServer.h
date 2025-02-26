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
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_ENGINE_SERVER__
#define __INCLUDED_DIA_ENGINE_SERVER__

#include <dia_core.h>

#include "dia_EngineDefs.h"
#include "dia_Engine.h"
#include <dia_Event.h>

namespace dia {

namespace engine {

class MessageBuffer;
class ServiceHandler;
class ServiceDispatcher;
class SessionController;
class Session;
class EngineServerConfiguration;
class EngineBody;

class EngineServer
   : public Engine
{
   friend class EngineBody;

   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( EngineServer );

public:
   //! class constructor
   EngineServer( const char* name, EngineServerConfiguration& config );

   //! class destructor
   ~EngineServer() override;

   //! we use a two level construction process
   tDiaResult setup() override;

   //! return true because this is the base class for engines processing diagnostic services
   bool isServer() const override
   {
      return true;
   }

   //! return a reference to the service provider configuration
   virtual const EngineServerConfiguration& getServerConfiguration() const;

   //
   // Message Buffer Handling
   //

   //! store a pointer to the diagnostic request that is going to pe processed
   virtual void setMessageBuffer( MessageBuffer* pBuffer );

   //! release the pointer to the diagnostic request after processing is done
   virtual void releaseMessageBuffer();

//
//   // msg buffer accessors
//   MessageBuffer&  oDiagMsgBuffer() const;
   //
   virtual MessageBuffer* getMessageBuffer() const;

   //
   // Session Handling
   //

   //! check if the given session is supported
   virtual bool isSessionSupported( uint8_t sessionID ) const;

   //! activate the specified session
   virtual tDiaResult setSession( uint8_t sessionID );

   //! return a pointer to the active session
   virtual Session* getActiveSession();

   //! return the ID of the active session
   virtual uint8_t getActiveSessionID();

   //! query for a pointer to the specified session. If no pointer is specified the default session will be returned
   virtual tDiaResult querySession( Session** pSession, uint8_t sessionID = 0xFFU );

   //! method used to populate the engine with service handlers
   virtual tDiaResult bAddServiceHandler( ServiceHandler* pHandler );

   //! method used to populate the engine with service handlers
   virtual tDiaResult bAddServiceHandler( ServiceHandler* pHandler, uint16_t numArgs, tArgsType vecArgs[] );  //lint !e818 Info: pointer parameter could be declared as pointing to const

   //! method used to populate the engine with service handlers
   virtual tDiaResult bAddServiceHandler( ServiceHandler* pHandler, uint16_t numSessions, const uint8_t vecSessions[] );

   //! method used to populate the engine with service handlers
   virtual tDiaResult bAddServiceHandler( ServiceHandler* pHandler, uint16_t numSessions, const uint8_t vecSessions[], uint16_t numArgs, tArgsType vecArgs[] );  //lint !e818 Info: pointer parameter could be declared as pointing to const

   //! Return the service dispatcher for the active session
   //!
   //! \return pointer to dispatcher of active session
   virtual ServiceDispatcher* getDispatcher();

   //! Return all registered dispatchers for all sessions.
   //
   //! \return vector of dispatchers
   virtual std::vector<ServiceDispatcher*> getDispatchers();

   //! return the session controller for this engine
   virtual SessionController* getSessionController() const
   {
      return mpSessionMgr;
   }

   //! deprecated class constructor
   EngineServer() = delete;

   //! post event to UDS engine, has to be implemented by derived class
   virtual tDiaResult postEvent( ukernel::Event* pEvent ) = 0;

protected:
   EngineServerConfiguration& mServerConfig;
   //! pointer to the diagnostic message buffer or NULL
   MessageBuffer* mpDiagMsgBuffer { nullptr };
   //! controller for session management
   SessionController* mpSessionMgr { nullptr };
};

} // namespace engine

} // namespace dia

#endif // __INCLUDED_DIA_ENGINE_SERVER__
