/*!
 * \file
 *
 * \brief      Contains unit tests for class dia::Conversation
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <memory>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <dia_EngineFeatureToggle.h>

#define protected   public
#define private     public
#include "dia_MockConversation.h"
#include "dia_Conversation.h"
#undef private
#undef protected

#define protected   public
#include "mocks/dia_MockConversationManager.h"
#include <dia_ConversationManager.h>
#include <dia_MockEngineManager.h>
#include <dia_MockMessageBuffer.h>
#include <dia_EngineManager.h>
#include <dia_EngineUds.h>
#undef protected

#include "dia_IConversationListener.h"
#include "interfaces/dia_IMockConversationListener.h"
#include "dia_InterfaceManager.h"
#include "dia_MockSecurityManager.h"
#include "dia_MockSecurityLevel.h"

#include "dia_MockEngineServerConfiguration.h"
#include "dia_MockEngineServer.h"
#include "dia_MockSessionController.h"
#include "dia_MockConfigurationManager.h"
#include "dia_MockEngineUds.h"
#include "dia_defsUds.h"

#include "dia_ConfigurationManager.h"
#include <dia_MockPropertyManager.h>
#include <dia_PropertyBagRAM.h>
#include <dia_MockThreadMonitor.h>
#include <dia_utilities.h>

using namespace ::testing;

namespace dia {

namespace engine {

/*!
 * \class   UTConversation
 *
 * \brief   base class for unittest related to dia_Conversation
 *
 * \see     dia::Conversation, ::testing::Test
 *
 * \ingroup dia_Conversation
 *
 */
class UTConversation
   : public ::testing::Test
{
public:
   UTConversation()
      : ::testing::Test(),
        m_mockEngineServer( "MyMockEngineServer", m_mockEngineServerConfiguration ),
        m_mockEngineManager_p( nullptr ),
        m_mockEngineUds_p( nullptr ),
        m_mockSessionController_p( nullptr ),
        m_RxConversationObject_p( nullptr ),
        m_newSession_p( nullptr ),
        m_oldSession_p( nullptr ),
        m_curSecurityLevelStatus( security::SecurityLevelStatus::UNKNOWN ),
        m_oldSecurityLevelStatus( security::SecurityLevelStatus::UNKNOWN )
   {
   }

   tDiaResult fakeQueryEngineServer( UID f_uid, EngineServer** f_engine_pp );
   void fakevOnConversationSecurityLevelUpdate( const Conversation& f_conversation, std::shared_ptr<const security::SecurityLevel> f_securityLevel_sp, security::SecurityLevelStatus f_oldStatus );
   void fakevOnConversationSessionUpdate( const Conversation&, const Session* f_newSession_p, const Session* f_oldSession_p );
   security::SecurityLevelStatus fakeGetStatus() const;
   SessionController* fakeGetSessionController() const;
   tDiaResult fakeGetPropertyP2CounterMax( uint32_t /*propID*/, uint64_t& f_propValue ) const;

   MOCK_METHOD1( mockConfirmEventExecuted, void (std::shared_ptr<ukernel::Message> f_msg_p ) );

protected:
   void SetUp() override;
   void TearDown() override;

   MockEngineServerConfiguration m_mockEngineServerConfiguration;
   dia_MockEngineServer          m_mockEngineServer;
   MockEngineManager*            m_mockEngineManager_p { nullptr };
   dia_MockEngineUds*            m_mockEngineUds_p { nullptr };

   std::shared_ptr<MockConversationManager> m_mockConversationManager_sp { nullptr };
   std::shared_ptr<MockConversation>        m_testObj_sp { nullptr };

   dia_MockSessionController*     m_mockSessionController_p { nullptr };
   props::MockPropertyManager*    m_propMgr_p { nullptr };
   security::MockSecurityManager* m_mockSecurityManager_p { nullptr };

   const Conversation* m_RxConversationObject_p;
   const Session*      m_newSession_p;
   const Session*      m_oldSession_p;


   std::shared_ptr<const security::SecurityLevel> m_receivedSecurityLevel_sp { nullptr };
   security::SecurityLevelStatus                  m_curSecurityLevelStatus;
   security::SecurityLevelStatus                  m_oldSecurityLevelStatus;
};

//-----------------------------------------------------------------------------

/*!
 *
 * method for invoking method queryEngineServer() of MockEngineManager
 *
 * \param[in]  uid
 *                unused
 *
 * \param[out] EngineServer** engine
 *                will be filled with a pointer to m_MockEngineServer
 *
 * \return     tDiaResult
 *                returns always DIA_SUCCESS
 *
 * \ingroup    dia_Conversation
 *
 */
tDiaResult UTConversation::fakeQueryEngineServer( UID f_uid, EngineServer** f_engine_pp )
{
   (void) f_uid;

   if( nullptr != f_engine_pp )
   {
      *f_engine_pp = &m_mockEngineServer;

      return DIA_SUCCESS;
   }

   return DIA_FAILED;
}

/*!
 *
 * method for invoking method vOnConversationSecurityLevelUpdate of dia::IMockConversationListener
 *
 * \param[in]  const Conversation& conversation
 *                unused
 * \param[in]  std::shared_ptr<const SecurityLevel> pSecurityLevel
 *                will be stored in m_pReceivedSecurityLevel for later comparison in the test
 * \param[in]  SecurityLevelStatus oldStatus
 *                will be stored in m_oldSecurityLevelStatus for later comparison in the test
 *
 * \return     n/a
 *
 * \ingroup    dia_Conversation
 *
 */
void UTConversation::fakevOnConversationSecurityLevelUpdate( const Conversation& f_conversation, std::shared_ptr<const security::SecurityLevel> f_securityLevel_sp, security::SecurityLevelStatus f_oldStatus )
{
   (void) f_conversation;
   m_receivedSecurityLevel_sp = f_securityLevel_sp;
   m_oldSecurityLevelStatus   = f_oldStatus;
}

/*!
 *
 * method for invoking method vOnConversationSessionUpdate of dia::IMockConversationListener
 *
 * \param[in]  conversation
 *                unused
 * \param[in]  pNewSession
 *                will be stored in m_pNewSession for later comparation in the test
 * \param[in]  pOldSession
 *                will be stored in m_pOldSession for later comparation in the test
 *
 * \return     n/a
 *
 * \ingroup    dia_Conversation
 *
 */
void UTConversation::fakevOnConversationSessionUpdate( const Conversation& f_conversation, const Session* f_newSession_p, const Session* f_oldSession_p )
{
   (void) f_conversation;
   m_newSession_p = f_newSession_p;
   m_oldSession_p = f_oldSession_p;
}

/*!
 *
 * method for invoking method getStatus() of dia::MockSecurityLevel
 *
 * \return     returns a copy of m_curSecurityLevelStatus
 *
 * \ingroup    dia_Conversation
 *
 */
security::SecurityLevelStatus UTConversation::fakeGetStatus() const
{
   return m_curSecurityLevelStatus;
}

/*!
 *
 * method for invoking method getSessionController() of dia_MockEngineServer
 *
 * \return     returns a pointer to m_pMockSessionController
 *
 * \ingroup    dia_Conversation
 *
 */
SessionController* UTConversation::fakeGetSessionController() const
{
   return m_mockSessionController_p;
}

/*!
 *
 * method for invoking method GetProperty() of dia_MockPropertyManager
 *
 * \param[in]  propID
 *                unused
 * \param[out] propValue
 *                will be updated for later comparation in the test
 *
 * \return     returns DIA_SUCCESS to MockPropertyManager
 *
 * \ingroup    dia_Conversation
 *
 */
