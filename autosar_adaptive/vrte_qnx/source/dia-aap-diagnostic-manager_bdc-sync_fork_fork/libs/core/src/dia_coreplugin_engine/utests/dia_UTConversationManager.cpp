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
#include <dia_utilities.h>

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

   tDiaResult fakeConversationRequestProcessedEvent( std::shared_ptr<ukernel::Event>& f_event_sp );
   tDiaResult fakeConversationIdleEvent( std::shared_ptr<ukernel::Event>& f_event_sp );
   tDiaResult fakeConversationReceived_TpEvent( std::shared_ptr<ukernel::Event>& f_event_sp );
   tDiaResult fakeConversationReceivedRequestEvent( std::shared_ptr<ukernel::Event>& f_event_sp );
   tDiaResult fakeConversationCancelRequestEvent( std::shared_ptr<ukernel::Event>& f_event_sp );
   tDiaResult fakeConversationReceptionCanceledEvent( std::shared_ptr<ukernel::Event>& f_event_sp );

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

tDiaResult UTConversationManager::fakeConversationRequestProcessedEvent( std::shared_ptr<ukernel::Event>& f_event_sp )
{
   EXPECT_STREQ( "EV_CONVERSATION_FSM_EVENT_REQUEST_PROCESSED", f_event_sp->getName().c_str() );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult UTConversationManager::fakeConversationIdleEvent( std::shared_ptr<ukernel::Event>& f_event_sp )
{
   EXPECT_STREQ( "EV_CONVERSATION_FSM_EVENT_IDLE", f_event_sp->getName().c_str() );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult UTConversationManager::fakeConversationReceived_TpEvent( std::shared_ptr<ukernel::Event>& f_event_sp )
{
   EXPECT_STREQ( "EV_CONVERSATION_FSM_EVENT_RECEIVED_TP", f_event_sp->getName().c_str() );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult UTConversationManager::fakeConversationReceivedRequestEvent( std::shared_ptr<ukernel::Event>& f_event_sp )
{
   EXPECT_STREQ( "EV_CONVERSATION_FSM_EVENT_RECEIVED_REQUEST", f_event_sp->getName().c_str() );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult UTConversationManager::fakeConversationCancelRequestEvent( std::shared_ptr<ukernel::Event>& f_event_sp )
{
   EXPECT_STREQ( "EV_CONVERSATION_FSM_EVENT_CANCEL_REQUEST", f_event_sp->getName().c_str() );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

tDiaResult UTConversationManager::fakeConversationReceptionCanceledEvent( std::shared_ptr<ukernel::Event>& f_event_sp )
{
   EXPECT_STREQ( "EV_CONVERSATION_FSM_EVENT_RECEPTION_CANCELED", f_event_sp->getName().c_str() );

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
   ukernel::releaseInstanceOfInterfaceManager();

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
///    Call tearDown() while there are nullptr conversations in repo.
///
/// Expected result:
///    Returns DIA_FAILED.
TEST_F( UTConversationManager, tearDown_with_nullptr_conversation_coverage )
{
   m_testObj_sp->m_conversationsRepo.push_back( nullptr );

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->ConversationManager::tearDown() );

   m_testObj_sp->m_conversationsRepo.clear();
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

   ASSERT_NE( nullptr, m_testObj_sp->m_fsm_p->mOnProcessEvent );
   ASSERT_NE( nullptr, m_testObj_sp->m_fsm_p->mOnDeferEvent );
   ASSERT_NE( nullptr, m_testObj_sp->m_fsm_p->mOnTriggerEvent );

   // call callback set to FSM
   m_testObj_sp->m_fsm_p->mOnProcessEvent( "evUnknown", "Active" );
   m_testObj_sp->m_fsm_p->mOnDeferEvent( "evUnknown", "Active" );
   m_testObj_sp->m_fsm_p->mOnTriggerEvent( "evUnknown", "Active" );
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

   msg_sp->setPropertyUInt64( static_cast<std::string>( "TesterAddress" ), 0x0767U );

   m_testObj_sp->ConversationManager::postDiagnosticRequestStartOfReception( msg_sp );

   m_testObj_sp->mock_setConversation( currentConversation );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postDiagnosticRequestStartOfReception on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, postDiagnosticRequestStartOfReception_msg_is_nullptr )
{
   std::shared_ptr<ukernel::Message> msg_sp;

   m_testObj_sp->ConversationManager::postDiagnosticRequestStartOfReception( msg_sp );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postDiagnosticRequestStartOfReception on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, postDiagnosticRequestStartOfReception_ValidTesterAddress )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg_sp->setPropertyUInt64( static_cast<std::string>( "TesterAddress" ), 0x0767U );

   m_testObj_sp->ConversationManager::vFsmEstablishConversation( static_cast<void*>( msg_sp.get() ) );

   // call with same tester address
   m_testObj_sp->ConversationManager::postDiagnosticRequestStartOfReception( msg_sp );

   // call with another tester address
   msg_sp->setPropertyUInt64( static_cast<std::string>( "TesterAddress" ), 0x0787U );
   m_testObj_sp->ConversationManager::postDiagnosticRequestStartOfReception( msg_sp );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postDeactivateConversationEvent on this Plugin.
///
/// Expected result:
///    acceptEvent(evDeactivateConversation) is called once.
TEST_F( UTConversationManager, postDeactivateConversationEvent )
{
   dia_ConversationManagerFSM::MockFsmBehaviour* mockBehaviour_p { new dia_ConversationManagerFSM::MockFsmBehaviour() };
   dia_ConversationManagerFSM::MockFsm*          mockFsm_p { new dia_ConversationManagerFSM::MockFsm( mockBehaviour_p ) };
   dia_ConversationManagerFSM::Fsm*              currentFsm_p { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evDeactivateConversation ), _ ) ).Times( 1 );

   m_testObj_sp->postDeactivateConversationEvent( m_mockConversation_sp.get() );

   ukernel::utils::sleep_ms( 100U ); // waiting for the ConversationManager thread to call acceptEvent().
   m_testObj_sp->setFsm( currentFsm_p );

   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call postDeactivateConversationEvent on this Plugin and pass a nullptr.
///
/// Expected result:
///    acceptEvent(evDeactivateConversation) is called once.
TEST_F( UTConversationManager, postDeactivateConversationEventNullptr )
{
   dia_ConversationManagerFSM::MockFsmBehaviour* mockBehaviour_p { new dia_ConversationManagerFSM::MockFsmBehaviour() };
   dia_ConversationManagerFSM::MockFsm*          mockFsm_p { new dia_ConversationManagerFSM::MockFsm( mockBehaviour_p ) };
   dia_ConversationManagerFSM::Fsm*              currentFsm_p { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evDeactivateConversation ), _ ) ).Times( 0 );

   m_testObj_sp->postDeactivateConversationEvent( nullptr );

   ukernel::utils::sleep_ms( 100U ); // waiting for the ConversationManager thread to call acceptEvent().
   m_testObj_sp->setFsm( currentFsm_p );

   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call handleDiagnosticRequest on this Plugin.
///
/// Expected result:
///    acceptEvent(evReceivedRequest) is called once.
///    Test functions return DIA_SUCCESS.
TEST_F( UTConversationManager, handleDiagnosticRequest )
{
   dia_ConversationManagerFSM::MockFsmBehaviour* mockBehaviour_p { new dia_ConversationManagerFSM::MockFsmBehaviour() };
   dia_ConversationManagerFSM::MockFsm*          mockFsm_p { new dia_ConversationManagerFSM::MockFsm( mockBehaviour_p ) };
   dia_ConversationManagerFSM::Fsm*              currentFsm_p { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evReceivedRequest ), _ ) ).Times( 1 );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleDiagnosticRequest( msg_sp ) );

   ukernel::utils::sleep_ms( 100U ); // waiting for the ConversationManager thread to call acceptEvent().
   m_testObj_sp->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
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

   msg_sp->setPropertyBool( "FunctionalAddressed", true );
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
///    Call handleDiagnosticResponseACK on this Plugin.
///
/// Expected result:
///    acceptEvent(evConversationUpdate) is never called.
///    Test functions return DIA_SUCCESS.
///    m_IsSetDefaultSessionInternally is FALSE
TEST_F( UTConversationManager, handleDiagnosticResponseACK )
{
   dia_ConversationManagerFSM::MockFsmBehaviour* mockBehaviour_p { new dia_ConversationManagerFSM::MockFsmBehaviour() };
   dia_ConversationManagerFSM::MockFsm*          mockFsm_p { new dia_ConversationManagerFSM::MockFsm( mockBehaviour_p ) };
   dia_ConversationManagerFSM::Fsm*              currentFsm_p { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationUpdate ), _ ) ).Times( 1 );

   // set isSessionChange, requestedSession
   std::vector<uint8_t> udsbuffer   = { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, defsUds::DIA_C_U8_UDS_SESSION_DEFAULT };
   auto                 pSessionMsg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( udsbuffer ) );

   m_mockConversation_sp->mock_setTesterAddress( 0x123U );
   m_mockConversation_sp->setSessionChangeIsActive( pSessionMsg );

   // set m_IsSetDefaultSessionInternally
   m_testObj_sp->ConversationManager::vFsmResetSessionToDefault( nullptr );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleDiagnosticResponseACK( nullptr, DIA_SUCCESS, 0x123U ) );
   EXPECT_EQ( false, m_testObj_sp->m_IsSetDefaultSessionInternally );

   ukernel::utils::sleep_ms( 100U ); // waiting for the ConversationManager thread to call acceptEvent().
   m_testObj_sp->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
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
   dia_ConversationManagerFSM::MockFsmBehaviour* mockBehaviour_p { new dia_ConversationManagerFSM::MockFsmBehaviour() };
   dia_ConversationManagerFSM::MockFsm*          mockFsm_p { new dia_ConversationManagerFSM::MockFsm( mockBehaviour_p ) };
   dia_ConversationManagerFSM::Fsm*              currentFsm_p { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationUpdate ), _ ) ).Times( 1 );

   // set isSessionChange, requestedSession
   std::vector<uint8_t> udsbuffer   = { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED };
   auto                 pSessionMsg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( udsbuffer ) );

   m_mockConversation_sp->mock_setTesterAddress( 0x123U );
   m_mockConversation_sp->setSessionChangeIsActive( pSessionMsg );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleDiagnosticResponseACK( nullptr, DIA_SUCCESS, 0x123U ) );
   EXPECT_EQ( false, m_testObj_sp->m_IsSetDefaultSessionInternally );

   ukernel::utils::sleep_ms( 100U ); // waiting for the ConversationManager thread to call acceptEvent().
   m_testObj_sp->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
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
   dia_ConversationManagerFSM::MockFsmBehaviour* mockBehaviour_p { new dia_ConversationManagerFSM::MockFsmBehaviour() };
   dia_ConversationManagerFSM::MockFsm*          mockFsm_p { new dia_ConversationManagerFSM::MockFsm( mockBehaviour_p ) };
   dia_ConversationManagerFSM::Fsm*              currentFsm_p { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationUpdate ), _ ) ).Times( 1 );

   // set isSessionChange, requestedSession
   std::vector<uint8_t> udsbuffer   = { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, defsUds::DIA_C_U8_UDS_SESSION_DEFAULT };
   auto                 pSessionMsg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( udsbuffer ) );

   m_mockConversation_sp->mock_setTesterAddress( 0x123U );
   m_mockConversation_sp->setSessionChangeIsActive( pSessionMsg );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleDiagnosticResponseACK( nullptr, DIA_SUCCESS, 0x123U ) );
   EXPECT_EQ( false, m_testObj_sp->m_IsSetDefaultSessionInternally );

   ukernel::utils::sleep_ms( 100U ); // waiting for the ConversationManager thread to call acceptEvent().
   m_testObj_sp->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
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
   dia_ConversationManagerFSM::MockFsmBehaviour* mockBehaviour_p { new dia_ConversationManagerFSM::MockFsmBehaviour() };
   dia_ConversationManagerFSM::MockFsm*          mockFsm_p { new dia_ConversationManagerFSM::MockFsm( mockBehaviour_p ) };
   dia_ConversationManagerFSM::Fsm*              currentFsm_p { m_testObj_sp->getFsm() };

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

   m_mockConversation_sp->mock_setTesterAddress( 0x123U );

   m_testObj_sp->ConversationManager::vFsmResetSessionToDefault( m_mockConversation_sp.get() );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleDiagnosticResponseACK( nullptr, DIA_SUCCESS, 0x123U ) );
   EXPECT_EQ( true, m_testObj_sp->m_IsSetDefaultSessionInternally );

   ukernel::utils::sleep_ms( 100U ); // waiting for the ConversationManager thread to call acceptEvent().
   m_testObj_sp->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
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
///    m_conversationsRepo is empty.
///    Test functions return DIA_FAILED.
TEST_F( UTConversationManager, handleCommChannelNotification_m_conversationsRepo_isEmpty )
{
   m_testObj_sp->m_conversationsRepo.clear();
   ASSERT_TRUE( m_testObj_sp->m_conversationsRepo.empty() );

   uint16_t testerAddress { 0x123U };

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->ConversationManager::handleCommChannelNotification( udd::udd_IDriver::eNotification::REQUEST_PROCESSED, testerAddress, msg_sp ) );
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
///    m_msgWaitingForCancel_sp is nullptr
TEST_F( UTConversationManager, handleDeactivated )
{
   dia_ConversationManagerFSM::MockFsmBehaviour* mockBehaviour_p { new dia_ConversationManagerFSM::MockFsmBehaviour() };
   dia_ConversationManagerFSM::MockFsm*          mockFsm_p { new dia_ConversationManagerFSM::MockFsm( mockBehaviour_p ) };
   dia_ConversationManagerFSM::Fsm*              currentFsm_p { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationCancelled ), _ ) ).Times( 1 );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->setWaitingForCancel( msg_sp );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleDeactivated() );
   EXPECT_EQ( nullptr, m_testObj_sp->m_msgWaitingForCancel_sp );

   ukernel::utils::sleep_ms( 100U ); // waiting for the ConversationManager thread to call acceptEvent().
   m_testObj_sp->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call handleDeactivated on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
