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
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#include "gtest/gtest.h"
#include <dia_trace.h>

#define protected   public
#include "dia_MockConversation.h"
#include "dia_MockConversationManager.h"
#include <dia_ConversationManager.h>
#undef protected


#include "dia_IConversationListener.h"
#include "interfaces/dia_IMockConversationListener.h"
#include "dia_InterfaceManager.h"
#include "dia_MockSecurityManager.h"
#include "dia_MockSecurityLevel.h"
#include "dia_MockEngineManager.h"
#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockEngineServer.h>
#include "dia_MockConfigurationManager.h"
#include "dia_MockSessionController.h"
#include <dia_MockSession.h>
#include "dia_MockConversationManagerFSM.h"
#define protected   public
#include "dia_MockEngineUds.h"
#undef protected
#include "dia_ConfigurationManager.h"

#include <memory>
#include "dia_defsUds.h"
#include "dia_MockThreadMonitor.h"

using namespace testing;

namespace dia {

namespace engine {

class UTConversationManager
   : public ::testing::Test
{
public:
   UTConversationManager()
      : ::testing::Test(),
        m_mockEngineServer( "MyMockEngineServer", m_mockEngineServerConfiguration ),
        m_mockEngineManager_p( nullptr ),
        m_mockSessionController_p( nullptr )
   {
   }

   tDiaResult fakeConversationRequestProcessedEvent( std::shared_ptr<ukernel::Event>& f_event_p );
   tDiaResult fakeConversationIdleEvent( std::shared_ptr<ukernel::Event>& f_event_p );
   tDiaResult fakeConversationReceived_TpEvent( std::shared_ptr<ukernel::Event>& f_event_p );
   tDiaResult fakeConversationReceivedRequestEvent( std::shared_ptr<ukernel::Event>& f_event_p );
   tDiaResult fakeConversationCancelRequestEvent( std::shared_ptr<ukernel::Event>& f_event_p );
   tDiaResult fakeConversationReceptionCanceledEvent( std::shared_ptr<ukernel::Event>& f_event_p );

   tDiaResult fakeQueryEngineServer( UID f_uid, EngineServer** f_engine_pp );
   SessionController* fakeGetSessionController() const;

   MOCK_METHOD1( mockConfirmEventExecuted, void (std::shared_ptr<ukernel::Message> f_msg_sp ) );

protected:
   void SetUp() override;
   void TearDown() override;

   static bool setGetSessionControllNullptr;
   static bool setQueryEngineServerFailed;

   security::MockSecurityManager* m_mockSecurityManager_p { nullptr };
   MockEngineServerConfiguration  m_mockEngineServerConfiguration;
   dia_MockEngineServer           m_mockEngineServer;
   MockEngineManager*             m_mockEngineManager_p { nullptr };
   ukernel::MockThreadMonitor*    m_threadMonitor_p { nullptr };

   std::shared_ptr<dia_MockEngineUds> m_mockEngineUds_sp { nullptr };

   dia_MockSession*           m_mockSession_p { nullptr };
   dia_MockSessionController* m_mockSessionController_p { nullptr };

   std::shared_ptr<MockConversationManager> m_testObj_sp { nullptr };
   std::shared_ptr<MockConversation>        m_mockConversation_sp { nullptr };
};

bool UTConversationManager::setGetSessionControllNullptr = false;
bool UTConversationManager::setQueryEngineServerFailed   = false;

// ----------------------------------------------------------------------------

tDiaResult UTConversationManager::fakeConversationRequestProcessedEvent( std::shared_ptr<ukernel::Event>& f_event_p )
{
   EXPECT_STREQ( "EV_CONVERSATION_FSM_EVENT_REQUEST_PROCESSED", f_event_p->getName().c_str() );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult UTConversationManager::fakeConversationIdleEvent( std::shared_ptr<ukernel::Event>& f_event_p )
{
   EXPECT_STREQ( "EV_CONVERSATION_FSM_EVENT_IDLE", f_event_p->getName().c_str() );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult UTConversationManager::fakeConversationReceived_TpEvent( std::shared_ptr<ukernel::Event>& f_event_p )
{
   EXPECT_STREQ( "EV_CONVERSATION_FSM_EVENT_RECEIVED_TP", f_event_p->getName().c_str() );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult UTConversationManager::fakeConversationReceivedRequestEvent( std::shared_ptr<ukernel::Event>& f_event_p )
{
   EXPECT_STREQ( "EV_CONVERSATION_FSM_EVENT_RECEIVED_REQUEST", f_event_p->getName().c_str() );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult UTConversationManager::fakeConversationCancelRequestEvent( std::shared_ptr<ukernel::Event>& f_event_p )
{
   EXPECT_STREQ( "EV_CONVERSATION_FSM_EVENT_CANCEL_REQUEST", f_event_p->getName().c_str() );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult UTConversationManager::fakeConversationReceptionCanceledEvent( std::shared_ptr<ukernel::Event>& f_event_p )
{
   EXPECT_STREQ( "EV_CONVERSATION_FSM_EVENT_RECEPTION_CANCELED", f_event_p->getName().c_str() );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult UTConversationManager::fakeQueryEngineServer( UID f_uid, EngineServer** f_engine_pp )
{
   (void) f_uid;

   if( UTConversationManager::setQueryEngineServerFailed )
   {
      return DIA_FAILED;
   }

   if( nullptr != f_engine_pp )
   {
      *f_engine_pp = &m_mockEngineServer;

      return DIA_SUCCESS;
   }

   return DIA_FAILED;
}

// ----------------------------------------------------------------------------

SessionController* UTConversationManager::fakeGetSessionController() const
{
   if( UTConversationManager::setGetSessionControllNullptr )
   {
      return nullptr;
   }

   return m_mockSessionController_p;
}

// ----------------------------------------------------------------------------

void UTConversationManager::SetUp()
{
   // Security
   m_mockSecurityManager_p = (security::MockSecurityManager*) security::getInstanceOfSecurityManager();
   ukernel::getInstanceOfInterfaceManager()->setInterface<security::ISecurityManager>( m_mockSecurityManager_p, 0x123U );

   m_mockSessionController_p = new dia_MockSessionController( m_mockEngineServer );
   m_mockSession_p           = new dia_MockSession( 0x01, m_mockEngineServer );
   m_mockEngineManager_p     = (MockEngineManager*) getInstanceOfEngineManager();
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, testing::An<EngineServer**>() ) ).WillRepeatedly( Invoke( this, &UTConversationManager::fakeQueryEngineServer ) );
   EXPECT_CALL( m_mockEngineServer, getSessionController() ).WillRepeatedly( Invoke( this, &UTConversationManager::fakeGetSessionController ) );
   EXPECT_CALL( *m_mockSessionController_p, removeListener( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );;

   m_testObj_sp          = std::make_shared<MockConversationManager>();
   m_mockConversation_sp = std::make_shared<MockConversation>();
   m_testObj_sp->mock_setConversation( m_mockConversation_sp );

   ASSERT_NE( nullptr, m_testObj_sp );
   ASSERT_NE( nullptr, m_mockConversation_sp );

   m_mockEngineUds_sp = std::make_shared<dia_MockEngineUds>( "UT", m_mockEngineServerConfiguration );
   m_mockEngineUds_sp->setConversationManager( m_testObj_sp );

   m_testObj_sp->ConversationManager::setup();
}

// ----------------------------------------------------------------------------

void UTConversationManager::TearDown()
{
   Mock::VerifyAndClearExpectations( m_mockEngineManager_p );

   m_testObj_sp->ConversationManager::tearDown();

   security::ISecurityManager* interface_p { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryInterface<security::ISecurityManager>( &interface_p, m_testObj_sp->getDiagSessionInstanceId() ) ) && ( nullptr != interface_p ) )
   {
      interface_p->removeListener( m_mockConversation_sp );
   }

   security::releaseInstanceOfSecurityManager();
   ukernel::getInstanceOfInterfaceManager()->unsetInterface<security::ISecurityManager>( m_mockSecurityManager_p, 0x123U );

   // After UTConversationManager::TearDown(), ConversationManager::~ConversationManager is called.
   // m_mockSessionController_p and m_mockEngineManager_p are used in the destructor, so cannot be released here.
   //delete m_mockSessionController_p;
   //m_mockSessionController_p = nullptr;

   testing::Mock::AllowLeak( m_mockSessionController_p );
   testing::Mock::AllowLeak( m_mockEngineManager_p );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call Destructor on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, Destructor_with_getSessionController_Failed )
{
   UTConversationManager::setGetSessionControllNullptr = true;

   std::shared_ptr<MockConversationManager> testObj_sp { nullptr };

   testObj_sp = std::make_shared<MockConversationManager>();
   testObj_sp = nullptr;

   UTConversationManager::setGetSessionControllNullptr = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call Destructor on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, Destructor_with_removeListener_Failed )
{
   EXPECT_CALL( *m_mockSessionController_p, removeListener( _ ) ).Times( 2 ).WillRepeatedly( Return( DIA_FAILED ) );
   std::shared_ptr<MockConversationManager> testObj_sp { nullptr };

   testObj_sp = std::make_shared<MockConversationManager>();
   testObj_sp = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call setup and tearDown on this Plugin.
///
/// Expected result:
///    Test functions (setup) return DIA_SUCCESS.
///    Test functions (tearDown) return DIA_SUCCESS or DIA_FAILED.
TEST_F( UTConversationManager, setup_tearDown )
{
   m_testObj_sp->ConversationManager::tearDown(); // For ConversationManager::setup() called in UTConversationManager::SetUp()
   m_testObj_sp->mock_resetIsSetupDone();

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::setup() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::setup() );   // check also double call of setup
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::tearDown() );
   ASSERT_EQ( DIA_FAILED, m_testObj_sp->ConversationManager::tearDown() ); // check also double call of tearDown

   m_testObj_sp->mock_resetIsSetupDone();
   m_testObj_sp->ConversationManager::setup(); // For ConversationManager::tearDown() called in UTConversationManager::TearDown()
}

// ----------------------------------------------------------------------------

/// Description:
///    Call setup and tearDown on this Plugin with ConfigItem for thread configuration.
///
/// Expected result:
///    Test functions (setup) return DIA_SUCCESS.
///    Test functions (tearDown) return DIA_SUCCESS.
TEST_F( UTConversationManager, setup_tearDown_withConfigItem )
{
   m_testObj_sp->ConversationManager::tearDown(); // For ConversationManager::setup() called in UTConversationManager::SetUp()
   m_testObj_sp->mock_resetIsSetupDone();

   // add Configuration entries
   std::string const configName { "ROOT_Config" };
   auto              configuration = std::make_unique<ukernel::Configuration>( configName );

   auto configItem_Uds                          = std::make_unique<ukernel::ConfigurationItem>( "UDS" );
   auto configItem_UdsConversationManager       = std::make_unique<ukernel::ConfigurationItem>( "ConversationManager" );
   auto configItem_UdsConversationManagerThread = std::make_unique<ukernel::ConfigurationItem>( "Thread" );

   configItem_UdsConversationManagerThread->setAttributeByID( "Priority", 0 );
   configItem_UdsConversationManagerThread->setAttributeByID( "Scheduler", SCHED_OTHER );

   configItem_UdsConversationManager->addChild( configItem_UdsConversationManagerThread );
   configItem_Uds->addChild( configItem_UdsConversationManager );

   configuration->addConfigItem( configItem_Uds );

   auto pConfigMgr = ukernel::getInstanceOfConfigurationManager();

   pConfigMgr->addConfiguration( "TestConfig", std::move( configuration ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::setup() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::tearDown() );

   m_testObj_sp->mock_resetIsSetupDone();
   ukernel::releaseInstanceOfConfigurationManager();
}

// ----------------------------------------------------------------------------

/// Description:
///    Call setup and tearDown on this Plugin with no Listener.
///
/// Expected result:
///    Test functions (setup) return DIA_FAILED.
///    Test functions (tearDown) return DIA_FAILED.
TEST_F( UTConversationManager, setup_queryInterface_Failed )
{
   m_testObj_sp->ConversationManager::tearDown(); // For ConversationManager::setup() called in UTConversationManager::SetUp()
   m_testObj_sp->mock_resetIsSetupDone();
   // remove listener
   ukernel::getInstanceOfInterfaceManager()->unsetInterface<security::ISecurityManager>( m_mockSecurityManager_p, 0x123U );

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->ConversationManager::setup() );
   ASSERT_EQ( DIA_FAILED, m_testObj_sp->ConversationManager::tearDown() );

   m_testObj_sp->mock_resetIsSetupDone();
   m_testObj_sp->ConversationManager::setup(); // For ConversationManager::tearDown() called in UTConversationManager::TearDown()
}

// ----------------------------------------------------------------------------

/// Description:
///    Call setup and tearDown on this Plugin with Listener already added.
///
/// Expected result:
///    Test functions (setup) return DIA_FAILED.
///    Test functions (tearDown) return DIA_SUCCESS.
TEST_F( UTConversationManager, setup_addListener_Failed )
{
   // no call m_testObj_sp->ConversationManager::tearDown()
   m_testObj_sp->mock_resetIsSetupDone();

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->ConversationManager::setup() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::tearDown() );

   m_testObj_sp->mock_resetIsSetupDone();
   m_testObj_sp->ConversationManager::setup(); // For ConversationManager::tearDown() called in UTConversationManager::TearDown()
}

// ----------------------------------------------------------------------------

/// Description:
///    Call setup on this Plugin.
///
/// Expected result:
///    This test case is for validation of confirmation of registered callback.
TEST_F( UTConversationManager, setup_callback )
{
   m_testObj_sp->ConversationManager::tearDown(); // For ConversationManager::setup() called in UTConversationManager::SetUp()
   m_testObj_sp->mock_resetIsSetupDone();

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::setup() );

   ASSERT_NE( nullptr, m_testObj_sp->m_pFSM->mOnProcessEvent );
   ASSERT_NE( nullptr, m_testObj_sp->m_pFSM->mOnDeferEvent );
   ASSERT_NE( nullptr, m_testObj_sp->m_pFSM->mOnTriggerEvent );

   // call callback set to FSM
   m_testObj_sp->m_pFSM->mOnProcessEvent( "evUnknown", "Active" );
   m_testObj_sp->m_pFSM->mOnDeferEvent( "evUnknown", "Active" );
   m_testObj_sp->m_pFSM->mOnTriggerEvent( "evUnknown", "Active" );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postDiagnosticRequest on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, postDiagnosticRequest )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->ConversationManager::postDiagnosticRequest( msg_sp );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postDiagnosticRequestStartOfReception on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, postDiagnosticRequestStartOfReception )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   m_testObj_sp->ConversationManager::postDiagnosticRequestStartOfReception( msg_sp );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postDiagnosticRequestStartOfReception on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, postDiagnosticRequestStartOfReception_Conversation_is_nullptr )
{
   std::shared_ptr<Conversation> currentConversation { m_mockConversation_sp };

   m_testObj_sp->mock_setConversation( nullptr );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   m_testObj_sp->ConversationManager::postDiagnosticRequestStartOfReception( msg_sp );

   m_testObj_sp->mock_setConversation( currentConversation );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postDeactivateConversationEvent on this Plugin.
///
/// Expected result:
///    acceptEvent(evDeactivateConversation) is called once.
TEST_F( UTConversationManager, postDeactivateConversationEvent )
{
   dia_ConversationManagerFSM::dia_MockFsm* mockFsm_p { new dia_ConversationManagerFSM::dia_MockFsm() };
   dia_ConversationManagerFSM::Fsm*         currentFsm { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evDeactivateConversation ), _ ) ).Times( 1 );