tDiaResult UTConversation::fakeGetPropertyP2CounterMax( uint32_t /*f_propId*/, uint64_t& f_propValue_r ) const
{
   f_propValue_r = 0xFFU;

   return DIA_SUCCESS;
}

/// Description:
/// set up unit test
///
/// Expected result:
///    dia_Conversation
void UTConversation::SetUp()
{
   ukernel::MockThreadMonitor::useMockSingleton = true;

   // Security
   m_mockSecurityManager_p = (security::MockSecurityManager*) security::getInstanceOfSecurityManager();
   ukernel::getInstanceOfInterfaceManager()->setInterface<security::ISecurityManager>( m_mockSecurityManager_p, 0x123U );

   m_mockEngineManager_p = (MockEngineManager*) getInstanceOfEngineManager();
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, testing::An<EngineServer**>() ) ).WillRepeatedly( Invoke( this, &UTConversation::fakeQueryEngineServer ) );
   EXPECT_CALL( m_mockEngineServer, getSessionController() ).WillRepeatedly( Invoke( this, &UTConversation::fakeGetSessionController ) );

   std::vector<uint8_t>        supportedSessions       = { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED };
   t_SessionTimingParameterMap sessionTimingParameters =
   {
      { defsUds::DIA_C_U8_UDS_SESSION_DEFAULT,     SessionTimingParameter( 50, 5000, 10, 500 ) },
      { defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, SessionTimingParameter( 50, 5000, 10, 500 ) },
      { defsUds::DIA_C_U8_UDS_SESSION_EXTENDED,    SessionTimingParameter( 50, 5000, 10, 500 ) }
   };

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .WillRepeatedly( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = nullptr;

            return DIA_SUCCESS;
         } );

   m_mockEngineServerConfiguration.loadSessions( supportedSessions );
   m_mockSessionController_p = new dia_MockSessionController( m_mockEngineServer );
   ASSERT_NE( nullptr, m_mockSessionController_p );
   EXPECT_CALL( *m_mockSessionController_p, addListener( testing::An<ISessionListener*>() ) ).Times( testing::AtLeast( 0 ) );
   tDiaResult result = m_mockSessionController_p->loadSessions( supportedSessions, sessionTimingParameters );

   EXPECT_EQ( DIA_SUCCESS, result );

   // PropertyManager
   m_propMgr_p = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();
   ASSERT_NE( nullptr, m_propMgr_p );

   m_testObj_sp                 = std::make_shared<MockConversation>();
   m_mockConversationManager_sp = std::make_shared<MockConversationManager>();

   ASSERT_NE( nullptr, m_testObj_sp );
   ASSERT_NE( nullptr, m_mockConversationManager_sp );

   m_mockConversationManager_sp->mock_setConversation( m_testObj_sp );
   m_mockEngineUds_p = { (dia_MockEngineUds*) UTgetInstanceOfEngineUDS() };
   ASSERT_NE( nullptr, m_mockEngineUds_p );

   EXPECT_CALL( *m_mockSessionController_p, removeListener( _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );;
   m_mockEngineUds_p->setConversationManager( m_mockConversationManager_sp );

   EXPECT_CALL( *m_propMgr_p, getProperty( _, An<uint64_t&>() ) )
   .Times( testing::AtLeast( 1 ) )
   .WillRepeatedly( Return( DIA_SUCCESS ) );
   m_testObj_sp->Conversation::setup();

#if 0
   //set up a DiagSessionUds singleton instance
   DiagSessionUds* pDiagSessionUds = getInstanceOfDiagSessionUDS();

   // this will normally done in constructor of DiagSessionUds but not in the corresponding mock class
   // therefore we have to do it manually here
   assignNotifier<IConversationListener, IConversationNotifier>();
#endif
}

//-----------------------------------------------------------------------------

/// Description:
/// tear down unit test
///
/// Expected result:
///    dia_Conversation
void UTConversation::TearDown()
{
   m_testObj_sp->Conversation::tearDown();

   security::ISecurityManager* pInterface { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryInterface<security::ISecurityManager>( &pInterface, m_mockEngineUds_p->getConversationManager()->getDiagSessionInstanceId() ) ) && ( nullptr != pInterface ) )
   {
      pInterface->removeListener( m_testObj_sp );
   }

   m_mockConversationManager_sp->mock_tearDown();
   m_mockConversationManager_sp = nullptr;

   security::releaseInstanceOfSecurityManager();
   ukernel::getInstanceOfInterfaceManager()->unsetInterface<security::ISecurityManager>( m_mockSecurityManager_p, 0x123U );

   releaseInstanceOfEngineManager();
   UTreleaseInstanceOfEngineUDS();
   props::releaseInstanceOfPropertyManager();
   m_propMgr_p = nullptr;

   testing::Mock::AllowLeak( m_mockSessionController_p );
   testing::Mock::AllowLeak( m_mockEngineManager_p );

   ukernel::MockThreadMonitor::useMockSingleton = false;
}

//-----------------------------------------------------------------------------

/// Description:
///    Test functionality of setup and teardown.
///
/// Expected result:
///    This test case is for validation of setup and teardown.
TEST_F( UTConversation, setup_teardown )
{
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->Conversation::setup() );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->Conversation::setup() );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->Conversation::tearDown() );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->Conversation::tearDown() );
}

/// Description:
///    Test functionality of setup.
///
/// Expected result:
///    This test case is for validation of setup.
TEST_F( UTConversation, setup_getProperty_Failed )
{
   m_testObj_sp->Conversation::tearDown(); // For Conversation::setup() called in UTConversation::SetUp()
   m_testObj_sp->mock_resetIsSetupDone();

   EXPECT_CALL( *m_propMgr_p, getProperty( dia::props::DIA_PROP_UDS_S3_SESSION_TIMEOUT, An<uint64_t&>() ) )
   .Times( 2 )
   .WillOnce( Return( DIA_FAILED ) )
   .WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->Conversation::setup() );
   EXPECT_EQ( 5000U, m_testObj_sp->Conversation::m_s3Timeout );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->Conversation::tearDown() );

   m_testObj_sp->mock_resetIsSetupDone();
   m_testObj_sp->Conversation::setup(); // For Conversation::tearDown() called in UTConversation::TearDown()
}

/// Description:
///    Test functionality of setup.
///
/// Expected result:
///    This test case is for validation of confirmation of registered callback.
TEST_F( UTConversation, setup_callback )
{
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->Conversation::setup() );

   ASSERT_NE( nullptr, m_testObj_sp->m_fsm_p->mOnProcessEvent );
   ASSERT_NE( nullptr, m_testObj_sp->m_fsm_p->mOnDeferEvent );
   ASSERT_NE( nullptr, m_testObj_sp->m_fsm_p->mOnTriggerEvent );

   // call callback set to FSM
   m_testObj_sp->m_fsm_p->mOnProcessEvent( "evUnknown", "Active" );
   m_testObj_sp->m_fsm_p->mOnDeferEvent( "evUnknown", "Active" );
   m_testObj_sp->m_fsm_p->mOnTriggerEvent( "evUnknown", "Active" );
}

/*!
 *
 * test setter and getter for ActivityStatus
 *
 * \ingroup    dia_Conversation
 *
 */
TEST_F( UTConversation, test_SetActivityStatus )
{
   m_testObj_sp->Conversation::setActivityStatus( true );
   ASSERT_TRUE( m_testObj_sp->Conversation::getActivityStatus() );

   m_testObj_sp->Conversation::setActivityStatus( false );
   ASSERT_FALSE( m_testObj_sp->Conversation::getActivityStatus() );
}

/*!
 *
 * test IConversationlistener for ActivityStatus
 *    - call of vOnConversationStatusUpdate
 *    - call of vOnConversationUpdate
 *    - content of instance of conversation
 *
 * \ingroup    dia_Conversation
 *
 */
