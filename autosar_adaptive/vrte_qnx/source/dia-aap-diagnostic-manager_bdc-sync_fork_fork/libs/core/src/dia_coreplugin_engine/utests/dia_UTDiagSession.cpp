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
#include <string>
#include <limits.h>

#include <gtest/gtest.h>
#include <gmock/gmock.h> // Brings in Google Mock.
#include <dia_DiagSession.h>
#include <dia_MessageBuffer.h>
#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockEngineServer.h>
#include <dia_MockEngineManager.h>
#include <dia_MockEngine.h>
#include <dia_MockMessageBuffer.h>
#include <dia_MockSessionController.h>
#include <dia_MockServiceDispatcher.h>
#include <dia_MockServiceHandler.h>
#include <dia_defsUds.h>

using ::testing::Return;

namespace dia {

namespace engine {

class UTDiagSession
   : public ::testing::Test
{
public:
   // UTDiagSession( ) : m_MockEngineServer( "MyMockEngineServer", m_MockEngineServerConfiguration ) {}

   tDiaResult fakeQueryEngineServer( UID uid, engine::EngineServer** engine );

protected:
   void SetUp() override;
   void TearDown() override;

   MockEngineServerConfiguration* m_pMockEngineServerConfiguration { nullptr };
   dia_MockEngineServer*          m_pMockEngineServer { nullptr };
   MockEngineManager*             m_pMockEngineManager { nullptr };
};

void UTDiagSession::SetUp()
{
   m_pMockEngineServerConfiguration = new MockEngineServerConfiguration();
   m_pMockEngineServer              = new dia_MockEngineServer( "MyMockEngineServer", *m_pMockEngineServerConfiguration );
   m_pMockEngineManager             = (engine::MockEngineManager*) engine::getInstanceOfEngineManager();
   ASSERT_NE( nullptr, m_pMockEngineManager );
   EXPECT_CALL( *m_pMockEngineManager, queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, testing::An<engine::EngineServer**>() ) )
   .WillRepeatedly( Invoke( this, &UTDiagSession::fakeQueryEngineServer ) );
   // EXPECT_CALL(mMockEngineServer, getSessionController()).WillRepeatedly(Invoke(this, &UTDiagSession::fakeGetSessionController));

