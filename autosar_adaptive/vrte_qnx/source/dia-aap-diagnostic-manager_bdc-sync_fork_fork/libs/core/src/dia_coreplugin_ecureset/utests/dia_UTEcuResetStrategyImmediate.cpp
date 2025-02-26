/**
 * \file
 *
 * \brief      Contains unit tests for class EcuResetStrategyImmediate
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#define protected   public
#define private     public
#include "dia_EcuResetStrategyImmediate.h"
#undef private
#undef protected

#define protected   public
#include "dia_MockConversation.h"
#undef protected

#include <dia_MockMessageBuffer.h>
#include <dia_MockEngineManager.h>
#include "dia_MockConversationManager.h"
#include "dia_MockEcuResetStrategy.h"
#include "dia_MockCommChannelDoIP.h"
#include "dia_MockEngineServerConfiguration.h"
#include "dia_MockEngineServer.h"
#include "dia_MockEngineUds.h"
#include "dia_MockSessionController.h"
#include "dia_defsUds.h"

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers


using namespace ::testing;

namespace dia {

namespace ecureset {

/*!
 * \class   UTResetStrategyImmediate
 *
 * \brief   base class for unittest related to dia_EcuResetStrategyImmediate
 *
 * \see     ::testing::Test
 *
 * \ingroup dia_coreplugin_ecureset_UT
 *
 */
class UTResetStrategyImmediate
   : public ::testing::Test
{
public:
   UTResetStrategyImmediate()
      : ::testing::Test(),
        m_mockEngineServer( "MyMockEngineServer", m_mockEngineServerConfiguration ),
        m_mockEngineUds_p( nullptr ),
        m_mockEngineManager_p( nullptr ),
        m_mockSessionController_p( nullptr ),
        m_sessionListener_p( nullptr )
   {
   }

   tDiaResult fakeQueryEngineServer( UID uid, engine::EngineServer** engine );
   engine::SessionController* fakeGetSessionController() const;

   bool fakeAddListener( engine::ISessionListener* );


protected:
   void SetUp() override;
   void TearDown() override;

   engine::MockEngineServerConfiguration m_mockEngineServerConfiguration;
   engine::dia_MockEngineServer          m_mockEngineServer;
   engine::dia_MockEngineUds*            m_mockEngineUds_p;
   engine::MockEngineManager*            m_mockEngineManager_p;
   engine::dia_MockSessionController*    m_mockSessionController_p;
   engine::ISessionListener*             m_sessionListener_p;

   std::shared_ptr<EcuResetStrategyImmediate> m_strategy_sp;
};

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * set up unit test
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
void UTResetStrategyImmediate::SetUp()
{
   m_mockEngineManager_p = (engine::MockEngineManager*) engine::getInstanceOfEngineManager();
   m_mockEngineUds_p     = (engine::dia_MockEngineUds*) engine::UTgetInstanceOfEngineUDS();
   ASSERT_NE( nullptr, m_mockEngineManager_p );
   ASSERT_NE( nullptr, m_mockEngineUds_p );
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, testing::An<engine::EngineServer**>() ) ).WillRepeatedly( Invoke( this, &UTResetStrategyImmediate::fakeQueryEngineServer ) );
   EXPECT_CALL( m_mockEngineServer, getSessionController() ).WillRepeatedly( Invoke( this, &UTResetStrategyImmediate::fakeGetSessionController ) );

   std::vector<uint8_t>                supportedSessions       = { engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED };
   engine::t_SessionTimingParameterMap sessionTimingParameters =
   {
      { engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT,     engine::SessionTimingParameter( 50, 5000, 0, 0 ) },
      { engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, engine::SessionTimingParameter( 50, 5000, 0, 0 ) },
      { engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED,    engine::SessionTimingParameter( 50, 5000, 0, 0 ) },
   };

   m_mockEngineServerConfiguration.loadSessions( supportedSessions );
   m_mockSessionController_p = new engine::dia_MockSessionController( m_mockEngineServer );
   ASSERT_NE( nullptr, m_mockSessionController_p );
   EXPECT_CALL( *m_mockSessionController_p, addListener( testing::An<engine::ISessionListener*>() ) ).WillRepeatedly( Invoke( this, &UTResetStrategyImmediate::fakeAddListener ) );
   tDiaResult result = m_mockSessionController_p->loadSessions( supportedSessions, sessionTimingParameters );

   ASSERT_EQ( DIA_SUCCESS, result );

   m_strategy_sp = std::make_shared<EcuResetStrategyImmediate>( "EcuResetStrategyImmediate", engine::defsUds::DIA_C_U8_UDS_RESET_HARD );
   ASSERT_NE( nullptr, m_strategy_sp );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * tear down unit test
 *
 * \ingroup    dia_Conversation
 *
 */