TEST_F( UTConversation, test_IConversationListener_ActivityStatus )
{
   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IConversationListener, IConversationNotifier>() ) );
   IMockConversationListener mockConversationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IConversationListener>( &mockConversationListener ) );

   EXPECT_CALL( mockConversationListener, vOnConversationStatusUpdate( testing::An<const Conversation&>(), true, false ) ).Times( 1 );
   m_testObj_sp->Conversation::setActivityStatus( true );

   //ASSERT_NE(nullptr,m_RxConversationObject_p);
   //EXPECT_EQ(true,m_RxConversationObject_p->getActivityStatus());

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IConversationListener>( &mockConversationListener ) );
}

/*!
 *
 * Test IConversationlistener for ActivityStatus for SecurityLevel change
 *
 * \ingroup    dia_Conversation
 *
 */
TEST_F( UTConversation, test_IConversationListener_SecurityLevel )
{
   std::shared_ptr<Conversation> testObject_sp = std::make_shared<Conversation>( "MyTestConversationObject" );

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IConversationListener, IConversationNotifier>() ) );

   IMockConversationListener mockConversationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IConversationListener>( &mockConversationListener ) );

   EXPECT_CALL( mockConversationListener, vOnConversationSecurityLevelUpdate( testing::An<const Conversation&>(), testing::An<std::shared_ptr<const security::SecurityLevel>>(), security::SecurityLevelStatus::NOT_ACTIVE ) ).WillRepeatedly( Invoke( this, &UTConversation::fakevOnConversationSecurityLevelUpdate ) );

   security::SecurityLevelConfiguration         config;
   std::shared_ptr<security::MockSecurityLevel> pMockSecurityLevel = std::make_shared<security::MockSecurityLevel>( "MyMockSecurityLevel", config );

   EXPECT_CALL( *pMockSecurityLevel, getStatus() ).WillRepeatedly( Invoke( this, &UTConversation::fakeGetStatus ) );
   // this is the return value for fakeGetStatus()
   m_curSecurityLevelStatus = security::SecurityLevelStatus::ACTIVE;
   security::SecurityLevelStatus oldStatus = security::SecurityLevelStatus::NOT_ACTIVE;

   testObject_sp->vOnSecurityLevelChange( *pMockSecurityLevel, m_curSecurityLevelStatus, oldStatus );

   EXPECT_EQ( security::SecurityLevelStatus::ACTIVE, m_receivedSecurityLevel_sp->getStatus() );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IConversationListener>( &mockConversationListener ) );
}

/*!
 *
 * Test IConversationlistener for ActivityStatus for Session change
 *
 * \ingroup    dia_Conversation
 *
 */
TEST_F( UTConversation, test_IConversationListener_Session )
{
   std::shared_ptr<ConversationSessionListener> testObject_sp = std::make_shared<ConversationSessionListener>( "MyTestConversationObject" );

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IConversationListener, IConversationNotifier>() ) );

   IMockConversationListener mockConversationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IConversationListener>( &mockConversationListener ) );

   EXPECT_CALL( mockConversationListener, vOnConversationSessionUpdate( testing::An<const Conversation&>(), testing::An<const Session*>(), testing::An<const Session*>() ) ).WillRepeatedly( Invoke( this, &UTConversation::fakevOnConversationSessionUpdate ) );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, testing::An<EngineServer**>() ) ).WillRepeatedly( Invoke( this, &UTConversation::fakeQueryEngineServer ) );

   m_testObj_sp->mock_setTesterAddress( 0x123U );

   m_mockConversationManager_sp->mock_setConversation( m_testObj_sp );

   m_mockEngineUds_p->setConversationManager( m_mockConversationManager_sp );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };

   auto msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );

   std::shared_ptr<engine::MockMessageBuffer> mockMsgBuffer_sp { std::make_shared<engine::MockMessageBuffer>( msg_sp, nullptr ) };

   ASSERT_NE( nullptr, mockMsgBuffer_sp );

   m_mockEngineUds_p->setDiagMsgBuffer( mockMsgBuffer_sp.get() );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .WillRepeatedly( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUds_p;

            return DIA_SUCCESS;
         } );

   testObject_sp->vOnSessionChanged( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, defsUds::DIA_C_U8_UDS_SESSION_INVALID );
   EXPECT_EQ( nullptr, m_oldSession_p );
   ASSERT_NE( nullptr, m_newSession_p );

   testObject_sp->vOnSessionChanged( defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, defsUds::DIA_C_U8_UDS_SESSION_DEFAULT );

   // for coverage call further functions
   // \todo: The functions will crash until further initializations had been done, e.g. for m_msgQueue_up
   m_testObj_sp->vFsmStopProcessing( nullptr );
   m_testObj_sp->vFsmSendBusyRepeatWithCondition( nullptr );
   m_testObj_sp->vFsmDeactivated( nullptr );
   m_testObj_sp->sendInternalResponse( nullptr, nullptr );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IConversationListener>( &mockConversationListener ) );
}

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTConversation, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   m_testObj_sp->Conversation::checkUpdateP2Timing();
   m_testObj_sp->Conversation::setUpdateP2Timing( 0U, 0U );
   m_testObj_sp->Conversation::checkUpdateP2Timing();

   m_testObj_sp->Conversation::vFsmResetConversationStatus( nullptr );

   // fsm
   m_testObj_sp->Conversation::vFsmInitialize( nullptr );
   m_testObj_sp->Conversation::vFsmActivated( nullptr );
}

/// Description:
///    vFsmDeactivated
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTConversation, vFsmDeactivated_DiagSessionUds_is_not_nullptr )
{
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, testing::An<EngineServer**>() ) ).WillRepeatedly( Invoke( this, &UTConversation::fakeQueryEngineServer ) );
   // create message queue
   m_mockEngineUds_p->setup();

   m_testObj_sp->Conversation::vFsmDeactivated( nullptr );

   // delete message queue
   m_mockEngineUds_p->tearDown();
}

/// Description:
///    vFsmDeactivated
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTConversation, vFsmDeactivated_DiagSessionUds_is_nullptr )
{
   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   m_testObj_sp->Conversation::vFsmDeactivated( nullptr );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

/// Description:
///    Coverage of vFsmRequestProcessed().
///
/// Expected result:
///    This test case for the coverage of the vFsmRequestProcessed.
TEST_F( UTConversation, vFsmRequestProcessed )
{
   m_testObj_sp->Conversation::vFsmRequestProcessed( nullptr );

   EXPECT_EQ( 0x00U, m_testObj_sp->mock_getActiveServiceID() );
   EXPECT_FALSE( m_testObj_sp->mock_getIsProcessing() );
   EXPECT_EQ( nullptr, m_testObj_sp->mock_getMessageRx() );
}

/// Description:
///    Coverage of vFsmResetP2Counter().
///
/// Expected result:
///    This test case for the coverage of the vFsmResetP2Counter.
TEST_F( UTConversation, vFsmResetP2Counter )
{
   m_testObj_sp->Conversation::vFsmResetP2Counter( nullptr );
   EXPECT_EQ( 0U, m_testObj_sp->mock_getP2Counter() );

   // set a rx message
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_OFFSET_SID, 0x02u, 0x03u };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );

   m_testObj_sp->mock_setMessageRx( msg );
   m_testObj_sp->Conversation::vFsmResetP2Counter( nullptr );

   bool response { true };

   EXPECT_EQ( 0U, m_testObj_sp->mock_getP2Counter() );
   ( m_testObj_sp->mock_getMessageRx() ).get()->getPropertyBool( "ResponsePendingSent", response );
   EXPECT_FALSE( response );
}

