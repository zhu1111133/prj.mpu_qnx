/*!
 * \file
 *
 * \brief      base class for unittest related to dia_ConversationSessionListener
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2023 ETAS GmbH. All rights reserved.
 */

#include <memory>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#define protected   public
#define private     public
#include "dia_ConversationSessionListener.h"
#undef private
#undef protected

#define protected   public
#include <dia_MockEngineManager.h>
#include <dia_MockMessageBuffer.h>
#include "mocks/dia_MockConversationManager.h"
#include "dia_MockConversation.h"
#undef protected

#include "dia_IConversationListener.h"
#include "interfaces/dia_IMockConversationListener.h"
#include "dia_MockEngineServerConfiguration.h"
#include "dia_MockEngineServer.h"
#include "dia_MockEngineUds.h"
#include "dia_MockSessionController.h"

using namespace ::testing;

namespace dia {

namespace engine {

class UTConversationSessionListener
   : public ::testing::Test
{
public:
   UTConversationSessionListener()
      : ::testing::Test(),
        m_mockEngineManager_p( nullptr ),
        m_mockEngineServer( "MyMockEngineServer", m_mockEngineServerConfiguration ),
        m_mockSessionController_p( nullptr )
   {
   }

   tDiaResult fakeQueryEngineServer( UID f_uid, EngineServer** f_engine_pp );

protected:
   void SetUp() override;
   void TearDown() override;

   MockEngineManager*            m_mockEngineManager_p { nullptr };
   MockEngineServerConfiguration m_mockEngineServerConfiguration;
   dia_MockEngineServer          m_mockEngineServer;
   dia_MockEngineUds*            m_mockEngineUds_p { nullptr };
   dia_MockSessionController*    m_mockSessionController_p { nullptr };

   std::shared_ptr<ConversationSessionListener> m_testObj_sp { nullptr };
};

// ----------------------------------------------------------------------------

void UTConversationSessionListener::SetUp()
{
   m_mockEngineManager_p     = (MockEngineManager*) getInstanceOfEngineManager();
   m_mockEngineUds_p         = (dia_MockEngineUds*) UTgetInstanceOfEngineUDS();
   m_mockSessionController_p = new dia_MockSessionController( m_mockEngineServer );

   m_testObj_sp = std::make_shared<ConversationSessionListener>( "MyTestConversationObject" );
}

// ----------------------------------------------------------------------------

void UTConversationSessionListener::TearDown()
{
   releaseInstanceOfEngineManager();
   UTreleaseInstanceOfEngineUDS();

   delete m_mockSessionController_p;
   m_mockSessionController_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vOnSessionChanged.
///
/// Expected result:
///    - Should increase code coverage.
///    - vOnConversationSessionUpdate is called.

TEST_F( UTConversationSessionListener, vOnSessionChanged )
{
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IConversationListener, IConversationNotifier>() ) );

   IMockConversationListener mockConversationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IConversationListener>( &mockConversationListener ) );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineServer( _, _ ) )
   .Times( 2 )
   .WillRepeatedly( [this]( dia::UID /*InEnginID*/, dia::engine::EngineServer** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = &m_mockEngineServer;

            return DIA_SUCCESS;
         } );

   EXPECT_CALL( m_mockEngineServer, getSessionController() ).Times( 3 ).WillRepeatedly( Return( m_mockSessionController_p ) );

   auto msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>() );

   uint64_t const testerAddress { 0x767U };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );

   std::shared_ptr<engine::MockMessageBuffer> mockMsgBuffer_sp { std::make_shared<engine::MockMessageBuffer>( msg_sp, nullptr ) };

   ASSERT_NE( nullptr, mockMsgBuffer_sp );

   m_mockEngineUds_p->setDiagMsgBuffer( mockMsgBuffer_sp.get() );

   auto mockConversation_sp        = std::make_shared<MockConversation>();
   auto mockConversationManager_sp = std::make_shared<MockConversationManager>();

   ASSERT_NE( nullptr, mockConversation_sp );
   ASSERT_NE( nullptr, mockConversationManager_sp );

   mockConversation_sp->setTesterAddress( testerAddress );

   mockConversationManager_sp->mock_setConversation( mockConversation_sp );
   m_mockEngineUds_p->setConversationManager( mockConversationManager_sp );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUds_p;

            return DIA_SUCCESS;
         } );

   EXPECT_CALL( mockConversationListener, vOnConversationSessionUpdate( _, _, _ ) ).Times( 1 );

   m_testObj_sp->vOnSessionChanged( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_INVALID );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IConversationListener>( &mockConversationListener ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vOnSessionChanged when engine::getInstanceOfEngineManager() returns nullptr.
///
/// Expected result:
///    - Should increase code coverage.
///    - queryEngineServer is never called.
///    - vOnConversationSessionUpdate is never called.

TEST_F( UTConversationSessionListener, vOnSessionChanged_engineManager_is_nullptr )
{
   bool initSingletonSetting = dia::engine::MockEngineManager::s_settings.m_preventSingletonCreation;

   dia::engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IConversationListener, IConversationNotifier>() ) );

   IMockConversationListener mockConversationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IConversationListener>( &mockConversationListener ) );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineServer( _, _ ) ).Times( 0 );
   EXPECT_CALL( mockConversationListener, vOnConversationSessionUpdate( _, _, _ ) ).Times( 0 );

   m_testObj_sp->vOnSessionChanged( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_INVALID );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IConversationListener>( &mockConversationListener ) );

   dia::engine::MockEngineManager::s_settings.m_preventSingletonCreation = initSingletonSetting;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vOnSessionChanged when queryEngineUdsServer fails.
