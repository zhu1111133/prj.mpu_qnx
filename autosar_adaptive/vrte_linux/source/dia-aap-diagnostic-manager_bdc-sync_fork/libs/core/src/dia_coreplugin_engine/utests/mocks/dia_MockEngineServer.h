/*!
 * \file
 *
 * \brief      Mock for the EngineServer class
 *
 * \details    Mock for the EngineServer class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_MOCKENGINESERVER_H_
#define DIA_MOCKENGINESERVER_H_

#include "gmock/gmock.h" // Brings in Google Mock.
#include <dia_EngineServer.h>

namespace dia {

namespace engine {

class MockEngineServerConfiguration;

class dia_MockEngineServer
   : public EngineServer
{
public:
   dia_MockEngineServer( const char* f_name, EngineServerConfiguration& f_config );

   ~dia_MockEngineServer() override
   {
   }

   MOCK_CONST_METHOD0( getMessageBuffer, MessageBuffer * ( ) );
   MOCK_CONST_METHOD0( getSessionController, SessionController * ( ) );

   MOCK_CONST_METHOD1( isSessionSupported, bool ( uint8_t f_sessionID ) );
   MOCK_METHOD1( setSession, tDiaResult( uint8_t f_sessionID ) );
   MOCK_METHOD0( getActiveSession, Session * ( ) );
   MOCK_METHOD0( getActiveSessionID, uint8_t() );

   MOCK_METHOD2( querySession, tDiaResult( Session * *f_session_pp, uint8_t f_sessionID ) );

   MOCK_METHOD0( getDispatcher, ServiceDispatcher * ( ) );
   MOCK_METHOD0( getDispatchers, std::vector<ServiceDispatcher*>() );

   MOCK_METHOD1( postEvent, tDiaResult( ukernel::Event * f_event_p ) );

   //! return the session controller for this engine
   void mock_setSessionController( SessionController* f_controller_p )
   {
      mpSessionMgr = f_controller_p;
   }

   std::vector<ServiceDispatcher*> mock_call_nonmock_getDispatchers()
   {
      return EngineServer::getDispatchers();
   }

protected:
   dia_MockEngineServer( void );
};

} // namespace engine

} // namespace dia
#endif /* DIA_MOCKENGINESERVER_H_ */