/// Description:
///    Coverage of vFsmStartTimerP2().
///
/// Expected result:
///    This test case for the coverage of the vFsmStartTimerP2.
TEST_F( UTConversation, vFsmStartTimerP2 )
{
   m_testObj_sp->Conversation::vFsmStartTimerP2( nullptr );
}

/// Description:
///    Coverage of vFsmStopTimerP2().
///
/// Expected result:
///    This test case for the coverage of the vFsmStopTimerP2.
TEST_F( UTConversation, vFsmStopTimerP2 )
{
   m_testObj_sp->Conversation::setup();
   m_testObj_sp->Conversation::vFsmStartTimerP2( nullptr );
   m_testObj_sp->Conversation::vFsmStopTimerP2( nullptr );
}

/// Description:
///    Coverage of vFsmStartTimerS3().
///
/// Expected result:
///    This test case for the coverage of the vFsmStartTimerS3.
TEST_F( UTConversation, vFsmStartTimerS3 )
{
   m_testObj_sp->Conversation::setup();
   m_testObj_sp->Conversation::vFsmStartTimerS3( nullptr );
}

/// Description:
///    Coverage of vFsmStopTimerS3().
///
/// Expected result:
///    This test case for the coverage of the vFsmStopTimerP2.
TEST_F( UTConversation, vFsmStopTimerS3 )
{
   m_testObj_sp->Conversation::setup();
   m_testObj_sp->Conversation::vFsmStartTimerS3( nullptr );
   m_testObj_sp->Conversation::vFsmStopTimerS3( nullptr );
}

/// Description:
///    Call bFsmIsP2CounterMaxExceeded on this Plugin.
///
/// Expected result:
///    This test case is for validation of bFsmIsP2CounterMaxExceeded functionality. As P2CounterMax is 0xFF, maxExceeded is set to false.
TEST_F( UTConversation, bFsmIsP2CounterMaxExceeded_P2CounterMax_is_0xFF )
{
   // set p2 counter max DIA_C_CONVERSATION_INFINITE_RESPONSE_PENDING_NRC(0xFF)
   EXPECT_CALL( *m_propMgr_p, getProperty( dia::props::DIA_PROP_MAX_RESPONSE_PENDING_NRC, An<uint64_t&>() ) ).WillOnce( Invoke( this, &UTConversation::fakeGetPropertyP2CounterMax ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->Conversation::setP2CounterMax( false ) );
   ASSERT_EQ( 0xFFU, m_testObj_sp->Conversation::m_p2CounterMax );

   ASSERT_FALSE( m_testObj_sp->Conversation::bFsmIsP2CounterMaxExceeded( nullptr ) );
}

/// Description:
///    Coverage of bFsmIsS3TimerRequired().
///
/// Expected result:
///    This test case for the coverage of the bFsmIsS3TimerRequired.
TEST_F( UTConversation, bFsmIsS3TimerRequired )
{
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED, 0x03u };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );

   // set extended session
   m_testObj_sp->Conversation::setSessionChangeIsActive( msg );
   EXPECT_TRUE( m_testObj_sp->Conversation::bFsmIsS3TimerRequired( nullptr ) );
}

/// Description:
///    Coverage of bFsmIsS3TimerAffected().
///
/// Expected result:
///    This test case for the coverage of the bFsmIsS3TimerAffected.
TEST_F( UTConversation, bFsmIsS3TimerAffected_noMessage )
{
   // default value
   EXPECT_TRUE( m_testObj_sp->Conversation::bFsmIsS3TimerAffected( nullptr ) );
}

/// Description:
///    Coverage of bFsmIsS3TimerAffected().
///
/// Expected result:
///    This test case for the coverage of the bFsmIsS3TimerAffected.
TEST_F( UTConversation, bFsmIsS3TimerAffected_noMessage_f_arg_p_getPropertyBool_fail )
{
   // create a rx message
   std::vector<uint8_t>              data { defsUds::DIA_C_U8_UDS_OFFSET_SID, 0x02U, 0x03U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) ) };

   ASSERT_NE( nullptr, msg_sp );

   // pass msg
   EXPECT_TRUE( m_testObj_sp->Conversation::bFsmIsS3TimerAffected( msg_sp.get() ) );
}

/// Description:
///    Coverage of bFsmIsS3TimerAffected().
///
/// Expected result:
///    This test case for the coverage of the bFsmIsS3TimerAffected.
TEST_F( UTConversation, bFsmIsS3TimerAffected_noMessage_f_arg_p_getPropertyBool_true )
{
   // create a rx message
   std::vector<uint8_t>              data { defsUds::DIA_C_U8_UDS_OFFSET_SID, 0x02U, 0x03U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) ) };

   msg_sp->setPropertyBool( "bDoesNotAffectTheS3Timer", true );
   bool test { false };

   EXPECT_EQ( DIA_SUCCESS, msg_sp->getPropertyBool( "bDoesNotAffectTheS3Timer", test ) );
   EXPECT_TRUE( test );

   ASSERT_NE( nullptr, msg_sp );

   // pass msg
   EXPECT_FALSE( m_testObj_sp->Conversation::bFsmIsS3TimerAffected( msg_sp.get() ) );
}

/// Description:
///    Coverage of bFsmIsS3TimerStarted().
///
/// Expected result:
///    This test case for the coverage of the bFsmIsS3TimerStarted.
TEST_F( UTConversation, bFsmIsS3TimerStarted )
{
   // default value
   EXPECT_FALSE( m_testObj_sp->Conversation::bFsmIsS3TimerStarted( nullptr ) );
}

/// Description:
///    Coverage of bFsmIsS3TimerAffected().
///
/// Expected result:
///    This test case for the coverage of the bFsmIsS3TimerAffected.
TEST_F( UTConversation, bFsmIsS3TimerAffected_default )
{
   // set a rx message
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_OFFSET_SID, 0x02U, 0x03U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg_sp );

   m_testObj_sp->mock_setMessageRx( msg_sp );

   // default value
   EXPECT_TRUE( m_testObj_sp->Conversation::bFsmIsS3TimerAffected( nullptr ) );

   m_testObj_sp->mock_setMessageRx( { nullptr } );
}

/// Description:
///    Coverage of bFsmIsS3TimerAffected().
///
/// Expected result:
///    This test case for the coverage of the bFsmIsS3TimerAffected.
TEST_F( UTConversation, bFsmIsS3TimerAffected_default_explicit )
{
   // set a rx message
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_OFFSET_SID, 0x02U, 0x03U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg_sp );

   msg_sp->setPropertyBool( "bDoesNotAffectTheS3Timer", false );

   m_testObj_sp->mock_setMessageRx( msg_sp );

   // default value
   EXPECT_TRUE( m_testObj_sp->Conversation::bFsmIsS3TimerAffected( nullptr ) );

   m_testObj_sp->mock_setMessageRx( { nullptr } );
}

/// Description:
///    Coverage of bFsmIsS3TimerAffected().
///
/// Expected result:
///    This test case for the coverage of the bFsmIsS3TimerAffected.
TEST_F( UTConversation, bFsmIsS3TimerAffected_S3TimerNotAffectedMessage )
{
   // set a rx message
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_OFFSET_SID, 0x02U, 0x03U };
   auto                 msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg_sp );

   msg_sp->setPropertyBool( "bDoesNotAffectTheS3Timer", true );

   m_testObj_sp->mock_setMessageRx( msg_sp );

   // default value
   EXPECT_FALSE( m_testObj_sp->Conversation::bFsmIsS3TimerAffected( nullptr ) );

   m_testObj_sp->mock_setMessageRx( { nullptr } );
}

