/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers

#include <dia_trace.h>

#include "dia_MockConversationManager.h"
#include "dia_MockConversation.h"

#define protected   public
#include <dia_EngineUds.h>
#include <dia_Session.h>
#undef protected
#include <dia_ServiceHandlerWrapper.h>
#include <dia_LookupKey.h>

#include <dia_MockEngineServerConfiguration.h>
#include "dia_MockEngineUds.h"
#include "dia_MockMessageBufferUDS.h"
#include "dia_MockSecurityManager.h"
#include <dia_MockEngineServer.h>
#include "dia_MockEngineManager.h"
#include "dia_MockServiceDispatcher.h"
#include "dia_MockSessionController.h"
#include <dia_MockSession.h>
#include "dia_MockNRCGenerator.h"
#include "dia_Mock_udd_Driver.h"
#include "dia_MockCommChannel.h"
#include "dia_MockEngineBody.h"
#include "dia_Profiler.h"

// 3rd library headers
#include "gtest/gtest.h"

// C++ standard library headers
#include <limits.h>

using namespace testing;


namespace dia {

namespace engine {

class dia_MockDiagnosticSessionControlServiceHandler
   : public ServiceHandler
{
public:
   dia_MockDiagnosticSessionControlServiceHandler()
      : ServiceHandler()
   {
   }

   uint8_t getGenericSid() const override
   {
      return 0x10U; //DiagnosticSessionControl
   }
};

class dia_TestEngineUds
   : public EngineUds
{
public:

   dia_TestEngineUds( const char* f_name, EngineServerConfiguration& f_config )
      : EngineUds( f_name, f_config )
   {
      m_conversationManager_sp = std::make_shared<MockConversationManager>();
   }

   tDiaResult mockSetup()
   {
      return EngineUds::setup();
   }

   tDiaResult mockTearDown()
   {
      return EngineUds::tearDown();
   }

   void setConversationManagerToNullptr()
   {
      m_conversationManager_sp = nullptr;
   }
};

// ----------------------------------------------------------------------------

using CbFuncAck = std::function<tDiaResult ( const std::shared_ptr<ukernel::Message> msgAck, tDiaResult ack, uint16_t testerAddress )>;

class dia_UTEngineUds
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   dia_MockEngineUds*             m_mockEngineUds_p { nullptr };
   MockEngineManager*             m_mockEngineManager_p { nullptr };
   dia_MockEngineServer*          m_mockEngineServer_p { nullptr };
   security::MockSecurityManager* m_mockSecurityManager_p { nullptr };
   MockEngineServerConfiguration  m_mockEngineServerConfiguration;
   void setupTestObj();
   void tearDownTestObj();