void UTResetStrategyImmediate::TearDown()
{
   delete m_mockSessionController_p;
   m_mockSessionController_p = nullptr;

   engine::releaseInstanceOfEngineManager();
   engine::UTreleaseInstanceOfEngineUDS();
}

// ----------------------------------------------------------------------------------------------------------------- //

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
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
tDiaResult UTResetStrategyImmediate::fakeQueryEngineServer( UID f_uid, engine::EngineServer** f_engine_pp )
{
   (void) f_uid;

   *f_engine_pp = &m_mockEngineServer;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * method for invoking method getSessionController() of dia_MockEngineServer
 *
 * \return     returns a pointer to m_pMockSessionController
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
engine::SessionController* UTResetStrategyImmediate::fakeGetSessionController() const
{
   return m_mockSessionController_p;
}

// ----------------------------------------------------------------------------------------------------------------- //

bool UTResetStrategyImmediate::fakeAddListener( engine::ISessionListener* f_sessionListener_p )
{
   m_sessionListener_p = f_sessionListener_p;

   return true;
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * test complete sequence
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
TEST_F( UTResetStrategyImmediate, test_complete_sequence )
{
   m_strategy_sp->initialize();

   m_strategy_sp->acceptEvent( dia_EcuResetImmediateFSM::evResetRequested, nullptr, 0 );
   m_strategy_sp->acceptEvent( dia_EcuResetImmediateFSM::evTxConfirmation, nullptr, 0 );
   m_strategy_sp->acceptEvent( dia_EcuResetImmediateFSM::evProcessingDone, nullptr, 0 );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * test cancel sequence
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 */
TEST_F( UTResetStrategyImmediate, test_cancel_sequence )
{
   m_strategy_sp->initialize();

   m_strategy_sp->acceptEvent( dia_EcuResetImmediateFSM::evResetRequested, nullptr, 0 );
   m_strategy_sp->acceptEvent( dia_EcuResetImmediateFSM::evCancel, nullptr, 0 );
   m_strategy_sp->acceptEvent( dia_EcuResetImmediateFSM::evProcessingCanceled, nullptr, 0 );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This UT tests function acceptEvent when mpFSM is nullptr
TEST_F( UTResetStrategyImmediate, test_acceptEvent_when_mpFSM_is_nullptr )
{
   auto strategy_sp = std::make_shared<MockEcuResetStrategyImmediate>( "EcuResetStrategyImmediate", engine::defsUds::DIA_C_U8_UDS_RESET_HARD );

   strategy_sp->setFsmToNullptr();
   EXPECT_EQ( DIA_E_FSM_NOT_AVAILABLE, strategy_sp->EcuResetStrategyImmediate::acceptEvent( dia_EcuResetImmediateFSM::evResetRequested, nullptr, DIA_SUCCESS ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This UT tests vOnEcuResetCancel where acceptEvent returns DIA_FAILED. Only for coverage since void function cannot be tested.
TEST_F( UTResetStrategyImmediate, test_vOnEcuResetCancel_when_acceptEvent_returns_DIA_FAILED )
{
   auto strategy_sp = std::make_shared<MockEcuResetStrategyImmediate>( "EcuResetStrategyImmediate", engine::defsUds::DIA_C_U8_UDS_RESET_HARD );

   EXPECT_CALL( *strategy_sp.get(), acceptEvent( dia_EcuResetImmediateFSM::evCancel, _, _ ) ).WillOnce( Return( DIA_FAILED ) );

   strategy_sp->EcuResetStrategyImmediate::vOnEcuResetCancel();
}

// ----------------------------------------------------------------------------------------------------------------- //

// This UT tests onTxConfirmation where acceptEvent returns DIA_FAILED. Only for coverage since void function cannot be tested.
TEST_F( UTResetStrategyImmediate, test_onTxConfirmation_when_acceptEvent_returns_DIA_FAILED )
{
   auto strategy_sp = std::make_shared<MockEcuResetStrategyImmediate>( "EcuResetStrategyImmediate", engine::defsUds::DIA_C_U8_UDS_RESET_HARD );

   EXPECT_CALL( *strategy_sp, acceptEvent( dia_EcuResetImmediateFSM::evTxConfirmation, _, _ ) ).WillOnce( Return( DIA_FAILED ) );

   strategy_sp->EcuResetStrategyImmediate::onTxConfirmation();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( UTResetStrategyImmediate, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   uint8_t    resetType     = 0x01U;
   uint8_t    powerDownTime = 10U;
   tDiaResult result        = 0x00U;

   std::shared_ptr<MockEcuResetStrategyImmediate> mockStrategy_sp = std::make_shared<MockEcuResetStrategyImmediate>( "EcuResetStrategyImmediate", engine::defsUds::DIA_C_U8_UDS_RESET_HARD );

   m_strategy_sp->initialize();
   m_strategy_sp->EcuResetStrategy::notifyEcuResetResult( result, resetType, powerDownTime );

   ASSERT_EQ( DIA_SUCCESS, m_strategy_sp->EcuResetStrategy::setup() );
   ASSERT_EQ( DIA_SUCCESS, m_strategy_sp->EcuResetStrategy::shutdown() );
   ASSERT_EQ( DIA_SUCCESS, m_strategy_sp->handleRequest() );
   m_strategy_sp->onTxConfirmation();
   m_strategy_sp->vOnEcuResetCancel();

   mockStrategy_sp->vFsmCheckConditions();
   mockStrategy_sp->vFsmSetErrorConditionsNotMatched();
   mockStrategy_sp->bFsmAreConditionsMatched();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call vFsmInitializeProcessing successfully.
///
/// Expected result:
///    Activity status of the conversation is set from true to false.

TEST_F( UTResetStrategyImmediate, test_vFsmInitializeProcessing )
{
   auto msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>() ) };

   uint64_t const testerAddress { 0x767U };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );

   auto mockConversation_sp { std::make_shared<engine::MockConversation>() };
   auto mockConversationManager_sp { std::make_shared<engine::MockConversationManager>() };

   ASSERT_NE( nullptr, mockConversation_sp );
   ASSERT_NE( nullptr, mockConversationManager_sp );

   mockConversation_sp->setTesterAddress( testerAddress );
   mockConversation_sp->setActivityStatus( true );

   EXPECT_TRUE( mockConversation_sp->getActivityStatus() );

   mockConversationManager_sp->mock_setConversation( mockConversation_sp );
   m_mockEngineUds_p->setConversationManager( mockConversationManager_sp );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUds_p;

            return DIA_SUCCESS;
         } );

   m_strategy_sp->setMessage( msg_sp );

   m_strategy_sp->vFsmInitializeProcessing( nullptr );

   EXPECT_FALSE( mockConversation_sp->getActivityStatus() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmInitializeProcessing when message is nullptr.
///
/// Expected result:
///    Increase coverage.

TEST_F( UTResetStrategyImmediate, test_vFsmInitializeProcessing_message_is_nullptr )
{
   m_strategy_sp->setMessage( nullptr );

   m_strategy_sp->vFsmInitializeProcessing( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmInitializeProcessing when testerAddress cannot be retrieved from the message.
///
/// Expected result:
///    Increase coverage.

TEST_F( UTResetStrategyImmediate, test_vFsmInitializeProcessing_no_testerAddress )
{
   auto msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>() ) };

   m_strategy_sp->setMessage( msg_sp );

   m_strategy_sp->vFsmInitializeProcessing( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmInitializeProcessing when engine::getInstanceOfEngineManager() returns nullptr.
///
/// Expected result:
///    Increase coverage.

TEST_F( UTResetStrategyImmediate, test_vFsmInitializeProcessing_engineManager_is_nullptr )
{
   bool initSingletonSetting { dia::engine::MockEngineManager::s_settings.m_preventSingletonCreation };

   dia::engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;

   auto msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>() ) };

   uint64_t const testerAddress { 0x767U };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );

   m_strategy_sp->setMessage( msg_sp );

   m_strategy_sp->vFsmInitializeProcessing( nullptr );

   dia::engine::MockEngineManager::s_settings.m_preventSingletonCreation = initSingletonSetting;
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmInitializeProcessing when queryEngineUdsServer fails.
///
/// Expected result:
///    Increase coverage.

TEST_F( UTResetStrategyImmediate, test_vFsmInitializeProcessing_queryEngineUdsServer_fails )
{
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** /*OutEngineServer*/ ) -> tDiaResult
         {
            return DIA_FAILED;
         } );

   auto msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>() ) };

   uint64_t const testerAddress { 0x767U };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );

   m_strategy_sp->setMessage( msg_sp );

   m_strategy_sp->vFsmInitializeProcessing( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmInitializeProcessing when engineServer is nullptr.
///
/// Expected result:
///    Increase coverage.

TEST_F( UTResetStrategyImmediate, test_vFsmInitializeProcessing_engineServer_is_nullptr )
{
   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = nullptr;

            return DIA_SUCCESS;
         } );

   auto msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>() ) };

   uint64_t const testerAddress { 0x767U };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );

   m_strategy_sp->setMessage( msg_sp );

   m_strategy_sp->vFsmInitializeProcessing( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmInitializeProcessing when Conversation Manager is nullptr.
///
/// Expected result:
///    Increase coverage.

TEST_F( UTResetStrategyImmediate, test_vFsmInitializeProcessing_conversationManager_is_nullptr )
{
   m_mockEngineUds_p->setConversationManager( nullptr );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUds_p;

            return DIA_SUCCESS;
         } );

   auto msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>() ) };

   uint64_t const testerAddress { 0x767U };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );

   m_strategy_sp->setMessage( msg_sp );

   m_strategy_sp->vFsmInitializeProcessing( nullptr );
}

// ----------------------------------------------------------------------------

/// Description:
///    Call vFsmInitializeProcessing when conversation is nullptr.
///
/// Expected result:
///    Increase coverage.

TEST_F( UTResetStrategyImmediate, test_vFsmInitializeProcessing_conversation_is_nullptr )
{
   auto mockConversationManager_sp { std::make_shared<engine::MockConversationManager>() };

   ASSERT_NE( nullptr, mockConversationManager_sp );

   m_mockEngineUds_p->setConversationManager( mockConversationManager_sp );

   EXPECT_CALL( *m_mockEngineManager_p, queryEngineUdsServer( _, _ ) )
   .WillOnce( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUds_p;

            return DIA_SUCCESS;
         } );

   auto msg_sp { std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>() ) };

   uint64_t const testerAddress { 0x767U };

   msg_sp->setPropertyUInt64( "TesterAddress", testerAddress );

   m_strategy_sp->setMessage( msg_sp );

   m_strategy_sp->vFsmInitializeProcessing( nullptr );
}

// ----------------------------------------------------------------------------

} // namespace ecureset

} // namespace dia