/// Description:
///    Coverage of resetS3TimerRequired().
///
/// Expected result:
///    This test case for the coverage of the resetS3TimerRequired.
TEST_F( UTConversation, resetS3TimerRequired )
{
   m_testObj_sp->Conversation::m_fsmIsS3TimerRequired = true;
   m_testObj_sp->Conversation::resetS3TimerRequired();
   EXPECT_EQ( false, m_testObj_sp->Conversation::m_fsmIsS3TimerRequired );
}

/// Description:
///    Coverage of vFsmSetSuppressResponse().
///
/// Expected result:
///    This test case for the coverage of the vFsmSetSuppressResponse.
TEST_F( UTConversation, vFsmSetSuppressResponse )
{
   m_testObj_sp->Conversation::vFsmSetSuppressResponse( nullptr );

   // set a rx message
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_OFFSET_SID, 0x02u, 0x03u };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );

   m_testObj_sp->mock_setMessageRx( msg );
   m_testObj_sp->Conversation::vFsmSetSuppressResponse( nullptr );

   bool response { false };

   ( m_testObj_sp->mock_getMessageRx() ).get()->getPropertyBool( "CanceledRequest", response );
   EXPECT_TRUE( response );
}

/// Description:
///    Coverage of setSessionChangeIsActive().
///
/// Expected result:
///    This test case for the coverage of the setSessionChangeIsActive. As this is void function this test case is only for coverage and nothing to be validated
TEST_F( UTConversation, setSessionChangeIsActive )
{
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_OFFSET_SID, 0x02u, 0x03u };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );

   EXPECT_FALSE( m_testObj_sp->Conversation::getSessionChangeIsActive() );

   // Message nullptr
   m_testObj_sp->Conversation::setSessionChangeIsActive( nullptr );
   EXPECT_FALSE( m_testObj_sp->Conversation::getSessionChangeIsActive() );

   // Message provided
   m_testObj_sp->Conversation::setSessionChangeIsActive( msg );
   EXPECT_FALSE( m_testObj_sp->Conversation::getSessionChangeIsActive() );

   // Message provided
   data[0] = defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL;
   msg     = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );
   m_testObj_sp->Conversation::setSessionChangeIsActive( msg );
   EXPECT_TRUE( m_testObj_sp->Conversation::getSessionChangeIsActive() );
}

/// Description:
///    Coverage of setSessionChangeIsActive().
///
/// Expected result:
///    This test case for the coverage of the setSessionChangeIsActive. As this is void function this test case is only for coverage and nothing to be validated
TEST_F( UTConversation, setSessionChangeIsActive_msg_size_is_zero )
{
   // msg.size() is zero
   std::vector<uint8_t> data {};
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );

   EXPECT_FALSE( m_testObj_sp->Conversation::getSessionChangeIsActive() );

   m_testObj_sp->Conversation::setSessionChangeIsActive( msg );

   EXPECT_FALSE( m_testObj_sp->Conversation::getSessionChangeIsActive() );
}

/// Description:
///    Coverage of setSessionChangeIsActive().
///
/// Expected result:
///    This test case for the coverage of the setSessionChangeIsActive. As this is void function this test case is only for coverage and nothing to be validated
TEST_F( UTConversation, setSessionChangeIsActive_msg_size_is_one )
{
   // msg.size() is 1
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );

   EXPECT_FALSE( m_testObj_sp->Conversation::getSessionChangeIsActive() );

   m_testObj_sp->Conversation::setSessionChangeIsActive( msg );

   EXPECT_FALSE( m_testObj_sp->Conversation::getSessionChangeIsActive() );
}

/// Description:
///    Coverage of resetSessionChangeIsActive().
///
/// Expected result:
///    This test case for the coverage of the resetSessionChangeIsActive. As this is void function this test case is only for coverage and nothing to be validated
TEST_F( UTConversation, resetSessionChangeIsActive )
{
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, 0x02u, 0x03u };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );

   // set session to active
   m_testObj_sp->Conversation::setSessionChangeIsActive( msg );
   EXPECT_TRUE( m_testObj_sp->Conversation::getSessionChangeIsActive() );

   //reset session
   m_testObj_sp->Conversation::resetSessionChangeIsActive();
   EXPECT_FALSE( m_testObj_sp->Conversation::getSessionChangeIsActive() );
}

/// Description:
///    Coverage of sendInternalResponse().
///
/// Expected result:
///    This test case for the coverage of the sendInternalResponse. As this is void function this test case is only for coverage and nothing to be validated
TEST_F( UTConversation, sendInternalResponse )
{
   auto                                  init = { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, static_cast<uint8_t>( 0x02u ), static_cast<uint8_t>( 0x03u ) };
   std::shared_ptr<std::vector<uint8_t>> data_sp { std::make_shared<std::vector<uint8_t>>( init ) };

   ASSERT_NE( nullptr, data_sp );

   // deep copy
   auto msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( *data_sp ) );

   ASSERT_NE( nullptr, msg_sp );

   // Message null
   m_testObj_sp->Conversation::sendInternalResponse( nullptr, data_sp );

   // Message provided
   m_testObj_sp->Conversation::sendInternalResponse( msg_sp, data_sp );
}

/// Description:
///    Coverage of sendInternalResponse().
///
/// Expected result:
///    This test case for the coverage of the sendInternalResponse. As this is void function this test case is only for coverage and nothing to be validated
TEST_F( UTConversation, sendInternalResponse_DiagSessionUds_is_nullptr )
{
   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   auto                                  init = { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, static_cast<uint8_t>( 0x02U ), static_cast<uint8_t>( 0x03U ) };
   std::shared_ptr<std::vector<uint8_t>> data_sp { std::make_shared<std::vector<uint8_t>>( init ) };

   ASSERT_NE( nullptr, data_sp );

   auto msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( *data_sp ) );

   ASSERT_NE( nullptr, msg_sp );

   // Message provided
   m_testObj_sp->Conversation::sendInternalResponse( msg_sp, data_sp );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

/// Description:
///    Coverage of isResponsePendingNRCSent().
///
/// Expected result:
///    This test case for the coverage of the isResponsePendingNRCSent.
TEST_F( UTConversation, isResponsePendingNRCSent )
{
   // default value 0
   EXPECT_FALSE( m_testObj_sp->Conversation::isResponsePendingNRCSent() );

   // increase P2 couter
   m_testObj_sp->Conversation::vFsmIncrP2Counter( nullptr );
   EXPECT_TRUE( m_testObj_sp->Conversation::isResponsePendingNRCSent() );

   //reset P2 counter
   m_testObj_sp->Conversation::vFsmResetP2Counter( nullptr );
   EXPECT_FALSE( m_testObj_sp->Conversation::isResponsePendingNRCSent() );
}

/// Description:
///    Coverage of vFsmStartProcessing().
///
/// Expected result:
///    This test case for the coverage of the vFsmStartProcessing.
TEST_F( UTConversation, vFsmStartProcessing )
{
   // ukernel::Message valid
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED, 0U };
   auto                 data_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );
   ukernel::Message*    msg_p { new ukernel::Message( data_sp ) };

   ASSERT_NE( nullptr, msg_p );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUds_p;

            return DIA_SUCCESS;
         } );

   m_testObj_sp->Conversation::vFsmStartProcessing( static_cast<void*>( msg_p ) );

   EXPECT_TRUE( m_testObj_sp->Conversation::getActivityStatus() );

   delete msg_p;
   msg_p = nullptr;
}

/// Description:
///    Coverage of vFsmStartProcessing().
///
/// Expected result:
///    This test case for the coverage of the vFsmStartProcessing.
TEST_F( UTConversation, vFsmStartProcessing_DiagSessionUds_msg_nullptr )
{
   // pMsg is null
   m_testObj_sp->Conversation::vFsmStartProcessing( static_cast<void*>( nullptr ) );
}

