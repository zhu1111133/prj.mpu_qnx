/*!
 * \file
 *
 * \brief      Mock for the EngineUds class
 *
 * \details    Mock for the EngineUds class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_MOCKENGINEUDS_H_
#define DIA_MOCKENGINEUDS_H_

#include "gmock/gmock.h" // Brings in Google Mock.
#include "dia_EngineUds.h"

namespace dia {

namespace engine {

class dia_MockEngineServer;
class Message;

class dia_MockEngineUds
   : public EngineUds
{
public:
   dia_MockEngineUds( const char* f_name, EngineServerConfiguration& f_config );

   ~dia_MockEngineUds() override
   {
   }

   MOCK_METHOD1( vOnTimerElapsed, void ( ukernel::TimerID f_Id ) );
   MOCK_CONST_METHOD0( vLookupSrvcHandler, void ( void ) );
   MOCK_METHOD2( vNullResponse, void ( const uint8_t*, uint16_t ) );
   MOCK_CONST_METHOD1( vEmit, void ( ukernel::Event* ) );
   MOCK_METHOD1( cancelMessage, tDiaResult( uint16_t const ) );
   MOCK_METHOD0( setup, tDiaResult() );
   MOCK_METHOD0( tearDown, tDiaResult() );
   MOCK_METHOD( tDiaResult, handleMessage, ( std::shared_ptr<dia::ukernel::Message> ), ( override ) );
   MOCK_METHOD2( setEngineUdsFunctionPointers, void ( t_EngineUdsFP, t_voidFP ) );

   static bool useMockSingleton;
   static bool setMockEngineUdsInstanceNullptr;

   void setDiagMsgBuffer( MessageBuffer* f_messageBuffer_p )
   {
      delete m_diagMsgBuffer_p;
      m_diagMsgBuffer_p = f_messageBuffer_p;
   }

   void setConversationManager( std::shared_ptr<ConversationManager> f_manager_sp )
   {
      m_conversationManager_sp = f_manager_sp;
   }

   void mock_call_nonmock_vNullResponse( MessageBuffer const* const f_msgBuffer_p )
   {
      EngineUds::vNullResponse( f_msgBuffer_p );
   }

   void mock_call_nonmock_vLookupSrvcHandler()
   {
      EngineUds::vLookupSrvcHandler();
   }

   void mock_call_nonmock_onDiagnosisResponse( MessageBuffer const* const f_msgBuffer_p )
   {
      EngineUds::onDiagnosisResponse( f_msgBuffer_p );
   }

   void mock_call_nonmock_vEmit( ukernel::Event* f_event_p )
   {
      EngineUds::vEmit( f_event_p );
   }

   tDiaResult mock_call_nonmock_startDiagnosticRequest( std::shared_ptr<ukernel::Message> f_message_sp )
   {
      return EngineUds::startDiagnosticRequest( f_message_sp );
   }

   tDiaResult mock_call_nonmock_setup()
   {
      return EngineUds::setup();
   }

   tDiaResult mock_call_nonmock_teardown()
   {
      return EngineUds::tearDown();
   }

   tDiaResult setEngine( Engine* f_engine_p )
   {
      return EngineUds::setEngine( f_engine_p );
   }
};

extern EngineUds* UTgetInstanceOfEngineUDS();
extern void UTreleaseInstanceOfEngineUDS();

} // namespace engine

} // namespace dia
#endif /* DIA_MOCKENGINEUDS_H_ */