///
/// Expected result:
///    - Should increase code coverage.
///    - queryEngineServer is never called.
///    - vOnConversationSessionUpdate is never called.

TEST_F( UTConversationSessionListener, vOnSessionChanged_queryEngineUdsServer_fails )
{
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IConversationListener, IConversationNotifier>() ) );

   IMockConversationListener mockConversationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IConversationListener>( &mockConversationListener ) );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineServer** /*OutEngineServer*/ ) -> tDiaResult
         {
            return DIA_FAILED;
         } );

   EXPECT_CALL( m_mockEngineServer, getSessionController() ).Times( 0 );
   EXPECT_CALL( mockConversationListener, vOnConversationSessionUpdate( _, _, _ ) ).Times( 0 );

   m_testObj_sp->vOnSessionChanged( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_INVALID );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IConversationListener>( &mockConversationListener ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vOnSessionChanged when engineServer is nullptr.
///
/// Expected result:
///    - Should increase code coverage.
///    - queryEngineServer is never called.
///    - vOnConversationSessionUpdate is never called.

TEST_F( UTConversationSessionListener, vOnSessionChanged_engineServer_is_nullptr )
{
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IConversationListener, IConversationNotifier>() ) );

   IMockConversationListener mockConversationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IConversationListener>( &mockConversationListener ) );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineServer** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = nullptr;

            return DIA_SUCCESS;
         } );

   EXPECT_CALL( m_mockEngineServer, getSessionController() ).Times( 0 );
   EXPECT_CALL( mockConversationListener, vOnConversationSessionUpdate( _, _, _ ) ).Times( 0 );

   m_testObj_sp->vOnSessionChanged( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_INVALID );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IConversationListener>( &mockConversationListener ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vOnSessionChanged when getSessionController() returns nullptr.
///
/// Expected result:
///    - Should increase code coverage.
///    - vOnConversationSessionUpdate is never called.

TEST_F( UTConversationSessionListener, vOnSessionChanged_sessionController_is_nullptr )
{
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IConversationListener, IConversationNotifier>() ) );

   IMockConversationListener mockConversationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IConversationListener>( &mockConversationListener ) );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineServer** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = &m_mockEngineServer;

            return DIA_SUCCESS;
         } );

   EXPECT_CALL( m_mockEngineServer, getSessionController() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( mockConversationListener, vOnConversationSessionUpdate( _, _, _ ) ).Times( 0 );

   m_testObj_sp->vOnSessionChanged( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_INVALID );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IConversationListener>( &mockConversationListener ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vOnSessionChanged when the conversation with active testerAddress could not obtained
///
/// Expected result:
///    - Should increase code coverage.
///    - vOnConversationSessionUpdate is never called.

TEST_F( UTConversationSessionListener, vOnSessionChanged_conversation_is_nullptr )
{
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IConversationListener, IConversationNotifier>() ) );

   IMockConversationListener mockConversationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IConversationListener>( &mockConversationListener ) );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineServer** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = &m_mockEngineServer;

            return DIA_SUCCESS;
         } );

   EXPECT_CALL( m_mockEngineServer, getSessionController() ).Times( 1 ).WillOnce( Return( m_mockSessionController_p ) );
   EXPECT_CALL( mockConversationListener, vOnConversationSessionUpdate( _, _, _ ) ).Times( 0 );

   m_testObj_sp->vOnSessionChanged( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_INVALID );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IConversationListener>( &mockConversationListener ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getActiveTesterAddress.
///
/// Expected result:
///    getActiveTesterAddress returns the expected testerAddress from from the message in engine.

TEST_F( UTConversationSessionListener, getActiveTesterAddress )
{
   auto msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>() );

   uint64_t const testerAddress { 0x123U };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );

   std::shared_ptr<engine::MockMessageBuffer> mockMsgBuffer_sp { std::make_shared<engine::MockMessageBuffer>( msg_sp, nullptr ) };

   ASSERT_NE( nullptr, mockMsgBuffer_sp );

   m_mockEngineUds_p->setDiagMsgBuffer( mockMsgBuffer_sp.get() );

   EXPECT_EQ( testerAddress, m_testObj_sp->getActiveTesterAddress( m_mockEngineUds_p ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getActiveTesterAddress when engineUds is nullptr.
///
/// Expected result:
///    getActiveTesterAddress returns 0U.

TEST_F( UTConversationSessionListener, getActiveTesterAddress_engineUds_is_nullptr )
{
   EXPECT_EQ( 0U, m_testObj_sp->getActiveTesterAddress( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getActiveTesterAddress when diagnosisMessageBuffer is nullptr.
///
/// Expected result:
///    getActiveTesterAddress returns 0U.

TEST_F( UTConversationSessionListener, getActiveTesterAddress_diagnosisMessageBuffer_is_nullptr )
{
   std::shared_ptr<engine::MockMessageBuffer> mockMsgBuffer_sp { nullptr };

   m_mockEngineUds_p->setDiagMsgBuffer( mockMsgBuffer_sp.get() );

   EXPECT_EQ( 0U, m_testObj_sp->getActiveTesterAddress( m_mockEngineUds_p ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getActiveTesterAddress when message is nullptr.
///
/// Expected result:
///    getActiveTesterAddress returns 0U.

TEST_F( UTConversationSessionListener, getActiveTesterAddress_message_is_nullptr )
{
   std::shared_ptr<ukernel::Message> msg_sp { nullptr };

   std::shared_ptr<engine::MockMessageBuffer> mockMsgBuffer_sp { std::make_shared<engine::MockMessageBuffer>( msg_sp, nullptr ) };

   ASSERT_NE( nullptr, mockMsgBuffer_sp );

   m_mockEngineUds_p->setDiagMsgBuffer( mockMsgBuffer_sp.get() );

   EXPECT_EQ( 0U, m_testObj_sp->getActiveTesterAddress( m_mockEngineUds_p ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getActiveTesterAddress when testerAddress can not be obtained from message.
///
/// Expected result:
///    getActiveTesterAddress returns 0U.

TEST_F( UTConversationSessionListener, getActiveTesterAddress_no_testerAddress )
{
   auto msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>() );

   std::shared_ptr<engine::MockMessageBuffer> mockMsgBuffer_sp { std::make_shared<engine::MockMessageBuffer>( msg_sp, nullptr ) };

   ASSERT_NE( nullptr, mockMsgBuffer_sp );

   m_mockEngineUds_p->setDiagMsgBuffer( mockMsgBuffer_sp.get() );

   EXPECT_EQ( 0U, m_testObj_sp->getActiveTesterAddress( m_mockEngineUds_p ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getConversation.
///
/// Expected result:
///    getConversation returns a conversation which matches the active testerAddress.

TEST_F( UTConversationSessionListener, test_getConversation )
{
   auto msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>() );

   uint64_t const testerAddress { 0x767U };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );

   std::shared_ptr<engine::MockMessageBuffer> mockMsgBuffer_sp { std::make_shared<engine::MockMessageBuffer>( msg_sp, nullptr ) };

   ASSERT_NE( nullptr, mockMsgBuffer_sp );

   m_mockEngineUds_p->setDiagMsgBuffer( mockMsgBuffer_sp.get() );

   auto mockConversation_sp        = std::make_shared<MockConversation>();
   auto mockConversationManager_sp = std::make_shared<MockConversationManager>();

   ASSERT_NE( nullptr, mockConversation_sp );
   ASSERT_NE( nullptr, mockConversationManager_sp );

   mockConversation_sp->setTesterAddress( testerAddress );

   mockConversationManager_sp->mock_setConversation( mockConversation_sp );
   m_mockEngineUds_p->setConversationManager( mockConversationManager_sp );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUds_p;

            return DIA_SUCCESS;
         } );

   auto conversation_p = m_testObj_sp->getConversation();

   EXPECT_NE( nullptr, conversation_p );
   EXPECT_EQ( testerAddress, conversation_p->getTesterAddress() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getConversation when engine::getInstanceOfEngineManager() returns nullptr.
///
/// Expected result:
///    getConversation returns nullptr.

TEST_F( UTConversationSessionListener, getConversation_engineManager_is_nullptr )
{
   bool initSingletonSetting = dia::engine::MockEngineManager::s_settings.m_preventSingletonCreation;

   dia::engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;

   EXPECT_EQ( nullptr, m_testObj_sp->getConversation() );

   dia::engine::MockEngineManager::s_settings.m_preventSingletonCreation = initSingletonSetting;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getConversation when engineUds is nullptr.
///
/// Expected result:
///    getConversation returns nullptr.

TEST_F( UTConversationSessionListener, getConversation_engineUds_nullptr )
{
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = nullptr;

            return DIA_SUCCESS;
         } );

   EXPECT_EQ( nullptr, m_testObj_sp->getConversation() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getConversation when testerAddress could not be obtained from message in engineUds.
///
/// Expected result:
///    getConversation returns nullptr.

TEST_F( UTConversationSessionListener, getConversation_active_testerAddress_notFound )
{
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUds_p;

            return DIA_SUCCESS;
         } );

   EXPECT_EQ( nullptr, m_testObj_sp->getConversation() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getConversation when ConversationManager is nullptr.
///
/// Expected result:
///    getConversation returns nullptr.

TEST_F( UTConversationSessionListener, getConversation_ConversationManager_is_nullptr )
{
   auto msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>() );

   uint64_t const testerAddress { 0x123U };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );

   std::shared_ptr<engine::MockMessageBuffer> mockMsgBuffer_sp { std::make_shared<engine::MockMessageBuffer>( msg_sp, nullptr ) };

   ASSERT_NE( nullptr, mockMsgBuffer_sp );

   m_mockEngineUds_p->setDiagMsgBuffer( mockMsgBuffer_sp.get() );
   m_mockEngineUds_p->setConversationManager( nullptr );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUds_p;

            return DIA_SUCCESS;
         } );

   EXPECT_EQ( nullptr, m_testObj_sp->getConversation() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getConversation when there is no conversation matching the active testerAddress.
///
/// Expected result:
///    getConversation returns nullptr.

TEST_F( UTConversationSessionListener, test_getConversation_conversation_nullptr )
{
   auto msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>() );

   uint64_t const activeTesterAddress { 0x123U };

   msg_sp->setPropertyUInt64( "TesterAddress", activeTesterAddress );

   std::shared_ptr<engine::MockMessageBuffer> mockMsgBuffer_sp { std::make_shared<engine::MockMessageBuffer>( msg_sp, nullptr ) };

   ASSERT_NE( nullptr, mockMsgBuffer_sp );

   m_mockEngineUds_p->setDiagMsgBuffer( mockMsgBuffer_sp.get() );

   auto mockConversation_sp        = std::make_shared<MockConversation>();
   auto mockConversationManager_sp = std::make_shared<MockConversationManager>();

   ASSERT_NE( nullptr, mockConversation_sp );
   ASSERT_NE( nullptr, mockConversationManager_sp );

   uint64_t const testerAddress { 0x767U };

   mockConversation_sp->setTesterAddress( testerAddress );

   mockConversationManager_sp->mock_setConversation( mockConversation_sp );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUds_p;

            return DIA_SUCCESS;
         } );

   EXPECT_EQ( nullptr, m_testObj_sp->getConversation() );
}

}

}