   m_testObj_sp->postDeactivateConversationEvent();

   ::usleep( 100000 ); // waiting for the ConversationManager thread to call acceptEvent(). (0.1s)
   m_testObj_sp->setFsm( currentFsm );
   delete mockFsm_p;
   mockFsm_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleDiagnosticRequest on this Plugin.
///
/// Expected result:
///    acceptEvent(evReceivedRequest) is called once.
///    Test functions return DIA_SUCCESS.
TEST_F( UTConversationManager, handleDiagnosticRequest )
{
   dia_ConversationManagerFSM::dia_MockFsm* mockFsm_p { new dia_ConversationManagerFSM::dia_MockFsm() };
   dia_ConversationManagerFSM::Fsm*         currentFsm { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evReceivedRequest ), _ ) ).Times( 1 );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleDiagnosticRequest( msg_sp ) );

   ::usleep( 100000 ); // waiting for the ConversationManager thread to call acceptEvent(). (0.1s)
   m_testObj_sp->setFsm( currentFsm );
   delete mockFsm_p;
   mockFsm_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleDiagnosticRequest on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTConversationManager, handleDiagnosticRequest_with_TesterPresent )
{
   std::vector<uint8_t>              buffer { 0x3EU, 0x80U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyBool( "functional_addressed", true );
   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleDiagnosticRequest( msg_sp ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleDiagnosticRequest on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_INVALID_POINTER.
TEST_F( UTConversationManager, handleDiagnosticRequest_Message_is_nullptr )
{
   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->ConversationManager::handleDiagnosticRequest( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleDiagnosticRequest on this Plugin.
///
/// Expected result:
///    Test functions return DIA_FAILED.
TEST_F( UTConversationManager, handleDiagnosticRequest_Conversation_is_nullptr )
{
   std::shared_ptr<Conversation> currentConversation { m_mockConversation_sp };

   m_testObj_sp->mock_setConversation( nullptr );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->ConversationManager::handleDiagnosticRequest( msg_sp ) );

   m_testObj_sp->mock_setConversation( currentConversation );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleDiagnosticResponseACK on this Plugin.
///
/// Expected result:
///    acceptEvent(evConversationUpdate) is never called.
///    Test functions return DIA_SUCCESS.
///    m_IsSetDefaultSessionInternally is FALSE
TEST_F( UTConversationManager, handleDiagnosticResponseACK )
{
   dia_ConversationManagerFSM::dia_MockFsm* mockFsm_p { new dia_ConversationManagerFSM::dia_MockFsm() };
   dia_ConversationManagerFSM::Fsm*         currentFsm { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationUpdate ), _ ) ).Times( 1 );

   // set isSessionChange, requestedSession
   std::vector<uint8_t> udsbuffer   = { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, defsUds::DIA_C_U8_UDS_SESSION_DEFAULT };
   auto                 pSessionMsg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( udsbuffer ) );

   m_mockConversation_sp->setSessionChangeIsActive( pSessionMsg );

   // set m_IsSetDefaultSessionInternally
   m_testObj_sp->ConversationManager::vFsmResetSessionToDefault( nullptr );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleDiagnosticResponseACK( nullptr, DIA_SUCCESS, 0x123U ) );
   EXPECT_EQ( false, m_testObj_sp->m_IsSetDefaultSessionInternally );

   ::usleep( 100000 ); // waiting for the ConversationManager thread to call acceptEvent(). (0.1s)
   m_testObj_sp->setFsm( currentFsm );
   delete mockFsm_p;
   mockFsm_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleDiagnosticResponseACK on this Plugin.
///
/// Expected result:
///    acceptEvent(evConversationUpdate) is called once.
///    Test functions return DIA_SUCCESS.
///    m_IsSetDefaultSessionInternally is FALSE
TEST_F( UTConversationManager, handleDiagnosticResponseACK_SessionChange_Default_Internally_with_Session_Extended )
{
   dia_ConversationManagerFSM::dia_MockFsm* mockFsm_p { new dia_ConversationManagerFSM::dia_MockFsm() };
   dia_ConversationManagerFSM::Fsm*         currentFsm { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationUpdate ), _ ) ).Times( 1 );

   // set isSessionChange, requestedSession
   std::vector<uint8_t> udsbuffer   = { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED };
   auto                 pSessionMsg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( udsbuffer ) );

   m_mockConversation_sp->setSessionChangeIsActive( pSessionMsg );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleDiagnosticResponseACK( nullptr, DIA_SUCCESS, 0x123U ) );
   EXPECT_EQ( false, m_testObj_sp->m_IsSetDefaultSessionInternally );

   ::usleep( 100000 ); // waiting for the ConversationManager thread to call acceptEvent(). (0.1s)
   m_testObj_sp->setFsm( currentFsm );
   delete mockFsm_p;
   mockFsm_p = nullptr;
}