///    m_msgWaitingForCancel_sp is nullptr
TEST_F( UTConversationManager, handleDeactivated_MsgWaitingForCancel_is_nullptr )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::handleDeactivated() );
   EXPECT_EQ( nullptr, m_testObj_sp->m_msgWaitingForCancel_sp );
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

   msg->setPropertyBool( "FunctionalAddressed", true );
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
   msg->setPropertyBool( "FunctionalAddressed", true );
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
   msg->setPropertyBool( "FunctionalAddressed", false );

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
///    Test function returns DIA_E_INVALID_POINTER.
TEST_F( UTConversationManager, handleTesterPresentMessage_Message_is_nullptr )
{
   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->ConversationManager::handleTesterPresentMessage( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call isFunctionalTesterPresentMessageWithSuppressPosRespBit with nullptr message.
///
/// Expected result:
///    Test function returns false.
TEST_F( UTConversationManager, isFunctionalTesterPresentMessageWithSuppressPosRespBit_Message_is_nullptr )
{
   ASSERT_FALSE( m_testObj_sp->ConversationManager::isFunctionalTesterPresentMessageWithSuppressPosRespBit( nullptr ) );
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
   dia_ConversationManagerFSM::MockFsmBehaviour* mockBehaviour_p { new dia_ConversationManagerFSM::MockFsmBehaviour() };
   dia_ConversationManagerFSM::MockFsm*          mockFsm_p { new dia_ConversationManagerFSM::MockFsm( mockBehaviour_p ) };
   dia_ConversationManagerFSM::Fsm*              currentFsm_p { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationUpdate ), _ ) ).Times( 1 );

   m_testObj_sp->vOnSessionChanged( defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, defsUds::DIA_C_U8_UDS_SESSION_DEFAULT );
   EXPECT_EQ( true, m_testObj_sp->getNonDefaultSession() );

   ukernel::utils::sleep_ms( 100U ); // waiting for the ConversationManager thread to call acceptEvent().
   m_testObj_sp->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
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
   dia_ConversationManagerFSM::MockFsmBehaviour* mockBehaviour_p { new dia_ConversationManagerFSM::MockFsmBehaviour() };
   dia_ConversationManagerFSM::MockFsm*          mockFsm_p { new dia_ConversationManagerFSM::MockFsm( mockBehaviour_p ) };
   dia_ConversationManagerFSM::Fsm*              currentFsm_p { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationUpdate ), _ ) ).Times( 1 );

   m_testObj_sp->vOnSessionChanged( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING );
   ukernel::utils::sleep_ms( 250U );
   EXPECT_EQ( false, m_testObj_sp->getNonDefaultSession() );

   ukernel::utils::sleep_ms( 100U ); // waiting for the ConversationManager thread to call acceptEvent().
   m_testObj_sp->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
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
///    Call initializeEngineUds on this Plugin.
///
/// Expected result:
///    ( void ) m_engineUds_p is already set
TEST_F( UTConversationManager, initializeEngineUds_m_engineUds_p_is_set )
{
   m_testObj_sp->m_engineUds_p = static_cast<dia::engine::EngineUds*>( m_mockEngineUds_sp.get() );
   ASSERT_NE( nullptr, m_testObj_sp->m_engineUds_p );

   m_testObj_sp->initializeEngineUds();
}