/// Description:
///    Coverage of vFsmStartProcessing().
///
/// Expected result:
///    This test case for the coverage of the vFsmStartProcessing.
TEST_F( UTConversation, vFsmStartProcessing_DiagSessionUds_invalid_msg_size )
{
   // ukernel::Message invalid
   std::vector<uint8_t> data {};
   auto                 data_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );
   ukernel::Message*    msg_p { new ukernel::Message( data_sp ) };

   ASSERT_NE( nullptr, msg_p );

   m_testObj_sp->Conversation::vFsmStartProcessing( static_cast<void*>( msg_p ) );

   delete msg_p;
   msg_p = nullptr;
}

/// Description:
///    Coverage of vFsmStartProcessing().
///
/// Expected result:
///    This test case for the coverage of the vFsmStartProcessing.
TEST_F( UTConversation, vFsmStartProcessing_DiagSessionUds_is_nullptr )
{
   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   // ukernel::Message valid
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED, 0U };
   auto                 data_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );
   ukernel::Message*    msg_p { new ukernel::Message( data_sp ) };

   ASSERT_NE( nullptr, msg_p );

   m_testObj_sp->Conversation::vFsmStartProcessing( static_cast<void*>( msg_p ) );

   delete msg_p;
   msg_p = nullptr;

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

/// Description:
///    Coverage of vFsmStopProcessing().
///
/// Expected result:
///    This test case for the coverage of the vFsmStopProcessing.
TEST_F( UTConversation, vFsmStopProcessing )
{
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED, 0U };
   auto                 data_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );
   ukernel::Message*    msg_p { new ukernel::Message( data_sp ) };

   ASSERT_NE( nullptr, msg_p );

   m_testObj_sp->Conversation::vFsmStopProcessing( nullptr );

   delete msg_p;
   msg_p = nullptr;
}

/// Description:
///    Coverage of vFsmStopProcessing().
///
/// Expected result:
///    This test case for the coverage of the vFsmStopProcessing.
TEST_F( UTConversation, vFsmStopProcessing_DiagSessionUds_is_nullptr )
{
   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   m_testObj_sp->Conversation::vFsmStopProcessing( nullptr );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

/// Description:
///    Testing of vFsmSendGeneralReject().
///
/// Expected result:
///    This test case for the coverage of the vFsmSendGeneralReject.
///    As this is void function and hence nothing can be validated. This test case is only for coverage.
TEST_F( UTConversation, vFsmSendGeneralReject_NoActiveService )
{
   // As this is void function, this test case is only for coverage and nothing to be validated.
   // No Active Service
   m_testObj_sp->Conversation::vFsmSendGeneralReject( nullptr );

   // Add an ActiveService by calling FsmStartProcessing
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED, 0U };
   auto                 data_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );
   ukernel::Message*    msg_p { new ukernel::Message( data_sp ) };

   ASSERT_NE( nullptr, msg_p );

   m_testObj_sp->Conversation::vFsmStartProcessing( static_cast<void*>( msg_p ) );
   m_testObj_sp->Conversation::vFsmSendGeneralReject( nullptr );

   delete msg_p;
   msg_p = nullptr;
}

/// Description:
///    Testing of vFsmSendResponsePending().
///
/// Expected result:
///    This test case for the coverage of the vFsmSendResponsePending.
///    As this is void function and hence nothing can be validated. This test case is only for coverage.
TEST_F( UTConversation, vFsmSendResponsePending )
{
   // As this is void function, this test case is only for coverage and nothing to be validated.
   // No ActiveService
   m_testObj_sp->Conversation::vFsmSendResponsePending( nullptr );

   // Add an ActiveService by calling FsmStartProcessing
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED, 0U };
   auto                 data_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );
   ukernel::Message*    msg_p { new ukernel::Message( data_sp ) };

   ASSERT_NE( nullptr, msg_p );

   m_testObj_sp->Conversation::vFsmStartProcessing( static_cast<void*>( msg_p ) );

   // No pending response m_P2Counter eq 0
   m_testObj_sp->Conversation::vFsmSendResponsePending( nullptr );

   // Increase m_P2Counter
   m_testObj_sp->Conversation::vFsmIncrP2Counter( nullptr );
   m_testObj_sp->Conversation::vFsmSendResponsePending( nullptr );

   delete msg_p;
   msg_p = nullptr;
}

/// Description:
///    Testing of vFsmSendBusyRepeatWithCondition().
///
/// Expected result:
///    This test case for the coverage of the vFsmSendBusyRepeatWithCondition.
///    As this is void function and hence nothing can be validated. This test case is only for coverage.
TEST_F( UTConversation, vFsmSendBusyRepeatWithCondition )
{
   // As this is void function, this test case is only for coverage and nothing to be validated.
   // No ActiveService
   m_testObj_sp->Conversation::vFsmSendBusyRepeatWithCondition( nullptr );

   // Add an ActiveService by calling FsmStartProcessing
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL, defsUds::DIA_C_U8_UDS_SESSION_EXTENDED, 0U };
   auto                 data_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );
   ukernel::Message*    msg_p { new ukernel::Message( data_sp ) };

   ASSERT_NE( nullptr, msg_p );

   m_testObj_sp->Conversation::vFsmStartProcessing( static_cast<void*>( msg_p ) );
   m_testObj_sp->Conversation::vFsmSendBusyRepeatWithCondition( nullptr );

   delete msg_p;
   msg_p = nullptr;
}