/// Description:
///    Call handleDiagnosticResponseACK on this Plugin.
///
/// Expected result:
///    acceptEvent(evConversationUpdate) is called once.
///    Test functions return DIA_SUCCESS.
///    m_IsSetDefaultSessionInternally is FALSE
TEST_F( UTConversationManager, handleDiagnosticResponseACK_SessionChange_Default_Internally_with_Session_Default )
{
   dia_ConversationManagerFSM::dia_MockFsm* mockFsm_p { new dia_ConversationManagerFSM::dia_MockFsm() };
   dia_ConversationManagerFSM::Fsm*         currentFsm { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationUpdate ), _ ) ).Times( 1 );

   // set isSessionChange, requestedSession
   std::vector<uint8_t> udsbuffer   = { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, defsUds::DIA_C_U8_UDS_SESSION_DEFAULT };
   auto                 pSessionMsg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( udsbuffer ) );

   m_mockConversation_sp->setSessionChangeIsActive( pSessionMsg );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleDiagnosticResponseACK( nullptr, DIA_SUCCESS, 0x123U ) );
   EXPECT_EQ( false, m_testObj_sp->m_IsSetDefaultSessionInternally );

   ::usleep( 100000 ); // waiting for the ConversationManager thread to call acceptEvent(). (0.1s)
   m_testObj_sp->setFsm( currentFsm );
   delete mockFsm_p;
   mockFsm_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleDiagnosticResponseACK on this Plugin.
///
/// Expected result:
///    acceptEvent(evConversationUpdate) is never called.
///    Test functions return DIA_SUCCESS.
///    m_IsSetDefaultSessionInternally is TRUE
TEST_F( UTConversationManager, handleDiagnosticResponseACK_not_SessionChange )
{
   dia_ConversationManagerFSM::dia_MockFsm* mockFsm_p { new dia_ConversationManagerFSM::dia_MockFsm() };
   dia_ConversationManagerFSM::Fsm*         currentFsm { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineUds_sp.get();

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationUpdate ), _ ) ).Times( 0 );
   m_testObj_sp->ConversationManager::vFsmResetSessionToDefault( nullptr );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleDiagnosticResponseACK( nullptr, DIA_SUCCESS, 0x123U ) );
   EXPECT_EQ( true, m_testObj_sp->m_IsSetDefaultSessionInternally );

   ::usleep( 100000 ); // waiting for the ConversationManager thread to call acceptEvent(). (0.1s)
   m_testObj_sp->setFsm( currentFsm );
   delete mockFsm_p;
   mockFsm_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleDiagnosticResponseACK on this Plugin.
///
/// Expected result:
///    Test functions return DIA_FAILED.
TEST_F( UTConversationManager, handleDiagnosticResponseACK_Conversation_is_nullptr )
{
   std::shared_ptr<Conversation> currentConversation { m_mockConversation_sp };

   m_testObj_sp->mock_setConversation( nullptr );

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->ConversationManager::handleDiagnosticResponseACK( nullptr, DIA_SUCCESS, 0x123U ) );

   m_testObj_sp->mock_setConversation( currentConversation );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleCommChannelNotification on this Plugin.
