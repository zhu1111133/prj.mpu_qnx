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
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "dia_EcuResetStrategyImmediate.h"
#include "dia_MockEcuResetStrategy.h"
#include "dia_MockCommChannelDoIP.h"
#include "dia_MockEngineServerConfiguration.h"
#include "dia_MockEngineServer.h"
#include "dia_MockEngineManager.h"
#include "dia_MockSessionController.h"
#include "dia_defsUds.h"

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
        mMockEngineServer( "MyMockEngineServer", mMockEngineServerConfiguration ),
        mpMockEngineManager( nullptr ),
        mpMockSessionController( nullptr ),
        mpSessionListener( nullptr )
   {
   }

   tDiaResult fakeQueryEngineServer( UID uid, engine::EngineServer** engine );
   engine::SessionController* fakeGetSessionController() const;

   bool fakeAddListener( engine::ISessionListener* );


protected:
   void SetUp() override;
   void TearDown() override;

   engine::MockEngineServerConfiguration mMockEngineServerConfiguration;
   engine::dia_MockEngineServer          mMockEngineServer;
   engine::MockEngineManager*            mpMockEngineManager;
   engine::dia_MockSessionController*    mpMockSessionController;

   engine::ISessionListener* mpSessionListener;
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
   mpMockEngineManager = (engine::MockEngineManager*) engine::getInstanceOfEngineManager();
   ASSERT_NE( nullptr, mpMockEngineManager );
   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, testing::An<engine::EngineServer**>() ) ).WillRepeatedly( Invoke( this, &UTResetStrategyImmediate::fakeQueryEngineServer ) );
   EXPECT_CALL( mMockEngineServer, getSessionController() ).WillRepeatedly( Invoke( this, &UTResetStrategyImmediate::fakeGetSessionController ) );

   std::vector<uint8_t>                supportedSessions       = { engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED };
   engine::t_SessionTimingParameterMap sessionTimingParameters =
   {
      { engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT,     engine::SessionTimingParameter( 50, 5000, 0, 0 ) },
      { engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, engine::SessionTimingParameter( 50, 5000, 0, 0 ) },
      { engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED,    engine::SessionTimingParameter( 50, 5000, 0, 0 ) },
   };

   mMockEngineServerConfiguration.loadSessions( supportedSessions );
   mpMockSessionController = new engine::dia_MockSessionController( mMockEngineServer );
   ASSERT_NE( nullptr, mpMockSessionController );
   EXPECT_CALL( *mpMockSessionController, addListener( testing::An<engine::ISessionListener*>() ) ).WillRepeatedly( Invoke( this, &UTResetStrategyImmediate::fakeAddListener ) );
   tDiaResult result = mpMockSessionController->loadSessions( supportedSessions, sessionTimingParameters );

   ASSERT_EQ( DIA_SUCCESS, result );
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
   delete mpMockSessionController;
   mpMockSessionController = nullptr;

   engine::releaseInstanceOfEngineManager();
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
tDiaResult UTResetStrategyImmediate::fakeQueryEngineServer( UID uid, engine::EngineServer** engine )
{
   (void) uid;

   *engine = &mMockEngineServer;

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
   return mpMockSessionController;
}

// ----------------------------------------------------------------------------------------------------------------- //

bool UTResetStrategyImmediate::fakeAddListener( engine::ISessionListener* pSessionListener )
{
   mpSessionListener = pSessionListener;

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
   std::shared_ptr<EcuResetStrategyImmediate> pStrategy = std::make_shared<EcuResetStrategyImmediate>( "EcuResetStrategyImmediate", engine::defsUds::DIA_C_U8_UDS_RESET_HARD );

   ASSERT_NE( nullptr, pStrategy );
   pStrategy->initialize();

   pStrategy->acceptEvent( dia_EcuResetImmediateFSM::evResetRequested, nullptr, 0 );
   pStrategy->acceptEvent( dia_EcuResetImmediateFSM::evTxConfirmation, nullptr, 0 );
   pStrategy->acceptEvent( dia_EcuResetImmediateFSM::evProcessingDone, nullptr, 0 );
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
   std::shared_ptr<EcuResetStrategyImmediate> pStrategy = std::make_shared<EcuResetStrategyImmediate>( "EcuResetStrategyImmediate", engine::defsUds::DIA_C_U8_UDS_RESET_HARD );

   ASSERT_NE( nullptr, pStrategy );
   pStrategy->initialize();

   pStrategy->acceptEvent( dia_EcuResetImmediateFSM::evResetRequested, nullptr, 0 );
   pStrategy->acceptEvent( dia_EcuResetImmediateFSM::evCancel, nullptr, 0 );
   pStrategy->acceptEvent( dia_EcuResetImmediateFSM::evProcessingCanceled, nullptr, 0 );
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

   std::shared_ptr<EcuResetStrategyImmediate>     pStrategy     = std::make_shared<EcuResetStrategyImmediate>( "EcuResetStrategyImmediate", engine::defsUds::DIA_C_U8_UDS_RESET_HARD );
   std::shared_ptr<MockEcuResetStrategyImmediate> pMockStrategy = std::make_shared<MockEcuResetStrategyImmediate>( "EcuResetStrategyImmediate", engine::defsUds::DIA_C_U8_UDS_RESET_HARD );

   ASSERT_NE( nullptr, pStrategy );
   pStrategy->initialize();
   pStrategy->EcuResetStrategy::notifyEcuResetResult( result, resetType, powerDownTime );

   ASSERT_EQ( DIA_SUCCESS, pStrategy->EcuResetStrategy::setup() );
   ASSERT_EQ( DIA_SUCCESS, pStrategy->EcuResetStrategy::shutdown() );
   ASSERT_EQ( DIA_SUCCESS, pStrategy->handleRequest() );
   pStrategy->onTxConfirmation();
   pStrategy->vOnEcuResetCancel();

   pMockStrategy->vFsmCheckConditions();
   pMockStrategy->vFsmSetErrorConditionsNotMatched();
   pMockStrategy->bFsmAreConditionsMatched();
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace ecureset

} // namespace dia