// ----------------------------------------------------------------------------

/// Description:
///    Call setWaitingForCancel on this Plugin.
///
/// Expected result:
///    m_msgWaitingForCancel_sp is set nullptr.
TEST_F( UTConversationManager, setWaitingForCancel )
{
   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->ConversationManager::setWaitingForCancel( msg_sp );
   EXPECT_NE( nullptr, m_testObj_sp->m_msgWaitingForCancel_sp );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call sendBusyRepeatWithCondition on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, sendBusyRepeatWithCondition )
{
   m_testObj_sp->mock_set_m_isResponseOnSecondDeclinedRequest( true );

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
   m_testObj_sp->mock_set_m_isResponseOnSecondDeclinedRequest( true );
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
   m_testObj_sp->mock_set_m_isResponseOnSecondDeclinedRequest( false );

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
///    m_isResponseOnSecondDeclinedRequest is set to TRUE.
TEST_F( UTConversationManager, setResponseOnSecondDeclinedRequest )
{
   auto mConfigurationItemDCM    = std::make_unique<ukernel::ConfigurationItem>( "DCM" );
   auto diagCommonPropConfigItem = std::make_unique<ukernel::ConfigurationItem>( "DiagnosticCommonProps" );

   diagCommonPropConfigItem->setAttributeByID( "ResponseOnSecondDeclinedRequest", true );
   mConfigurationItemDCM->addChild( diagCommonPropConfigItem );
   auto cfg_up = std::make_unique<ukernel::Configuration>( "Test" );

   cfg_up->addConfigItem( mConfigurationItemDCM );

   ukernel::ConfigurationManager* m_pConfigMgr { nullptr };

   m_pConfigMgr = ukernel::getInstanceOfConfigurationManager();

   m_pConfigMgr->addConfiguration( "TestConfig", std::move( cfg_up ) );

   m_testObj_sp->mock_set_m_isResponseOnSecondDeclinedRequest( false );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::setResponseOnSecondDeclinedRequest() );

   //check m_isResponseOnSecondDeclinedRequest
   ASSERT_EQ( true, m_testObj_sp->getResponseOnSecondDeclinedRequest() );

   ukernel::releaseInstanceOfConfigurationManager();
}

// ----------------------------------------------------------------------------