///
/// Expected result:
///    postEvent() is called once.
///    Test functions return DIA_SUCCESS.
TEST_F( UTConversationManager, handleCommChannelNotification_eNotification_is_REQUEST_PROCESSED )
{
   EXPECT_CALL( *m_mockConversation_sp, postEvent( _ ) ).WillOnce( Invoke( this, &UTConversationManager::fakeConversationRequestProcessedEvent ) );

   uint16_t testerAddress { 0x123U };

   m_mockConversation_sp->mock_setTesterAddress( testerAddress );
   m_mockConversation_sp->mock_setRequestStatus( true );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleCommChannelNotification( udd::udd_IDriver::eNotification::REQUEST_PROCESSED, testerAddress, msg_sp ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleCommChannelNotification on this Plugin.
///
/// Expected result:
///    postEvent() is called once.
///    Test functions return DIA_SUCCESS.
TEST_F( UTConversationManager, handleCommChannelNotification_eNotification_is_RECEPTION_CANCELED )
{
   EXPECT_CALL( *m_mockConversation_sp, postEvent( _ ) ).WillOnce( Invoke( this, &UTConversationManager::fakeConversationReceptionCanceledEvent ) );

   uint16_t testerAddress { 0x123U };

   m_mockConversation_sp->mock_setTesterAddress( testerAddress );
   m_mockConversation_sp->mock_setRequestStatus( true );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleCommChannelNotification( udd::udd_IDriver::eNotification::RECEPTION_CANCELED, testerAddress, msg_sp ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleCommChannelNotification on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_INVALID_POINTER.
TEST_F( UTConversationManager, handleCommChannelNotification_eNotification_is_REQUEST_PROCESSED_Msg_is_nullptr )
{
   uint16_t testerAddress { 0x123U };

   m_mockConversation_sp->mock_setTesterAddress( testerAddress );
   m_mockConversation_sp->mock_setRequestStatus( true );

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->ConversationManager::handleCommChannelNotification( udd::udd_IDriver::eNotification::REQUEST_PROCESSED, testerAddress, nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleCommChannelNotification on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTConversationManager, handleCommChannelNotification_eNotification_is_REQUEST_PROCESSED_Msg_is_internal )
{
   uint16_t testerAddress { 0x123U };

   m_mockConversation_sp->mock_setTesterAddress( testerAddress );
   m_mockConversation_sp->mock_setRequestStatus( true );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );
   msg_sp->setInternal( true );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleCommChannelNotification( udd::udd_IDriver::eNotification::REQUEST_PROCESSED, testerAddress, msg_sp ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleCommChannelNotification on this Plugin.
///
/// Expected result:
///    postEvent() is called once.
///    Test functions return DIA_SUCCESS.
TEST_F( UTConversationManager, handleCommChannelNotification_eNotification_is_IDLE )
{
   EXPECT_CALL( *m_mockConversation_sp, postEvent( _ ) ).WillOnce( Invoke( this, &UTConversationManager::fakeConversationIdleEvent ) );

   uint16_t testerAddress { 0x123U };

   m_mockConversation_sp->mock_setTesterAddress( testerAddress );
   m_mockConversation_sp->mock_setRequestStatus( true );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleCommChannelNotification( udd::udd_IDriver::eNotification::IDLE, testerAddress, msg_sp ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleCommChannelNotification on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTConversationManager, handleCommChannelNotification_eNotification_is_default )
{
   uint16_t testerAddress { 0x123U };

   m_mockConversation_sp->mock_setTesterAddress( testerAddress );
   m_mockConversation_sp->mock_setRequestStatus( true );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleCommChannelNotification( udd::udd_IDriver::eNotification::UNKNOWN, testerAddress, msg_sp ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleCommChannelNotification on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTConversationManager, handleCommChannelNotification_TesterAddress_is_different )
{
   uint16_t testerAddress { 0x123U };

   m_mockConversation_sp->mock_setTesterAddress( 0x456U );
   m_mockConversation_sp->mock_setRequestStatus( true );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleCommChannelNotification( udd::udd_IDriver::eNotification::REQUEST_PROCESSED, testerAddress, msg_sp ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleCommChannelNotification on this Plugin.
///
/// Expected result:
///    Test functions return DIA_FAILED.
TEST_F( UTConversationManager, handleCommChannelNotification_Conversation_is_nullptr )
{
   //m_pConversation is null
   uint16_t testerAddress { 0x456U };

   std::shared_ptr<Conversation> currentConversation { m_mockConversation_sp };

   m_testObj_sp->mock_setConversation( nullptr );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->ConversationManager::handleCommChannelNotification( udd::udd_IDriver::eNotification::REQUEST_PROCESSED, testerAddress, msg_sp ) );

   m_testObj_sp->mock_setConversation( currentConversation );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleDeactivated on this Plugin.
///
/// Expected result:
///    acceptEvent(evConversationCancelled) is called once.
///    Test functions return DIA_SUCCESS.
///    m_pMsgWaitingForCancel is nullptr
TEST_F( UTConversationManager, handleDeactivated )
{
   dia_ConversationManagerFSM::dia_MockFsm* mockFsm_p { new dia_ConversationManagerFSM::dia_MockFsm() };
   dia_ConversationManagerFSM::Fsm*         currentFsm { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationCancelled ), _ ) ).Times( 1 );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->setWaitingForCancel( msg_sp );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleDeactivated() );
   EXPECT_EQ( nullptr, m_testObj_sp->m_pMsgWaitingForCancel );

   ::usleep( 100000 ); // waiting for the ConversationManager thread to call acceptEvent(). (0.1s)
   m_testObj_sp->setFsm( currentFsm );
   delete mockFsm_p;
   mockFsm_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleDeactivated on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
///    m_pMsgWaitingForCancel is nullptr
TEST_F( UTConversationManager, handleDeactivated_MsgWaitingForCancel_is_nullptr )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleDeactivated() );
   EXPECT_EQ( nullptr, m_testObj_sp->m_pMsgWaitingForCancel );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleTesterPresentMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTConversationManager, handleTesterPresentMessage_with_KeepAlive )
{
   EXPECT_CALL( *m_mockConversation_sp, postEvent( _ ) ).WillOnce( Invoke( this, &UTConversationManager::fakeConversationReceived_TpEvent ) );

   std::vector<uint8_t> buffer { 0x3EU, 0x80U };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg->setPropertyBool( "functional_addressed", true );
   msg->setPropertyUInt64( "TesterAddress", 0x123U );
   m_mockConversation_sp->mock_setTesterAddress( 0x123U );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleTesterPresentMessage( msg ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleTesterPresentMessage on this Plugin.
///
/// Expected result:
///    postEvent() is called once.
///    Test functions return DIA_SUCCESS.
TEST_F( UTConversationManager, handleTesterPresentMessage_TesterAddress_is_different )
{
   std::vector<uint8_t> buffer { 0x3EU, 0x80U };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg->setPropertyUInt64( "TesterAddress", 0x123U );
   msg->setPropertyBool( "functional_addressed", true );
   m_mockConversation_sp->mock_setTesterAddress( 0x456U );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleTesterPresentMessage( msg ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleTesterPresentMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_NOT_AVAILABLE.
TEST_F( UTConversationManager, handleTesterPresentMessage_not_KeepAlive )
{
   std::vector<uint8_t> buffer { 0x3EU, 0x00U };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg->setPropertyUInt64( "TesterAddress", 0x123U );
   msg->setPropertyBool( "functional_addressed", false );

   ASSERT_EQ( DIA_E_NOT_AVAILABLE, m_testObj_sp->ConversationManager::handleTesterPresentMessage( msg ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleTesterPresentMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_NOT_AVAILABLE.
TEST_F( UTConversationManager, handleTesterPresentMessage_invalid_Length )
{
   std::vector<uint8_t> buffer { 0x3EU, 0x00U, 0x00U };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg->setPropertyUInt64( "TesterAddress", 0x123U );

   ASSERT_EQ( DIA_E_NOT_AVAILABLE, m_testObj_sp->ConversationManager::handleTesterPresentMessage( msg ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleTesterPresentMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_NOT_AVAILABLE.
TEST_F( UTConversationManager, handleTesterPresentMessage_not_TesterPresent )
{
   std::vector<uint8_t> buffer { 0x22U, 0x00U };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg->setPropertyUInt64( "TesterAddress", 0x123U );

   ASSERT_EQ( DIA_E_NOT_AVAILABLE, m_testObj_sp->ConversationManager::handleTesterPresentMessage( msg ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleTesterPresentMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_FAILED.
TEST_F( UTConversationManager, handleTesterPresentMessage_TesterAddress_not_Set )
{
   std::vector<uint8_t> buffer { 0x3EU, 0x80U };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->ConversationManager::handleTesterPresentMessage( msg ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleTesterPresentMessage on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_INVALID_POINTER.
TEST_F( UTConversationManager, handleTesterPresentMessage_Message_is_nullptr )
{
   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->ConversationManager::handleTesterPresentMessage( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vOnSessionChanged on this Plugin.
///
/// Expected result:
///    acceptEvent(evConversationUpdate) is called once.
///    m_isNonDefaultSession is true.
TEST_F( UTConversationManager, vOnSessionChanged_with_NonDefaultSession )
{
   dia_ConversationManagerFSM::dia_MockFsm* mockFsm_p { new dia_ConversationManagerFSM::dia_MockFsm() };
   dia_ConversationManagerFSM::Fsm*         currentFsm { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationUpdate ), _ ) ).Times( 1 );

   m_testObj_sp->vOnSessionChanged( defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, defsUds::DIA_C_U8_UDS_SESSION_DEFAULT );
   EXPECT_EQ( true, m_testObj_sp->getNonDefaultSession() );

   ::usleep( 100000 ); // waiting for the ConversationManager thread to call acceptEvent(). (0.1s)
   m_testObj_sp->setFsm( currentFsm );
   delete mockFsm_p;
   mockFsm_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vOnSessionChanged on this Plugin.
///
/// Expected result:
///    acceptEvent(evConversationUpdate) is called once.
///    m_isNonDefaultSession is false.
TEST_F( UTConversationManager, vOnSessionChanged_with_DefaultSession )
{
   dia_ConversationManagerFSM::dia_MockFsm* mockFsm_p { new dia_ConversationManagerFSM::dia_MockFsm() };
   dia_ConversationManagerFSM::Fsm*         currentFsm { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationUpdate ), _ ) ).Times( 1 );

   m_testObj_sp->vOnSessionChanged( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING );
   EXPECT_EQ( false, m_testObj_sp->getNonDefaultSession() );

   ::usleep( 100000 ); // waiting for the ConversationManager thread to call acceptEvent(). (0.1s)
   m_testObj_sp->setFsm( currentFsm );
   delete mockFsm_p;
   mockFsm_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call addSessionListener on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, addSessionListener )
{
   m_testObj_sp->ConversationManager::addSessionListener();
}

// ----------------------------------------------------------------------------

/// Description:
///    Call addSessionListener on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, addSessionListener_with_getSessionController_Failed )
{
   UTConversationManager::setGetSessionControllNullptr = true;

   m_testObj_sp->ConversationManager::addSessionListener();

   UTConversationManager::setGetSessionControllNullptr = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call addSessionListener on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, addSessionListener_with_queryEngineServer_Failed )
{
   UTConversationManager::setQueryEngineServerFailed = true;
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, testing::An<EngineServer**>() ) ).WillRepeatedly( Invoke( this, &UTConversationManager::fakeQueryEngineServer ) );
   m_testObj_sp->ConversationManager::addSessionListener();
   UTConversationManager::setQueryEngineServerFailed = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call addSessionListener on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, addSessionListener_with_addListener_Failed )
{
   EXPECT_CALL( *m_mockSessionController_p, addListener( _ ) ).WillOnce( Return( DIA_FAILED ) );;
   m_testObj_sp->ConversationManager::addSessionListener();
}

// ----------------------------------------------------------------------------

/// Description:
///    Call removeSessionListener on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, removeSessionListener )
{
   m_testObj_sp->ConversationManager::removeSessionListener();
}

// ----------------------------------------------------------------------------

/// Description:
///    Call removeSessionListener on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, removeSessionListener_getSessionController_Failed )
{
   UTConversationManager::setGetSessionControllNullptr = true;
   m_testObj_sp->ConversationManager::removeSessionListener();
   UTConversationManager::setGetSessionControllNullptr = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call removeSessionListener on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, removeSessionListener_with_queryEngineServer_Failed )
{
   UTConversationManager::setQueryEngineServerFailed = true;
   m_testObj_sp->ConversationManager::removeSessionListener();
   UTConversationManager::setQueryEngineServerFailed = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call removeSessionListener on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, removeSessionListener_with_removeListener_Failed )
{
   EXPECT_CALL( *m_mockSessionController_p, removeListener( _ ) ).Times( 2 ).WillRepeatedly( Return( DIA_FAILED ) );
   m_testObj_sp->ConversationManager::removeSessionListener();
}

// ----------------------------------------------------------------------------

/// Description:
///    Call setWaitingForCancel on this Plugin.
///
/// Expected result:
///    m_pMsgWaitingForCancel is set nullptr.
TEST_F( UTConversationManager, setWaitingForCancel )
{
   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->ConversationManager::setWaitingForCancel( msg_sp );
   EXPECT_NE( nullptr, m_testObj_sp->m_pMsgWaitingForCancel );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call sendBusyRepeatWithCondition on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, sendBusyRepeatWithCondition )
{
   m_testObj_sp->mock_set_m_IsResponseOnSecondDeclinedRequest( true );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->ConversationManager::sendBusyRepeatWithCondition( msg_sp );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call sendBusyRepeatWithCondition on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, sendBusyRepeatWithCondition_DiagSessionUds_is_nullptr )
{
   m_testObj_sp->mock_set_m_IsResponseOnSecondDeclinedRequest( true );
   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->ConversationManager::sendBusyRepeatWithCondition( msg_sp );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call sendBusyRepeatWithCondition on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, sendBusyRepeatWithCondition_IsResponseOnSecondDeclinedRequest_is_false )
{
   m_testObj_sp->mock_set_m_IsResponseOnSecondDeclinedRequest( false );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->ConversationManager::sendBusyRepeatWithCondition( msg_sp );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call sendBusyRepeatWithCondition on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, sendBusyRepeatWithCondition_Message_is_nullptr )
{
   m_testObj_sp->ConversationManager::sendBusyRepeatWithCondition( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call setResponseOnSecondDeclinedRequest on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
///    m_IsResponseOnSecondDeclinedRequest is set to TRUE.
TEST_F( UTConversationManager, setResponseOnSecondDeclinedRequest )
{
   auto mConfigurationItemDCM    = std::make_unique<ukernel::ConfigurationItem>( "DCM" );
   auto diagCommonPropConfigItem = std::make_unique<ukernel::ConfigurationItem>( "DiagnosticCommonProps" );

   diagCommonPropConfigItem->setAttributeByID( "responseOnSecondDeclinedRequest", true );
   mConfigurationItemDCM->addChild( diagCommonPropConfigItem );
   auto cfg_up = std::make_unique<ukernel::Configuration>( "Test" );

   cfg_up->addConfigItem( mConfigurationItemDCM );

   ukernel::ConfigurationManager* m_pConfigMgr { nullptr };

   m_pConfigMgr = ukernel::getInstanceOfConfigurationManager();

   m_pConfigMgr->addConfiguration( "TestConfig", std::move( cfg_up ) );

   m_testObj_sp->mock_set_m_IsResponseOnSecondDeclinedRequest( false );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::setResponseOnSecondDeclinedRequest() );

   //check m_IsResponseOnSecondDeclinedRequest
   ASSERT_EQ( true, m_testObj_sp->getResponseOnSecondDeclinedRequest() );

   ukernel::releaseInstanceOfConfigurationManager();
}

// ----------------------------------------------------------------------------

/// Description:
///    Call setResponseOnSecondDeclinedRequest on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_NOT_FOUND.
///    There is no attribute for responseOnSecondDeclinedRequest.
TEST_F( UTConversationManager, setResponseOnSecondDeclinedRequest_with_getAttributeByID_Failed )
{
   ukernel::ConfigurationManager* mpConfigMgr { ukernel::getInstanceOfConfigurationManager() };
   auto                           mConfigurationItemDCM    = std::make_unique<ukernel::ConfigurationItem>( "DCM" );
   auto                           diagCommonPropConfigItem = std::make_unique<ukernel::ConfigurationItem>( "DiagnosticCommonProps" );

   mConfigurationItemDCM->addChild( diagCommonPropConfigItem );
   auto cfg_up = std::make_unique<ukernel::Configuration>( "TestConfig" );

   cfg_up->addConfigItem( mConfigurationItemDCM );
   mpConfigMgr->addConfiguration( "TestConfig", std::move( cfg_up ) );
   ASSERT_EQ( DIA_E_NOT_FOUND, m_testObj_sp->ConversationManager::setResponseOnSecondDeclinedRequest() );
   ukernel::releaseInstanceOfConfigurationManager();
}

// ----------------------------------------------------------------------------

/// Description:
///    Call setResponseOnSecondDeclinedRequest on this Plugin.
///
/// Expected result:
///    Test functions return DIA_FAILED.
///    This test case fails due to ConfigurationManager.
TEST_F( UTConversationManager, setResponseOnSecondDeclinedRequest_with_ConfigurationManage_is_nullptr )
{
   ukernel::MockConfigurationManager::preventSingletonCreation = true;

   ukernel::ConfigurationManager* configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_EQ( nullptr, configurationManager_p );

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->ConversationManager::setResponseOnSecondDeclinedRequest() );

   ukernel::releaseInstanceOfConfigurationManager();
   ukernel::MockConfigurationManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call resetRequestStatus on this Plugin.
///
/// Expected result:
///    Test functions return FALSE(for both case).
TEST_F( UTConversationManager, resetRequestStatus )
{
   // set TRUE to Conversation' RequestStatus
   m_mockConversation_sp->mock_setRequestStatus( true );

   m_testObj_sp->ConversationManager::resetRequestStatus();
   ASSERT_EQ( false, m_mockConversation_sp->getRequestStatus() );

   // Conversation' RequestStatus is false
   m_testObj_sp->ConversationManager::resetRequestStatus();
   ASSERT_EQ( false, m_mockConversation_sp->getRequestStatus() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call setRequestStatus on this Plugin.
///
/// Expected result:
///    Test functions return TRUE(for both case).
TEST_F( UTConversationManager, setRequestStatus )
{
   // Conversation' RequestStatus is false
   m_mockConversation_sp->mock_setRequestStatus( false );

   m_testObj_sp->ConversationManager::setRequestStatus();
   ASSERT_EQ( true, m_mockConversation_sp->getRequestStatus() );

   // Conversation' RequestStatus is true
   m_testObj_sp->ConversationManager::setRequestStatus();
   ASSERT_EQ( true, m_mockConversation_sp->getRequestStatus() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postReceivedRequestEvent on this Plugin.
///
/// Expected result:
///    acceptEvent(evReceivedRequest) is called once.
TEST_F( UTConversationManager, postReceivedRequestEvent )
{
   dia_ConversationManagerFSM::dia_MockFsm* mockFsm_p { new dia_ConversationManagerFSM::dia_MockFsm() };
   dia_ConversationManagerFSM::Fsm*         currentFsm { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evReceivedRequest ), _ ) ).Times( 1 );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->ConversationManager::postReceivedRequestEvent( msg_sp );

   ::usleep( 100000 ); // waiting for the ConversationManager thread to call acceptEvent(). (0.1s)
   m_testObj_sp->setFsm( currentFsm );
   delete mockFsm_p;
   mockFsm_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postReceivedRequestEvent on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, postReceivedRequestEvent_FSM_is_nullptr )
{
   //set m_pFSM nullptr
   m_testObj_sp->mock_reset_fsm();

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->ConversationManager::postReceivedRequestEvent( msg_sp );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postConversationUpdateEvent on this Plugin.
///
/// Expected result:
///    acceptEvent(evConversationCancelled) is called once.
TEST_F( UTConversationManager, postConversationUpdateEvent )
{
   dia_ConversationManagerFSM::dia_MockFsm* mockFsm_p { new dia_ConversationManagerFSM::dia_MockFsm() };
   dia_ConversationManagerFSM::Fsm*         currentFsm { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationUpdate ), _ ) ).Times( 1 );

   m_testObj_sp->ConversationManager::postConversationUpdateEvent();

   ::usleep( 100000 ); // waiting for the ConversationManager thread to call acceptEvent(). (0.1s)
   m_testObj_sp->setFsm( currentFsm );
   delete mockFsm_p;
   mockFsm_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postConversationUpdateEvent on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, postConversationUpdateEvent_FSM_is_nullptr )
{
   //set m_pFSM nullptr
   m_testObj_sp->mock_reset_fsm();

   m_testObj_sp->ConversationManager::postConversationUpdateEvent();
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postConversationCancelledEvent on this Plugin.
///
/// Expected result:
///    acceptEvent(evConversationCancelled) is called once.
TEST_F( UTConversationManager, postConversationCancelledEvent )
{
   dia_ConversationManagerFSM::dia_MockFsm* mockFsm_p { new dia_ConversationManagerFSM::dia_MockFsm() };
   dia_ConversationManagerFSM::Fsm*         currentFsm { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationCancelled ), _ ) ).Times( 1 );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->ConversationManager::postConversationCancelledEvent( msg_sp );

   ::usleep( 100000 ); // waiting for the ConversationManager thread to call acceptEvent(). (0.1s)
   m_testObj_sp->setFsm( currentFsm );
   delete mockFsm_p;
   mockFsm_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postConversationCancelledEvent on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, postConversationCancelledEvent_FSM_is_nullptr )
{
   //set m_pFSM nullptr
   m_testObj_sp->mock_reset_fsm();

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->ConversationManager::postConversationCancelledEvent( msg_sp );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postEvent on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTConversationManager, postEvent )
{
   EXPECT_CALL( *this, mockConfirmEventExecuted( _ ) ).Times( 1 );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   std::shared_ptr<ukernel::Event> pEvent = std::make_shared<ukernel::Event>(
      std::string( "EV_CONVERSATION_MANAGER_POST_TEST_EVENT" ),
      [this, msg_sp]
         {
            this->mockConfirmEventExecuted( msg_sp );
         }
      );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::postEvent( pEvent ) );
}

// ----------------------------------------------------------------------------

#if 0
TEST_F( UTConversationManager, postEvent_with_addElement_Failed )
{
   // TODO To test that m_pMsgQueue->addElement() fails, need to make/use mock method.
}
#endif

// ----------------------------------------------------------------------------

/// Description:
///    Call postEvent on this Plugin.
///
/// Expected result:
///    Test functions return DIA_FAILED.
TEST_F( UTConversationManager, postEvent_Event_is_nullptr )
{
   //event is not null, m_pMsgQueue->addElement success

   EXPECT_CALL( *this, mockConfirmEventExecuted( _ ) ).Times( 0 );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   std::shared_ptr<ukernel::Event> pEvent { nullptr };

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->ConversationManager::postEvent( pEvent ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vThreadEntrypointObject on this Plugin.
///
/// Expected result:
///    postEvent() return DIA_SUCCESS
TEST_F( UTConversationManager, vThreadEntrypointObject_Succeed )
{
   //m_pMsgQueue is not null and getElement() success and pEvent is not null

   EXPECT_CALL( *this, mockConfirmEventExecuted( _ ) ).Times( 1 );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   std::shared_ptr<ukernel::Event> pEvent = std::make_shared<ukernel::Event>(
      std::string( "EV_CONVERSATION_MANAGER_POST_TEST_EVENT" ),
      [this, msg_sp]
         {
            this->mockConfirmEventExecuted( msg_sp );
         }
      );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::postEvent( pEvent ) );
}

// ----------------------------------------------------------------------------

#if 0
TEST_F( UTConversationManager, vThreadEntrypointObject_with_getElement_Failed )
{
   // TODO To test that m_pMsgQueue->getElement() fails, need to make/use mock method.
}
#endif

// ----------------------------------------------------------------------------

#if 0
TEST_F( UTConversationManager, vThreadEntrypointObject_with_Event_is_Nullptr_Failed )
{
   // TODO To test that m_pMsgQueue->getElement() success and event is nullptr, need to make/use mock method.
}
#endif

// ----------------------------------------------------------------------------

/// Description:
///    Call vOnTimerElapsed on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, vOnTimerElapsed )
{
   //for route coverage
   ukernel::TimerID const fakeId { 42 };

   m_testObj_sp->ConversationManager::vOnTimerElapsed( fakeId );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmAssignConversation on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, vFsmAssignConversation )
{
   //for route coverage
   m_testObj_sp->ConversationManager::vFsmAssignConversation( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmCheckConversations on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, vFsmCheckConversations )
{
   //for route coverage
   m_testObj_sp->ConversationManager::vFsmCheckConversations( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmEstablishConversation on this Plugin.
///
/// Expected result:
///    TesterAddress is set to specified value.
///    TesterPriority is set to specified value.
TEST_F( UTConversationManager, vFsmEstablishConversation )
{
   ukernel::Message* msg_sp { new ukernel::Message() };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_mockConversation_sp->mock_setTesterAddress( 0x456U );
   m_mockConversation_sp->mock_setTesterPriority( 0x02U );

   // TesterAddress and Priority is set
   m_testObj_sp->ConversationManager::vFsmEstablishConversation( msg_sp );

   ASSERT_EQ( 0x123U, m_mockConversation_sp->getTesterAddress() );
   ASSERT_EQ( 0x01, m_mockConversation_sp->getTesterPriority() );

   delete msg_sp;
   msg_sp = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmEstablishConversation on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, vFsmEstablishConversation_Message_is_nullptr )
{
   // pMsg is null
   m_testObj_sp->ConversationManager::vFsmEstablishConversation( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmEstablishConversation on this Plugin.
///
/// Expected result:
///    TesterAddress is set to default(0U).
///    TesterPriority is set to default(0U).
TEST_F( UTConversationManager, vFsmEstablishConversation_testerAddress_priority_not_set )
{
   // TesterAddress and Priority is not set
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );
   ukernel::Message*    msg_sp { new ukernel::Message( msg ) };

   m_testObj_sp->ConversationManager::vFsmEstablishConversation( msg_sp );

   ASSERT_EQ( 0U, m_mockConversation_sp->getTesterAddress() );
   ASSERT_EQ( 0U, m_mockConversation_sp->getTesterPriority() );

   delete msg_sp;
   msg_sp = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmPrioritizeConversation on this Plugin.
///
/// Expected result:
///    m_pMsgWaitingForCancel is set nullptr.
TEST_F( UTConversationManager, vFsmPrioritizeConversation_rejected )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 pWaitMsg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   m_testObj_sp->setWaitingForCancel( pWaitMsg );

   //set same priority to Conversation
   m_mockConversation_sp->mock_setTesterPriority( 0x01U );

   auto              msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );
   ukernel::Message* msg_p { new ukernel::Message( msg_sp ) };  //Msg is not deleted at vFsmPrioritizeConversation()

   msg_p->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_p->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->ConversationManager::vFsmPrioritizeConversation( msg_p );
   EXPECT_EQ( nullptr, m_testObj_sp->m_pMsgWaitingForCancel );

   delete msg_p;
   msg_sp = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmPrioritizeConversation on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, vFsmPrioritizeConversation_with_Message_is_nullptr )
{
   // pMsg is null
   m_testObj_sp->ConversationManager::vFsmPrioritizeConversation( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmPrioritizeConversation on this Plugin.
///
/// Expected result:
///    m_pMsgWaitingForCancel is set nullptr.
TEST_F( UTConversationManager, vFsmPrioritizeConversation_cancelled )
{
   //set priority to Conversation
   m_mockConversation_sp->mock_setTesterPriority( 0x2U );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );
   ukernel::Message*    msg_p { new ukernel::Message( msg_sp ) };

   msg_p->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_p->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->ConversationManager::vFsmPrioritizeConversation( msg_p );
   EXPECT_NE( nullptr, m_testObj_sp->m_pMsgWaitingForCancel );

   // no need to delete pMsg here, because it will be deleted at vFsmPrioritizeConversation()
   // TODO confirm pMsg already deleted. (we confirmed to get assert if we call delete here.)
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmPrioritizeConversation on this Plugin.
///
/// Expected result:
///    m_pMsgWaitingForCancel is set nullptr.
TEST_F( UTConversationManager, vFsmPrioritizeConversation_Priority_not_Set_cancelled )
{
   //set priority to Conversation
   m_mockConversation_sp->mock_setTesterPriority( 0x1U );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );
   ukernel::Message*    msg_p { new ukernel::Message( msg_sp ) };

   m_testObj_sp->ConversationManager::vFsmPrioritizeConversation( msg_p );
   EXPECT_NE( nullptr, m_testObj_sp->m_pMsgWaitingForCancel );

   // no need to delete pMsg here, because it will be deleted at vFsmPrioritizeConversation()
   // TODO confirm pMsg already deleted. (we confirmed to get assert if we call delete here.)
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmProcessRequest on this Plugin.
///
/// Expected result:
///    postEvent() is called once.
TEST_F( UTConversationManager, vFsmProcessRequest )
{
   ukernel::Message* msg_sp { new ukernel::Message() };

   EXPECT_CALL( *m_mockConversation_sp, postEvent( _ ) ).WillOnce( Invoke( this, &UTConversationManager::fakeConversationReceivedRequestEvent ) );
   m_testObj_sp->ConversationManager::vFsmProcessRequest( msg_sp );

   // no need to delete pMsg here, because it will be deleted at vFsmProcessRequest()
   // TODO confirm pMsg already deleted. (we confirmed to get assert if we call delete here.)
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmProcessRequest on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, vFsmProcessRequest_Message_is_nullptr )
{
   // pMsg is null
   m_testObj_sp->ConversationManager::vFsmProcessRequest( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmRejectRequestDueToPrioritization on this Plugin.
///
/// Expected result:
///    pMsg is deleted.
TEST_F( UTConversationManager, vFsmRejectRequestDueToPrioritization )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 psMsg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   psMsg->setPropertyUInt64( "TesterAddress", 0x123U );
   psMsg->setPropertyUInt64( "TesterPriority", 0x01 );
   ukernel::Message* msg_sp { new ukernel::Message( psMsg ) };

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineUds_sp.get();

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );

   m_testObj_sp->ConversationManager::vFsmRejectRequestDueToPrioritization( msg_sp );

   // no need to delete pMsg here, because it will be deleted at vFsmRejectRequestDueToPrioritization()
   // TODO confirm pMsg already deleted. (we confirmed to get assert if we call delete here.)
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmRejectRequestDueToPrioritization on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, vFsmRejectRequestDueToPrioritization_Message_is_nullptr )
{
   // pMsg is null
   m_testObj_sp->ConversationManager::vFsmRejectRequestDueToPrioritization( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmRejectRequestSilently on this Plugin.
///
/// Expected result:
///    pMsg is deleted.
TEST_F( UTConversationManager, vFsmRejectRequestSilently )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 psMsg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   psMsg->setPropertyUInt64( "TesterAddress", 0x123U );
   psMsg->setPropertyUInt64( "TesterPriority", 0x01 );
   ukernel::Message* msg_sp { new ukernel::Message( psMsg ) };

   // msg_sp is not null
   m_testObj_sp->ConversationManager::vFsmRejectRequestSilently( msg_sp );

   // no need to delete pMsg here, because it will be deleted at vFsmRejectRequestSilently()
   // TODO confirm pMsg already deleted. (we confirmed to get assert if we call delete here.)
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmRejectRequestSilently on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, vFsmRejectRequestSilently_Message_is_nullptr )
{
   // pMsg is null
   m_testObj_sp->ConversationManager::vFsmRejectRequestSilently( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmRequestCancellation on this Plugin.
///
/// Expected result:
///    postEvent() is called once.
TEST_F( UTConversationManager, vFsmRequestCancellation )
{
   EXPECT_CALL( *m_mockConversation_sp, postEvent( _ ) ).WillOnce( Invoke( this, &UTConversationManager::fakeConversationCancelRequestEvent ) );

   m_testObj_sp->ConversationManager::vFsmRequestCancellation( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmResetSessionToDefault on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, vFsmResetSessionToDefault )
{
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** outEngineServer_pp ) -> tDiaResult
         {
            if( nullptr != outEngineServer_pp )
            {
               *outEngineServer_pp = m_mockEngineUds_sp.get();

               return DIA_SUCCESS;
            }

            return DIA_FAILED;
         } );
   EXPECT_CALL( m_mockEngineServer, getActiveSession() ).WillOnce( Return( m_mockSession_p ) );
   m_testObj_sp->ConversationManager::vFsmResetSessionToDefault( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmResetSessionToDefault on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, vFsmResetSessionToDefault_invalid_DiagSessionUds_Instance )
{
   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;
   EXPECT_CALL( m_mockEngineServer, getActiveSession() ).Times( 0 ).WillOnce( Return( m_mockSession_p ) );
   m_testObj_sp->ConversationManager::vFsmResetSessionToDefault( nullptr );
   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmResetToNext on this Plugin.
///
/// Expected result:
///    acceptEvent(evConversationCancelled) is called once.
TEST_F( UTConversationManager, vFsmResetToNext )
{
   dia_ConversationManagerFSM::dia_MockFsm* mockFsm_p { new dia_ConversationManagerFSM::dia_MockFsm() };
   dia_ConversationManagerFSM::Fsm*         currentFsm { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationCancelled ), _ ) ).Times( 1 );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 psMsg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   psMsg->setPropertyUInt64( "TesterAddress", 0x123U );
   psMsg->setPropertyUInt64( "TesterPriority", 0x01 );
   m_testObj_sp->setWaitingForCancel( psMsg );

   m_testObj_sp->ConversationManager::vFsmResetToNext( nullptr );

   EXPECT_EQ( nullptr, m_testObj_sp->m_pMsgWaitingForCancel );

   ::usleep( 100000 ); // waiting for the ConversationManager thread to call acceptEvent(). (0.1s)
   m_testObj_sp->setFsm( currentFsm );
   delete mockFsm_p;
   mockFsm_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call areNoConversationsActive on this Plugin.
///
/// Expected result:
///    Test functions return always TRUE.
TEST_F( UTConversationManager, noConversationsActive )
{
   ASSERT_EQ( true, m_testObj_sp->ConversationManager::areNoConversationsActive( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call areNonDefaultConversationsActive on this Plugin.
///
/// Expected result:
///    Test functions return TRUE/FALSE.
TEST_F( UTConversationManager, nonDefaultConversationsActive )
{
   m_testObj_sp->mock_setNonDefaultSession( true );
   ASSERT_EQ( true, m_testObj_sp->ConversationManager::areNonDefaultConversationsActive( nullptr ) );

   m_testObj_sp->mock_setNonDefaultSession( false );
   ASSERT_EQ( false, m_testObj_sp->ConversationManager::areNonDefaultConversationsActive( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call isClientAlreadyAssigned on this Plugin.
///
/// Expected result:
///    Test functions return TRUE.
TEST_F( UTConversationManager, isClientAlreadyAssigned_Assigned )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01 );
   ukernel::Message* msg_p { new ukernel::Message( msg_sp ) };

   //set TesterAddress to Conversation
   m_mockConversation_sp->mock_setTesterAddress( 0x123U );

   ASSERT_EQ( true, m_testObj_sp->ConversationManager::isClientAlreadyAssigned( msg_p ) );

   delete msg_p;
   msg_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call isClientAlreadyAssigned on this Plugin.
///
/// Expected result:
///    Test functions return FALSE.
TEST_F( UTConversationManager, isClientAlreadyAssigned_not_Assigned_with_Message_is_Nullptr )
{
   ASSERT_EQ( false, m_testObj_sp->ConversationManager::isClientAlreadyAssigned( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call isClientAlreadyAssigned on this Plugin.
///
/// Expected result:
///    Test functions return TRUE.
TEST_F( UTConversationManager, isClientAlreadyAssigned_not_Assigned_with_no_TesterAddress )
{
   // TesterAddress is not set
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );
   ukernel::Message*    msg_p { new ukernel::Message( msg_sp ) };

   ASSERT_EQ( false, m_testObj_sp->ConversationManager::isClientAlreadyAssigned( msg_p ) );

   delete msg_p;
   msg_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call isClientAlreadyAssigned on this Plugin.
///
/// Expected result:
///    Test functions return TRUE.
TEST_F( UTConversationManager, isClientAlreadyAssigned_not_Assigned_with_Another_Tester )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 psMsg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   psMsg->setPropertyUInt64( "TesterAddress", 0x123U );
   psMsg->setPropertyUInt64( "TesterPriority", 0x01 );
   ukernel::Message* msg_p { new ukernel::Message( psMsg ) };

   //set TesterAddress to Conversation
   m_mockConversation_sp->mock_setTesterAddress( 0x456U );

   ASSERT_EQ( false, m_testObj_sp->ConversationManager::isClientAlreadyAssigned( msg_p ) );

   delete msg_p;
   msg_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call isConversationBusy on this Plugin.
///
/// Expected result:
///    Test functions return TRUE/FALSE.
TEST_F( UTConversationManager, isConversationBusy )
{
   m_mockConversation_sp->mock_setRequestStatus( true );
   ASSERT_EQ( true, m_testObj_sp->ConversationManager::isConversationBusy( nullptr ) );

   m_mockConversation_sp->mock_setRequestStatus( false );
   ASSERT_EQ( false, m_testObj_sp->ConversationManager::isConversationBusy( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call isConversationReplacementRequired on this Plugin.
///
/// Expected result:
///    Test functions return TRUE.
TEST_F( UTConversationManager, isConversationReplacementRequired_replace_required_with_MsgWaitingForCancel_is_not_nullptr )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->setWaitingForCancel( msg_sp );
   ASSERT_EQ( true, m_testObj_sp->ConversationManager::isConversationReplacementRequired( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call isConversationReplacementRequired on this Plugin.
///
/// Expected result:
///    Test functions return FALSE.
TEST_F( UTConversationManager, isConversationReplacementRequired_replace_not_required_with_MsgWaitingForCancel_is_nullptr )
{
   m_testObj_sp->setWaitingForCancel( nullptr );
   ASSERT_EQ( false, m_testObj_sp->ConversationManager::isConversationReplacementRequired( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call isMaxNumberOfConversationsReached on this Plugin.
///
/// Expected result:
///    Test functions return TRUE/FALSE.
TEST_F( UTConversationManager, isMaxNumberOfConversationsReached )
{
   m_mockConversation_sp->mock_setRequestStatus( true );
   ASSERT_EQ( true, m_testObj_sp->ConversationManager::isMaxNumberOfConversationsReached( nullptr ) );

   m_mockConversation_sp->mock_setRequestStatus( false );
   ASSERT_EQ( false, m_testObj_sp->ConversationManager::isMaxNumberOfConversationsReached( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getResponseOnSecondDeclinedRequest on this Plugin.
///
/// Expected result:
///    Test functions return TRUE/FALSE.
TEST_F( UTConversationManager, getResponseOnSecondDeclinedRequest )
{
   m_testObj_sp->mock_setIsResponseOnSecondDeclinedRequest( true );
   ASSERT_EQ( true, m_testObj_sp->ConversationManager::getResponseOnSecondDeclinedRequest() );

   m_testObj_sp->mock_setIsResponseOnSecondDeclinedRequest( false );
   ASSERT_EQ( false, m_testObj_sp->ConversationManager::getResponseOnSecondDeclinedRequest() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getConversation on this Plugin.
///
/// Expected result:
///    Test functions return std::shared_ptr<Conversation>.
TEST_F( UTConversationManager, getConversation )
{
   std::shared_ptr<Conversation> pConversation = m_testObj_sp->ConversationManager::getConversation();

   ASSERT_EQ( m_mockConversation_sp, pConversation );
   ASSERT_EQ( "MockConversation", pConversation->getName() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call getConversationSession on this Plugin.
///
/// Expected result:
///    Test functions return std::shared_ptr<ConversationSessionListener>.
TEST_F( UTConversationManager, getConversationSession )
{
   std::shared_ptr<ConversationSessionListener> pListener = std::make_shared<ConversationSessionListener>( "MyTestConversationObject" );

   m_testObj_sp->mock_setConversationSessionListener( pListener );

   std::shared_ptr<ConversationSessionListener> pConversationSessionListener = m_testObj_sp->ConversationManager::getConversationSession();

   ASSERT_EQ( pListener, pConversationSessionListener );
   ASSERT_EQ( "MyTestConversationObject", pConversationSessionListener->getName() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call setNonDefaultSession and getNonDefaultSession on this Plugin.
///
/// Expected result:
///    getNonDefaultSession is set TRUE/FALSE.
TEST_F( UTConversationManager, set_getNonDefaultSession )
{
   m_testObj_sp->ConversationManager::setNonDefaultSession( true );
   ASSERT_EQ( true, m_testObj_sp->ConversationManager::getNonDefaultSession() );

   m_testObj_sp->ConversationManager::setNonDefaultSession( false );
   ASSERT_EQ( false, m_testObj_sp->ConversationManager::getNonDefaultSession() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call isS3TimerRequired on this Plugin.
///
/// Expected result:
///    isS3TimerRequired is set FALSE.
TEST_F( UTConversationManager, isS3TimerRequired_not_required_with_sessionDefault )
{
   std::vector<uint8_t> buffer = { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, defsUds::DIA_C_U8_UDS_SESSION_DEFAULT };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   m_mockConversation_sp->setSessionChangeIsActive( msg_sp );

   EXPECT_EQ( false, m_testObj_sp->ConversationManager::isS3TimerRequired( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call isS3TimerRequired on this Plugin.
///
/// Expected result:
///    isS3TimerRequired is set TRUE.
TEST_F( UTConversationManager, isS3TimerRequired_not_required_with_sessionNonDefault )
{
   std::vector<uint8_t> buffer = { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   m_mockConversation_sp->setSessionChangeIsActive( msg_sp );

   EXPECT_EQ( true, m_testObj_sp->ConversationManager::isS3TimerRequired( nullptr ) );
}

// ----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