   std::shared_ptr<EngineUds> m_testObj_sp;

public:
   tDiaResult fakesendAsync( UID /*f_uid*/, std::shared_ptr<ukernel::Message> /*f_msgTx_sp*/, CbFuncAck f_cbFuncTxAck )
   {
      DIA_TR_INF( "dia_UTEngineUds::fakesendAsync" );

      // call EngineUds::onDiagnosticResponseACK
      (void) f_cbFuncTxAck( nullptr, DIA_SUCCESS, static_cast<uint16_t>( 0x767U ) );

      return DIA_SUCCESS;
   }
};

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call setup methods.
///
/// Expected result:
///    DIA_SUCCESS
void dia_UTEngineUds::setupTestObj()
{
   dia_MockEngineBody mockEngineBody;

   ASSERT_NE( nullptr, m_testObj_sp );
   EXPECT_CALL( mockEngineBody, setup() ).WillOnce( Return( DIA_SUCCESS ) );
   m_testObj_sp->setBody( mockEngineBody );

   MockEngineManager* pEngineManagerMock { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   EXPECT_CALL( *pEngineManagerMock, queryEngineServer( _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->EngineServer::setup() );
}

// ------------------------------------------------------------------------------------------------

void dia_UTEngineUds::tearDownTestObj()
{
   releaseInstanceOfEngineManager();
}

// ------------------------------------------------------------------------------------------------

void dia_UTEngineUds::SetUp()
{
   std::string const name { "EngineServer" };

   std::vector<uint8_t> supportedSessions = { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED };

   m_mockEngineServerConfiguration.loadSessions( supportedSessions );

   m_testObj_sp = std::make_shared<EngineUds>( name.c_str(), m_mockEngineServerConfiguration );
   ASSERT_NE( nullptr, m_testObj_sp );

   m_mockEngineUds_p = { (dia_MockEngineUds*) UTgetInstanceOfEngineUDS() };
   ASSERT_NE( nullptr, m_mockEngineUds_p );

   m_mockEngineManager_p = static_cast<MockEngineManager*>( getInstanceOfEngineManager() );
   ASSERT_NE( nullptr, m_mockEngineManager_p );

   m_mockEngineServer_p = new dia_MockEngineServer( "MyMockEngineServer", m_mockEngineServerConfiguration );
   ASSERT_NE( nullptr, m_mockEngineServer_p );

   m_mockSecurityManager_p = (security::MockSecurityManager*) security::getInstanceOfSecurityManager();
   ASSERT_NE( nullptr, m_mockSecurityManager_p );

   ukernel::getInstanceOfInterfaceManager()->setInterface<security::ISecurityManager>( m_mockSecurityManager_p, 0x123U );
}

// ----------------------------------------------------------------------------

void dia_UTEngineUds::TearDown()
{
   ukernel::getInstanceOfInterfaceManager()->unsetInterface<security::ISecurityManager>( m_mockSecurityManager_p, 0x123U );
   security::releaseInstanceOfSecurityManager();

   delete m_mockEngineServer_p;
   m_mockEngineServer_p = nullptr;

   releaseInstanceOfEngineManager();
   m_mockEngineManager_p = nullptr;

   UTreleaseInstanceOfEngineUDS();
}

// ----------------------------------------------------------------------------

/// Description:
///    Test execution of setup success
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( dia_UTEngineUds, setupSuccess )
{
   dia_TestEngineUds testObj( "UT", m_mockEngineServerConfiguration );

   EXPECT_EQ( DIA_SUCCESS, testObj.mockSetup() );
   EXPECT_EQ( DIA_SUCCESS, testObj.mockTearDown() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test execution of setup failed due to ConversationManager.setup
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTEngineUds, setupFailed )
{
   dia_TestEngineUds testObj( "UT", m_mockEngineServerConfiguration );

   ukernel::getInstanceOfInterfaceManager()->unsetInterface<security::ISecurityManager>( m_mockSecurityManager_p, 0x123U );

   EXPECT_EQ( DIA_FAILED, testObj.mockSetup() );
   EXPECT_EQ( DIA_FAILED, testObj.mockTearDown() );

   ukernel::releaseInstanceOfInterfaceManager();
}

// ----------------------------------------------------------------------------

/// Description:
///    Test execution of several functions with invalid conversationManager pointer
///
/// Expected result:
///    Return DIA_E_INVALID_POINTER
TEST_F( dia_UTEngineUds, call_different_functions_with_InvalidPointer )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   mockEngineUds_sp->setConversationManager( nullptr );
   EXPECT_EQ( DIA_E_INVALID_POINTER, mockEngineUds_sp->mock_call_nonmock_setup() );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   EXPECT_EQ( DIA_E_INVALID_POINTER, mockEngineUds_sp->onDiagnosticRequest( msg_sp ) );

   EXPECT_EQ( DIA_E_INVALID_POINTER, mockEngineUds_sp->onDiagnosticResponseACK( msg_sp, DIA_SUCCESS, 0U ) );

   EXPECT_EQ( DIA_E_INVALID_POINTER, mockEngineUds_sp->onCommChannelNotification( udd::udd_IDriver::eNotification::UNKNOWN, 0U, msg_sp ) );

   EXPECT_EQ( DIA_E_INVALID_POINTER, mockEngineUds_sp->mock_call_nonmock_teardown() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test execution of tearDown success but ConversationManager.tearDown failed
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTEngineUds, tearDownFailed )
{
   dia_TestEngineUds testObj( "UT", m_mockEngineServerConfiguration );

   // for coverage
   testObj.getConversationManager()->tearDown();

   EXPECT_EQ( DIA_FAILED, testObj.mockTearDown() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test setEngine
///
/// Expected result:
///    Verify that setEngine returns DIA_SUCCESS.
TEST_F( dia_UTEngineUds, setEngine_Success )
{
   dia_TestEngineUds    testObj( "UT", m_mockEngineServerConfiguration );
   dia_MockEngineServer testEngineServer( "MyMockEngineServer", m_mockEngineServerConfiguration );

   EXPECT_EQ( DIA_SUCCESS, testObj.mockSetup() );
   EXPECT_EQ( DIA_SUCCESS, testObj.setEngine( &testEngineServer ) );
   EXPECT_EQ( DIA_SUCCESS, testObj.mockTearDown() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vLookupSrvcHandler
///
/// Expected result:
///    Verify that the active session dispatcher is used.
TEST_F( dia_UTEngineUds, vLookupSrvcHandler_Success_On_ActiveSession )
{
   MockEngineManager*    engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };
   const uint8_t         byteBuffer[2U] { 0x10U, 0x03U };                                            //DiagnosticSessionControl(0x10) Subfunction(0x03)
   auto                  mockDiagMsgBuffer_up { std::make_unique<MockMessageBufferUDS>( byteBuffer, sizeof( byteBuffer ), nullptr, (MessageBuffer::enBufferState) 0, 0, false, false ) };
   MockServiceDispatcher mockServiceDispatcher {};
   ServiceHandler*       serviceHandler_p { new dia_MockDiagnosticSessionControlServiceHandler() };

   ASSERT_NE( nullptr, engineManager_p );
   ASSERT_NE( nullptr, mockDiagMsgBuffer_up );
   ASSERT_NE( nullptr, serviceHandler_p );

   //Forcefully set the message buffer
   m_mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_up.get() );

   //Add the mock service handler
   mockServiceDispatcher.bAddServiceHandler( serviceHandler_p );

   //Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*inEngineID*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineServer_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   //Mock the getDispatcher method on the Engine
   EXPECT_CALL( *m_mockEngineServer_p, getDispatcher() )
   .Times( 1 )
   .WillOnce( Return( &mockServiceDispatcher ) );

   //Make sure we dont enter the next branch
   EXPECT_CALL( *m_mockEngineServer_p, getDispatchers() )
   .Times( 0 );

   // call to be tested method
   m_mockEngineUds_p->mock_call_nonmock_vLookupSrvcHandler();
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vLookupSrvcHandler
///
/// Expected result:
///    Verify that the dispatcher from other session is used.
TEST_F( dia_UTEngineUds, vLookupSrvcHandler_Success_On_OtherSession )
{
   MockEngineManager*              engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };
   const uint8_t                   byteBuffer[2U] { 0x10U, 0x03U };
   auto                            mockDiagMsgBuffer_up { std::make_unique<MockMessageBufferUDS>( byteBuffer, sizeof( byteBuffer ), nullptr, (MessageBuffer::enBufferState) 0, 0, true, true ) };
   MockServiceDispatcher           mockServiceDispatcher {};
   std::vector<ServiceDispatcher*> mockServiceDispatchers_p { new MockServiceDispatcher() };
   ServiceHandler*                 serviceHandler_p { new dia_MockDiagnosticSessionControlServiceHandler() };

   ASSERT_NE( nullptr, engineManager_p );
   ASSERT_NE( nullptr, mockDiagMsgBuffer_up );
   ASSERT_NE( nullptr, serviceHandler_p );

   dia_MockNRCGenerator::useMockObject            = true;
   dia_MockNRCGenerator::preventSingletonCreation = true;

   ASSERT_TRUE( mockDiagMsgBuffer_up->isInternal() );
   ASSERT_TRUE( mockDiagMsgBuffer_up->isValidationSuppressed() );

   //Forcefully set the message buffer
   m_mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_up.get() );

   //Add the mock service handler to the other session's service dispatchers
   mockServiceDispatchers_p[0]->bAddServiceHandler( serviceHandler_p );

   //Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*inEngineID*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineServer_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   //Mock the getDispatcher method on the Engine
   EXPECT_CALL( *m_mockEngineServer_p, getDispatcher() )
   .Times( 1 )
   .WillOnce( Return( &mockServiceDispatcher ) );

   //Mock getDispatchers on the Engine
   EXPECT_CALL( *m_mockEngineServer_p, getDispatchers() )
   .Times( 1 )
   .WillOnce( Return( mockServiceDispatchers_p ) );

   // call to be tested method
   m_mockEngineUds_p->mock_call_nonmock_vLookupSrvcHandler();

   // cleanup
   delete mockServiceDispatchers_p[0];
   mockServiceDispatchers_p.clear();

   dia_MockNRCGenerator::useMockObject            = false;
   dia_MockNRCGenerator::preventSingletonCreation = false;

   releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vNullResponse
///
/// Expected result:
///    Verify that the no session dispatcher is available.
TEST_F( dia_UTEngineUds, vLookupSrvcHandler_Failed )
{
   MockEngineManager*              engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };
   const uint8_t                   byteBuffer[2U] { 0x10U, 0x03U };
   auto                            mockDiagMsgBuffer_up { std::make_unique<MockMessageBufferUDS>( byteBuffer, sizeof( byteBuffer ), nullptr, (MessageBuffer::enBufferState) 0, 0, false, false ) };
   MockServiceDispatcher           mockServiceDispatcher {};
   std::vector<ServiceDispatcher*> mockServiceDispatchers_p { new MockServiceDispatcher() };
   ServiceHandler*                 serviceHandler_p { new dia_MockDiagnosticSessionControlServiceHandler() };

   ASSERT_NE( nullptr, engineManager_p );
   ASSERT_NE( nullptr, mockDiagMsgBuffer_up );
   ASSERT_NE( nullptr, serviceHandler_p );

   ASSERT_FALSE( mockDiagMsgBuffer_up->isInternal() );
   ASSERT_FALSE( mockDiagMsgBuffer_up->isValidationSuppressed() );

   dia_MockNRCGenerator::useMockObject            = true;
   dia_MockNRCGenerator::preventSingletonCreation = true;

   //Forcefully set the message buffer
   m_mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_up.get() );

   //Add the mock service handler to the other session's service dispatchers
   mockServiceDispatchers_p[0]->bAddServiceHandler( serviceHandler_p );

   //Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineServer_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   //Mock the getDispatcher method on the Engine
   EXPECT_CALL( *m_mockEngineServer_p, getDispatcher() )
   .Times( 1 )
   .WillOnce( Return( &mockServiceDispatcher ) );

   //Mock getDispatchers on the Engine
   EXPECT_CALL( *m_mockEngineServer_p, getDispatchers() )
   .Times( 0 );

   // call to be tested method
   m_mockEngineUds_p->mock_call_nonmock_vLookupSrvcHandler();

   // cleanup
   delete mockServiceDispatchers_p[0];
   mockServiceDispatchers_p.clear();

   dia_MockNRCGenerator::useMockObject            = false;
   dia_MockNRCGenerator::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vLookupSrvcHandler
///
/// Expected result:
///    Verify that the vLookupSrvcHandler call is correctly performed.
TEST_F( dia_UTEngineUds, vLookupSrvcHandler_Failed_NullEngineServer )
{
   MockEngineManager* engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, engineManager_p );

   dia_MockNRCGenerator::useMockObject            = true;
   dia_MockNRCGenerator::preventSingletonCreation = true;

   //Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } );

   // call to be tested method
   m_mockEngineUds_p->mock_call_nonmock_vLookupSrvcHandler();

   dia_MockNRCGenerator::useMockObject            = false;
   dia_MockNRCGenerator::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vNullResponse
///
/// Expected result:
///    Verify that the vLookupSrvcHandler call is correctly performed.
TEST_F( dia_UTEngineUds, vLookupSrvcHandler_Failed_NullDispatcher )
{
   MockEngineManager* engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, engineManager_p );

   dia_MockNRCGenerator::useMockObject            = true;
   dia_MockNRCGenerator::preventSingletonCreation = true;

   //Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineServer_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   //Mock the getDispatcher method on the Engine
   EXPECT_CALL( *m_mockEngineServer_p, getDispatcher() )
   .Times( 1 )
   .WillOnce( Return( nullptr ) );

   // call to be tested method
   m_mockEngineUds_p->mock_call_nonmock_vLookupSrvcHandler();

   dia_MockNRCGenerator::useMockObject            = false;
   dia_MockNRCGenerator::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vNullResponse
///
/// Expected result:
///    Verify that the vNullResponse call is correctly performed.
TEST_F( dia_UTEngineUds, vNullResponse_Success )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_sp]( dia::UID /*inEngineId*/, EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = mockEngineUds_sp.get();

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   EXPECT_CALL( *mockEngineUds_sp, vEmit( testing::Matcher<dia::ukernel::Event*>( _ ) ) )
   .Times( 1 );

   // call to be tested method
   mockEngineUds_sp->mock_call_nonmock_vNullResponse( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vNullResponse
///
/// Expected result:
///    Verify that the vNullResponse call is correctly performed.
TEST_F( dia_UTEngineUds, vNullResponse_setTime_Failed )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this, mockEngineUds_sp]( dia::UID /*inEngineId*/, EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = mockEngineUds_sp.get();

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   //Delete the timer to make the setTime() failed
   mockEngineUds_sp->m_timer.deleteTimer();

   EXPECT_CALL( *mockEngineUds_sp, vEmit( testing::Matcher<dia::ukernel::Event*>( _ ) ) )
   .Times( 1 );

   // call to be tested method
   mockEngineUds_sp->mock_call_nonmock_vNullResponse( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test onDiagnosticRequestStartOfReception
///
/// Expected result:
///    Verify that the onDiagnosticRequestStartOfReception return DIA_SUCCESS.
TEST_F( dia_UTEngineUds, onDiagnosticRequestStartOfReception_Success )
{
   dia_TestEngineUds testObj( "UT", m_mockEngineServerConfiguration );

   EXPECT_EQ( DIA_SUCCESS, testObj.mockSetup() );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   // call to be tested method
   EXPECT_EQ( DIA_SUCCESS, testObj.onDiagnosticRequestStartOfReception( msg_sp ) );

   EXPECT_EQ( DIA_SUCCESS, testObj.mockTearDown() );
}

/// Description:
///    Test onDiagnosticRequestStartOfReception
///
/// Expected result:
///    Verify that the onDiagnosticRequestStartOfReception return DIA_FAILED if m_conversationManager_sp nullptr.
TEST_F( dia_UTEngineUds, onDiagnosticRequestStartOfReception_Failed_with_conversationManager_is_nullptr )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   EXPECT_NE( nullptr, mockEngineUds_sp->getConversationManager() );
   mockEngineUds_sp->setConversationManager( nullptr );
   EXPECT_EQ( nullptr, mockEngineUds_sp->getConversationManager() );

   // call to be tested method
   EXPECT_EQ( DIA_E_INVALID_POINTER, mockEngineUds_sp->onDiagnosticRequestStartOfReception( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test onDiagnosticRequest
///
/// Expected result:
///    Verify that the onDiagnosticRequest return DIA_SUCCESS.
TEST_F( dia_UTEngineUds, onDiagnosticRequest_Success )
{
   dia_TestEngineUds testObj( "UT", m_mockEngineServerConfiguration );

   EXPECT_EQ( DIA_SUCCESS, testObj.mockSetup() );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   // call to be tested method
   EXPECT_EQ( DIA_SUCCESS, testObj.onDiagnosticRequest( msg_sp ) );

   EXPECT_EQ( DIA_SUCCESS, testObj.mockTearDown() );
}

/// Description:
///    Test onDiagnosticRequest
///
/// Expected result:
///    Verify that the onDiagnosticRequest return DIA_E_INVALID_POINTER when argument is nullptr.
TEST_F( dia_UTEngineUds, onDiagnosticRequest_Failed_with_Msg_is_nullptr )
{
   // call to be tested method
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_mockEngineUds_p->onDiagnosticRequest( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test onDiagnosticRequest
///
/// Expected result:
///    Verify that the onDiagnosticRequest call is correctly performed.
// TEST_F( dia_UTEngineUds, onDiagnosticRequest_Success )
// {
//    dia_MockEngineUds* mockEngineUds_p       = { (dia_MockEngineUds*) UTgetInstanceOfEngineUDS() }; ASSERT_NE( nullptr, mockEngineUds_p );
//    MockEngineManager*      pEngineManager = { static_cast<MockEngineManager*>( getInstanceOfEngineManager()) };  ASSERT_NE( nullptr, pEngineManager );

//    //Mock the queryEngineServer method on the EngineManager
//    EXPECT_CALL( *pEngineManager, queryEngineServer( _, _ ) )
//       .WillRepeatedly( []( dia::UID /*inEngineId*/, EngineServer** OutEngineServer ) -> tDiaResult
//       {
//          *OutEngineServer = nullptr;
//          return DIA_FAILED;
//       } );

//    mockEngineUds_p->setConversationManager( std::static_pointer_cast<ConversationManager>( std::make_shared<MockConversationManager>( ) ) );
//    std::shared_ptr<MockConversationManager>  mockConversationManager_sp = std::static_pointer_cast<MockConversationManager>( mockEngineUds_p->getConversationManager() );
//    std::shared_ptr<ukernel::Message>         message_sp                 = std::make_shared<ukernel::Message>();
//    ASSERT_NE( nullptr, message_sp.get() );
//    ASSERT_NE( nullptr, mockConversationManager_sp.get() );

//    EXPECT_CALL( *mockConversationManager_sp.get(), postEvent( _ ) )
//       .Times(1)
//       .WillOnce([]( std::shared_ptr<ukernel::Event>& f_event_p ) -> tDiaResult
//       {
//          EXPECT_NE( nullptr, f_event_p.get() );

//          return DIA_SUCCESS;
//       });

//    // call to be tested method
//    EXPECT_EQ( DIA_SUCCESS, mockEngineUds_p->onDiagnosticRequest( std::move( message_sp ) ) );

//    // cleanup
//    UTreleaseInstanceOfEngineUDS();
// }

// ----------------------------------------------------------------------------

/// Description:
///    Test onDiagnosticRequest
///
/// Expected result:
///    DIA_E_INVALID_POINTER is returned.
// TEST_F( dia_UTEngineUds, onDiagnosticRequest_Fail )
// {
//    dia_MockEngineUds* mockEngineUds_p       = { (dia_MockEngineUds*) UTgetInstanceOfEngineUDS() }; ASSERT_NE( nullptr, mockEngineUds_p );
//    MockEngineManager*      pEngineManager = { static_cast<MockEngineManager*>( getInstanceOfEngineManager() )};  ASSERT_NE( nullptr, pEngineManager );

//    //Mock the queryEngineServer method on the EngineManager
//    EXPECT_CALL( *pEngineManager, queryEngineServer( _, _ ) )
//       .WillRepeatedly( []( dia::UID /*inEngineId*/, EngineServer** OutEngineServer ) -> tDiaResult
//       {
//          *OutEngineServer = nullptr;
//          return DIA_FAILED;
//       } );

//    mockEngineUds_p->setConversationManager( std::static_pointer_cast<ConversationManager>( std::make_shared<MockConversationManager>( ) ) );
//    std::shared_ptr<MockConversationManager>  mockConversationManager_sp = std::static_pointer_cast<MockConversationManager>( mockEngineUds_p->getConversationManager() );
//    ASSERT_NE( nullptr, mockConversationManager_sp.get() );

//    EXPECT_CALL( *mockConversationManager_sp.get(), postEvent( _ ) )
//       .Times(0);

//    // call to be tested method
//    EXPECT_EQ( DIA_E_INVALID_POINTER, mockEngineUds_p->onDiagnosticRequest( { nullptr } ) );

//    // cleanup
//    UTreleaseInstanceOfEngineUDS();
// }

// ----------------------------------------------------------------------------

/// Description:
///    Test resetSessionToDefault
///
/// Covers:
///    EngineUds::resetSessionToDefault(), EngineUds::setDefaultSession()
///
/// Expected result:
///    DIA_SUCCESS is returned and setDefaultSession() did not emit any event.
// TEST_F( dia_UTEngineUds, resetSessionToDefault_noSend )
// {
//    dia_MockEngineUds* mockEngineUds_p            = { (dia_MockEngineUds*) UTgetInstanceOfEngineUDS() };
//    MockEngineManager*      pEngineManager      = { static_cast<MockEngineManager*>( getInstanceOfEngineManager()) };
//    dia_MockSession         pMockDefaultSession = { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, *static_cast<EngineServer*>( m_mockEngineServer_p ) };
//    ASSERT_NE( nullptr, mockEngineUds_p );
//    ASSERT_NE( nullptr, pEngineManager );

//    EXPECT_CALL( *pEngineManager, queryEngineServer( _, _ ) )
//       .Times(2)
//       .WillOnce( [this]( dia::UID /*inEngineId*/, EngineServer** OutEngineServer ) -> tDiaResult
//       {
//          *OutEngineServer = m_mockEngineServer_p;
//          return DIA_SUCCESS;
//       } )
//       .WillOnce( []( dia::UID /*inEngineId*/, EngineServer** OutEngineServer ) -> tDiaResult
//       {
//          //This is called from the CommunicationManager's destructor
//          *OutEngineServer = nullptr;
//          return DIA_FAILED;
//       } );

//    EXPECT_CALL( *m_mockEngineServer_p, getActiveSession() )
//       .Times(1)
//       .WillOnce( Return( &pMockDefaultSession ) );

//    //Make sure vEmit was not called
//    EXPECT_CALL( *mockEngineUds_p, vEmit( testing::Matcher<dia_MockEngineUds::Event*>( _ ) ) )
//       .Times(0);

//    // call to be tested method
//    EXPECT_EQ( false, m_pSession->resetSessionToDefault( ) );

//    // cleanup
//    UTreleaseInstanceOfEngineUDS();
// }

// ----------------------------------------------------------------------------

/// Description:
///    Test resetSessionToDefault
///
/// Covers:
///    EngineUds::resetSessionToDefault(), EngineUds::setDefaultSession()
///
/// Expected result:
///    DIA_SUCCESS is returned and setDefaultSession() emits one EventReqRx event and one EventIdle event.
TEST_F( dia_UTEngineUds, resetSessionToDefault_withSend )
{
   auto               mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };
   MockEngineManager* engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };
   dia_MockSession    mockExtendedSession { defsUds::DIA_C_U8_UDS_SESSION_EXTENDED, *static_cast<EngineServer*>( m_mockEngineServer_p ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   ASSERT_NE( nullptr, engineManager_p );

   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .Times( 2 )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineServer_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineServer_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   EXPECT_CALL( *m_mockEngineServer_p, getActiveSession() )
   .Times( 1 )
   .WillOnce( Return( &mockExtendedSession ) );

   //Make sure vEmit was not called
   EXPECT_CALL( *mockEngineUds_sp, vEmit( testing::Matcher<dia::ukernel::Event*>( _ ) ) )
   .Times( 2 )
   .WillOnce( []( dia::ukernel::Event* event ) -> void
         {
            EXPECT_EQ( event->getEventID(), dia::ukernel::event::tenEventId::enEvIdReqRx );

            MessageBuffer* buffer_p { static_cast<EventReqRx*>( event )->poMsgBuffer() };

            uint64_t testerAddress { 0U };
            uint64_t testerPriority { 0U };

            buffer_p->getMessage()->getPropertyUInt64( static_cast<std::string>( "TesterAddress" ), testerAddress );
            buffer_p->getMessage()->getPropertyUInt64( static_cast<std::string>( "TesterPriority" ), testerPriority );

            EXPECT_EQ( testerAddress, 0x123U );
            EXPECT_EQ( testerPriority, 1U );

            //delete resource
            delete event;
            event = nullptr;
         } )
   .WillOnce( []( dia::ukernel::Event* event ) -> void
         {
            EXPECT_EQ( event->getEventID(), dia::ukernel::event::tenEventId::enEvIdIdle );

            //delete resource
            delete event;
            event = nullptr;
         } );

   // call to be tested method
   EXPECT_EQ( true, mockEngineUds_sp->resetSessionToDefault( 0x123U, 1U ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test oDiagMsgBuffer
///
/// Expected result:
///    Verify that the oDiagMsgBuffer call is correctly performed.
TEST_F( dia_UTEngineUds, oDiagMsgBuffer )
{
   auto          mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };
   const uint8_t byteBuffer[2U] { 0x10U, 0x03U };                                             //DiagnosticSessionControl(0x10) Subfunction(0x03)
   auto          mockDiagMsgBuffer_up { std::make_unique<MockMessageBufferUDS>( byteBuffer, sizeof( byteBuffer ), nullptr, (MessageBuffer::enBufferState) 0, 0, false, false ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   ASSERT_NE( nullptr, mockDiagMsgBuffer_up );

   mockEngineUds_sp->setDiagMsgBuffer( mockDiagMsgBuffer_up.get() );

   // call to be tested method
   MessageBufferUDS& result = mockEngineUds_sp->oDiagMsgBuffer();

   EXPECT_EQ( 0x10U, result.u8GetServiceId() );
   EXPECT_EQ( 0x03U, result.u8GetSubServiceId() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test poUdsMsgBuffer
///
/// Expected result:
///    Verify that the poUdsMsgBuffer call is correctly performed.
TEST_F( dia_UTEngineUds, poUdsMsgBuffer )
{
   auto          mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };
   const uint8_t byteBuffer[2U] { 0x10U, 0x03U };                                             //DiagnosticSessionControl(0x10) Subfunction(0x03)
   auto          mockDiagMsgBuffer_up { std::make_unique<MockMessageBufferUDS>( byteBuffer, sizeof( byteBuffer ), nullptr, (MessageBuffer::enBufferState) 0, 0, false, false ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   ASSERT_NE( nullptr, mockDiagMsgBuffer_up );

   mockEngineUds_sp->setDiagMsgBuffer( mockDiagMsgBuffer_up.get() );

   // call to be tested method
   const MessageBufferUDS* result = mockEngineUds_sp->poUdsMsgBuffer();

   EXPECT_NE( nullptr, result );
   EXPECT_EQ( 0x10U, result->u8GetServiceId() );
   EXPECT_EQ( 0x03U, result->u8GetSubServiceId() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test postEvent
///
/// Expected result:
///    Verify that the DIA_SUCCESS is returned from postEvent method call.
TEST_F( dia_UTEngineUds, postEvent )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );

   EXPECT_EQ( DIA_SUCCESS, mockEngineUds_sp->postEvent( nullptr ) );
}

// ----------------------------------------------------------------------------
/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( dia_UTEngineUds, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );

   mockEngineUds_sp->vLookupSrvcHandler();
   EXPECT_EQ( DIA_FAILED, mockEngineUds_sp->setEngine( nullptr ) );

   m_testObj_sp->setMessageBuffer( nullptr );
   ASSERT_EQ( nullptr, m_testObj_sp->getMessageBuffer() );
   m_testObj_sp->releaseMessageBuffer();

   dia_MockEngineBody mockEngineBody;

   EXPECT_CALL( mockEngineBody, setup() ).WillOnce( Return( DIA_SUCCESS ) );
   m_testObj_sp->setBody( mockEngineBody );
   MockEngineManager* pEngineManagerMock { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   EXPECT_CALL( *pEngineManagerMock, queryEngineServer( _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->EngineServer::setup() );

   auto pServiceDispatcher { m_testObj_sp->getDispatcher() };

   ASSERT_NE( nullptr, pServiceDispatcher );
   auto dispatcherVec { m_testObj_sp->getDispatchers() };

   ASSERT_EQ( 3U, dispatcherVec.size() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test cancelDiagnosticRequest
///
/// Expected result:
///    Verify that the cancelDiagnosticRequest returns DIA_E_INVALID_POINTER in case of EngineManager nullptr.
TEST_F( dia_UTEngineUds, cancelDiagnosticRequest_engineManagerNullPointer )
{
   bool returnNullptrOnGetInstanceGeneric { MockEngineManager::s_settings.m_preventSingletonCreation };

   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_mockEngineUds_p->cancelDiagnosticRequest() );
   MockEngineManager::s_settings.m_preventSingletonCreation = returnNullptrOnGetInstanceGeneric;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test cancelDiagnosticRequest
///
/// Expected result:
///    Verify that the cancelDiagnosticRequest call is correctly performed.
///    Message is not verified in queue, message is cancelled but not available.
TEST_F( dia_UTEngineUds, cancelDiagnosticRequest_cancelMessage_notAvailable )
{
   EXPECT_CALL( *m_mockEngineUds_p, cancelMessage( _ ) )
   .Times( 1 )
   .WillOnce( []() -> tDiaResult
         {
            return DIA_E_NOT_AVAILABLE;
         } );

   EXPECT_CALL( *m_mockEngineUds_p, vEmit( testing::Matcher<dia::ukernel::Event*>( _ ) ) )
   .Times( 1 )
   .WillOnce( []( dia::ukernel::Event* event_p ) -> void
         {
            //free resource
            delete event_p;
            event_p = nullptr;
         } );

   // call to be tested method
   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_mockEngineUds_p->cancelDiagnosticRequest() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test cancelDiagnosticRequest
///
/// Expected result:
///    Verify that the cancelDiagnosticRequest call is correctly performed.
///    Message is not verified in queue, message is cancelled with success.
TEST_F( dia_UTEngineUds, cancelDiagnosticRequest_cancelMessage_success )
{
   EXPECT_CALL( *m_mockEngineUds_p, cancelMessage( _ ) )
   .Times( 1 )
   .WillOnce( []() -> tDiaResult
         {
            return DIA_SUCCESS;
         } );

   // call to be tested method
   EXPECT_EQ( DIA_SUCCESS, m_mockEngineUds_p->cancelDiagnosticRequest() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test cancelDiagnosticRequest
///
/// Expected result:
///    Verify that the cancelDiagnosticRequest call is correctly performed.
///    Message found and removed from queue with success.
TEST_F( dia_UTEngineUds, cancelDiagnosticRequest_removeFromQueue_success )
{
   m_mockEngineManager_p->mock_createMessageQueue();

   auto event_sp { std::make_shared<ukernel::Event>( "EV_TEST" ) };

   EXPECT_EQ( DIA_SUCCESS, m_mockEngineManager_p->postEvent( event_sp ) );
   ASSERT_EQ( DIA_SUCCESS, m_mockEngineManager_p->postEvent( 0U, event_sp ) );
   ASSERT_EQ( DIA_SUCCESS, m_mockEngineManager_p->postEvent( 0x100U, event_sp ) );

   EXPECT_EQ( DIA_SUCCESS, m_mockEngineUds_p->cancelDiagnosticRequest( 100U ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test cancelDiagnosticRequest
///
/// Expected result:
///    Verify that the cancelDiagnosticRequest call is correctly performed.
///    Message not found in queue, message cancelled with success.
TEST_F( dia_UTEngineUds, cancelDiagnosticRequest_removeFromQueueNotFound_cancelMessageSuccess )
{
   m_mockEngineManager_p->mock_createMessageQueue();

   auto event_sp { std::make_shared<ukernel::Event>( "EV_TEST" ) };

   ASSERT_EQ( DIA_SUCCESS, m_mockEngineManager_p->postEvent( 0U, event_sp ) );
   ASSERT_EQ( DIA_SUCCESS, m_mockEngineManager_p->postEvent( 0x100U, event_sp ) );

   EXPECT_CALL( *m_mockEngineUds_p, cancelMessage( _ ) )
   .Times( 1 )
   .WillOnce( []() -> tDiaResult
         {
            return DIA_SUCCESS;
         } );

   EXPECT_EQ( DIA_SUCCESS, m_mockEngineUds_p->cancelDiagnosticRequest( 101U ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test cancelDiagnosticRequest
///
/// Expected result:
///    Verify that the cancelDiagnosticRequest call is correctly performed.
///    Message not found in queue, message cancelled not available.
TEST_F( dia_UTEngineUds, cancelDiagnosticRequest_removeFromQueueNotFound_cancelMessageNotAvailable )
{
   m_mockEngineManager_p->mock_createMessageQueue();

   auto event_sp { std::make_shared<ukernel::Event>( "EV_TEST" ) };

   ASSERT_EQ( DIA_SUCCESS, m_mockEngineManager_p->postEvent( 0U, event_sp ) );
   ASSERT_EQ( DIA_SUCCESS, m_mockEngineManager_p->postEvent( 0x100U, event_sp ) );

   EXPECT_CALL( *m_mockEngineUds_p, cancelMessage( _ ) )
   .Times( 1 )
   .WillOnce( []() -> tDiaResult
         {
            return DIA_E_NOT_AVAILABLE;
         } );

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_mockEngineUds_p->cancelDiagnosticRequest( 101U ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test sendInternalResponse
///
/// Expected result:
///    Verify that the sendInternalResponse validates the message parameter.
TEST_F( dia_UTEngineUds, sendInternalResponse_invalidMessageParam )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );

   // call to be tested method
   EXPECT_NO_THROW( mockEngineUds_sp->sendInternalResponse( { nullptr }, {} ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test sendInternalResponse
///
/// Expected result:
///    Verify that the sendInternalResponse validates the message parameter.
TEST_F( dia_UTEngineUds, sendInternalResponse_invalidResponseParam )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   std::shared_ptr<ukernel::Message> pEmptyMessage = std::make_shared<ukernel::Message>();

   EXPECT_EQ( nullptr, mockEngineUds_sp->getCommunicationChannel() );

   // call to be tested method
   mockEngineUds_sp->sendInternalResponse( pEmptyMessage, {} );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test sendInternalResponse
///
/// Expected result:
///    Verify that the sendInternalResponse call is correctly performed.
TEST_F( dia_UTEngineUds, sendInternalResponse_noTesterAddress )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   auto emptyMessage_sp { std::make_shared<ukernel::Message>() };

   ASSERT_NE( nullptr, emptyMessage_sp );

   auto                                  init { static_cast<uint8_t>( 0x00U ) };
   std::shared_ptr<std::vector<uint8_t>> responseData_sp { std::make_shared<std::vector<uint8_t>>( init ) };

   ASSERT_NE( nullptr, responseData_sp );

   EXPECT_EQ( nullptr, mockEngineUds_sp->getCommunicationChannel() );

   // call to be tested method
   mockEngineUds_sp->sendInternalResponse( emptyMessage_sp, responseData_sp );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test sendInternalResponse
///
/// Expected result:
///    Verify that the sendInternalResponse call is correctly performed.
TEST_F( dia_UTEngineUds, sendInternalResponse_success )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   MockUDDDriver                     commChannel {};
   std::shared_ptr<ukernel::Message> message_sp { std::make_shared<ukernel::Message>() };

   ASSERT_NE( nullptr, message_sp );

   auto                                  init { static_cast<uint8_t>( 0x00U ) };
   std::shared_ptr<std::vector<uint8_t>> responseData_sp { std::make_shared<std::vector<uint8_t>>( init ) };

   ASSERT_NE( nullptr, responseData_sp );

   message_sp->setPropertyUInt64( "TesterAddress", static_cast<uint64_t>( 1 ) );

   mockEngineUds_sp->setCommunicationChannel( &commChannel );

   EXPECT_CALL( commChannel, sendAsync( testing::Matcher<dia::UID>( testing::_ ), testing::Matcher<std::shared_ptr<ukernel::Message>>( testing::_ ), testing::Matcher<dia::udd::udd_IDriver::CbFuncAck>( testing::_ ) ) )
   .Times( 1 )
   .WillOnce( Return( DIA_SUCCESS ) );

   // call to be tested method
   mockEngineUds_sp->sendInternalResponse( message_sp, responseData_sp );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test sendInternalResponse_lengthExceedsMax
///
/// Expected result:
///    Verify that the sendInternalResponse call is correctly performed.
TEST_F( dia_UTEngineUds, sendInternalResponse_lengthExceedsMax )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   MockUDDDriver                     commChannel {};
   std::shared_ptr<ukernel::Message> message_sp { std::make_shared<ukernel::Message>() };

   ASSERT_NE( nullptr, message_sp );

   std::shared_ptr<std::vector<uint8_t>> responseData_sp { std::make_shared<std::vector<uint8_t>>() };

   ASSERT_NE( nullptr, responseData_sp );

   //prepare huge data
   responseData_sp->resize( 0xFFFFU + 1 );
   memset( responseData_sp->data(), 0, sizeof( uint8_t ) * responseData_sp->size() );

   message_sp->setPropertyUInt64( "TesterAddress", static_cast<uint64_t>( 1 ) );

   mockEngineUds_sp->setCommunicationChannel( &commChannel );

   EXPECT_CALL( commChannel, sendAsync( testing::Matcher<dia::UID>( testing::_ ), testing::Matcher<std::shared_ptr<ukernel::Message>>( testing::_ ), testing::Matcher<dia::udd::udd_IDriver::CbFuncAck>( testing::_ ) ) )
   .Times( 1 )
   .WillOnce( Return( DIA_SUCCESS ) );

   // call to be tested method
   mockEngineUds_sp->sendInternalResponse( message_sp, responseData_sp );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test onCommChannelNotification
///
/// Expected result:
///    Verify that the onCommChannelNotification call is correctly performed.
TEST_F( dia_UTEngineUds, onCommChannelNotification )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   MockEngineManager* engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, engineManager_p );

   //Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .WillRepeatedly( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } );

   mockEngineUds_sp->setConversationManager( std::static_pointer_cast<ConversationManager>( std::make_shared<MockConversationManager>() ) );
   std::shared_ptr<MockConversationManager> mockConversationManager_sp = std::static_pointer_cast<MockConversationManager>( mockEngineUds_sp->getConversationManager() );

   ASSERT_NE( nullptr, mockConversationManager_sp );

   mockConversationManager_sp->mock_clearConversation();
   EXPECT_EQ( nullptr, mockConversationManager_sp->getConversation( 0x474U ).get() );

   // call to be tested method
   EXPECT_EQ( DIA_FAILED, mockEngineUds_sp->onCommChannelNotification( udd::udd_IDriver::eNotification::UNKNOWN, 0x01U, { nullptr } ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test onDiagnosticResponseACK
///
/// Expected result:
///    Verify that the onDiagnosticResponseACK call is correctly performed.
TEST_F( dia_UTEngineUds, onDiagnosticResponseACK_success )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   MockEngineManager* engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, engineManager_p );

   //Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .WillRepeatedly( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } );

   mockEngineUds_sp->setConversationManager( std::static_pointer_cast<ConversationManager>( std::make_shared<MockConversationManager>() ) );
   std::shared_ptr<MockConversationManager> mockConversationManager_sp = std::static_pointer_cast<MockConversationManager>( mockEngineUds_sp->getConversationManager() );

   ASSERT_NE( nullptr, mockConversationManager_sp );

   mockConversationManager_sp->mock_clearConversation();
   EXPECT_EQ( nullptr, mockConversationManager_sp->getConversation( 0x474U ).get() );

   EXPECT_CALL( *mockEngineUds_sp, vEmit( testing::Matcher<dia::ukernel::Event*>( _ ) ) )
   .Times( 1 )
   .WillOnce( []( dia::ukernel::Event* event ) -> void
         {
            //free resource
            delete event;
            event = nullptr;
         } );

   // call to be tested method
   EXPECT_EQ( DIA_FAILED, mockEngineUds_sp->onDiagnosticResponseACK( { nullptr }, DIA_SUCCESS, 0x0001U ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test onDiagnosticResponseACK
///
/// Expected result:
///    Verify that the onDiagnosticResponseACK call is correctly performed.
TEST_F( dia_UTEngineUds, onDiagnosticResponseACK_fail )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   MockEngineManager* engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, engineManager_p );

   //Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .WillRepeatedly( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } );

   mockEngineUds_sp->setConversationManager( std::static_pointer_cast<ConversationManager>( std::make_shared<MockConversationManager>() ) );
   std::shared_ptr<MockConversationManager> mockConversationManager_sp = std::static_pointer_cast<MockConversationManager>( mockEngineUds_sp->getConversationManager() );

   ASSERT_NE( nullptr, mockConversationManager_sp );

   mockConversationManager_sp->mock_clearConversation();
   EXPECT_EQ( nullptr, mockConversationManager_sp->getConversation( 0x474U ).get() );

   EXPECT_CALL( *mockEngineUds_sp, vEmit( testing::Matcher<dia::ukernel::Event*>( _ ) ) )
   .Times( 1 )
   .WillOnce( []( dia::ukernel::Event* event ) -> void
         {
            //free resource
            delete event;
            event = nullptr;
         } );

   // call to be tested method
   EXPECT_EQ( DIA_FAILED, mockEngineUds_sp->onDiagnosticResponseACK( { nullptr }, DIA_FAILED, 0x0001U ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test startDiagnosticRequest
///
/// Expected result:
///    Verify that the startDiagnosticRequest validates the message parameter.
TEST_F( dia_UTEngineUds, startDiagnosticRequest_invalidMessageParam )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );

   // call to be tested method
   EXPECT_EQ( DIA_E_INVALID_POINTER, mockEngineUds_sp->startDiagnosticRequest( { nullptr } ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test startDiagnosticRequest
///
/// Expected result:
///    Verify that the startDiagnosticRequest correctly handles internal failure.
TEST_F( dia_UTEngineUds, startDiagnosticRequest_failedTo_handleMessage )
{
   std::shared_ptr<ukernel::Message> message_sp = std::make_shared<ukernel::Message>();

   EXPECT_CALL( *m_mockEngineUds_p, handleMessage( _ ) )
   .Times( 1 )
   .WillOnce( []( std::shared_ptr<dia::ukernel::Message> msg ) -> tDiaResult
         {
            EXPECT_NE( nullptr, msg.get() );

            return DIA_FAILED;
         } );

   // call to be tested method
   EXPECT_EQ( DIA_FAILED, m_mockEngineUds_p->startDiagnosticRequest( std::move( message_sp ) ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test startDiagnosticRequest
///
/// Expected result:
///    Verify that the startDiagnosticRequest is correctly performed.
TEST_F( dia_UTEngineUds, startDiagnosticRequest_successful_handleMessage )
{
   std::shared_ptr<ukernel::Message> message_sp = std::make_shared<ukernel::Message>();

   EXPECT_CALL( *m_mockEngineUds_p, handleMessage( _ ) )
   .Times( 1 )
   .WillOnce( []( std::shared_ptr<dia::ukernel::Message> msg ) -> tDiaResult
         {
            EXPECT_NE( nullptr, msg.get() );

            return DIA_SUCCESS;
         } );

   // call to be tested method
   EXPECT_EQ( DIA_SUCCESS, m_mockEngineUds_p->startDiagnosticRequest( std::move( message_sp ) ) );

   // cleanup
   UTreleaseInstanceOfEngineUDS();
}

// ----------------------------------------------------------------------------

/// Description:
///    Test startDiagnosticRequest
///
/// Expected result:
///    Verify that the startDiagnosticRequest is correctly performed.
TEST_F( dia_UTEngineUds, startDiagnosticRequest_not_available )
{
   MockEngineManager* engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, engineManager_p );
   std::shared_ptr<ukernel::Message> message_sp = std::make_shared<ukernel::Message>();

   //Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .WillRepeatedly( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } );

   EXPECT_CALL( *m_mockEngineUds_p, handleMessage( _ ) )
   .Times( 1 )
   .WillOnce( []( std::shared_ptr<dia::ukernel::Message> msg ) -> tDiaResult
         {
            EXPECT_NE( nullptr, msg.get() );

            return DIA_E_NOT_AVAILABLE;
         } );

   EXPECT_CALL( *m_mockEngineUds_p, vEmit( testing::Matcher<dia::ukernel::Event*>( _ ) ) )
   .Times( 1 )
   .WillOnce( []( dia::ukernel::Event* event ) -> void
         {
            //free resource
            delete event;
            event = nullptr;
         } );

   // call to be tested method
   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_mockEngineUds_p->startDiagnosticRequest( std::move( message_sp ) ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test startDiagnosticRequest
///
/// Expected result:
///    Verify that the startDiagnosticRequest is correctly performed.
TEST_F( dia_UTEngineUds, startDiagnosticRequest_DSC_0x03 )
{
   MockEngineManager* engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, engineManager_p );
   std::vector<uint8_t>              buffer { 0x10U, 0x03U };
   std::shared_ptr<ukernel::Message> message_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   //Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .WillRepeatedly( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } );

   EXPECT_CALL( *m_mockEngineUds_p, handleMessage( _ ) )
   .Times( 1 )
   .WillOnce( []( std::shared_ptr<dia::ukernel::Message> msg ) -> tDiaResult
         {
            EXPECT_NE( nullptr, msg.get() );

            return DIA_E_NOT_AVAILABLE;
         } );

   EXPECT_CALL( *m_mockEngineUds_p, vEmit( testing::Matcher<dia::ukernel::Event*>( _ ) ) )
   .Times( 1 )
   .WillOnce( []( dia::ukernel::Event* event ) -> void
         {
            //free resource
            delete event;
            event = nullptr;
         } );

   // call to be tested method
   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_mockEngineUds_p->startDiagnosticRequest( std::move( message_sp ) ) );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTEngineUds, startDiagnosticRequest_DSC_0x03_WithMeasuring )
{
   MockEngineManager* engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, engineManager_p );
   std::vector<uint8_t>              buffer { 0x10U, 0x03U };
   std::shared_ptr<ukernel::Message> message_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   //Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .WillRepeatedly( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } );

   EXPECT_CALL( *m_mockEngineUds_p, handleMessage( _ ) )
   .Times( 1 )
   .WillOnce( []( std::shared_ptr<dia::ukernel::Message> msg ) -> tDiaResult
         {
            EXPECT_NE( nullptr, msg.get() );

            return DIA_E_NOT_AVAILABLE;
         } );

   EXPECT_CALL( *m_mockEngineUds_p, vEmit( testing::Matcher<dia::ukernel::Event*>( _ ) ) )
   .Times( 1 )
   .WillOnce( []( dia::ukernel::Event* event ) -> void
         {
            //free resource
            delete event;
            event = nullptr;
         } );

   // call to be tested method with Meterpoint active
   bool measuringActive { ukernel::Profiler::isActivated() };

   if( measuringActive )
   {
      ukernel::Profiler::deactivate();
   }
   else
   {
      ukernel::Profiler::activate();
   }

   EXPECT_EQ( DIA_E_NOT_AVAILABLE, m_mockEngineUds_p->startDiagnosticRequest( std::move( message_sp ) ) );

   // set to original values
   if( measuringActive )
   {
      ukernel::Profiler::activate();
   }
   else
   {
      ukernel::Profiler::deactivate();
   }
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vEmit
///
/// Expected result:
///    Verify that the vEmit validates the event parameter.
TEST_F( dia_UTEngineUds, vEmit_invalidEventParam )
{
   MockEngineManager* engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, engineManager_p );

   EXPECT_CALL( *engineManager_p, postEvent( _ ) )
   .Times( 0 );

   // call to be tested method
   m_mockEngineUds_p->mock_call_nonmock_vEmit( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vEmit
///
/// Expected result:
///    Verify that the vEmit is correctly performed.
TEST_F( dia_UTEngineUds, vEmit_validEvent )
{
   MockEngineManager* engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   std::shared_ptr<ukernel::Message> message_sp { std::make_shared<ukernel::Message>() };

   ASSERT_NE( nullptr, message_sp );

   message_sp->setPropertyUInt64( "TesterAddress", static_cast<uint64_t>( 100U ) );

   auto msgBufferUDS_p { new MessageBufferUDS( message_sp ) };

   auto* event1_p { new EventReqRx( msgBufferUDS_p ) };
   auto* event2_p { new ukernel::EventIdle() };

   ASSERT_NE( nullptr, engineManager_p );

   //Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .WillRepeatedly( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } );

   EXPECT_CALL( *engineManager_p, postEvent( _, _ ) )
   .Times( 2 )
   .WillOnce( [](uint16_t testerAddress, std::shared_ptr<ukernel::Event> event_sp ) -> tDiaResult
         {
            EXPECT_EQ( 100U, testerAddress );
            EXPECT_NE( nullptr, event_sp.get() );

            return DIA_SUCCESS;
         } )
   .WillOnce( [](uint16_t testerAddress, std::shared_ptr<ukernel::Event> event_sp ) -> tDiaResult
         {
            EXPECT_EQ( 0U, testerAddress );
            EXPECT_NE( nullptr, event_sp.get() );

            return DIA_SUCCESS;
         } );

   // call to be tested method
   m_mockEngineUds_p->mock_call_nonmock_vEmit( event1_p );
   m_mockEngineUds_p->mock_call_nonmock_vEmit( event2_p );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test onDiagnosisResponse
///
/// Expected result:
///    Verify that the onDiagnosisResponse is correctly performed.
TEST_F( dia_UTEngineUds, onDiagnosisResponse_invalidMsgBufferParam )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );

   // call to be tested method
   mockEngineUds_sp->onDiagnosisResponse( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test onDiagnosisResponse
///
/// Expected result:
///    Verify that the onDiagnosisResponse is correctly performed.
TEST_F( dia_UTEngineUds, onDiagnosisResponse_DiagSessionUds_is_nullptr )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   const uint8_t     Buffer[2U] { 0x10U, 0x03U };
   MessageBufferUDS* msg_p { new MessageBufferUDS( &Buffer[0], uint16_t( sizeof Buffer ), nullptr ) };

   // call to be tested method
   mockEngineUds_sp->onDiagnosisResponse( msg_p );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test onDiagnosisResponse when ConversationManager is nullptr.
///
/// Expected result:
///    Increase Coverage.
TEST_F( dia_UTEngineUds, onDiagnosisResponse_ConversationManager_Nullptr )
{
   MockEngineManager*                    engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };
   MockUDDDriver                         commChannel {};
   dia_MockSessionController             mockSessionController { *m_mockEngineServer_p };
   dia_MockSession                       mockSession { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, *static_cast<EngineServer*>( m_mockEngineServer_p ), {} };
   std::shared_ptr<dia_MockEngineUds>    mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };
   std::shared_ptr<ukernel::ByteBuffer>  byteBuffer_sp { std::make_shared<ukernel::ByteBuffer>( std::vector<uint8_t>{ 0x50U, 0x01U } ) };
   std::shared_ptr<ukernel::Message>     message_sp { std::make_shared<ukernel::Message>( std::move( byteBuffer_sp ) ) };
   std::unique_ptr<MockMessageBufferUDS> mockDiagMsgBuffer_up { std::make_unique<MockMessageBufferUDS>( message_sp ) };

   message_sp->setPropertyUInt64( "TesterAddress", 0x78U );

   m_mockEngineUds_p->setCommunicationChannel( &commChannel );
   message_sp->setInternal( true );

   // Mock the queryEngineUdsServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineUdsServer( _, _ ) )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineUds** outEngineUdsServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineUdsServer_pp )
            {
               m_mockEngineUds_p->setConversationManager( nullptr );
               *outEngineUdsServer_pp = m_mockEngineUds_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   // Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .WillOnce( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            // This is called from the CommunicationManager's destructor
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineServer_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } )
   .WillOnce( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            // This is called from the CommunicationManager's destructor
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } );

   EXPECT_CALL( *m_mockEngineServer_p, getSessionController() )
   .WillRepeatedly( Return( &mockSessionController ) );

   EXPECT_CALL( mockSessionController, querySession( _, _ ) )
   .WillOnce( [&mockSession]( Session** ppSession, uint8_t /*sessionID*/ ) -> tDiaResult
         {
            *ppSession = &mockSession;

            return DIA_SUCCESS;
         } );

   EXPECT_CALL( commChannel, sendAsync( testing::Matcher<dia::UID>( testing::_ ), testing::Matcher<std::shared_ptr<ukernel::Message>>( testing::_ ), testing::Matcher<dia::udd::udd_IDriver::CbFuncAck>( testing::_ ) ) )
   .WillOnce( Return( DIA_SUCCESS ) );

   mockEngineUds_sp->onDiagnosisResponse( mockDiagMsgBuffer_up.get() );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTEngineUds, onDiagnosisResponse_ConversationManager_Nullptr_InvalidSessionId )
{
   MockEngineManager*                    engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };
   MockUDDDriver                         commChannel {};
   dia_MockSessionController             mockSessionController { *m_mockEngineServer_p };
   dia_MockSession                       mockSession { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, *static_cast<EngineServer*>( m_mockEngineServer_p ), {} };
   std::shared_ptr<dia_MockEngineUds>    mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };
   std::shared_ptr<ukernel::ByteBuffer>  byteBuffer_sp { std::make_shared<ukernel::ByteBuffer>( std::vector<uint8_t>{ 0x50U, 0x08U } ) };
   std::shared_ptr<ukernel::Message>     message_sp { std::make_shared<ukernel::Message>( std::move( byteBuffer_sp ) ) };
   std::unique_ptr<MockMessageBufferUDS> mockDiagMsgBuffer_up { std::make_unique<MockMessageBufferUDS>( message_sp ) };

   message_sp->setPropertyUInt64( "TesterAddress", 0x78U );

   m_mockEngineUds_p->setCommunicationChannel( &commChannel );
   message_sp->setInternal( true );

   // Mock the queryEngineUdsServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineUdsServer( _, _ ) )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineUds** outEngineUdsServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineUdsServer_pp )
            {
               m_mockEngineUds_p->setConversationManager( nullptr );
               *outEngineUdsServer_pp = m_mockEngineUds_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   // Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .WillOnce( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            // This is called from the CommunicationManager's destructor
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineServer_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } )
   .WillOnce( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            // This is called from the CommunicationManager's destructor
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } );

   EXPECT_CALL( *m_mockEngineServer_p, getSessionController() )
   .WillRepeatedly( Return( nullptr ) );

   EXPECT_CALL( commChannel, sendAsync( testing::Matcher<dia::UID>( testing::_ ), testing::Matcher<std::shared_ptr<ukernel::Message>>( testing::_ ), testing::Matcher<dia::udd::udd_IDriver::CbFuncAck>( testing::_ ) ) )
   .WillOnce( Return( DIA_SUCCESS ) );

   mockEngineUds_sp->onDiagnosisResponse( mockDiagMsgBuffer_up.get() );
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTEngineUds, onDiagnosisResponse_ShortMessage_ConversationManager_Nullptr )
{
   MockEngineManager*                    engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };
   MockUDDDriver                         commChannel {};
   dia_MockSessionController             mockSessionController { *m_mockEngineServer_p };
   dia_MockSession                       mockSession { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, *static_cast<EngineServer*>( m_mockEngineServer_p ), {} };
   std::shared_ptr<dia_MockEngineUds>    mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };
   std::shared_ptr<ukernel::ByteBuffer>  byteBuffer_sp { std::make_shared<ukernel::ByteBuffer>( std::vector<uint8_t>{ 0x50U } ) };
   std::shared_ptr<ukernel::Message>     message_sp { std::make_shared<ukernel::Message>( std::move( byteBuffer_sp ) ) };
   std::unique_ptr<MockMessageBufferUDS> mockDiagMsgBuffer_up { std::make_unique<MockMessageBufferUDS>( message_sp ) };

   message_sp->setPropertyUInt64( "TesterAddress", 0x78U );

   m_mockEngineUds_p->setCommunicationChannel( nullptr );
   message_sp->setInternal( true );

   // Mock the queryEngineUdsServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineUdsServer( _, _ ) )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineUds** outEngineUdsServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineUdsServer_pp )
            {
               m_mockEngineUds_p->setConversationManager( nullptr );
               *outEngineUdsServer_pp = m_mockEngineUds_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   // Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .WillOnce( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            // This is called from the CommunicationManager's destructor
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineServer_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   EXPECT_CALL( *m_mockEngineServer_p, getSessionController() )
   .WillRepeatedly( Return( &mockSessionController ) );

   EXPECT_CALL( commChannel, sendAsync( testing::Matcher<dia::UID>( testing::_ ), testing::Matcher<std::shared_ptr<ukernel::Message>>( testing::_ ), testing::Matcher<dia::udd::udd_IDriver::CbFuncAck>( testing::_ ) ) )
   .Times( 0 );

   mockEngineUds_sp->onDiagnosisResponse( mockDiagMsgBuffer_up.get() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test onDiagnosisResponse
///
/// Expected result:
///    Verify that the onDiagnosisResponse is correctly performed.
TEST_F( dia_UTEngineUds, onDiagnosisResponse_callback )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   const uint8_t         byteBuffer[2] { 0x10, 0x03 };
   MockMessageBufferUDS* msg_p { new MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, msg_p );

   udd::MockCommChannel* testChannelObj_p { nullptr };

   testChannelObj_p = new udd::MockCommChannel();
   ASSERT_NE( nullptr, testChannelObj_p );

   mockEngineUds_sp->setCommunicationChannel( testChannelObj_p );

   // check callback forwarded to sendAsync() at fakesendAsync()
   EXPECT_CALL( *testChannelObj_p, sendAsync( _, An<std::shared_ptr<ukernel::Message>>(), An<CbFuncAck>() ) ).WillRepeatedly( Invoke( this, &dia_UTEngineUds::fakesendAsync ) );

   // call to be tested method
   mockEngineUds_sp->onDiagnosisResponse( msg_p );


   delete testChannelObj_p;
   testChannelObj_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test onDiagnosisResponse when getConversation returns nullptr.
///
/// Expected result:
///    Increase Coverage.
TEST_F( dia_UTEngineUds, onDiagnosisResponse_Conversation_Nullptr )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   MockEngineManager* engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, engineManager_p );
   MockUDDDriver             commChannel {};
   dia_MockSessionController mockSessionController { *m_mockEngineServer_p };
   dia_MockSession           mockSession { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, *static_cast<EngineServer*>( m_mockEngineServer_p ), {} };
   SessionTimingParameter    sessionTimingParams { 3U, 3U, 3U, 3U };

   mockSession.mSessionTimingParameter = sessionTimingParams;
   ASSERT_EQ( 0U, mockSession.mSessionTimingParameter.getP2ValueReducedByThreshold() );
   ASSERT_EQ( 0U, mockSession.mSessionTimingParameter.getP2ExtValueReducedByThreshold() );

   // Mock the queryEngineUdsServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineUdsServer( _, _ ) )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineUds** outEngineUdsServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineUdsServer_pp )
            {
               *outEngineUdsServer_pp = m_mockEngineUds_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   // Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .WillOnce( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            // This is called from the CommunicationManager's destructor
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineServer_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } )
   .WillOnce( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            // This is called from the CommunicationManager's destructor
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } );

   m_mockEngineUds_p->setConversationManager( std::static_pointer_cast<ConversationManager>( std::make_shared<MockConversationManager>() ) );
   std::shared_ptr<MockConversationManager> mockConversationManager_sp { std::static_pointer_cast<MockConversationManager>( m_mockEngineUds_p->getConversationManager() ) };
   std::shared_ptr<MockConversation>        mockConversation_sp { std::make_shared<MockConversation>() };
   std::shared_ptr<ukernel::ByteBuffer>     byteBuffer_sp { std::make_shared<ukernel::ByteBuffer>( std::vector<uint8_t>{ 0x50U, 0x01U } ) };
   std::shared_ptr<ukernel::Message>        message_sp { std::make_shared<ukernel::Message>( std::move( byteBuffer_sp ) ) };

   message_sp->setPropertyUInt64( "TesterAddress", 0x767U );
   std::unique_ptr<MockMessageBufferUDS> mockDiagMsgBuffer_up { std::make_unique<MockMessageBufferUDS>( message_sp ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_up );
   ASSERT_NE( nullptr, mockConversationManager_sp );
   ASSERT_NE( nullptr, mockDiagMsgBuffer_up->getMessage().get() );
   ASSERT_NE( nullptr, mockConversation_sp );

   mockConversation_sp->mock_setTesterAddress( 0x78U );
   ASSERT_EQ( 0x78U, mockConversation_sp->mock_getTesterAddress() );

   mockConversation_sp->mock_setActivityStatus( false );

   mockConversationManager_sp->mock_setConversation( mockConversation_sp );

   mockConversationManager_sp->mock_setNonDefaultSession( true );

   m_mockEngineUds_p->setCommunicationChannel( &commChannel );
   message_sp->setInternal( true );

   EXPECT_CALL( *m_mockEngineServer_p, getSessionController() )
   .WillRepeatedly( Return( &mockSessionController ) );

   EXPECT_CALL( mockSessionController, querySession( _, _ ) )
   .WillOnce( [&mockSession]( Session** ppSession, uint8_t /*sessionID*/ ) -> tDiaResult
         {
            *ppSession = &mockSession;

            return DIA_SUCCESS;
         } );

   EXPECT_CALL( commChannel, sendAsync( testing::Matcher<dia::UID>( testing::_ ), testing::Matcher<std::shared_ptr<ukernel::Message>>( testing::_ ), testing::Matcher<dia::udd::udd_IDriver::CbFuncAck>( testing::_ ) ) )
   .WillOnce( Return( DIA_SUCCESS ) );

   // call to be tested method
   mockEngineUds_sp->onDiagnosisResponse( mockDiagMsgBuffer_up.get() );

   ASSERT_EQ( 44U, mockConversation_sp->m_p2ValueReducedByThresholdUpdate );
   ASSERT_EQ( 4555U, mockConversation_sp->m_p2ExtValueReducedByThresholdUpdate );
   EXPECT_FALSE( mockConversation_sp->m_needToUpdateP2Timing );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test onDiagnosisResponse
///
/// Expected result:
///    Verify that the onDiagnosisResponse is correctly performed.
TEST_F( dia_UTEngineUds, onDiagnosisResponse )
{
   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   MockEngineManager* engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   ASSERT_NE( nullptr, engineManager_p );
   MockUDDDriver             commChannel {};
   dia_MockSessionController mockSessionController { *m_mockEngineServer_p };
   dia_MockSession           mockSession { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, *static_cast<EngineServer*>( m_mockEngineServer_p ), {} };
   SessionTimingParameter    sessionTimingParams { 3U, 3U, 3U, 3U };

   mockSession.mSessionTimingParameter = sessionTimingParams;
   ASSERT_EQ( 0U, mockSession.mSessionTimingParameter.getP2ValueReducedByThreshold() );
   ASSERT_EQ( 0U, mockSession.mSessionTimingParameter.getP2ExtValueReducedByThreshold() );

   //Mock the queryEngineUdsServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineUds** outEngineUdsServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineUdsServer_pp )
            {
               *outEngineUdsServer_pp = m_mockEngineUds_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   //Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .Times( 3 )
   .WillOnce( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            //This is called from the CommunicationManager's destructor
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineServer_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } )
   .WillOnce( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            //This is called from the CommunicationManager's destructor
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } );

   m_mockEngineUds_p->setConversationManager( std::static_pointer_cast<ConversationManager>( std::make_shared<MockConversationManager>() ) );
   std::shared_ptr<MockConversationManager> mockConversationManager_sp = { std::static_pointer_cast<MockConversationManager>( m_mockEngineUds_p->getConversationManager() ) };
   std::shared_ptr<MockConversation>        mockConversation_sp { std::make_shared<MockConversation>() };
   std::shared_ptr<ukernel::ByteBuffer>     byteBuffer_sp = { std::make_shared<ukernel::ByteBuffer>( std::vector<uint8_t>{ 0x50U, 0x01U } ) };
   std::shared_ptr<ukernel::Message>        message_sp    = { std::make_shared<ukernel::Message>( std::move( byteBuffer_sp ) ) };

   message_sp->setPropertyUInt64( "TesterAddress", 0x78U );
   std::unique_ptr<MockMessageBufferUDS> mockDiagMsgBuffer_up = { std::make_unique<MockMessageBufferUDS>( message_sp ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_up );
   ASSERT_NE( nullptr, mockConversationManager_sp );
   ASSERT_NE( nullptr, mockDiagMsgBuffer_up->getMessage().get() );
   ASSERT_NE( nullptr, mockConversation_sp );

   mockConversation_sp->mock_setTesterAddress( 0x78U );
   ASSERT_EQ( 0x78U, mockConversation_sp->mock_getTesterAddress() );

   mockConversationManager_sp->mock_setConversation( mockConversation_sp );

   m_mockEngineUds_p->setCommunicationChannel( &commChannel );
   message_sp->setInternal( true );

//    EXPECT_CALL( *mockDiagMsgBuffer_up, needToSuppressResponse() )
//       .Times(1)
//       .WillOnce( Return( true ) );

   EXPECT_CALL( *m_mockEngineServer_p, getSessionController() )
   .Times( 2 )
   .WillRepeatedly( Return( &mockSessionController ) );

   EXPECT_CALL( mockSessionController, querySession( _, _ ) )
   .Times( 1 )
   .WillOnce( [&mockSession]( Session** ppSession, uint8_t /*sessionID*/ ) -> tDiaResult
         {
            *ppSession = &mockSession;

            return DIA_SUCCESS;
         } );

   EXPECT_CALL( commChannel, sendAsync( testing::Matcher<dia::UID>( testing::_ ), testing::Matcher<std::shared_ptr<ukernel::Message>>( testing::_ ), testing::Matcher<dia::udd::udd_IDriver::CbFuncAck>( testing::_ ) ) )
   .Times( 1 )
   .WillOnce( Return( DIA_SUCCESS ) );

   // call to be tested method
   mockEngineUds_sp->onDiagnosisResponse( mockDiagMsgBuffer_up.get() );

   ASSERT_EQ( 0U, mockConversation_sp->m_p2ValueReducedByThresholdUpdate );
   ASSERT_EQ( 0U, mockConversation_sp->m_p2ExtValueReducedByThresholdUpdate );
   ASSERT_EQ( true, mockConversation_sp->m_needToUpdateP2Timing );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test onDiagnosisResponse
///
/// Expected result:
///    Verify that the onDiagnosisResponse is correctly performed.
TEST_F( dia_UTEngineUds, onDiagnosisResponse_nullMessage )
{
   auto               mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };
   MockEngineManager* engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };
   MockUDDDriver      commChannel {};

   ASSERT_NE( nullptr, mockEngineUds_sp );
   ASSERT_NE( nullptr, engineManager_p );

   //Mock the queryEngineUdsServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineUds** outEngineUdsServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineUdsServer_pp )
            {
               *outEngineUdsServer_pp = m_mockEngineUds_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   std::unique_ptr<MockMessageBufferUDS> mockDiagMsgBuffer_up = { std::make_unique<MockMessageBufferUDS>( nullptr ) };

   m_mockEngineUds_p->setCommunicationChannel( &commChannel );

   // check that sendAsync will NOT be called
   EXPECT_CALL( commChannel, sendAsync( testing::Matcher<dia::UID>( testing::_ ), testing::Matcher<std::shared_ptr<ukernel::Message>>( testing::_ ), testing::Matcher<dia::udd::udd_IDriver::CbFuncAck>( testing::_ ) ) )
   .Times( 0 );

   // call to be tested method
   mockEngineUds_sp->onDiagnosisResponse( mockDiagMsgBuffer_up.get() );
}

// ----------------------------------------------------------------------------
///    Test onDiagnosisResponse_noCommChannel
///
/// Expected result:
///    Verify that the onDiagnosisResponse is correctly performed.
TEST_F( dia_UTEngineUds, onDiagnosisResponse_noCommChannel )
{
   auto                      mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };
   MockEngineManager*        engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };
   dia_MockSessionController mockSessionController { *m_mockEngineServer_p };
   dia_MockSession           mockSession { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, *static_cast<EngineServer*>( m_mockEngineServer_p ), {} };

   ASSERT_NE( nullptr, mockEngineUds_sp );
   ASSERT_NE( nullptr, engineManager_p );

   //Mock the queryEngineUdsServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineUds** outEngineUdsServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineUdsServer_pp )
            {
               *outEngineUdsServer_pp = m_mockEngineUds_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   //Mock the queryEngineServer method on the EngineManager
   EXPECT_CALL( *engineManager_p, queryEngineServer( _, _ ) )
   .Times( 3 )
   .WillOnce( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            //This is called from the CommunicationManager's destructor
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } )
   .WillOnce( [this]( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineServer_p;

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } )
   .WillOnce( []( dia::UID /*inEngineId*/, EngineServer** outEngineServer_pp ) -> tDiaResult
         {
            //This is called from the CommunicationManager's destructor
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = nullptr;
            }

            return DIA_FAILED;
         } );

   m_mockEngineUds_p->setConversationManager( std::static_pointer_cast<ConversationManager>( std::make_shared<MockConversationManager>() ) );
   std::shared_ptr<MockConversationManager> mockConversationManager_sp = { std::static_pointer_cast<MockConversationManager>( m_mockEngineUds_p->getConversationManager() ) };
   std::shared_ptr<ukernel::ByteBuffer>     byteBuffer_sp              = { std::make_shared<ukernel::ByteBuffer>( std::vector<uint8_t>{ 0x50U, 0x01U } ) };
   std::shared_ptr<ukernel::Message>        message_sp                 = { std::make_shared<ukernel::Message>( std::move( byteBuffer_sp ) ) };
   std::unique_ptr<MockMessageBufferUDS>    mockDiagMsgBuffer_up       = { std::make_unique<MockMessageBufferUDS>( message_sp ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_up );
   ASSERT_NE( nullptr, mockConversationManager_sp );
   ASSERT_NE( nullptr, mockDiagMsgBuffer_up->getMessage().get() );

//    EXPECT_CALL( *mockDiagMsgBuffer_up, needToSuppressResponse() )
//       .Times(0);

   EXPECT_CALL( *m_mockEngineServer_p, getSessionController() )
   .Times( 2 )
   .WillRepeatedly( Return( &mockSessionController ) );

   EXPECT_CALL( mockSessionController, querySession( _, _ ) )
   .Times( 1 )
   .WillOnce( [&mockSession]( Session** ppSession, uint8_t /*sessionID*/ ) -> tDiaResult
         {
            *ppSession = &mockSession;

            return DIA_SUCCESS;
         } );

   // call to be tested method
   mockEngineUds_sp->onDiagnosisResponse( mockDiagMsgBuffer_up.get() );
}

/// Description:
///    Call setup method twice.
///
/// Expected result:
///    returns also DIA_SUCCESS when setup is called 2nd time
TEST_F( dia_UTEngineUds, setup_twice_failed )
{
   setupTestObj();
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->EngineServer::setup() );
   tearDownTestObj();
}

/// Description:
///    test isSessionSupported true
///
/// Expected result:
///    returns true
TEST_F( dia_UTEngineUds, isSessionSupported_true )
{
   setupTestObj();
   EXPECT_TRUE( m_testObj_sp->isSessionSupported( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT ) );
   tearDownTestObj();
}

/// Description:
///    test isSessionSupported false
///
/// Expected result:
///    returns false
TEST_F( dia_UTEngineUds, isSessionSupported_false )
{
   setupTestObj();
   EXPECT_FALSE( m_testObj_sp->isSessionSupported( defsUds::DIA_C_U8_UDS_SESSION_RBCM_PRODUCTION ) );
   tearDownTestObj();
}

/// Description:
///    test setSession ok
///
/// Expected result:
///    returns DIA_SUCCESS
TEST_F( dia_UTEngineUds, setSession_ok )
{
   setupTestObj();
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->setSession( defsUds::DIA_C_U8_UDS_SESSION_EXTENDED ) );
   tearDownTestObj();
}

/// Description:
///    test setSession failed
///
/// Expected result:
///    returns DIA_FAILED
TEST_F( dia_UTEngineUds, setSession_failed )
{
   setupTestObj();
   EXPECT_EQ( DIA_FAILED, m_testObj_sp->setSession( defsUds::DIA_C_U8_UDS_SESSION_RBCM_PRODUCTION ) );
   tearDownTestObj();
}

/// Description:
///    test getActiveSession
///
/// Expected result:
///    returns non nullptr
TEST_F( dia_UTEngineUds, getActiveSession )
{
   setupTestObj();
   Session* activeSession = m_testObj_sp->getActiveSession();

   EXPECT_NE( nullptr, activeSession );
   EXPECT_EQ( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, activeSession->getID() );
   tearDownTestObj();
}

/// Description:
///    test querySession
///
/// Expected result:
///    returns non nullptr
TEST_F( dia_UTEngineUds, querySession )
{
   setupTestObj();
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->setSession( defsUds::DIA_C_U8_UDS_SESSION_EXTENDED ) );
   Session* pActiveSession = m_testObj_sp->getActiveSession();

   Session* pQuerySession { nullptr };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->querySession( &pQuerySession, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED ) );
   ASSERT_NE( nullptr, pQuerySession );
   EXPECT_EQ( pActiveSession, pQuerySession );

   tearDownTestObj();
}

TEST_F( dia_UTEngineUds, querySession_sessionMgr_nullptr )
{
   EXPECT_EQ( DIA_FAILED, m_testObj_sp->setSession( defsUds::DIA_C_U8_UDS_SESSION_EXTENDED ) );
   EXPECT_FALSE( m_testObj_sp->isSessionSupported( defsUds::DIA_C_U8_UDS_SESSION_EXTENDED ) );
   EXPECT_EQ( nullptr, m_testObj_sp->getActiveSession() );

   Session* pQuerySession { nullptr };

   EXPECT_EQ( DIA_FAILED, m_testObj_sp->querySession( &pQuerySession, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED ) );
   ASSERT_EQ( nullptr, pQuerySession );

   tearDownTestObj();
}

TEST_F( dia_UTEngineUds, bAddServiceHandler )
{
   setupTestObj();
   ServiceHandler* handler_p { new dia_MockDiagnosticSessionControlServiceHandler() };
   uint16_t        argc { 0U };
   tArgsType       argv[] {};

   EXPECT_EQ( DIA_FAILED, m_testObj_sp->bAddServiceHandler( handler_p, argc, argv ) );

   tearDownTestObj();
}

/// Description:
///    Test isServer
///
/// Expected result:
///    returns true
TEST_F( dia_UTEngineUds, isServer )
{
   EXPECT_TRUE( m_testObj_sp->isServer() );
}

/// Description:
///    Test getSessionController without setup
///
/// Expected result:
///    returns nullptr
TEST_F( dia_UTEngineUds, getSessionController_nullptr )
{
   EXPECT_EQ( nullptr, m_testObj_sp->getSessionController() );
}

/// Description:
///    Verify that bAddServiceHandler (ServiceHandler*) fails when pHandler is a nullptr
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTEngineUds, bAddServiceHandlerArgsServiceHandlerFailNullptr )
{
   ServiceHandler* pServiceHandler { nullptr };

   EXPECT_EQ( DIA_FAILED, m_testObj_sp->bAddServiceHandler( pServiceHandler ) );
}

/// Description:
///    Verify that bAddServiceHandler (ServiceHandler*) fails when SessionController.bAddServiceHandler fails.
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTEngineUds, bAddServiceHandlerArgsServiceHandlerFail )
{
   setupTestObj();
   ServiceHandler* pServiceHandler = new ServiceHandler( "Testhandler" );

   EXPECT_EQ( DIA_FAILED, m_testObj_sp->bAddServiceHandler( pServiceHandler ) );
   tearDownTestObj();
}

/// Description:
///    Verify that bAddServiceHandler (ServiceHandler*, uint16_t, tArgsType[]) fails when pHandler is a nullptr
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTEngineUds, bAddServiceHandlerArgsServiceHandlerAndUint16AndTArgsTypeArrayFailNullptr )
{
   ServiceHandler*        pServiceHandler { nullptr };
   uint16_t               argc { 1U };
   std::vector<tArgsType> argv { 0U };

   EXPECT_EQ( DIA_FAILED, m_testObj_sp->bAddServiceHandler( pServiceHandler, argc, argv.data() ) );
}

/// Description:
///    Verify that bAddServiceHandler (ServiceHandler*, uint16_t, uint8_t[]) fails when pHandler is a nullptr
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTEngineUds, bAddServiceHandlerArgsServiceHandlerAndUint16AndUint8ArrayFailNullptr )
{
   ServiceHandler*      pServiceHandler { nullptr };
   uint16_t             numSessions { 1U };
   std::vector<uint8_t> sessions { 0U };

   EXPECT_EQ( DIA_FAILED, m_testObj_sp->bAddServiceHandler( pServiceHandler, numSessions, sessions.data() ) );
}

/// Description:
///    Verify that bAddServiceHandler (ServiceHandler*, uint16_t, uint8_t[]) fails when SessionController.bAddServiceHandler fails
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTEngineUds, bAddServiceHandlerArgsServiceHandlerAndUint16AndUint8ArrayFail )
{
   setupTestObj();
   ServiceHandler*      pServiceHandler { new ServiceHandler( "Testhandler" ) };
   uint16_t             numSessions { 1U };
   std::vector<uint8_t> sessions { 0U };

   EXPECT_EQ( DIA_FAILED, m_testObj_sp->bAddServiceHandler( pServiceHandler, numSessions, sessions.data() ) );

   tearDownTestObj();
}

/// Description:
///    Verify that bAddServiceHandler (ServiceHandler*, uint16_tt, uint8_t[], uint16_t, tArgsType[]) fails when pHandler is a nullptr
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTEngineUds, bAddServiceHandlerArgsServiceHandlerAndUint16AndUint8ArrayAndUint16AndTArgsTypeArrayFailNullptr )
{
   ServiceHandler*        pServiceHandler { nullptr };
   uint16_t               numSessions { 1U };
   std::vector<uint8_t>   sessions { 0U };
   uint16_t               argc { 1U };
   std::vector<tArgsType> argv { 0U };

   EXPECT_EQ( DIA_FAILED, m_testObj_sp->bAddServiceHandler( pServiceHandler, numSessions, sessions.data(), argc, argv.data() ) );
}

/// Description:
///    Verify that bAddServiceHandler (ServiceHandler*, uint16_tt, uint8_t[], uint16_t, tArgsType[]) fails SessionController.bAddServiceHandler fails
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( dia_UTEngineUds, bAddServiceHandlerArgsServiceHandlerAndUint16AndUint8ArrayAndUint16AndTArgsTypeArrayFail )
{
   setupTestObj();
   ServiceHandler*        pServiceHandler { new ServiceHandler( "Testhandler" ) };
   uint16_t               numSessions { 1U };
   std::vector<uint8_t>   sessions { 0U };
   uint16_t               argc { 1U };
   std::vector<tArgsType> argv { 0U };

   EXPECT_EQ( DIA_FAILED, m_testObj_sp->bAddServiceHandler( pServiceHandler, numSessions, sessions.data(), argc, argv.data() ) );

   tearDownTestObj();
}

// ----------------------------------------------------------------------------

/// Description:
///    Test execution of restartTimerWaitConfAndQuit success
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( dia_UTEngineUds, restartTimerWaitConfAndQuit )
{
   dia_TestEngineUds testObj( "UT", m_mockEngineServerConfiguration );

   EXPECT_EQ( DIA_SUCCESS, testObj.restartTimerWaitConfAndQuit() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test execution of restartTimerValidationAndConfirmation success
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( dia_UTEngineUds, restartTimerValidationAndConfirmation )
{
   dia_TestEngineUds testObj( "UT", m_mockEngineServerConfiguration );

   EXPECT_EQ( DIA_SUCCESS, testObj.restartTimerValidationAndConfirmation() );
}

// ----------------------------------------------------------------------------

// This UT tests getConversationSession if m_conversationManager_sp is nullptr
TEST_F( dia_UTEngineUds, vOnSessionChanged_conversationManager_is_nullptr )
{
   dia_TestEngineUds testObj( "UT", m_mockEngineServerConfiguration );

   testObj.setConversationManagerToNullptr();
   EXPECT_EQ( nullptr, testObj.getConversationSession() );
}

// ----------------------------------------------------------------------------

// This UT tests functions where EngineManager is nullptr
TEST_F( dia_UTEngineUds, setDefaultSession_engineManager_is_nullptr )
{
   releaseInstanceOfEngineManager();

   bool returnNullptrOnGetInstanceGeneric { MockEngineManager::s_settings.m_preventSingletonCreation };
   bool useMockSingleton { MockEngineManager::s_settings.m_useMockSingleton };

   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   MockEngineManager::s_settings.m_useMockSingleton         = true;

   MockEngineManager* mockEngineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   EXPECT_EQ( nullptr, mockEngineManager_p );

   dia_TestEngineUds testObj( "UT", m_mockEngineServerConfiguration );

   EXPECT_TRUE( testObj.setDefaultSession( 0U, 0U ) );

   // cleanup
   releaseInstanceOfEngineManager();
   MockEngineManager::s_settings.m_preventSingletonCreation = returnNullptrOnGetInstanceGeneric;
   MockEngineManager::s_settings.m_useMockSingleton         = useMockSingleton;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTEngineUds, vLookupSrvcHandler_engineManager_is_nullptr )
{
   releaseInstanceOfEngineManager();

   bool returnNullptrOnGetInstanceGeneric { MockEngineManager::s_settings.m_preventSingletonCreation };
   bool useMockSingleton { MockEngineManager::s_settings.m_useMockSingleton };

   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   MockEngineManager::s_settings.m_useMockSingleton         = true;

   MockEngineManager* mockEngineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   EXPECT_EQ( nullptr, mockEngineManager_p );

   dia_TestEngineUds testObj( "UT", m_mockEngineServerConfiguration );

   testObj.vLookupSrvcHandler();

   // cleanup
   releaseInstanceOfEngineManager();
   MockEngineManager::s_settings.m_preventSingletonCreation = returnNullptrOnGetInstanceGeneric;
   MockEngineManager::s_settings.m_useMockSingleton         = useMockSingleton;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTEngineUds, vEmit_validEvent_engineManager_is_nullptr )
{
   releaseInstanceOfEngineManager();

   bool returnNullptrOnGetInstanceGeneric { MockEngineManager::s_settings.m_preventSingletonCreation };
   bool useMockSingleton { MockEngineManager::s_settings.m_useMockSingleton };

   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   MockEngineManager::s_settings.m_useMockSingleton         = true;

   MockEngineManager* engineManager_p { static_cast<MockEngineManager*>( getInstanceOfEngineManager() ) };

   std::shared_ptr<ukernel::Message> message_sp { std::make_shared<ukernel::Message>() };

   ASSERT_NE( nullptr, message_sp );

   message_sp->setPropertyUInt64( "TesterAddress", static_cast<uint64_t>( 100U ) );

   auto msgBufferUDS_p { new MessageBufferUDS( message_sp ) };

   auto* event1_p { new EventReqRx( msgBufferUDS_p ) };
   auto* event2_p { new ukernel::EventIdle() };

   ASSERT_EQ( nullptr, engineManager_p );

   // call to be tested method
   m_mockEngineUds_p->mock_call_nonmock_vEmit( event1_p );
   m_mockEngineUds_p->mock_call_nonmock_vEmit( event2_p );

   // cleanup
   releaseInstanceOfEngineManager();
   MockEngineManager::s_settings.m_preventSingletonCreation = returnNullptrOnGetInstanceGeneric;
   MockEngineManager::s_settings.m_useMockSingleton         = useMockSingleton;

   delete event1_p;
   event1_p = nullptr;
   delete event2_p;
   event2_p = nullptr;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTEngineUds, vNullResponse_engineManager_is_nullptr )
{
   releaseInstanceOfEngineManager();

   bool returnNullptrOnGetInstanceGeneric { MockEngineManager::s_settings.m_preventSingletonCreation };
   bool useMockSingleton { MockEngineManager::s_settings.m_useMockSingleton };

   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   MockEngineManager::s_settings.m_useMockSingleton         = true;

   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   // call to be tested method
   mockEngineUds_sp->mock_call_nonmock_vNullResponse( nullptr );

   // cleanup
   releaseInstanceOfEngineManager();
   MockEngineManager::s_settings.m_preventSingletonCreation = returnNullptrOnGetInstanceGeneric;
   MockEngineManager::s_settings.m_useMockSingleton         = useMockSingleton;
}

// ----------------------------------------------------------------------------

TEST_F( dia_UTEngineUds, onDiagnosisResponse_callback_engineManager_is_nullptr )
{
   releaseInstanceOfEngineManager();

   bool returnNullptrOnGetInstanceGeneric { MockEngineManager::s_settings.m_preventSingletonCreation };
   bool useMockSingleton { MockEngineManager::s_settings.m_useMockSingleton };

   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   MockEngineManager::s_settings.m_useMockSingleton         = true;

   auto mockEngineUds_sp { std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration ) };

   const uint8_t         byteBuffer[2] { 0x10, 0x03 };
   MockMessageBufferUDS* msg_p { new MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, msg_p );

   // call to be tested method
   mockEngineUds_sp->onDiagnosisResponse( msg_p );

   // cleanup
   releaseInstanceOfEngineManager();
   MockEngineManager::s_settings.m_preventSingletonCreation = returnNullptrOnGetInstanceGeneric;
   MockEngineManager::s_settings.m_useMockSingleton         = useMockSingleton;

   delete msg_p;
   msg_p = nullptr;
}

// ----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