/// Description:
///    Call setResponseOnSecondDeclinedRequest on this Plugin.
///
/// Expected result:
///    Test functions return DIA_E_NOT_FOUND.
///    There is no attribute for ResponseOnSecondDeclinedRequest.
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

   m_testObj_sp->ConversationManager::resetRequestStatus( *m_mockConversation_sp );
   ASSERT_EQ( false, m_mockConversation_sp->getRequestStatus() );

   // Conversation' RequestStatus is false
   m_testObj_sp->ConversationManager::resetRequestStatus( *m_mockConversation_sp );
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

   m_testObj_sp->ConversationManager::setRequestStatus( *m_mockConversation_sp );
   ASSERT_EQ( true, m_mockConversation_sp->getRequestStatus() );

   // Conversation' RequestStatus is true
   m_testObj_sp->ConversationManager::setRequestStatus( *m_mockConversation_sp );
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
   dia_ConversationManagerFSM::MockFsmBehaviour* mockBehaviour_p { new dia_ConversationManagerFSM::MockFsmBehaviour() };
   dia_ConversationManagerFSM::MockFsm*          mockFsm_p { new dia_ConversationManagerFSM::MockFsm( mockBehaviour_p ) };
   dia_ConversationManagerFSM::Fsm*              currentFsm_p { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evReceivedRequest ), _ ) ).Times( 1 );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->ConversationManager::postReceivedRequestEvent( msg_sp );

   ukernel::utils::sleep_ms( 100U ); // waiting for the ConversationManager thread to call acceptEvent().
   m_testObj_sp->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postReceivedRequestEvent on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, postReceivedRequestEvent_FSM_is_nullptr )
{
   //set m_fsm_p nullptr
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
   dia_ConversationManagerFSM::MockFsmBehaviour* mockBehaviour_p { new dia_ConversationManagerFSM::MockFsmBehaviour() };
   dia_ConversationManagerFSM::MockFsm*          mockFsm_p { new dia_ConversationManagerFSM::MockFsm( mockBehaviour_p ) };
   dia_ConversationManagerFSM::Fsm*              currentFsm_p { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationUpdate ), _ ) ).Times( 1 );

   m_testObj_sp->ConversationManager::postConversationUpdateEvent();

   ukernel::utils::sleep_ms( 100U ); // waiting for the ConversationManager thread to call acceptEvent().
   m_testObj_sp->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postConversationUpdateEvent on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, postConversationUpdateEvent_FSM_is_nullptr )
{
   //set m_fsm_p nullptr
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
   dia_ConversationManagerFSM::MockFsmBehaviour* mockBehaviour_p { new dia_ConversationManagerFSM::MockFsmBehaviour() };
   dia_ConversationManagerFSM::MockFsm*          mockFsm_p { new dia_ConversationManagerFSM::MockFsm( mockBehaviour_p ) };
   dia_ConversationManagerFSM::Fsm*              currentFsm_p { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationCancelled ), _ ) ).Times( 1 );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->ConversationManager::postConversationCancelledEvent( msg_sp );

   ukernel::utils::sleep_ms( 100U ); // waiting for the ConversationManager thread to call acceptEvent().
   m_testObj_sp->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call postConversationCancelledEvent on this Plugin.