   //   std::vector<uint8_t> supportedSessions = { engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING,
   //   engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED }; engine::t_SessionTimingParameterMap sessionTimingParameters =
   //         {
   //            {engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT,     engine::SessionTimingParameter(50, 5000,0,0)},
   //            {engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, engine::SessionTimingParameter(50, 5000,0,0)},
   //            {engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED,    engine::SessionTimingParameter(50, 5000,0,0)},
   //
   //         };
   //   mMockEngineServerConfiguration.loadSessions(supportedSessions);
}

void UTDiagSession::TearDown()
{
   engine::releaseInstanceOfEngineManager();
   m_pMockEngineManager = nullptr;

   delete m_pMockEngineServer;
   m_pMockEngineServer = nullptr;

   delete m_pMockEngineServerConfiguration;
   m_pMockEngineServerConfiguration = nullptr;
}

tDiaResult UTDiagSession::fakeQueryEngineServer( UID uid, engine::EngineServer** engine )
{
   (void) uid;

   *engine = m_pMockEngineServer;

   return DIA_SUCCESS;
}

class TestSession
   : public DiagSession
{
public:
   TestSession()
      : DiagSession()
   {
   }

   TestSession( UID const f_InstanceID )
      : DiagSession( f_InstanceID )
   {
   }

   // send an event to the own state machine
   void vEmit( ukernel::Event* /*f_pEvent*/ ) const override
   {
      ++m_vEmitCalled;
   }

   uint32_t get_m_vEmitCalled() const
   {
      return m_vEmitCalled;
   }

private:
   mutable uint32_t m_vEmitCalled { 0 };
};

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Define TestSession object. This means that constructor and destructor are called. There should be no problem.
///
/// Expected result:
///    Construction and destruction works without problems.
TEST_F( UTDiagSession, test_constructor_destructor )
{
   TestSession l_TestObject;

   EXPECT_EQ( 0U, l_TestObject.getInstanceId() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDiagSession, test_InstanceId )
{
   TestSession l_TestObject;

   ASSERT_EQ( 0U, l_TestObject.getInstanceId() );
   UID const instanceId { 0x123U };

   l_TestObject.setInstanceId( instanceId );
   EXPECT_EQ( instanceId, l_TestObject.getInstanceId() );
}
// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDiagSession, test_constructor_destructor_InstanceId )
{
   UID const   instanceId { 0x123U };
   TestSession l_TestObject( instanceId );

   EXPECT_EQ( instanceId, l_TestObject.getInstanceId() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDiagSession, test_isDiagMsgBufferValid )
{
   TestSession l_TestObject;

   EXPECT_FALSE( l_TestObject.isDiagMsgBufferValid() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call setDiagnosisMessageBuffer(f_oEv) for the TestSession. Check that it returns the expected result.
///
/// Expected result:
///    Function responds with correct value (DIA_FAILED).
TEST_F( UTDiagSession, test_setDiagnosisMessageBuffer )
{
   TestSession l_TestObject;

   std::vector<uint8_t> l_ByteBuffer;

   MockMessageBuffer f_MsgBuffer( l_ByteBuffer, nullptr );
   EventReqRx        f_oEv( &f_MsgBuffer );

   EXPECT_EQ( DIA_FAILED, l_TestObject.setDiagnosisMessageBuffer( f_oEv ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call setDiagnosisMessageBuffer(f_oEv) for the TestSession. Check that function returns correct values.
///
/// Expected result:
///    Function returns correct values (DIA_FAILED).
TEST_F( UTDiagSession, test_setDiagnosisMessageBufferWhereSecondCallIsWithoutNullptr )
{
   TestSession l_TestObject;

   std::vector<uint8_t> l_ByteBuffer;

   MockMessageBuffer f_MsgBuffer( l_ByteBuffer, nullptr );
   EventReqRx        f_oEv( &f_MsgBuffer );

   EXPECT_EQ( DIA_FAILED, l_TestObject.setDiagnosisMessageBuffer( f_oEv ) );
   // second call will also return DIA_FAILED, because m_diagMsgBuffer_p is != nullptr
   EXPECT_EQ( DIA_FAILED, l_TestObject.setDiagnosisMessageBuffer( f_oEv ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call setDiagnosisMessageBuffer(f_oEv) for the TestSession where f_oEv is a nullptr. Check that function returns correct value.
///
/// Expected result:
///    Function returns correct values (DIA_E_INVALID_POINTER).
TEST_F( UTDiagSession, test_setDiagnosisMessageBufferWithNullptrInEvent )
{
   TestSession l_TestObject;

   std::vector<uint8_t> l_ByteBuffer;

   EventReqRx f_oEv( nullptr );

   EXPECT_EQ( DIA_E_INVALID_POINTER, l_TestObject.setDiagnosisMessageBuffer( f_oEv ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call setDiagnosisMessageBuffer(f_oEv) for the TestSession where Engine.isServer() returns false. Check that function returns correct value.
///
/// Expected result:
///    Function returns correct value (DIA_FAILED).
TEST_F( UTDiagSession, test_setDiagnosisMessageBufferIsServerFalse )
{
   // set up environment
   TestSession          l_TestObject;
   MockEngine           l_Engine;
   std::vector<uint8_t> l_ByteBuffer;
   MockMessageBuffer    f_MsgBuffer( l_ByteBuffer, nullptr );
   EventReqRx           f_oEv( &f_MsgBuffer );

   ASSERT_EQ( DIA_SUCCESS, m_pMockEngineManager->EngineManager::addEngine( l_Engine ) );
   // will fail because method isServer() always returns false
   EXPECT_EQ( DIA_FAILED, l_TestObject.setDiagnosisMessageBuffer( f_oEv ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDiagSession, test_setDiagnosisMessageBufferIsServerTrue )
{
   // set up environment
   TestSession          testObject;
   EngineUds            engine( "TestName", *m_pMockEngineServerConfiguration );
   std::vector<uint8_t> byteBuffer;
   MockMessageBuffer    msgBuffer( byteBuffer, nullptr );
   EventReqRx           oEv( &msgBuffer );

   ASSERT_EQ( DIA_SUCCESS, m_pMockEngineManager->EngineManager::addEngine( engine ) );
   // will succeed because method isServer() returns true
   EXPECT_EQ( DIA_SUCCESS, testObject.setDiagnosisMessageBuffer( oEv ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDiagSession, test_setDiagnosisMessageBuffer_EngineManager_nullptr )
{
   releaseInstanceOfEngineManager();
   bool preventOri { MockEngineManager::s_settings.m_preventSingletonCreation };
   bool useMockOri { MockEngineManager::s_settings.m_useMockSingleton };

   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   MockEngineManager::s_settings.m_useMockSingleton         = true;
   // set up environment
   TestSession          testObject;
   MockEngine           engine;
   std::vector<uint8_t> byteBuffer;
   MockMessageBuffer    msgBuffer( byteBuffer, nullptr );
   EventReqRx           oEv( &msgBuffer );

   EXPECT_EQ( DIA_E_INVALID_POINTER, testObject.setDiagnosisMessageBuffer( oEv ) );

   MockEngineManager::s_settings.m_preventSingletonCreation = preventOri;
   MockEngineManager::s_settings.m_useMockSingleton         = useMockOri;

   releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call setDiagnosisMessageBuffer(f_oEv) and deleteDiagnosisMessageBuffer() for the TestSession. Check that it works.
///
/// Expected result:
///    set function responds with correct values. Delete function returns void and cannot be checked.
TEST_F( UTDiagSession, test_deleteDiagnosisMessageBuffer )
{
   TestSession l_TestObject;

   // check error case
   l_TestObject.deleteDiagnosisMessageBuffer();

   // check good case
   std::vector<uint8_t> l_ByteBuffer;
   MockMessageBuffer*   f_MsgBuffer = new MockMessageBuffer( l_ByteBuffer, nullptr );
   EventReqRx           f_oEv( f_MsgBuffer );

   EXPECT_EQ( DIA_FAILED, l_TestObject.setDiagnosisMessageBuffer( f_oEv ) );

   l_TestObject.deleteDiagnosisMessageBuffer();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call vOnTimerElapsed and get_m_vEmitCalled on TestSession object. Check that get function delivers correct result.
///
/// Expected result:
///    get function responds with correct value.
TEST_F( UTDiagSession, test_vOnTimerElapsed )
{
   TestSession            l_TestObject;
   ukernel::TimerID const l_TimerId { 0xf00 };

   l_TestObject.vOnTimerElapsed( l_TimerId );
   EXPECT_EQ( 1U, l_TestObject.get_m_vEmitCalled() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call isServiceActive. Check that get function delivers correct result.
///
/// Expected result:
///    Function responds with correct value (FALSE).
TEST_F( UTDiagSession, test_isServiceActive )
{
   MockServiceDispatcher* m_pMockServiceDispatcher { new MockServiceDispatcher() };

   ASSERT_NE( nullptr, m_pMockServiceDispatcher );

   dia_MockServiceHandler* m_pMockServiceHandler { new dia_MockServiceHandler() };

   ASSERT_NE( nullptr, m_pMockServiceHandler );

   // specify expect calls
   EXPECT_CALL( *m_pMockEngineServer, getDispatcher() ).WillRepeatedly( Return( m_pMockServiceDispatcher ) );
   EXPECT_CALL( *m_pMockServiceDispatcher, getServiceHandler( nullptr ) ).WillRepeatedly( Return( m_pMockServiceHandler ) );

   TestSession l_TestObject;

   EXPECT_CALL( *m_pMockEngineManager, queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, testing::An<engine::EngineServer**>() ) )
   .WillRepeatedly( Invoke( this, &UTDiagSession::fakeQueryEngineServer ) );

   EXPECT_CALL( *m_pMockServiceDispatcher, bIsServiceActive() ).Times( 1 );
   EXPECT_FALSE( l_TestObject.bIsServiceActive() );

   delete m_pMockServiceHandler;
   m_pMockServiceHandler = nullptr;
   delete m_pMockServiceDispatcher;
   m_pMockServiceDispatcher = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call getEngineID() for the TestSession. Check that function returns correct ID.
///
/// Expected result:
///    Function returns correct ID (DIA_UID_ENGINE_UNKNOWN).
TEST_F( UTDiagSession, test_getEngineID )
{
   TestSession l_TestObject;

   EXPECT_EQ( DIA_UID_ENGINE_UNKNOWN, l_TestObject.getEngineID() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call DiagSession::getEventName. Check that functions return correct values.
///
/// Expected result:
///    Functions return correct values.
TEST_F( UTDiagSession, test_getEventName )
{
   EXPECT_STREQ( "enEvIdUnknown", ukernel::event::getEventName( ukernel::event::tenEventId::enEvIdUnknown ) );
   EXPECT_STREQ( "enEvIdConfTxOk", ukernel::event::getEventName( ukernel::event::tenEventId::enEvIdConfTxOk ) );
   EXPECT_STREQ( "enEvIdCancel", ukernel::event::getEventName( ukernel::event::tenEventId::enEvIdCancel ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDiagSession, test_bIsServiceActive_Dispatcher_nullptr )
{
   // specify expect calls
   EXPECT_CALL( *m_pMockEngineServer, getDispatcher() ).WillRepeatedly( Return( nullptr ) );

   TestSession testObject;

   EXPECT_CALL( *m_pMockEngineManager, queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, testing::An<engine::EngineServer**>() ) )
   .WillRepeatedly( Invoke( this, &UTDiagSession::fakeQueryEngineServer ) );

   EXPECT_FALSE( testObject.bIsServiceActive() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDiagSession, test_bIsServiceActive_queryEngineServer_FAILED )
{
   TestSession testObject;

   EXPECT_CALL( *m_pMockEngineManager, queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, testing::An<engine::EngineServer**>() ) )
   .WillOnce( Return( DIA_FAILED ) );

   EXPECT_FALSE( testObject.bIsServiceActive() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTDiagSession, test_bIsServiceActive_EngineManager_nullptr )
{
   releaseInstanceOfEngineManager();
   bool preventOri { MockEngineManager::s_settings.m_preventSingletonCreation };
   bool useMockOri { MockEngineManager::s_settings.m_useMockSingleton };

   MockEngineManager::s_settings.m_preventSingletonCreation = true;
   MockEngineManager::s_settings.m_useMockSingleton         = true;
   TestSession testObject;

   EXPECT_FALSE( testObject.bIsServiceActive() );

   MockEngineManager::s_settings.m_preventSingletonCreation = preventOri;
   MockEngineManager::s_settings.m_useMockSingleton         = useMockOri;

   releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