/// Description:
///    Testing of vFsmSendBusyRepeatWithCondition().
///
/// Expected result:
///    This test case for the coverage of the vFsmSendBusyRepeatWithCondition.
///    As this is void function and hence nothing can be validated. This test case is only for coverage.
TEST_F( UTConversation, vFsmSendBusyRepeatWithCondition_DiagSessionUds_is_nullptr )
{
   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   m_testObj_sp->Conversation::vFsmSendBusyRepeatWithCondition( nullptr );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

/// Description:
///    Testing of vFsmSendBusyRepeatWithCondition().
///
/// Expected result:
///    This test case for the coverage of the vFsmSendBusyRepeatWithCondition.
///    As this is void function and hence nothing can be validated. This test case is only for coverage.
TEST_F( UTConversation, vFsmSendBusyRepeatWithCondition_getResponseOnSecondDeclinedRequest_return_False )
{
   ukernel::ConfigurationManager* mpConfigMgr { ukernel::getInstanceOfConfigurationManager() };
   auto                           mConfigurationItemDCM    = std::make_unique<ukernel::ConfigurationItem>( "DCM" );
   auto                           diagCommonPropConfigItem = std::make_unique<ukernel::ConfigurationItem>( "DiagnosticCommonProps" );

   diagCommonPropConfigItem->setAttributeByID( "ResponseOnSecondDeclinedRequest", false );
   mConfigurationItemDCM->addChild( diagCommonPropConfigItem );
   auto cfg_up = std::make_unique<ukernel::Configuration>( "TestConfig" );

   cfg_up->addConfigItem( mConfigurationItemDCM );
   mpConfigMgr->addConfiguration( "TestConfig", std::move( cfg_up ) );
   m_mockEngineUds_p->getConversationManager()->setResponseOnSecondDeclinedRequest();
   EXPECT_EQ( false, m_mockEngineUds_p->getConversationManager()->getResponseOnSecondDeclinedRequest() );

   m_testObj_sp->Conversation::vFsmSendBusyRepeatWithCondition( nullptr );

   ukernel::releaseInstanceOfConfigurationManager();
}

/// Description:
///    Test functionality of vFsmIncrP2Counter().
///
/// Expected result:
///    This test case is for validation of vFsmIncrP2Counter functionality. As P2CounterMax is 6, Counter shall overflow on 6th count.
TEST_F( UTConversation, P2CounterMax_Overflow )
{
   if( engine::FeatureToggle::FEATURE_P2COUNTERMAX_FROM_CONFIG )
   {
      //Inc the P2 counter to reach max limit
      // constexpr uint16_t DIA_C_U16_P2_COUNTER_DEFAULT { 6U };
      for( uint16_t index = 1; index < 6U; ++index )
      {
         m_testObj_sp->Conversation::vFsmIncrP2Counter( nullptr );
         ASSERT_FALSE( m_testObj_sp->Conversation::bFsmIsP2CounterMaxExceeded( nullptr ) );
      }

      // once the limit is reached , the function bFsmIsP2CounterMaxExceeded returns true
      m_testObj_sp->Conversation::vFsmIncrP2Counter( nullptr );
      ASSERT_TRUE( m_testObj_sp->Conversation::bFsmIsP2CounterMaxExceeded( nullptr ) );
   }
}


/// Description:
///    Test functionality of setP2CounterMax().
///
/// Expected result:
///    This test case is for validation of setP2CounterMax functionality.
TEST_F( UTConversation, setP2CounterMax_ReadFromConfig )
{
   ukernel::ConfigurationManager* mpConfigMgr { ukernel::getInstanceOfConfigurationManager() };
   auto                           mConfigurationItemDCM    = std::make_unique<ukernel::ConfigurationItem>( "DCM" );
   auto                           diagCommonPropConfigItem = std::make_unique<ukernel::ConfigurationItem>( "DiagnosticCommonProps" );
   uint16_t                       tmpmaxRespPend           = 10U;

   diagCommonPropConfigItem->setAttributeByID( "MaxNumberOfResponsePending", tmpmaxRespPend );
   mConfigurationItemDCM->addChild( diagCommonPropConfigItem );
   auto cfg_up = std::make_unique<ukernel::Configuration>( "TestConfig" );

   cfg_up->addConfigItem( mConfigurationItemDCM );
   mpConfigMgr->addConfiguration( "TestConfig", std::move( cfg_up ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->Conversation::setP2CounterMax( true ) );

   //since m_p2CounterMax is not accessible we validate by exceeding
   for( uint16_t index = 1; index < tmpmaxRespPend; ++index )
   {
      m_testObj_sp->Conversation::vFsmIncrP2Counter( nullptr );
      ASSERT_FALSE( m_testObj_sp->Conversation::bFsmIsP2CounterMaxExceeded( nullptr ) );
   }

   m_testObj_sp->Conversation::vFsmIncrP2Counter( nullptr );
   ASSERT_TRUE( m_testObj_sp->Conversation::bFsmIsP2CounterMaxExceeded( nullptr ) );

   ukernel::releaseInstanceOfConfigurationManager();
}

/// Description:
///    Test functionality of setP2CounterMax().
///
/// Expected result:
///    This test case is for validation of setP2CounterMax functionality with invalid configuration.
TEST_F( UTConversation, setP2CounterMax_ReadFromConfig_Invalid )
{
   ukernel::ConfigurationManager* mpConfigMgr { ukernel::getInstanceOfConfigurationManager() };
   auto                           mConfigurationItemDCM = std::make_unique<ukernel::ConfigurationItem>( "DCM" );

   auto cfg_up = std::make_unique<ukernel::Configuration>( "TestConfig" );

   cfg_up->addConfigItem( mConfigurationItemDCM );
   mpConfigMgr->addConfiguration( "TestConfig", std::move( cfg_up ) );

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->Conversation::setP2CounterMax( true ) );

   ukernel::releaseInstanceOfConfigurationManager();
}

/// Description:
///    Test functionality of setP2CounterMax().
///
/// Expected result:
///    This test case is for validation of setP2CounterMax functionality with configuration without "MaxNumberOfResponsePending" attribute.
TEST_F( UTConversation, setP2CounterMax_ReadFromConfig_AttributeByID_Failed )
{
   ukernel::ConfigurationManager* mpConfigMgr { ukernel::getInstanceOfConfigurationManager() };
   auto                           mConfigurationItemDCM    = std::make_unique<ukernel::ConfigurationItem>( "DCM" );
   auto                           diagCommonPropConfigItem = std::make_unique<ukernel::ConfigurationItem>( "DiagnosticCommonProps" );

   mConfigurationItemDCM->addChild( diagCommonPropConfigItem );
   auto cfg_up = std::make_unique<ukernel::Configuration>( "TestConfig" );

   cfg_up->addConfigItem( mConfigurationItemDCM );
   mpConfigMgr->addConfiguration( "TestConfig", std::move( cfg_up ) );

   ASSERT_EQ( DIA_E_NOT_FOUND, m_testObj_sp->Conversation::setP2CounterMax( true ) );

   ukernel::releaseInstanceOfConfigurationManager();
}

/// Description:
///    Test functionality of setP2CounterMax().
///
/// Expected result:
///    This test case is for validation of setP2CounterMax functionality without configuration with "MaxNumberOfResponsePending" property.
TEST_F( UTConversation, setP2CounterMax_ReadFromConfig_ConfigurationManager_is_nullptr )
{
   ukernel::MockConfigurationManager::preventSingletonCreation = true;

   ukernel::ConfigurationManager* configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_EQ( nullptr, configurationManager_p );

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->Conversation::setP2CounterMax( true ) );

   ukernel::releaseInstanceOfConfigurationManager();
   ukernel::MockConfigurationManager::preventSingletonCreation = false;
}

/// Description:
///    Test functionality of setP2CounterMax().
///
/// Expected result:
///    This test case is for validation of setP2CounterMax functionality with max from properties.
TEST_F( UTConversation, setP2CounterMax_Property )
{
   EXPECT_CALL( *m_propMgr_p, getProperty( dia::props::DIA_PROP_MAX_RESPONSE_PENDING_NRC, An<uint64_t&>() ) ).WillOnce( Invoke( this, &UTConversation::fakeGetPropertyP2CounterMax ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->Conversation::setP2CounterMax( false ) );
}

/// Description:
///    Test functionality of setP2CounterMax().
///
/// Expected result:
///    This test case is for validation of setP2CounterMax functionality with getProperty() failed.
TEST_F( UTConversation, setP2CounterMax_Property_getProperty_Failed )
{
   // getProperty(DIA_C_CONVERSATION_INFINITE_RESPONSE_PENDING_NRC) failed
   EXPECT_CALL( *m_propMgr_p, getProperty( dia::props::DIA_PROP_MAX_RESPONSE_PENDING_NRC, An<uint64_t&>() ) ).WillOnce( Return( DIA_FAILED ) );

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->Conversation::setP2CounterMax( false ) );
}

/// Description:
///    Test functionality of setters and getters.
///
/// Expected result:
///    This test case is for validation of setters and getters.
TEST_F( UTConversation, SettersAndGetters )
{
   EXPECT_FALSE( m_testObj_sp->Conversation::getActivityStatus() );
   m_testObj_sp->Conversation::setActivityStatus( true );
   EXPECT_TRUE( m_testObj_sp->Conversation::getActivityStatus() );

   EXPECT_FALSE( m_testObj_sp->Conversation::getRequestStatus() );
   m_testObj_sp->Conversation::setRequestStatus( true );
   EXPECT_TRUE( m_testObj_sp->Conversation::getRequestStatus() );

   EXPECT_EQ( m_testObj_sp->Conversation::getTesterAddress(), 0U );
   m_testObj_sp->Conversation::setTesterAddress( 10U );
   EXPECT_EQ( m_testObj_sp->Conversation::getTesterAddress(), 10U );

   EXPECT_EQ( m_testObj_sp->Conversation::getTesterPriority(), 0U );
   m_testObj_sp->Conversation::setTesterPriority( 10U );
   EXPECT_EQ( m_testObj_sp->Conversation::getTesterPriority(), 10U );

   EXPECT_EQ( m_testObj_sp->Conversation::getDiagnosticServerAddress(), 0U );
   m_testObj_sp->Conversation::setDiagnosticServerAddress( 10U );
   EXPECT_EQ( m_testObj_sp->Conversation::getDiagnosticServerAddress(), 10U );
}