///
/// Expected result:
///    Should increase code coverage.
TEST_F( UTConversationManager, postConversationCancelledEvent_FSM_is_nullptr )
{
   //set m_fsm_p nullptr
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

   auto event_sp = std::make_shared<ukernel::Event>(
      std::string( "EV_CONVERSATION_MANAGER_POST_TEST_EVENT" ),
      [this, msg_sp]()
         {
            this->mockConfirmEventExecuted( msg_sp );
         }
      );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::postEvent( 0U, event_sp ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Call postEvent on this object and remove this event afterwards.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTConversationManager, postEventAndRemoveEvent )
{
   EXPECT_CALL( *this, mockConfirmEventExecuted( _ ) ).Times( 1 );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   auto event_sp = std::make_shared<ukernel::Event>(
      std::string( "EV_CONVERSATION_MANAGER_POST_TEST_EVENT" ),
      [this, msg_sp]()
         {
            ukernel::utils::sleep_ms( 10U );
            this->mockConfirmEventExecuted( msg_sp );
         }
      );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::postEvent( 0U, event_sp ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::postEvent( 0x42U, event_sp ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::removeAllEventsFromQueue( 0x42U ) );
   ASSERT_EQ( DIA_E_NOT_FOUND, m_testObj_sp->ConversationManager::removeAllEventsFromQueue( 0x42U ) );
   ukernel::utils::sleep_ms( 10U );
}

// ------------------------------------------------------------------------------------------------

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

   std::shared_ptr<ukernel::Event> event_sp { nullptr };

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->ConversationManager::postEvent( 0U, event_sp ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vThreadEntrypointObject on this Plugin.
///
/// Expected result:
///    postEvent() return DIA_SUCCESS
TEST_F( UTConversationManager, vThreadEntrypointObject_Succeed )
{
   //m_pMsgQueue is not null and getElement() success and event_sp is not null

   EXPECT_CALL( *this, mockConfirmEventExecuted( _ ) ).Times( 1 );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   std::shared_ptr<ukernel::Event> event_sp = std::make_shared<ukernel::Event>(
      std::string( "EV_CONVERSATION_MANAGER_POST_TEST_EVENT" ),
      [this, msg_sp]()
         {
            this->mockConfirmEventExecuted( msg_sp );
         }
      );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->ConversationManager::postEvent( 0U, event_sp ) );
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
///    DiagnosticServerAddress is set to specified value.
TEST_F( UTConversationManager, vFsmEstablishConversation )
{
   ukernel::Message* msg_sp { new ukernel::Message() };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_sp->setPropertyUInt64( "TesterPriority", 0x01U );
   msg_sp->setPropertyUInt64( "TargetAddress", 0x747U );

   m_mockConversation_sp->mock_setTesterAddress( 0x456U );
   m_mockConversation_sp->mock_setTesterPriority( 0x02U );
   m_mockConversation_sp->setDiagnosticServerAddress( 0x767U );

   // TesterAddress, Priority and Server Address are set
   m_testObj_sp->ConversationManager::vFsmEstablishConversation( msg_sp );

   ASSERT_EQ( 0x123U, m_mockConversation_sp->getTesterAddress() );
   ASSERT_EQ( 0x01U, m_mockConversation_sp->getTesterPriority() );
   ASSERT_EQ( 0x747U, m_mockConversation_sp->getDiagnosticServerAddress() );

   delete msg_sp;
   msg_sp = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmEstablishConversation while there is an active conversation and a nullptr one.
///
/// Expected result:
///    No conversation is established.
TEST_F( UTConversationManager, vFsmEstablishConversation_nullptr_conversation )
{
   uint8_t const  initialTesterPriority { 0x00U };
   uint16_t const initialTesterAddress { 0x787U };
   uint16_t const initialTargetAddress { 0x7A7U };

   ukernel::Message* msg_p { new ukernel::Message() };

   msg_p->setPropertyUInt64( "TesterAddress", 0x767U );
   msg_p->setPropertyUInt64( "TesterPriority", 0x01U );
   msg_p->setPropertyUInt64( "TargetAddress", 0x747U );

   m_mockConversation_sp->mock_setTesterAddress( initialTesterAddress );
   m_mockConversation_sp->mock_setTesterPriority( initialTesterPriority );
   m_mockConversation_sp->setDiagnosticServerAddress( initialTargetAddress );
   m_mockConversation_sp->setRequestStatus( true );

   // add a nullptr conversation
   m_testObj_sp->m_conversationsRepo.push_back( nullptr );

   m_testObj_sp->ConversationManager::vFsmEstablishConversation( msg_p );

   // TesterAddress, Priority and Server Address are the initial ones
   ASSERT_EQ( initialTesterAddress, m_mockConversation_sp->getTesterAddress() );
   ASSERT_EQ( initialTesterPriority, m_mockConversation_sp->getTesterPriority() );
   ASSERT_EQ( initialTargetAddress, m_mockConversation_sp->getDiagnosticServerAddress() );

   // cleanup
   m_testObj_sp->m_conversationsRepo.clear();

   delete msg_p;
   msg_p = nullptr;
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
///    DiagnosticServerAddress is set to default(0U).
TEST_F( UTConversationManager, vFsmEstablishConversation_testerAddress_priority_serverAddress_not_set )
{
   // TesterAddress and Priority is not set
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );
   ukernel::Message*    msg_sp { new ukernel::Message( msg ) };

   m_testObj_sp->ConversationManager::vFsmEstablishConversation( msg_sp );

   ASSERT_EQ( 0U, m_mockConversation_sp->getTesterAddress() );
   ASSERT_EQ( 0U, m_mockConversation_sp->getTesterPriority() );
   ASSERT_EQ( 0U, m_mockConversation_sp->getDiagnosticServerAddress() );

   delete msg_sp;
   msg_sp = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmPrioritizeConversation on this Plugin.
///
/// Expected result:
///    m_msgWaitingForCancel_sp is set nullptr.
TEST_F( UTConversationManager, vFsmPrioritizeConversation_rejected )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 waitMsg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   m_testObj_sp->setWaitingForCancel( waitMsg_sp );

   //set same priority to Conversation
   m_mockConversation_sp->mock_setTesterPriority( 0x01U );

   auto              msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );
   ukernel::Message* msg_p { new ukernel::Message( msg_sp ) };  //Msg is not deleted at vFsmPrioritizeConversation()

   msg_p->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_p->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->ConversationManager::vFsmPrioritizeConversation( msg_p );
   EXPECT_EQ( nullptr, m_testObj_sp->m_msgWaitingForCancel_sp );

   delete msg_p;
   msg_sp = nullptr;
}

/// Description:
///    Call vFsmPrioritizeConversation on this Plugin.
///
/// Expected result:
/// A higher priority tester will replace the active conversation in non-default session
/// ( void ) m_isNonDefaultSession is set to true.
TEST_F( UTConversationManager, vFsmPrioritizeConversation_m_isNonDefaultSession_is_true_higher_priority )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };

   ASSERT_EQ( nullptr, m_testObj_sp->m_msgWaitingForCancel_sp );

   m_mockConversation_sp->setActivityStatus( true );
   m_mockConversation_sp->setTesterAddress( 0x97U );
   m_mockConversation_sp->mock_setTesterPriority( 0x02U );

   ASSERT_EQ( true, m_mockConversation_sp->getActivityStatus() );
   ASSERT_EQ( 0x97U, m_mockConversation_sp->getTesterAddress() );
   ASSERT_EQ( 0x02U, m_mockConversation_sp->getTesterPriority() );

   auto              msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );
   ukernel::Message* msg_p { new ukernel::Message( msg_sp ) };  // Msg is deleted at handlePrioritizeConversation()

   msg_p->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_p->setPropertyUInt64( "TesterPriority", 0x01U );

   m_testObj_sp->m_isNonDefaultSession = true;
   ASSERT_EQ( true, m_testObj_sp->m_isNonDefaultSession );

   m_testObj_sp->ConversationManager::vFsmPrioritizeConversation( msg_p );

   ASSERT_NE( nullptr, m_testObj_sp->m_msgWaitingForCancel_sp );
   ASSERT_EQ( 0x97U, m_testObj_sp->m_conversationToBeReplaced_sp->getTesterAddress() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmPrioritizeConversation on this Plugin.
///
/// Expected result:
/// A lower priority tester will be rejected in non-default session
/// ( void ) m_isNonDefaultSession is set to true.
TEST_F( UTConversationManager, vFsmPrioritizeConversation_m_isNonDefaultSession_is_true_lower_priority )
{
   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 waitMsg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   m_testObj_sp->setWaitingForCancel( waitMsg_sp );
   ASSERT_NE( nullptr, m_testObj_sp->m_msgWaitingForCancel_sp );

   //set same priority to Conversation
   m_mockConversation_sp->setActivityStatus( true );
   m_mockConversation_sp->setTesterAddress( 0x97U );
   m_mockConversation_sp->mock_setTesterPriority( 0x01U );

   ASSERT_EQ( true, m_mockConversation_sp->getActivityStatus() );
   ASSERT_EQ( 0x97U, m_mockConversation_sp->getTesterAddress() );
   ASSERT_EQ( 0x01U, m_mockConversation_sp->getTesterPriority() );

   auto              msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );
   ukernel::Message* msg_p { new ukernel::Message( msg_sp ) };  // Msg is not deleted at handlePrioritizeConversation()

   msg_p->setPropertyUInt64( "TesterAddress", 0x123U );
   msg_p->setPropertyUInt64( "TesterPriority", 0x02U );

   m_testObj_sp->m_isNonDefaultSession = true;
   ASSERT_EQ( true, m_testObj_sp->m_isNonDefaultSession );

   m_testObj_sp->ConversationManager::vFsmPrioritizeConversation( msg_p );

   ASSERT_EQ( nullptr, m_testObj_sp->m_msgWaitingForCancel_sp );
   ASSERT_EQ( nullptr, m_testObj_sp->m_conversationToBeReplaced_sp );

   delete msg_p;
   msg_p = nullptr;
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
///    m_msgWaitingForCancel_sp is set nullptr.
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
   EXPECT_NE( nullptr, m_testObj_sp->m_msgWaitingForCancel_sp );

   // no need to delete pMsg here, because it will be deleted at vFsmPrioritizeConversation()
   // TODO confirm pMsg already deleted. (we confirmed to get assert if we call delete here.)
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmPrioritizeConversation on this Plugin.
///
/// Expected result:
///    m_msgWaitingForCancel_sp is set nullptr.
TEST_F( UTConversationManager, vFsmPrioritizeConversation_Priority_not_Set_cancelled )
{
   //set priority to Conversation
   m_mockConversation_sp->mock_setTesterPriority( 0x1U );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );
   ukernel::Message*    msg_p { new ukernel::Message( msg_sp ) };

   m_testObj_sp->ConversationManager::vFsmPrioritizeConversation( msg_p );
   EXPECT_NE( nullptr, m_testObj_sp->m_msgWaitingForCancel_sp );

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

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );
   m_mockConversation_sp->mock_setTesterAddress( 0x123U );

   EXPECT_CALL( *m_mockConversation_sp, postEvent( _ ) ).WillOnce( Invoke( this, &UTConversationManager::fakeConversationReceivedRequestEvent ) );
   m_testObj_sp->ConversationManager::vFsmProcessRequest( msg_sp );

   // no need to delete pMsg here, because it will be deleted at vFsmProcessRequest()
   // TODO confirm pMsg already deleted. (we confirmed to get assert if we call delete here.)
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmProcessRequest when there is no conversation assigned to the specified tester.
///
/// Expected result:
///    postEvent() is never called.
TEST_F( UTConversationManager, vFsmProcessRequest_Conversation_Nullptr )
{
   ukernel::Message* msg_p { new ukernel::Message() };

   msg_p->setPropertyUInt64( "TesterAddress", 0x123U );
   m_mockConversation_sp->mock_setTesterAddress( 0x767U );

   EXPECT_CALL( *m_mockConversation_sp, postEvent( _ ) ).Times( 0U );
   m_testObj_sp->ConversationManager::vFsmProcessRequest( msg_p );

   // no need to delete pMsg here, because it will be deleted at vFsmProcessRequest()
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
///    Call vFsmRequestCancellation when there is no conversation to be replaced.
///
/// Expected result:
///    Nothing should happen, test scenario added for code coverage.
TEST_F( UTConversationManager, vFsmRequestCancellation_satisfyConverage )
{
   m_testObj_sp->ConversationManager::setConversationToBeReplaced( nullptr );

   m_testObj_sp->ConversationManager::vFsmRequestCancellation( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmRequestCancellation on this Plugin.
///
/// Expected result:
///    postEvent() is called once.
TEST_F( UTConversationManager, vFsmRequestCancellation )
{
   m_testObj_sp->ConversationManager::setConversationToBeReplaced( m_mockConversation_sp );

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
   m_testObj_sp->ConversationManager::vFsmResetSessionToDefault( m_mockConversation_sp.get() );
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
   EXPECT_CALL( m_mockEngineServer, getActiveSession() ).Times( 0 );
   m_testObj_sp->ConversationManager::vFsmResetSessionToDefault( m_mockConversation_sp.get() );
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
   dia_ConversationManagerFSM::MockFsmBehaviour* mockBehaviour_p { new dia_ConversationManagerFSM::MockFsmBehaviour() };
   dia_ConversationManagerFSM::MockFsm*          mockFsm_p { new dia_ConversationManagerFSM::MockFsm( mockBehaviour_p ) };
   dia_ConversationManagerFSM::Fsm*              currentFsm_p { m_testObj_sp->getFsm() };

   m_testObj_sp->setFsm( mockFsm_p );
   EXPECT_CALL( *mockFsm_p, acceptEvent( Matcher<dia_ConversationManagerFSM::FsmEvent>( dia_ConversationManagerFSM::evConversationCancelled ), _ ) ).Times( 1 );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   auto                 psMsg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   psMsg->setPropertyUInt64( "TesterAddress", 0x123U );
   psMsg->setPropertyUInt64( "TesterPriority", 0x01 );
   m_testObj_sp->setWaitingForCancel( psMsg );

   m_testObj_sp->ConversationManager::vFsmResetToNext( nullptr );

   EXPECT_EQ( nullptr, m_testObj_sp->m_msgWaitingForCancel_sp );

   ukernel::utils::sleep_ms( 100U ); // waiting for the ConversationManager thread to call acceptEvent().
   m_testObj_sp->setFsm( currentFsm_p );
   delete mockFsm_p;
   mockFsm_p = nullptr;
   delete mockBehaviour_p;
   mockBehaviour_p = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmCancelDefaultConversations while there are no conversations active.
///
/// Expected result:
///    postEvent(evCancelRequest) is not called.
TEST_F( UTConversationManager, vFsmCancelDefaultConversations_noActiveConversations )
{
   std::shared_ptr<MockConversation> inactiveConversation_sp { std::make_shared<MockConversation>() };

   inactiveConversation_sp->mock_setActivityStatus( false );
   inactiveConversation_sp->mock_setRequestedSession( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT );

   m_testObj_sp->m_conversationsRepo.clear();
   m_testObj_sp->m_conversationsRepo.push_back( nullptr );
   m_testObj_sp->m_conversationsRepo.push_back( inactiveConversation_sp );

   EXPECT_CALL( *inactiveConversation_sp, postEvent( _ ) ).Times( 0U );

   // test
   m_testObj_sp->vFsmCancelDefaultConversations( nullptr );

   // cleanup
   m_testObj_sp->m_conversationsRepo.clear();
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmCancelDefaultConversations while there are no conversations in the Default session.
///
/// Expected result:
///    postEvent(evCancelRequest) is not called.
TEST_F( UTConversationManager, vFsmCancelDefaultConversations_noConversationsInDefaultSession )
{
   std::shared_ptr<MockConversation> nonDefaultConversation_sp { std::make_shared<MockConversation>() };

   nonDefaultConversation_sp->mock_setActivityStatus( true );
   nonDefaultConversation_sp->mock_setRequestedSession( defsUds::DIA_C_U8_UDS_SESSION_EXTENDED );

   m_testObj_sp->m_conversationsRepo.clear();
   m_testObj_sp->m_conversationsRepo.push_back( nullptr );
   m_testObj_sp->m_conversationsRepo.push_back( nonDefaultConversation_sp );

   EXPECT_CALL( *nonDefaultConversation_sp, postEvent( _ ) ).Times( 0U );

   // test
   m_testObj_sp->vFsmCancelDefaultConversations( nullptr );

   // cleanup
   m_testObj_sp->m_conversationsRepo.clear();
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmCancelDefaultConversations while we have both active Default and active non-Default conversations.
///
/// Expected result:
///    postEvent(evCancelRequest) is called for the active Default conversations.
TEST_F( UTConversationManager, vFsmCancelDefaultConversations_success )
{
   std::shared_ptr<MockConversation> defaultConversation1_sp { std::make_shared<MockConversation>() };
   std::shared_ptr<MockConversation> defaultConversation2_sp { std::make_shared<MockConversation>() };
   std::shared_ptr<MockConversation> nonDefaultConversation_sp { std::make_shared<MockConversation>() };

   defaultConversation1_sp->mock_setActivityStatus( true );
   defaultConversation1_sp->mock_setRequestedSession( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT );

   defaultConversation2_sp->mock_setActivityStatus( true );
   defaultConversation2_sp->mock_setRequestedSession( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT );

   nonDefaultConversation_sp->mock_setActivityStatus( true );
   nonDefaultConversation_sp->mock_setRequestedSession( defsUds::DIA_C_U8_UDS_SESSION_EXTENDED );

   m_testObj_sp->m_conversationsRepo.clear();
   m_testObj_sp->m_conversationsRepo.push_back( defaultConversation1_sp );
   m_testObj_sp->m_conversationsRepo.push_back( nonDefaultConversation_sp );
   m_testObj_sp->m_conversationsRepo.push_back( defaultConversation2_sp );

   EXPECT_CALL( *nonDefaultConversation_sp, postEvent( _ ) ).Times( 0U );
   EXPECT_CALL( *defaultConversation1_sp, postEvent( _ ) ).Times( 1U ).WillOnce( Invoke( this, &UTConversationManager::fakeConversationCancelRequestEvent ) );
   EXPECT_CALL( *defaultConversation2_sp, postEvent( _ ) ).Times( 1U ).WillOnce( Invoke( this, &UTConversationManager::fakeConversationCancelRequestEvent ) );

   // test
   m_testObj_sp->vFsmCancelDefaultConversations( nullptr );

   // cleanup
   m_testObj_sp->m_conversationsRepo.clear();
}

// ----------------------------------------------------------------------------

/// Description:
///    Call areNoConversationsActive on this Plugin.
///
/// Expected result:
///    Test functions return always TRUE.
TEST_F( UTConversationManager, noConversationsActive )
{
   EXPECT_TRUE( m_testObj_sp->ConversationManager::areNoConversationsActive( nullptr ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call areNoConversationsActive while there is an active conversation and a nullptr one.
///
/// Expected result:
///    Returns false.
TEST_F( UTConversationManager, areNoConversationsActive_false )
{
   std::shared_ptr<MockConversation> activeConversation_sp { std::make_shared<MockConversation>() };

   activeConversation_sp->mock_setActivityStatus( true );

   m_testObj_sp->m_conversationsRepo.clear();
   m_testObj_sp->m_conversationsRepo.push_back( nullptr );
   m_testObj_sp->m_conversationsRepo.push_back( activeConversation_sp );

   EXPECT_FALSE( m_testObj_sp->ConversationManager::areNoConversationsActive( nullptr ) );

   // cleanup
   m_testObj_sp->m_conversationsRepo.clear();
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
   ukernel::Message* msg_sp { new ukernel::Message() };

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );

   m_mockConversation_sp->mock_setTesterAddress( 0x123U );
   m_mockConversation_sp->mock_setRequestStatus( true );

   ASSERT_EQ( true, m_testObj_sp->ConversationManager::isConversationBusy( msg_sp ) );

   m_mockConversation_sp->mock_setRequestStatus( false );
   ASSERT_EQ( false, m_testObj_sp->ConversationManager::isConversationBusy( msg_sp ) );

   delete msg_sp;
   msg_sp = nullptr;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call isConversationBusy when there is no conversation assigned to the specified tester.
///
/// Expected result:
///    Returns FALSE.
TEST_F( UTConversationManager, isConversationBusy_Conversation_Nullptr )
{
   ukernel::Message* msg_p { new ukernel::Message() };

   msg_p->setPropertyUInt64( "TesterAddress", 0x123U );

   m_mockConversation_sp->mock_setTesterAddress( 0x767U );

   EXPECT_FALSE( m_testObj_sp->ConversationManager::isConversationBusy( msg_p ) );

   delete msg_p;
   msg_p = nullptr;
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
///    Call isMaxNumberOfConversationsReached while there is an active processing conversation and a nullptr one.
///
/// Expected result:
///    Returns true.
TEST_F( UTConversationManager, isMaxNumberOfConversationsReached_true )
{
   std::shared_ptr<MockConversation> processingConversation_sp { std::make_shared<MockConversation>() };

   processingConversation_sp->mock_setRequestStatus( true );

   m_testObj_sp->m_conversationsRepo.clear();
   m_testObj_sp->m_conversationsRepo.push_back( nullptr );
   m_testObj_sp->m_conversationsRepo.push_back( processingConversation_sp );

   EXPECT_TRUE( m_testObj_sp->ConversationManager::isMaxNumberOfConversationsReached( nullptr ) );

   // cleanup
   m_testObj_sp->m_conversationsRepo.clear();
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
   m_mockConversation_sp->mock_setTesterAddress( 0x474U );
   ASSERT_EQ( 0x474U, m_mockConversation_sp->mock_getTesterAddress() );

   m_testObj_sp->mock_setConversation( m_mockConversation_sp );
   ASSERT_EQ( m_mockConversation_sp, m_testObj_sp->mock_getConversation() );

   std::shared_ptr<Conversation> convResult_sp = m_testObj_sp->ConversationManager::getConversation( 0x474U );

   ASSERT_NE( nullptr, convResult_sp );

   ASSERT_EQ( m_mockConversation_sp, convResult_sp );
   ASSERT_EQ( "MockConversation", convResult_sp->getName() );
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
   m_mockConversation_sp->m_requestedSession      = defsUds::DIA_C_U8_UDS_SESSION_EXTENDED;
   m_mockConversation_sp->m_sessionChangeIsActive = true;

   ASSERT_EQ( defsUds::DIA_C_U8_UDS_SESSION_EXTENDED, m_mockConversation_sp->m_requestedSession );
   ASSERT_EQ( true, m_mockConversation_sp->m_sessionChangeIsActive );

   EXPECT_EQ( true, m_testObj_sp->ConversationManager::isS3TimerRequired( m_mockConversation_sp.get() ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that createAllConversations() creates by default one conversation when
///    the read from config fails.
///
/// Expected result:
///    One conversation is created.
TEST_F( UTConversationManager, createAllConversations_readConfigValue_fails )
{
   bool const origPreventSingletonCreation { ukernel::MockConfigurationManager::preventSingletonCreation };
   bool const origUseMockSingleton { ukernel::MockConfigurationManager::useMockSingleton };

   ukernel::MockConfigurationManager::preventSingletonCreation = false;
   ukernel::MockConfigurationManager::useMockSingleton         = false;

   ukernel::ConfigurationManager* configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configurationManager_p );

   auto noConversationConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "NoConversationConfigItem" ) };
   auto cfg_up { std::make_unique<ukernel::Configuration>( "TestConfig" ) };

   cfg_up->addConfigItem( noConversationConfigItem_up );

   configurationManager_p->addConfiguration( "TestConfig", std::move( cfg_up ) );

   m_testObj_sp->m_conversationsRepo.clear();

   m_testObj_sp->createAllConversations();

   EXPECT_EQ( 1U, m_testObj_sp->m_conversationsRepo.size() );
   ASSERT_NE( nullptr, m_testObj_sp->m_conversationsRepo[0U] );

   ukernel::MockConfigurationManager::preventSingletonCreation = origPreventSingletonCreation;
   ukernel::MockConfigurationManager::useMockSingleton         = origUseMockSingleton;

   ukernel::releaseInstanceOfConfigurationManager();
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that createAllConversations() creates by default one conversation when
///    the read from config succeedes but the configured value is 0.
///
/// Expected result:
///    One conversation is created.
TEST_F( UTConversationManager, createAllConversations_readConfigValue_success_zeroConnections )
{
   bool const origPreventSingletonCreation { ukernel::MockConfigurationManager::preventSingletonCreation };
   bool const origUseMockSingleton { ukernel::MockConfigurationManager::useMockSingleton };

   ukernel::MockConfigurationManager::preventSingletonCreation = false;
   ukernel::MockConfigurationManager::useMockSingleton         = false;

   ukernel::ConfigurationManager* configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configurationManager_p );

   auto conversationConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ConversationConfiguration" ) };
   auto cfg_up { std::make_unique<ukernel::Configuration>( "TestConfig" ) };

   conversationConfigItem_up->setAttributeByID( "MaxConversations", 0U );

   cfg_up->addConfigItem( conversationConfigItem_up );

   configurationManager_p->addConfiguration( "TestConfig", std::move( cfg_up ) );

   m_testObj_sp->m_conversationsRepo.clear();

   m_testObj_sp->createAllConversations();

   EXPECT_EQ( 1U, m_testObj_sp->m_conversationsRepo.size() );
   ASSERT_NE( nullptr, m_testObj_sp->m_conversationsRepo[0U] );

   ukernel::MockConfigurationManager::preventSingletonCreation = origPreventSingletonCreation;
   ukernel::MockConfigurationManager::useMockSingleton         = origUseMockSingleton;

   ukernel::releaseInstanceOfConfigurationManager();
}

// ----------------------------------------------------------------------------
/// Description:
///    Verify that createAllConversations() successfully creates as many Conversation
///    instances as defined by ConversationConfiguration.MaxConversations.
///
/// Expected result:
///    A number of MaxConversations conversations are created.
TEST_F( UTConversationManager, createAllConversations_readConfigValue_success )
{
   uint8_t const expectedMaxConversations { 2U };
   bool const    origPreventSingletonCreation { ukernel::MockConfigurationManager::preventSingletonCreation };
   bool const    origUseMockSingleton { ukernel::MockConfigurationManager::useMockSingleton };

   ukernel::MockConfigurationManager::preventSingletonCreation = false;
   ukernel::MockConfigurationManager::useMockSingleton         = false;

   ukernel::ConfigurationManager* configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configurationManager_p );

   auto conversationConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ConversationConfiguration" ) };
   auto cfg_up { std::make_unique<ukernel::Configuration>( "TestConfig" ) };

   conversationConfigItem_up->setAttributeByID( "MaxConversations", expectedMaxConversations );

   cfg_up->addConfigItem( conversationConfigItem_up );

   // add doip config item to increase coverage for the MaxTesterConnections branch. This has no effect on the test.
   auto doipConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "DoIp" ) };

   uint8_t const maxTesterConnections { 3U };

   doipConfigItem_up->setAttributeByID( "MaxTesterConnections", maxTesterConnections );

   cfg_up->addConfigItem( doipConfigItem_up );

   configurationManager_p->addConfiguration( "TestConfig", std::move( cfg_up ) );

   m_testObj_sp->m_conversationsRepo.clear();

   m_testObj_sp->createAllConversations();

   EXPECT_EQ( expectedMaxConversations, m_testObj_sp->m_conversationsRepo.size() );
   ASSERT_NE( nullptr, m_testObj_sp->m_conversationsRepo[0U] );
   ASSERT_NE( nullptr, m_testObj_sp->m_conversationsRepo[1U] );

   ukernel::MockConfigurationManager::preventSingletonCreation = origPreventSingletonCreation;
   ukernel::MockConfigurationManager::useMockSingleton         = origUseMockSingleton;

   ukernel::releaseInstanceOfConfigurationManager();
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that createAllConversations() successfully creates at least one Conversation
///    instance, even if only 0 is defined by ConversationConfiguration.MaxConversations.
///
/// Expected result:
///    One conversations is created.
TEST_F( UTConversationManager, createAllConversations_readConfigValue0_success )
{
   uint8_t const expectedMaxConversations { 1U };
   bool const    origPreventSingletonCreation { ukernel::MockConfigurationManager::preventSingletonCreation };
   bool const    origUseMockSingleton { ukernel::MockConfigurationManager::useMockSingleton };

   ukernel::MockConfigurationManager::preventSingletonCreation = false;
   ukernel::MockConfigurationManager::useMockSingleton         = false;

   ukernel::ConfigurationManager* configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configurationManager_p );

   auto conversationConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ConversationConfiguration" ) };
   auto cfg_up { std::make_unique<ukernel::Configuration>( "TestConfig" ) };

   EXPECT_EQ( DIA_SUCCESS, conversationConfigItem_up->setAttributeByID( "MaxConversations", 0U ) );

   cfg_up->addConfigItem( conversationConfigItem_up );

   configurationManager_p->addConfiguration( "TestConfig", std::move( cfg_up ) );

   m_testObj_sp->m_conversationsRepo.clear();

   m_testObj_sp->createAllConversations();

   EXPECT_EQ( expectedMaxConversations, m_testObj_sp->m_conversationsRepo.size() );
   ASSERT_NE( nullptr, m_testObj_sp->m_conversationsRepo[0U] );

   ukernel::MockConfigurationManager::preventSingletonCreation = origPreventSingletonCreation;
   ukernel::MockConfigurationManager::useMockSingleton         = origUseMockSingleton;

   ukernel::releaseInstanceOfConfigurationManager();
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that isConversationValid() returns false when there is no
///    conversation associated with the provided tester address.
///
/// Expected result:
///    Return false.
TEST_F( UTConversationManager, isConversationValid_conversation_notFound )
{
   bool const     activityStatus { true };
   uint16_t const activeTesterAddress { 0x767U };

   m_mockConversation_sp->mock_setActivityStatus( activityStatus );
   m_mockConversation_sp->mock_setTesterAddress( activeTesterAddress );

   ASSERT_EQ( activityStatus, m_mockConversation_sp->m_activityStatus );
   ASSERT_EQ( activeTesterAddress, m_mockConversation_sp->mock_getTesterAddress() );

   EXPECT_FALSE( m_testObj_sp->isConversationValid( 0x747U ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that isConversationValid() returns false when the conversation
///    associated with the provided tester address is no longer active.
///
/// Expected result:
///    Return false.
TEST_F( UTConversationManager, isConversationValid_conversation_inactive )
{
   bool const     activityStatus { false };
   uint16_t const activeTesterAddress { 0x767U };

   m_mockConversation_sp->mock_setActivityStatus( activityStatus );
   m_mockConversation_sp->mock_setTesterAddress( activeTesterAddress );

   ASSERT_EQ( activityStatus, m_mockConversation_sp->m_activityStatus );
   ASSERT_EQ( activeTesterAddress, m_mockConversation_sp->mock_getTesterAddress() );

   EXPECT_FALSE( m_testObj_sp->isConversationValid( activeTesterAddress ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Verify that isConversationValid() returns true when the conversation
///    associated with the provided tester address is valid/active.
///
/// Expected result:
///    Return true.
TEST_F( UTConversationManager, isConversationValid_conversation_active )
{
   bool const     activityStatus { true };
   uint16_t const activeTesterAddress { 0x767U };

   m_mockConversation_sp->mock_setActivityStatus( activityStatus );
   m_mockConversation_sp->mock_setTesterAddress( activeTesterAddress );

   ASSERT_EQ( activityStatus, m_mockConversation_sp->m_activityStatus );
   ASSERT_EQ( activeTesterAddress, m_mockConversation_sp->mock_getTesterAddress() );

   EXPECT_TRUE( m_testObj_sp->isConversationValid( activeTesterAddress ) );
}

} // namespace engine

} // namespace dia