/// Description:
///    Test functionality of postReceivedTPEvent.
///
/// Expected result:
///    This test case is for the coverage of postReceivedTPEvent.
TEST_F( UTConversation, postReceivedTPEvent )
{
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_OFFSET_SID, 0x02u, 0x03u };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );

   m_testObj_sp->Conversation::postReceivedTPEvent( msg );
}

/// Description:
///    Test functionality of postReceivedRequestEvent.
///
/// Expected result:
///    This test case is for the coverage of postReceivedRequestEvent.
TEST_F( UTConversation, postReceivedRequestEvent )
{
   std::vector<uint8_t> data { defsUds::DIA_C_U8_UDS_OFFSET_SID, 0x02u, 0x03u };
   auto                 msg = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( data ) );

   ASSERT_NE( nullptr, msg );

   m_testObj_sp->Conversation::postReceivedRequestEvent( msg );
}

/// Description:
///    Test functionality of postRequestProcessedEvent.
///
/// Expected result:
///    This test case is for the coverage of postRequestProcessedEvent.
TEST_F( UTConversation, postRequestProcessedEvent )
{
   m_testObj_sp->Conversation::postRequestProcessedEvent();
}

/// Description:
///    Test functionality of postCancelEvent.
///
/// Expected result:
///    This test case is for the coverage of postCancelEvent.
TEST_F( UTConversation, postCancelEvent )
{
   m_testObj_sp->Conversation::postCancelEvent();
}

/// Description:
///    Test functionality of postIdleEvent.
///
/// Expected result:
///    This test case is for the coverage of postIdleEvent.
TEST_F( UTConversation, postIdleEvent )
{
   m_testObj_sp->Conversation::postIdleEvent();
}

/// Description:
///    Test functionality of postReceptionStartEvent.
///
/// Expected result:
///    This test case is for the coverage of postReceptionStartEvent.
TEST_F( UTConversation, postReceptionStartEvent )
{
   // here we are not in state ResponsePending
   EXPECT_STRNE( "ResponsePending", m_testObj_sp->Conversation::m_fsm_p->getStateName() );
   m_testObj_sp->Conversation::postReceptionStartEvent();
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->Conversation::postReceptionStartEvent() );
}

/// Description:
///    Test functionality of postReceptionStartEvent in state ResponsePending.
///
/// Expected result:
///    This test case is for the coverage of postReceptionStartEvent.
TEST_F( UTConversation, postReceptionStartEvent_InResponsePending )
{
   m_testObj_sp->Conversation::m_fsm_p->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedRequest, nullptr );
   m_testObj_sp->Conversation::m_fsm_p->acceptEvent( dia_ConversationFSM::FsmEvent::evReceivedRequest, nullptr );
   // now we are in state ResponsePending
   EXPECT_STREQ( "ResponsePending", m_testObj_sp->Conversation::m_fsm_p->getStateName() );
   EXPECT_EQ( DIA_E_RESPONSE_PENDING, m_testObj_sp->Conversation::postReceptionStartEvent() );
}

/// Description:
///    Test functionality of postReceptionCanceledEvent.
///
/// Expected result:
///    This test case is for the coverage of postReceptionCanceledEvent.
TEST_F( UTConversation, postReceptionCanceledEvent )
{
   m_testObj_sp->Conversation::postReceptionCanceledEvent();
}

/// Description:
///    Test functionality of postEvent.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTConversation, postEvent_DiagSessionUds_is_not_nullptr )
{
   EXPECT_CALL( *this, mockConfirmEventExecuted( _ ) ).Times( 1 );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   ASSERT_NE( nullptr, msg_sp );

   std::shared_ptr<ukernel::Event> event_sp = std::make_shared<ukernel::Event>(
      std::string( "EV_CONVERSATION_POST_TEST_EVENT" ),
      [this, msg_sp]()
         {
            this->mockConfirmEventExecuted( msg_sp );
         }
      );

   // create message queue
   m_mockEngineUds_p->setup();
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .Times( 1 )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   m_mockConversationManager_sp->mock_setup();
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->Conversation::postEvent( event_sp ) );

   // Give the thread enough time to finish the work until shutting down
   ukernel::utils::sleep_ms( 20U );

   // delete message queue
   m_mockEngineUds_p->tearDown();
}

/// Description:
///    Test functionality of postEvent.
///
/// Expected result:
///    Test functions return DIA_FAILED.
TEST_F( UTConversation, postEvent_DiagSessionUds_is_nullptr )
{
   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = true;

   EXPECT_CALL( *this, mockConfirmEventExecuted( _ ) ).Times( 0 );

   std::vector<uint8_t>              buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   std::shared_ptr<ukernel::Message> msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) ) };

   ASSERT_NE( nullptr, msg_sp );

   std::shared_ptr<ukernel::Event> event_sp = std::make_shared<ukernel::Event>(
      std::string( "EV_CONVERSATION_POST_TEST_EVENT" ),
      [this, msg_sp]()
         {
            this->mockConfirmEventExecuted( msg_sp );
         }
      );

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->Conversation::postEvent( event_sp ) );

   dia_MockEngineUds::setMockEngineUdsInstanceNullptr = false;
}

/// Description:
///    Test functionality of acceptEvent.
///
/// Expected result:
///    This test case is for the coverage of acceptEvent.
TEST_F( UTConversation, acceptEvent )
{
   m_testObj_sp->Conversation::acceptEvent( dia_ConversationFSM::FsmEvent::evUnknown, nullptr );
}

/// Description:
///    Test functionality of acceptEvent.
///
/// Expected result:
///    This test case is for the coverage of acceptEvent.
TEST_F( UTConversation, acceptEvent_pFSM_is_nullptr )
{
   m_testObj_sp->Conversation::m_fsm_p = nullptr;
   m_testObj_sp->Conversation::acceptEvent( dia_ConversationFSM::FsmEvent::evUnknown, nullptr );
}

/// Description:
///    Test functionality of vOnTimerElapsed.
///
/// Expected result:
///    This test case is for the coverage of vOnTimerElapsed.
TEST_F( UTConversation, vOnTimerElapsed_evTimeoutP2 )
{
   ukernel::TimerID id { 0U };

   m_testObj_sp->Conversation::vOnTimerElapsed( id );
}

/// Description:
///    Test functionality of vOnTimerElapsed.
///
/// Expected result:
///    This test case is for the coverage of vOnTimerElapsed.
TEST_F( UTConversation, vOnTimerElapsed_evTimeoutS3 )
{
   ukernel::TimerID id { 0U };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IConversationListener, IConversationNotifier>() ) );
   IMockConversationListener mockConversationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IConversationListener>( &mockConversationListener ) );

   EXPECT_CALL( mockConversationListener, vOnConversationS3TimerElapsed( testing::An<const Conversation&>() ) ).Times( 1 );

   id = m_testObj_sp->Conversation::m_timerS3.getID();

   m_testObj_sp->Conversation::vOnTimerElapsed( id );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IConversationListener>( &mockConversationListener ) );
}

} // namespace engine

} // namespace dia
