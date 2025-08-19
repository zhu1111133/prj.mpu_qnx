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
 * \copyright  (c) 2017-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <limits.h>
#include <iostream>
#include "gtest/gtest.h"
#include <dia_MockEngineUds.h>
#include <dia_MockConversationManager.h>
#include <dia_MockMessageBuffer.h>
#include <dia_MockSession.h>
#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockEngineServer.h>
#include "dia_MockSessionController.h"
#include <dia_MockPropertyManager.h>
#include "interfaces/dia_IMockSessionListener.h"
#include <dia_MockFactory.h>
#include <dia_MockServiceHandler.h>
#include <dia_LookupKey.h>
#include <dia_SessionController.h>
//#include <dia_ValidatorPermissionCheck.h>

#include "dia_Conversation.h"
#include "dia_ConversationSessionListener.h"
#include "dia_InterfaceManager.h"
#include "dia_IConversationListener.h"
#include "interfaces/dia_IMockConversationListener.h"
#include "dia_MockEngineManager.h"

#include "dia_defsUds.h"
#include <dia_EngineFeatureToggle.h>

using namespace ::testing;
using ::testing::DoAll;

namespace dia {

namespace engine {

using namespace defsUds;

// ----------------------------------------------------------------------------------------------------------------- //

class UTSessionController;

class my_MockSessionController
   : public dia_MockSessionController
{
public:
   my_MockSessionController( EngineServer& engine, UTSessionController* pParent )
      : dia_MockSessionController( engine ),
        pParent( pParent )
   {
   }

   virtual tDiaResult loadSessions( const std::vector<uint8_t>& supportedSessions, const t_SessionTimingParameterMap& sessionTimingParameters );

private:
   UTSessionController* pParent;
};

class UTSessionController
   : public ::testing::Test
{
public:
   UTSessionController()
      : ::testing::Test(),
        mpMockEngineConfig( nullptr ),
        mpMockEngineServer( nullptr ),
        mpConfigManager( nullptr ),
        mpMockEngineManager( nullptr ),
        mpFactory( nullptr ),
        mpSessionDefault( nullptr ),
        mpSessionProgramming( nullptr ),
        mpSessionExtended( nullptr ),
        mpTestObj( nullptr ),
        mSuppressPositiveResponseMode( false ),
        m_defaultSessionId( DIA_C_U8_UDS_SESSION_DEFAULT ),
        mpSessionToEnter( nullptr ),
        mpSessionToLeave( nullptr ),
        mpRealSessionController( nullptr ),
        mpNewSession( nullptr ),
        mpOldSession( nullptr )
   {
   }

   tDiaResult fakeGetPropertyBool( uint32_t /*propID*/, bool& data )
   {
      data = mSuppressPositiveResponseMode;

      return DIA_SUCCESS;
   }

   tDiaResult fakeGetPropertyU8( uint32_t /*propID*/, uint8_t& data )
   {
      data = m_defaultSessionId;

      return DIA_SUCCESS;
   }

   tDiaResult delegateOnEnterSession( void )
   {
      return ( mpSessionToEnter ) ? mpSessionToEnter->Session::onEnterSession() : DIA_FAILED;
   }

   tDiaResult delegateOnLeaveSession( void )
   {
      return ( mpSessionToLeave ) ? mpSessionToLeave->Session::onLeaveSession() : DIA_FAILED;
   }

   void fakeOnSessionChanged( uint8_t, uint8_t )
   {
      // \todo
   }

   tDiaResult fakeQueryEngineServer( UID uid, EngineServer** engine );
   tDiaResult fakeQueryEngineUdsServer( UID uid, EngineUds** engine );
   SessionController* fakeGetSessionController() const;
   SessionController* fakeGetRealSessionController() const;
   void fakevOnConversationSessionUpdate( const Conversation& conversation, const Session* pNewSession, const Session* pOldSession );

   dia_MockSession* getDefaultSession()
   {
      return mpSessionDefault;
   }

   dia_MockSession* getProgrammingSession()
   {
      return mpSessionProgramming;
   }

   dia_MockSession* getExtendedSession()
   {
      return mpSessionExtended;
   }

protected:
   void SetUp() override;
   void TearDown() override;

   void setupSessionController( void );
   void setInitialSessionProgramming( void );

protected:
   MockEngineServerConfiguration* mpMockEngineConfig;
   MockEngineServerConfiguration  m_mockEngineServerConfiguration;
   dia_MockEngineServer*          mpMockEngineServer;
   props::MockPropertyManager*    mpConfigManager;
   MockEngineManager*             mpMockEngineManager;
   ukernel::MockFactory*          mpFactory;
   dia_MockSession*               mpSessionDefault;
   dia_MockSession*               mpSessionProgramming;
   dia_MockSession*               mpSessionExtended;
   my_MockSessionController*      mpTestObj;
   bool                           mSuppressPositiveResponseMode;
   uint8_t                        m_defaultSessionId;
   engine::dia_MockEngineUds*     m_mockEngineUds_p { nullptr };

   dia_MockSession* mpSessionToEnter;
   dia_MockSession* mpSessionToLeave;

   SessionController* mpRealSessionController;
   const Session*     mpNewSession;
   const Session*     mpOldSession;
};

// ------------------------------------------------------------------------------------------------

tDiaResult fakePropertyGetSession( uint32_t /*f_propId*/, props::tPropBackendU8& f_propValue_r )
{
   f_propValue_r = 0x42U;

   return DIA_FAILED;
}

// ------------------------------------------------------------------------------------------------

tDiaResult my_MockSessionController::loadSessions( const std::vector<uint8_t>& supportedSessions, const t_SessionTimingParameterMap& sessionTimingParameters )
{
   DIA_TR_SCOPE();

   (void) supportedSessions;
   (void) sessionTimingParameters;

   assert( nullptr != pParent );

   m_pSessionRep[DIA_C_U8_UDS_SESSION_DEFAULT]     = pParent->getDefaultSession();
   m_pSessionRep[DIA_C_U8_UDS_SESSION_PROGRAMMING] = pParent->getProgrammingSession();
   m_pSessionRep[DIA_C_U8_UDS_SESSION_EXTENDED]    = pParent->getExtendedSession();

   m_defaultSessionId = DIA_C_U8_UDS_SESSION_DEFAULT;
   m_pActiveSession   = m_pSessionRep[m_defaultSessionId];

   return DIA_SUCCESS;
}

void UTSessionController::setupSessionController( void )
{
   mpSessionToEnter = mpSessionDefault;
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( mpTestObj ) );
   EXPECT_CALL( *mpSessionToEnter, onEnterSession() ).WillOnce( Invoke( this, &UTSessionController::delegateOnEnterSession ) );

   ASSERT_NE( nullptr, mpTestObj );
   mpTestObj->SessionController::onSetSessionTimeout(); // just call to go into nullptr branch
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SessionController::setup() );
   EXPECT_EQ( 3U, mpTestObj->mock_getSessionRep().size() );
   EXPECT_EQ( mpSessionDefault, mpTestObj->mock_getActiveSession() );
}

void UTSessionController::setInitialSessionProgramming( void )
{
   setupSessionController();

   mpSessionToEnter = mpSessionProgramming;
   mpSessionToLeave = mpSessionDefault;

   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( mpTestObj ) );
   EXPECT_CALL( *mpSessionToLeave, onLeaveSession() ).WillOnce( Invoke( this, &UTSessionController::delegateOnLeaveSession ) );
   EXPECT_CALL( *mpSessionToEnter, onEnterSession() ).WillOnce( Invoke( this, &UTSessionController::delegateOnEnterSession ) );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SessionController::setSession( DIA_C_U8_UDS_SESSION_PROGRAMMING ) );
   EXPECT_EQ( DIA_C_U8_UDS_SESSION_PROGRAMMING, mpTestObj->mock_getActiveSession()->getID() );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTSessionController::SetUp( void )
{
   mpMockEngineManager = static_cast<MockEngineManager*>( getInstanceOfEngineManager() );
   EXPECT_CALL( *mpMockEngineManager, queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, An<EngineServer**>() ) ).WillRepeatedly( Invoke( this, &UTSessionController::fakeQueryEngineServer ) );
   EXPECT_CALL( *mpMockEngineManager, queryEngineUdsServer( DIA_UID_ENGINE_CUSTOMER_UDS, An<EngineUds**>() ) ).WillRepeatedly( Invoke( this, &UTSessionController::fakeQueryEngineUdsServer ) );
   mSuppressPositiveResponseMode = false;

   mpMockEngineConfig = new MockEngineServerConfiguration;
   std::vector<uint8_t> vec;

   vec.push_back( DIA_C_U8_UDS_SESSION_DEFAULT );     //add default session
   vec.push_back( DIA_C_U8_UDS_SESSION_PROGRAMMING ); //add programming session (none default session)
   vec.push_back( DIA_C_U8_UDS_SESSION_EXTENDED );    //add extended session (none default session)

   mpMockEngineConfig->loadSessions( vec );
   mpMockEngineServer = new dia_MockEngineServer( "dia_MockEngineServer", *mpMockEngineConfig );
   m_mockEngineUds_p  = (dia_MockEngineUds*) UTgetInstanceOfEngineUDS();

   ASSERT_NE( nullptr, m_mockEngineUds_p );

   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Invoke( this, &UTSessionController::fakeGetSessionController ) );

   mpConfigManager = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();

   mpFactory            = (ukernel::MockFactory*) ukernel::getInstanceOfFactory();
   mpSessionDefault     = new dia_MockSession( DIA_C_U8_UDS_SESSION_DEFAULT, *mpMockEngineServer );
   mpSessionProgramming = new dia_MockSession( DIA_C_U8_UDS_SESSION_PROGRAMMING, *mpMockEngineServer );
   mpSessionExtended    = new dia_MockSession( DIA_C_U8_UDS_SESSION_EXTENDED, *mpMockEngineServer );
   mpSessionToEnter     = 0;
   mpSessionToLeave     = 0;

   mpTestObj = new my_MockSessionController( *mpMockEngineServer, this );

   mpRealSessionController = new SessionController( *mpMockEngineServer );
   mpNewSession            = nullptr;
   mpOldSession            = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTSessionController::TearDown( void )
{
   delete mpMockEngineServer;
   mpMockEngineServer = nullptr;
   delete mpMockEngineConfig;
   mpMockEngineConfig = nullptr;

   delete mpTestObj;
   mpTestObj = nullptr;

   ukernel::releaseInstanceOfFactory();
   delete mpSessionDefault;
   mpSessionDefault = nullptr;
   delete mpSessionProgramming;
   mpSessionProgramming = nullptr;
   delete mpSessionExtended;
   mpSessionExtended = nullptr;

   delete mpRealSessionController;
   mpRealSessionController = nullptr;

   releaseInstanceOfEngineManager();

   UTreleaseInstanceOfEngineUDS();

   props::releaseInstanceOfPropertyManager();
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
 * \ingroup    SessionController
 *
 */
tDiaResult UTSessionController::fakeQueryEngineServer( UID uid, EngineServer** engine )
{
   (void) uid;

   *engine = mpMockEngineServer;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * method for invoking method queryEngineUdsServer() of MockEngineManager
 *
 * \param[in]  uid
 *                unused
 *
 * \param[out] EngineUds** engine
 *                will be filled with a pointer to m_MockEngineUds
 *
 * \return     tDiaResult
 *                returns always DIA_SUCCESS
 *
 * \ingroup    SessionController
 *
 */
tDiaResult UTSessionController::fakeQueryEngineUdsServer( UID uid, EngineUds** engine )
{
   (void) uid;

   *engine = m_mockEngineUds_p;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * method for invoking method getSessionController() of dia_MockEngineServer
 *
 * \return     returns a pointer to m_pMockSessionController
 *
 * \ingroup    dia_Conversation
 *
 */
SessionController* UTSessionController::fakeGetSessionController() const
{
   return mpTestObj;
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * method for invoking method getSessionController() of dia_MockEngineServer
 *
 * \return     returns a pointer to m_pMockSessionController
 *
 * \ingroup    SessionController
 *
 */
SessionController* UTSessionController::fakeGetRealSessionController() const
{
   return mpRealSessionController;
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * method for invoking method vOnConversationSessionUpdate of dia::IMockConversationListener
 *
 * \param[in]  conversation
 *                unused
 * \param[in]  pNewSession
 *                will be stored in m_pNewSession for later comparation in the test
 * \param[in]  pOldSession
 *                will be stored in mpOldSession for later comparation in the test
 *
 * \return     n/a
 *
 * \ingroup    SessionController
 *
 */
void UTSessionController::fakevOnConversationSessionUpdate( const Conversation& conversation, const Session* pNewSession, const Session* pOldSession )
{
   (void) conversation;
   mpNewSession = pNewSession;
   mpOldSession = pOldSession;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTSessionController, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   mpTestObj->SessionController::vSuppressPositiveResponseMode( true );
   mpTestObj->vInitialize();
   mpTestObj->SessionController::onSetSessionTimeout(); // just call to go into non-nullptr branch
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SessionController::shutdown() );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SessionController::setSessionDefault() );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SessionController::setSessionDefault() );
   EXPECT_FALSE( mpTestObj->bIsSessionChangeRequired( nullptr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    shutdown where m_pSessionRep has been filled before
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTSessionController, ShutdownWithFilledSessionRep )
{
   mpTestObj->SessionController::vSuppressPositiveResponseMode( true );
   mpTestObj->mock_getSessionRep()[0] = nullptr;
   mpTestObj->mock_getSessionRep()[1] = mpSessionDefault;
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SessionController::shutdown() );
   // since mpSessionDefault is deleted inside shutdown function, it must not be deleted in TearDown again.
   // To avoid a second deletion, it is set to nullptr here
   mpSessionDefault = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    call isSessionSupported with SuppressPositiveResponseMode
///
/// Expected result:
///    true or false, dependent on whether it is supprted or not
TEST_F( UTSessionController, IsSessionSupportedWithSuppressPosResp )
{
   mpTestObj->SessionController::vSuppressPositiveResponseMode( true );
   mpTestObj->mock_getSessionRep()[0] = nullptr;
   mpTestObj->mock_getSessionRep()[1] = mpSessionDefault;
   EXPECT_FALSE( mpTestObj->testIsSessionSupported( DIA_C_U8_UDS_SESSION_EXTENDED ) );
   EXPECT_FALSE( mpTestObj->testIsSessionSupported( DIA_C_U8_UDS_SESSION_PROGRAMMING ) );
   EXPECT_FALSE( mpTestObj->testIsSessionSupported( DIA_C_U8_UDS_SESSION_INVALID ) );
   EXPECT_TRUE( mpTestObj->testIsSessionSupported( DIA_C_U8_UDS_SESSION_DEFAULT ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    call setSession with SuppressPositiveResponseMode
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTSessionController, SetSessionWithSuppressPosResp )
{
   mpTestObj->SessionController::vSuppressPositiveResponseMode( true );
   setInitialSessionProgramming();
   mpTestObj->vFsmReset( nullptr ); // for code coverage - no test
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    call several functions where m_pActiveSession is nullptr
///
/// Expected result:
///    The functions deliver the expected results
TEST_F( UTSessionController, CallsWithm_pActiveSessionBeingNullptr )
{
   UTSessionController*           pParent { nullptr };
   MockEngineServerConfiguration* pMockEngineConfig { new MockEngineServerConfiguration };

   dia_MockEngineServer* pMockEngineServer = new dia_MockEngineServer( "dia_MockEngineServer", *pMockEngineConfig );

   ASSERT_NE( nullptr, pMockEngineServer );

   my_MockSessionController* pTestObj2 { new my_MockSessionController( *pMockEngineServer, pParent ) };

   ASSERT_NE( nullptr, pTestObj2 );

   pTestObj2->vInitialize();

   EXPECT_EQ( DIA_C_U8_UDS_SESSION_INVALID, pTestObj2->SessionController::getSessionID() );
   EXPECT_EQ( DIA_FAILED, pTestObj2->testSetSession( DIA_C_U8_UDS_SESSION_DEFAULT ) );
   EXPECT_EQ( DIA_FAILED, pTestObj2->SessionController::setSession( DIA_C_U8_UDS_SESSION_PROGRAMMING ) );

   // call next function (no check possible, just ensure that it does not crash)
   pTestObj2->vFsmNotifySessionChange( nullptr );
   pTestObj2->vFsmSetLastSession( nullptr );
   pTestObj2->vFsmLeaveSession( nullptr );
   pTestObj2->vFsmSetActiveSession( nullptr );
   pTestObj2->vFsmEnterSession( nullptr );

   // just for coverage. Nothing what can be tested
   dia_MockSession* pMockSessionDefault { new dia_MockSession( DIA_C_U8_UDS_SESSION_DEFAULT, *pMockEngineServer ) };

   ASSERT_NE( nullptr, pMockSessionDefault );
   pTestObj2->vOnSessionUpdate( *pMockSessionDefault );

   std::vector<uint8_t> supportedSessions =
   { 0x01U, 0x03U, 0x02U };

   t_SessionTimingParameterMap sessionTimingParameters =
   {
      { 0x02U, SessionTimingParameter( 52U, 5020U, 0U, 0U ) },
      { 0x03U, SessionTimingParameter( 53U, 5030U, 0U, 0U ) },
      { 0x01U, SessionTimingParameter( 51U, 5010U, 0U, 0U ) }
   };

   ASSERT_EQ( DIA_SUCCESS, pTestObj2->SessionController::loadSessions( supportedSessions, sessionTimingParameters ) );
   EXPECT_EQ( DIA_SUCCESS, pTestObj2->SessionController::setSession( DIA_C_U8_UDS_SESSION_DEFAULT ) );
   pTestObj2->vFsmReset( nullptr ); // just call for coverage

   delete pMockSessionDefault;
   pMockSessionDefault = nullptr;
   delete pMockEngineServer;
   pMockEngineServer = nullptr;
   delete pMockEngineConfig;
   pMockEngineConfig = nullptr;
   delete pTestObj2;
   pTestObj2 = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    test updateSessions with empty list
///
/// Expected result:
///    return DIA_SUCCESS
TEST_F( UTSessionController, updateSessionsWithEmptyList )
{
   std::vector<Session*> newSessions;

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->updateSessions( newSessions ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    test updateSessions with nullptr element
///
/// Expected result:
///    return DIA_E_INVALID_POINTER
TEST_F( UTSessionController, updateSessionsWithNullptrElement )
{
   std::vector<Session*> newSessions;

   newSessions.push_back( nullptr );
   EXPECT_EQ( DIA_E_INVALID_POINTER, mpTestObj->updateSessions( newSessions ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    test updateSessions with new elements where existing elements once need to be replaced and once not.
///
/// Expected result:
///    return DIA_SUCCESS
TEST_F( UTSessionController, updateSessionsWithNewElements )
{
   mpTestObj->vInitialize();

   MockEngineServerConfiguration* mockEngineConfig_p { new MockEngineServerConfiguration };

   dia_MockEngineServer* mockEngineServer_p { new dia_MockEngineServer( "dia_MockEngineServer", *mockEngineConfig_p ) };

   ASSERT_NE( nullptr, mockEngineServer_p );

   dia_MockSession* mockSessionDefault_p { new dia_MockSession( DIA_C_U8_UDS_SESSION_DEFAULT, *mockEngineServer_p ) };

   ASSERT_NE( nullptr, mockSessionDefault_p );

   dia_MockEngineServer* mockEngineServer2_p { new dia_MockEngineServer( "dia_MockEngineServer", *mockEngineConfig_p ) };

   ASSERT_NE( nullptr, mockEngineServer2_p );

   dia_MockSession* mockSessionDefault2_p { new dia_MockSession( DIA_C_U8_UDS_SESSION_DEFAULT, *mockEngineServer2_p ) };

   ASSERT_NE( nullptr, mockSessionDefault2_p );

   std::vector<Session*> newSessions;

   newSessions.push_back( mockSessionDefault_p );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->updateSessions( newSessions ) );
   newSessions.clear();
   newSessions.push_back( mockSessionDefault2_p );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->updateSessions( newSessions ) );

   std::vector<uint8_t> supportedSessions =
   { 0x01U, 0x03U, 0x02U };

   t_SessionTimingParameterMap sessionTimingParameters =
   {
      { 0x02U, SessionTimingParameter( 52U, 5020U, 0U, 0U ) },
      { 0x03U, SessionTimingParameter( 53U, 5030U, 0U, 0U ) },
      { 0x01U, SessionTimingParameter( 51U, 5010U, 0U, 0U ) }
   };

   ASSERT_EQ( DIA_SUCCESS, mpTestObj->loadSessions( supportedSessions, sessionTimingParameters ) );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SessionController::setSession( DIA_C_U8_UDS_SESSION_DEFAULT ) );
   // set same session again to go into other branch in code
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SessionController::setSession( DIA_C_U8_UDS_SESSION_DEFAULT ) );

   mpTestObj->vFsmReset( nullptr ); // just call for coverage

   // Note that mockSessionDefault_p is already deleted within updateSessions function
   delete mockSessionDefault2_p;
   mockSessionDefault2_p = nullptr;

   delete mockEngineServer2_p;
   mockEngineServer2_p = nullptr;

   delete mockEngineServer_p;
   mockEngineServer_p = nullptr;

   delete mockEngineConfig_p;
   mockEngineConfig_p = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    test updateSessions with new elements where existing elements once need to be replaced and once not.
///
/// Expected result:
///    return DIA_SUCCESS
TEST_F( UTSessionController, updateSessionsWithNewElements_NonIsoConformVersion )
{
   mpTestObj->vInitialize();

   MockEngineServerConfiguration* mockEngineConfig_p { new MockEngineServerConfiguration };

   dia_MockEngineServer* mockEngineServer_p { new dia_MockEngineServer( "dia_MockEngineServer", *mockEngineConfig_p ) };

   ASSERT_NE( nullptr, mockEngineServer_p );

   dia_MockSession* mockSessionDefault_p { new dia_MockSession( DIA_C_U8_UDS_SESSION_DEFAULT, *mockEngineServer_p ) };

   ASSERT_NE( nullptr, mockSessionDefault_p );

   dia_MockEngineServer* mockEngineServer2_p { new dia_MockEngineServer( "dia_MockEngineServer", *mockEngineConfig_p ) };

   ASSERT_NE( nullptr, mockEngineServer2_p );

   dia_MockSession* mockSessionDefault2_p { new dia_MockSession( DIA_C_U8_UDS_SESSION_DEFAULT, *mockEngineServer2_p ) };

   ASSERT_NE( nullptr, mockSessionDefault2_p );

   std::vector<Session*> newSessions;

   newSessions.push_back( mockSessionDefault_p );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->updateSessions( newSessions ) );
   newSessions.clear();
   newSessions.push_back( mockSessionDefault2_p );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->updateSessions( newSessions ) );

   std::vector<uint8_t> supportedSessions =
   { 0x01U, 0x03U, 0x02U };

   t_SessionTimingParameterMap sessionTimingParameters =
   {
      { 0x02U, SessionTimingParameter( 52U, 5020U, 0U, 0U ) },
      { 0x03U, SessionTimingParameter( 53U, 5030U, 0U, 0U ) },
      { 0x01U, SessionTimingParameter( 51U, 5010U, 0U, 0U ) }
   };

   ASSERT_EQ( DIA_SUCCESS, mpTestObj->loadSessions( supportedSessions, sessionTimingParameters ) );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SessionController::setSessionNonIsoConform( DIA_C_U8_UDS_SESSION_DEFAULT ) );
   // set same session again to go into other branch in code
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SessionController::setSessionNonIsoConform( DIA_C_U8_UDS_SESSION_DEFAULT ) );
   // set other session to go into other branch in code
   EXPECT_EQ( DIA_FAILED, mpTestObj->SessionController::setSessionNonIsoConform( DIA_C_U8_UDS_SESSION_EXTENDED ) );

   mpTestObj->vFsmReset( nullptr ); // just call for coverage

   // Note that mockSessionDefault_p is already deleted within updateSessions function
   delete mockSessionDefault2_p;
   mockSessionDefault2_p = nullptr;

   delete mockEngineServer2_p;
   mockEngineServer2_p = nullptr;

   delete mockEngineServer_p;
   mockEngineServer_p = nullptr;

   delete mockEngineConfig_p;
   mockEngineConfig_p = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * Test empty elements without call of SessionController::setup().
 *
 * \ingroup    SessionController
 */
TEST_F( UTSessionController, constructorCalledNotSetUp )
{
   EXPECT_EQ( mpMockEngineServer, mpTestObj->mock_getEngine() );
   EXPECT_EQ( (dia_SessionControlFSM::Fsm*) 0, mpTestObj->mock_getFSM() );
   EXPECT_EQ( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, mpTestObj->mock_getDefaultSessionID() );
   EXPECT_EQ( (Session*) 0, mpTestObj->mock_getActiveSession() );
   EXPECT_EQ( (Session*) 0, mpTestObj->mock_getPreviousSession() );
   EXPECT_EQ( (Session*) 0, mpTestObj->mock_getSessionToEnter() );
   EXPECT_EQ( 0U, mpTestObj->mock_getSessionRep().size() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * Test successful setup with call of SessionController::setup().
 *
 * \ingroup    SessionController
 */
TEST_F( UTSessionController, setup_ok )
{
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( mpTestObj ) );
   EXPECT_CALL( *mpSessionDefault, onEnterSession() ).Times( 1 );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SessionController::setup() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * Test change from default session to programming session.
 *
 * \ingroup    SessionController
 */
TEST_F( UTSessionController, changeSession_DefaultToNoneDefault )
{
   setupSessionController();

   mpSessionToLeave = mpSessionDefault;
   mpSessionToEnter = mpSessionProgramming;

   dia_IMockSessionListener oMockSessionListener;

   mpTestObj->SessionController::addListener( &oMockSessionListener );

   EXPECT_CALL( oMockSessionListener, vOnSessionChanged( DIA_C_U8_UDS_SESSION_PROGRAMMING, DIA_C_U8_UDS_SESSION_DEFAULT ) ).Times( 1 );

   EXPECT_CALL( *mpSessionToLeave, onLeaveSession() ).WillOnce( Invoke( this, &UTSessionController::delegateOnLeaveSession ) );
   EXPECT_CALL( *mpSessionToEnter, onEnterSession() ).WillOnce( Invoke( this, &UTSessionController::delegateOnEnterSession ) );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SessionController::setSession( DIA_C_U8_UDS_SESSION_PROGRAMMING ) );

   EXPECT_EQ( mpSessionProgramming, mpTestObj->mock_getActiveSession() );

   // since we are using a member variable and adding a local listener we have to remove them! \u1F92E
   mpTestObj->SessionController::removeListener( &oMockSessionListener );

   // nullptr cases
   dia_IMockSessionListener* pMockNullptrSessionListener { nullptr };

   mpTestObj->SessionController::addListener( pMockNullptrSessionListener );
   mpTestObj->SessionController::removeListener( pMockNullptrSessionListener );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * Test change from programming session to extended session.
 *
 * \ingroup    SessionController
 */
TEST_F( UTSessionController, changeSession_NoneDefaultToNoneDefault )
{
   setInitialSessionProgramming();

   mpSessionToLeave = mpSessionProgramming;
   mpSessionToEnter = mpSessionExtended;

   dia_IMockSessionListener oMockSessionListener;

   mpTestObj->SessionController::addListener( &oMockSessionListener );

   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( mpTestObj ) );
   EXPECT_CALL( *mpSessionToLeave, onLeaveSession() ).WillOnce( Invoke( this, &UTSessionController::delegateOnLeaveSession ) );
   EXPECT_CALL( *mpSessionToEnter, onEnterSession() ).WillOnce( Invoke( this, &UTSessionController::delegateOnEnterSession ) );
   EXPECT_CALL( oMockSessionListener, vOnSessionChanged( DIA_C_U8_UDS_SESSION_EXTENDED, DIA_C_U8_UDS_SESSION_PROGRAMMING ) ).Times( 1 );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SessionController::setSession( DIA_C_U8_UDS_SESSION_EXTENDED ) );
   EXPECT_EQ( mpSessionExtended, mpTestObj->mock_getActiveSession() );

   // since we are using a member variable and adding a local listener we have to remove them! \u1F92E
   mpTestObj->SessionController::removeListener( &oMockSessionListener );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * Test change from programming session to programming session.
 *
 * \ingroup    SessionController
 */
TEST_F( UTSessionController, changeSession_NoneDefaultToSameNoneDefault )
{
   setInitialSessionProgramming();

   mpSessionToEnter = mpSessionProgramming;
   mpSessionToLeave = mpSessionProgramming;

   dia_IMockSessionListener oMockSessionListener;

   mpTestObj->SessionController::addListener( &oMockSessionListener );

   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( mpTestObj ) );
   EXPECT_CALL( *mpSessionToLeave, onLeaveSession() ).Times( 1 );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SessionController::setSession( DIA_C_U8_UDS_SESSION_PROGRAMMING ) );
   EXPECT_EQ( DIA_C_U8_UDS_SESSION_PROGRAMMING, mpTestObj->mock_getActiveSession()->getID() );

   // since we are using a member variable and adding a local listener we have to remove them! \u1F92E
   mpTestObj->SessionController::removeListener( &oMockSessionListener );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * Test SessionController::loadSessions(...) with specified values for
 * session timing parameters
 *
 * \ingroup    SessionController
 */
TEST_F( UTSessionController, Test_loadSessions_GoodCase )
{
   SessionController    sessionController( *mpMockEngineServer );
   std::vector<uint8_t> supportedSessions =
   { 0x01U, 0x03U, 0x02U };

   t_SessionTimingParameterMap sessionTimingParameters =
   {
      { 0x02U, SessionTimingParameter( 52U, 5020U, 0U, 0U ) },
      { 0x03U, SessionTimingParameter( 53U, 5030U, 0U, 0U ) },
      { 0x01U, SessionTimingParameter( 51U, 5010U, 0U, 0U ) }
   };

   ASSERT_EQ( DIA_SUCCESS, sessionController.loadSessions( supportedSessions, sessionTimingParameters ) );
   // call second time to reach other branch in code (where old information is deleted)
   ASSERT_EQ( DIA_SUCCESS, sessionController.loadSessions( supportedSessions, sessionTimingParameters ) );
   Session* pActiveSession = sessionController.getActiveSession();

   ASSERT_NE( nullptr, pActiveSession );
   std::vector<uint8_t> responseData;
   tDiaResult           result = pActiveSession->getResponseParameters( responseData );

   ASSERT_EQ( DIA_SUCCESS, result );
   ASSERT_EQ( 4U, responseData.size() );
   // 0x0033 = 51ms
   EXPECT_EQ( 0x00U, responseData[0] );
   EXPECT_EQ( 0x33U, responseData[1] );
   // 0x01F5 = 501 to represent 5010 ms in 10 ms resolution
   EXPECT_EQ( 0x01U, responseData[2] );
   EXPECT_EQ( 0xF5U, responseData[3] );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * Test SessionController::loadSessions(...) with default values for
 * session timing parameters (50ms/5000ms)
 *
 * \ingroup    SessionController
 */
TEST_F( UTSessionController, Test_loadSessions_DefaultValues )
{
   SessionController    sessionController( *mpMockEngineServer );
   std::vector<uint8_t> supportedSessions =
   { 0x01U, 0x03U, 0x02U };

   t_SessionTimingParameterMap sessionTimingParameters =
   {
      { 0x02U, SessionTimingParameter( 52U, 5020U, 0U, 0U ) },
      { 0x03U, SessionTimingParameter( 53U, 5030U, 0U, 0U ) }
   };

   ASSERT_EQ( DIA_SUCCESS, sessionController.loadSessions( supportedSessions, sessionTimingParameters ) );
   Session* pActiveSession = sessionController.getActiveSession();

   ASSERT_NE( nullptr, pActiveSession );
   std::vector<uint8_t> responseData;
   tDiaResult           result = pActiveSession->getResponseParameters( responseData );

   ASSERT_EQ( DIA_SUCCESS, result );
   ASSERT_EQ( 4U, responseData.size() );
   // 0x0032 = 50ms
   EXPECT_EQ( 0x00U, responseData[0] );
   EXPECT_EQ( 0x32U, responseData[1] );
   // 0x01F4 = (500 * 10) ms = 5000 ms
   EXPECT_EQ( 0x01U, responseData[2] );
   EXPECT_EQ( 0xF4U, responseData[3] );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * Test SessionController::loadSessions(...) with no supported session
 *
 * \ingroup    SessionController
 */
TEST_F( UTSessionController, Test_loadSessionsNoSupportedSession )
{
   SessionController           sessionController( *mpMockEngineServer );
   std::vector<uint8_t>        supportedSessions       = {};
   t_SessionTimingParameterMap sessionTimingParameters =
   {
      { 0x02U, SessionTimingParameter( 52U, 5002U, 0U, 0U ) },
      { 0x03U, SessionTimingParameter( 53U, 5003U, 0U, 0U ) },
   };

   ASSERT_EQ( DIA_FAILED, sessionController.loadSessions( supportedSessions, sessionTimingParameters ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * Test call of vOnConversationSessionUpdate on call of loadSessions and
 * setup of default session.
 *
 * \ingroup   SessionController
 *
 */
TEST_F( UTSessionController, Test_loadSessions_GoodCase_CheckConversationListener )
{
   MockEngineManager* pMockEngineManager = static_cast<MockEngineManager*>( getInstanceOfEngineManager() );

   EXPECT_CALL( *pMockEngineManager, queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, An<EngineServer**>() ) ).WillRepeatedly( Invoke( this, &UTSessionController::fakeQueryEngineServer ) );
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Invoke( this, &UTSessionController::fakeGetRealSessionController ) );

   std::vector<uint8_t> supportedSessions =
   { 0x01U, 0x03U, 0x02U };

   t_SessionTimingParameterMap sessionTimingParameters =
   {
      { 0x02U, SessionTimingParameter( 52U, 5002U, 0U, 0U ) },
      { 0x03U, SessionTimingParameter( 53U, 5003U, 0U, 0U ) },
      { 0x01U, SessionTimingParameter( 51U, 5001U, 0U, 0U ) }
   };

   IMockConversationListener mockConversationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IConversationListener>( &mockConversationListener ) );
   EXPECT_CALL( mockConversationListener, vOnConversationSessionUpdate( An<const Conversation&>(), An<const Session*>(), An<const Session*>() ) ).WillRepeatedly( Invoke( this, &UTSessionController::fakevOnConversationSessionUpdate ) );

   m_mockEngineUds_p = (dia_MockEngineUds*) UTgetInstanceOfEngineUDS();

   auto mockConversation_sp        = std::make_shared<Conversation>( "1" );
   auto mockConversationManager_sp = std::make_shared<MockConversationManager>();

   ASSERT_NE( nullptr, mockConversation_sp );
   ASSERT_NE( nullptr, mockConversationManager_sp );

   mockConversation_sp->setTesterAddress( 0x123U );

   mockConversationManager_sp->mock_setConversation( mockConversation_sp );

   m_mockEngineUds_p->setConversationManager( mockConversationManager_sp );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };

   auto msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );

   std::shared_ptr<engine::MockMessageBuffer> mockMsgBuffer_sp { std::make_shared<engine::MockMessageBuffer>( msg_sp, nullptr ) };

   ASSERT_NE( nullptr, mockMsgBuffer_sp );

   m_mockEngineUds_p->setDiagMsgBuffer( mockMsgBuffer_sp.get() );

   EXPECT_CALL( *pMockEngineManager, queryEngineUdsServer( _, _ ) )
   .Times( 2 )
   .WillRepeatedly( [this]( dia::UID /*InEnginID*/, dia::engine::EngineUds** OutEngineServer ) -> tDiaResult
         {
            *OutEngineServer = m_mockEngineUds_p;

            return DIA_SUCCESS;
         } );
   ASSERT_EQ( DIA_SUCCESS, mpRealSessionController->loadSessions( supportedSessions, sessionTimingParameters ) );

   ASSERT_NE( nullptr, mpNewSession );
   EXPECT_EQ( 0x01U, mpNewSession->getID() );
   EXPECT_EQ( nullptr, mpOldSession );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IConversationListener>( &mockConversationListener ) );
   releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

/*!
 *
 * Test call of vOnConversationSessionUpdate() when changing from from default session to programming session.
 *
 * \ingroup    SessionController
 */
TEST_F( UTSessionController, changeSession_DefaultToNoneDefault_CheckConversationListener )
{
   m_mockEngineUds_p = (dia_MockEngineUds*) UTgetInstanceOfEngineUDS();

   auto mockConversation_sp        = std::make_shared<Conversation>( "1" );
   auto mockConversationManager_sp = std::make_shared<MockConversationManager>();

   ASSERT_NE( nullptr, mockConversation_sp );
   ASSERT_NE( nullptr, mockConversationManager_sp );

   mockConversation_sp->setTesterAddress( 0x123U );

   mockConversationManager_sp->mock_setConversation( mockConversation_sp );

   m_mockEngineUds_p->setConversationManager( mockConversationManager_sp );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };

   auto msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );

   std::shared_ptr<engine::MockMessageBuffer> mockMsgBuffer_sp { std::make_shared<engine::MockMessageBuffer>( msg_sp, nullptr ) };

   ASSERT_NE( nullptr, mockMsgBuffer_sp );

   m_mockEngineUds_p->setDiagMsgBuffer( mockMsgBuffer_sp.get() );

   setupSessionController();

   MockEngineManager* pMockEngineManager = static_cast<MockEngineManager*>( getInstanceOfEngineManager() );

   EXPECT_CALL( *pMockEngineManager, queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, An<EngineServer**>() ) ).WillRepeatedly( Invoke( this, &UTSessionController::fakeQueryEngineServer ) );

   mpSessionToLeave = mpSessionDefault;
   mpSessionToEnter = mpSessionProgramming;

   dia_IMockSessionListener oMockSessionListener;

   mpTestObj->SessionController::addListener( &oMockSessionListener );

   EXPECT_CALL( oMockSessionListener, vOnSessionChanged( DIA_C_U8_UDS_SESSION_PROGRAMMING, DIA_C_U8_UDS_SESSION_DEFAULT ) ).WillRepeatedly( Invoke( this, &UTSessionController::fakeOnSessionChanged ) );

   EXPECT_CALL( *mpSessionToLeave, onLeaveSession() ).WillOnce( Invoke( this, &UTSessionController::delegateOnLeaveSession ) );
   EXPECT_CALL( *mpSessionToEnter, onEnterSession() ).WillOnce( Invoke( this, &UTSessionController::delegateOnEnterSession ) );

   IMockConversationListener mockConversationListener;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IConversationListener>( &mockConversationListener ) );
   EXPECT_CALL( mockConversationListener, vOnConversationSessionUpdate( An<const Conversation&>(), An<const Session*>(), An<const Session*>() ) ).WillRepeatedly( Invoke( this, &UTSessionController::fakevOnConversationSessionUpdate ) );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->SessionController::setSession( DIA_C_U8_UDS_SESSION_PROGRAMMING ) );

   EXPECT_EQ( mpSessionProgramming, mpTestObj->mock_getActiveSession() );
   ASSERT_NE( nullptr, mpNewSession );
   ASSERT_NE( nullptr, mpOldSession );
   EXPECT_EQ( DIA_C_U8_UDS_SESSION_PROGRAMMING, mpNewSession->getID() );
   EXPECT_EQ( DIA_C_U8_UDS_SESSION_DEFAULT, mpOldSession->getID() );

   // since we are using a member variable and adding a local listener we have to remove them! \u1F92E
   mpTestObj->SessionController::removeListener( &oMockSessionListener );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IConversationListener>( &mockConversationListener ) );
   releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that setSession fails when newSession is invalid
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, setSessionInvalidSessionId )
{
   EXPECT_EQ( DIA_FAILED, mpTestObj->SessionController::setSession( DIA_C_U8_UDS_SESSION_INVALID ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of getSessionID
///
/// Expected result:
///    Return session ID
TEST_F( UTSessionController, getSessionIdSuccess )
{
   m_mockEngineUds_p = (dia_MockEngineUds*) UTgetInstanceOfEngineUDS();

   auto mockConversation_sp        = std::make_shared<Conversation>( "1" );
   auto mockConversationManager_sp = std::make_shared<MockConversationManager>();

   ASSERT_NE( nullptr, mockConversation_sp );
   ASSERT_NE( nullptr, mockConversationManager_sp );

   mockConversation_sp->setTesterAddress( 0x123U );

   mockConversationManager_sp->mock_setConversation( mockConversation_sp );

   m_mockEngineUds_p->setConversationManager( mockConversationManager_sp );

   std::vector<uint8_t> buffer { 0x22U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };

   auto msg_sp = std::make_shared<ukernel::Message>( std::make_shared<ukernel::ByteBuffer>( buffer ) );

   msg_sp->setPropertyUInt64( "TesterAddress", 0x123U );

   std::shared_ptr<engine::MockMessageBuffer> mockMsgBuffer_sp { std::make_shared<engine::MockMessageBuffer>( msg_sp, nullptr ) };

   ASSERT_NE( nullptr, mockMsgBuffer_sp );

   m_mockEngineUds_p->setDiagMsgBuffer( mockMsgBuffer_sp.get() );

   setupSessionController();
   EXPECT_EQ( DIA_C_U8_UDS_SESSION_DEFAULT, mpTestObj->SessionController::getSessionID() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of isDefaultSession
///
/// Expected result:
///    Return true
TEST_F( UTSessionController, isDefaultSessionSuccess )
{
   setupSessionController();
   EXPECT_EQ( true, mpTestObj->SessionController::isDefaultSession() );
   EXPECT_EQ( true, mpTestObj->SessionController::isDefaultSession( mpSessionDefault ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that bAddGenericServiceHandler fails when pHandler is a nullptr
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, bAddGenericServiceHandlerNullptr )
{
   EXPECT_EQ( DIA_FAILED, mpTestObj->SessionController::bAddGenericServiceHandler( nullptr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test bAddGenericServiceHandler with Sid 0
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, bAddGenericServiceHandlerNoNullptrSid0 )
{
   dia_MockServiceHandler testServiceHandler;

   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddGenericServiceHandler( &testServiceHandler ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test bAddGenericServiceHandler with Sid 1
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, bAddGenericServiceHandlerNoNullptrSid1 )
{
   dia_MockServiceHandler testServiceHandler;

   testServiceHandler.mock_SetGenericSid( 0x01U );
   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddGenericServiceHandler( &testServiceHandler ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test bAddServiceHandler where makeLookupKeys returns DIA_FAILED and Sid is 1
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, bAddServiceHandlerNoNullptrLookupKeysFalseSid1 )
{
   dia_MockServiceHandler testServiceHandler;

   // next result is DIA_FAILED because there are no keys
   EXPECT_CALL( testServiceHandler, makeLookupKeys( _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   testServiceHandler.mock_SetGenericSid( 0x01U );
   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( &testServiceHandler ) );
   std::vector<tArgsType> vecArgs {};

   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( &testServiceHandler, vecArgs ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test bAddServiceHandler where makeLookupKeys returns DIA_FAILED and Sid is 0
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, bAddServiceHandlerNoNullptrLookupKeysFalseSid0 )
{
   dia_MockServiceHandler testServiceHandler;

   // next result is DIA_FAILED because there are no keys
   EXPECT_CALL( testServiceHandler, makeLookupKeys( _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   testServiceHandler.mock_SetGenericSid( 0x0U );
   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( &testServiceHandler ) );
   std::vector<tArgsType> vecArgs {};

   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( &testServiceHandler, vecArgs ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test bAddServiceHandler where makeLookupKeys returns DIA_SUCCESS, but there are no keys
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, bAddServiceHandlerNoNullptrLookupKeysSuccessButEmpty )
{
   dia_MockServiceHandler  testServiceHandler;
   std::vector<LookupKey*> keys {};

   EXPECT_CALL( testServiceHandler, makeLookupKeys( _ ) ).WillRepeatedly( DoAll( SetArgReferee<0>( keys ), Return( DIA_SUCCESS ) ) );
   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( &testServiceHandler ) );
   std::vector<tArgsType> vecArgs {};

   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( &testServiceHandler, vecArgs ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test bAddServiceHandler where GeneridSid is 1, i.e. bAddGenericServiceHandler is called
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, bAddServiceHandlerNoNullptrCallingGenericFunction )
{
   dia_MockServiceHandler testServiceHandler;

   testServiceHandler.mock_SetGenericSid( 0x01U );
   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( &testServiceHandler ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test bAddServiceHandler where makeLookupKeys returns DIA_SUCCESS and there is a key which is not found
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, bAddServiceHandlerNoNullptrLookupKeysSuccessAndKeyNotPresent )
{
   dia_MockServiceHandler  testServiceHandler;
   std::vector<LookupKey*> keys {};
   // not found key
   uint8_t const  sid { 0x1U };
   uint16_t const parameter { 0x1U };
   LookupKey*     pKey = new LookupKey( sid, parameter );

   keys.push_back( pKey );
   EXPECT_CALL( testServiceHandler, makeLookupKeys( _ ) ).WillRepeatedly( DoAll( SetArgReferee<0>( keys ), Return( DIA_SUCCESS ) ) );
   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( &testServiceHandler ) );
   std::vector<tArgsType> vecArgs {};

   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( &testServiceHandler, vecArgs ) );

   delete pKey;
   pKey = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test bAddServiceHandler where makeLookupKeys returns DIA_SUCCESS and there is a key which is found
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, bAddServiceHandlerNoNullptrLookupKeysSuccessAndKeyPresentEmptySessionRep )
{
   std::vector<uint8_t> l_sessions {};
   std::vector<UID>     l_secLevels {};

   std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>> l_srvInfo;

   l_srvInfo[0] = nullptr;
   l_srvInfo[1] = std::make_shared<ServiceAccessInfo>( 3U, 3U, 2U, 1U, l_sessions, l_secLevels );
   l_srvInfo[2] = std::make_shared<ServiceAccessInfo>( 4U, 4U, 2U, 1U, l_sessions, l_secLevels );
   l_srvInfo[3] = std::make_shared<ServiceAccessInfo>();

   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> l_srvSubfuncInfo;

   l_srvSubfuncInfo[0] = std::move( l_srvInfo );
   EXPECT_EQ( DIA_SUCCESS, ( (EngineServerConfiguration*) &mpMockEngineServer->getServerConfiguration() )->updateServiceSubfunctionInfo( l_srvSubfuncInfo ) );

   dia_MockServiceHandler  testServiceHandler;
   std::vector<LookupKey*> keys {};
   // not found key
   uint8_t const sid { 0x3U };
   uint8_t const parameter { 0x3U };
   LookupKey*    pKey { new LookupKey( sid, parameter ) };

   keys.push_back( pKey );
   EXPECT_CALL( testServiceHandler, makeLookupKeys( _ ) ).WillRepeatedly( DoAll( SetArgReferee<0>( keys ), Return( DIA_SUCCESS ) ) );
   testServiceHandler.mock_SetGenericSid( 0x00U );

   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( &testServiceHandler ) );
   std::vector<tArgsType> vecArgs {};

   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( &testServiceHandler, vecArgs ) );

   std::vector<uint8_t> vecSessions {};

   for( uint8_t i = 0U; i < 5U; ++i )
   {
      vecSessions.push_back( i );
   }
   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( &testServiceHandler, vecSessions, vecArgs ) );

   testServiceHandler.mock_SetGenericSid( 0x01U );
   EXPECT_EQ( DIA_FAILED, mpTestObj->bAddServiceHandler( &testServiceHandler ) );

   delete pKey;
   pKey = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test bAddServiceHandler where makeLookupKeys returns DIA_SUCCESS and there is a key which is found
///
/// Expected result:
///    Return DIA_SUCCESS
TEST_F( UTSessionController, bAddServiceHandlerNoNullptrLookupKeysSuccessAndKeyPresentSessionRepFilled )
{
   std::vector<uint8_t> l_sessions {};
   std::vector<UID>     l_secLevels {};

   std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>> l_srvInfo;

   l_srvInfo[0] = nullptr;
   l_srvInfo[1] = std::make_shared<ServiceAccessInfo>( 3U, 3U, 2U, 1U, l_sessions, l_secLevels );
   l_srvInfo[2] = std::make_shared<ServiceAccessInfo>( 4U, 4U, 2U, 1U, l_sessions, l_secLevels );
   l_srvInfo[3] = std::make_shared<ServiceAccessInfo>();

   std::map<uint32_t, std::map<uint32_t, std::shared_ptr<ServiceAccessInfo>>> l_srvSubfuncInfo;

   l_srvSubfuncInfo[0] = std::move( l_srvInfo );
   EXPECT_EQ( DIA_SUCCESS, ( (EngineServerConfiguration*) &mpMockEngineServer->getServerConfiguration() )->updateServiceSubfunctionInfo( l_srvSubfuncInfo ) );

   dia_MockServiceHandler  testServiceHandler;
   std::vector<LookupKey*> keys {};
   // not found key
   uint8_t const sid { 0x3u };
   uint8_t const parameter { 0x3u };
   LookupKey*    pKey = new LookupKey( sid, parameter );

   keys.push_back( pKey );
   EXPECT_CALL( testServiceHandler, makeLookupKeys( _ ) ).WillRepeatedly( DoAll( SetArgReferee<0>( keys ), Return( DIA_SUCCESS ) ) );
   testServiceHandler.mock_SetGenericSid( 0x00U );

   std::vector<uint8_t> supportedSessions =
   { 0x01U, 0x03U, 0x02U };

   t_SessionTimingParameterMap sessionTimingParameters =
   {
      { 0x02U, SessionTimingParameter( 52U, 5020U, 0U, 0U ) },
      { 0x03U, SessionTimingParameter( 53U, 5030U, 0U, 0U ) },
      { 0x01U, SessionTimingParameter( 51U, 5010U, 0U, 0U ) }
   };

   ASSERT_EQ( DIA_SUCCESS, mpTestObj->loadSessions( supportedSessions, sessionTimingParameters ) );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testServiceHandler ) );
   std::vector<tArgsType> vecArgs {};

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testServiceHandler, vecArgs ) );

   std::vector<uint8_t> vecSessions {};

   for( uint8_t i = 0U; i < 5U; ++i )
   {
      vecSessions.push_back( i );
   }
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testServiceHandler, vecSessions, vecArgs ) );

   testServiceHandler.mock_SetGenericSid( 0x01U );
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->bAddServiceHandler( &testServiceHandler ) );

   delete pKey;
   pKey = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test addKeysToDispatcherOfSupportedSessions with nullptr handler
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, addKeysToDispatcherOfSupportedSessionsNullptr )
{
   dia_MockServiceHandler*    pTestServiceHandler { nullptr };
   std::vector<tArgsType>     vecArgs {};
   const std::vector<uint8_t> vecSessions {};

   EXPECT_EQ( DIA_FAILED, mpTestObj->addKeysToDispatcherOfSupportedSessions( pTestServiceHandler, vecArgs ) );
   EXPECT_EQ( DIA_FAILED, mpTestObj->addKeysToDispatcherOfSupportedSessions( pTestServiceHandler, vecSessions, vecArgs ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test addKeysToDispatcherOfSupportedSessions with sensible handler
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, addKeysToDispatcherOfSupportedSessionsNoNullptr )
{
   dia_MockServiceHandler     testServiceHandler;
   std::vector<tArgsType>     vecArgs {};
   const std::vector<uint8_t> vecSessions {};

   EXPECT_EQ( DIA_FAILED, mpTestObj->addKeysToDispatcherOfSupportedSessions( &testServiceHandler, vecArgs ) );
   EXPECT_EQ( DIA_FAILED, mpTestObj->addKeysToDispatcherOfSupportedSessions( &testServiceHandler, vecSessions, vecArgs ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test addKeysToDispatcherOfSupportedSessions with valid handler and empty vecSessions
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, addKeysToDispatcherOfSupportedSessionsNoNullptrEmptyVecSessions )
{
   dia_MockServiceHandler  testServiceHandler;
   std::vector<LookupKey*> keys {};

   EXPECT_CALL( testServiceHandler, makeLookupKeys( _ ) ).WillRepeatedly( DoAll( SetArgReferee<0>( keys ), Return( DIA_SUCCESS ) ) );
   std::vector<tArgsType>     vecArgs {};
   const std::vector<uint8_t> vecSessions {};

   EXPECT_EQ( DIA_FAILED, mpTestObj->addKeysToDispatcherOfSupportedSessions( &testServiceHandler, vecSessions, vecArgs ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test addKeysToDispatcherOfSupportedSessions with valid handler and failed makeLookupKeys
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, addKeysToDispatcherOfSupportedSessionsNoNullptrMakeLookupKeysFailed )
{
   dia_MockServiceHandler  testServiceHandler;
   std::vector<LookupKey*> keys {};

   EXPECT_CALL( testServiceHandler, makeLookupKeys( _ ) ).WillRepeatedly( DoAll( SetArgReferee<0>( keys ), Return( DIA_FAILED ) ) );
   std::vector<tArgsType>     vecArgs {};
   const std::vector<uint8_t> vecSessions {};

   EXPECT_EQ( DIA_FAILED, mpTestObj->addKeysToDispatcherOfSupportedSessions( &testServiceHandler, vecSessions, vecArgs ) );
   EXPECT_EQ( DIA_FAILED, mpTestObj->addKeysToDispatcherOfSupportedSessions( &testServiceHandler, vecArgs ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test addKeysToDispatcherOfSupportedSessions with valid handler and filled vecSessions
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, addKeysToDispatcherOfSupportedSessionsNoNullptrFilledVecSessions )
{
   dia_MockServiceHandler  testServiceHandler;
   std::vector<LookupKey*> keys {};
   std::vector<uint8_t>    vecSessions {};

   for( uint8_t i = 0U; i < 25U; ++i )
   {
      uint16_t const parameter { 0x1U };
      LookupKey*     pKey = new LookupKey( i, parameter );
      keys.push_back( pKey );
      vecSessions.push_back( i );
   }

   EXPECT_CALL( testServiceHandler, makeLookupKeys( _ ) ).WillRepeatedly( DoAll( SetArgReferee<0>( keys ), Return( DIA_SUCCESS ) ) );
   std::vector<tArgsType> vecArgs {};

   EXPECT_EQ( DIA_FAILED, mpTestObj->addKeysToDispatcherOfSupportedSessions( &testServiceHandler, vecSessions, vecArgs ) );

   // check result for "standard" function
   EXPECT_EQ( DIA_FAILED, mpTestObj->addKeysToDispatcherOfSupportedSessions( &testServiceHandler, vecArgs ) );

   for( size_t i { 0U }; i < keys.size(); ++i )
   {
      delete keys[i];
      keys[i] = nullptr;
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that bAddServiceHandler (ServiceHandler*) fails when pHandler is a nullptr
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, bAddServiceHandlerNullptr )
{
   EXPECT_EQ( DIA_FAILED, mpTestObj->SessionController::bAddServiceHandler( nullptr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that bAddServiceHandler (ServiceHandler* , vector<tArgsType>& vecArgs) fails when pHandler is a nullptr
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, bAddServiceHandlerVectorArgsNullptr )
{
   std::vector<tArgsType> vecArgs;

   EXPECT_EQ( DIA_FAILED, mpTestObj->SessionController::bAddServiceHandler( nullptr, vecArgs ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Verify that bAddServiceHandler (ServiceHandler*, vector<uint8_t>&, vector<tArgsType>& ) fails when pHandler is a nullptr
///
/// Expected result:
///    Return DIA_FAILED
TEST_F( UTSessionController, bAddServiceHandlerVectorArgsNullVectorSessionsNullptr )
{
   std::vector<tArgsType> vecArgs;
   std::vector<uint8_t>   vecSessions;

   EXPECT_EQ( DIA_FAILED, mpTestObj->SessionController::bAddServiceHandler( nullptr, vecSessions, vecArgs ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

// Test setSessionNonIsoConform with invalid new session
TEST_F( UTSessionController, setSessionNonIsoConformInvalidNewSession )
{
   EXPECT_EQ( DIA_FAILED, mpTestObj->SessionController::setSessionNonIsoConform( DIA_C_U8_UDS_SESSION_INVALID ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

// Test setSessionNonIsoConform with m_SuppressPositiveResponseMode set to true
TEST_F( UTSessionController, setSessionNonIsoConformPositiveResponseBitSet )
{
   // set m_SuppressPositiveResponseMode to true
   mpTestObj->SessionController::vSuppressPositiveResponseMode( true );

   EXPECT_EQ( DIA_FAILED, mpTestObj->SessionController::setSessionNonIsoConform( DIA_C_U8_UDS_SESSION_PROGRAMMING ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

// Test changeSession where f_session_p is nullptr
TEST_F( UTSessionController, changeSessionNullptr )
{
   EXPECT_EQ( DIA_FAILED, mpTestObj->SessionController::changeSession( nullptr, DIA_C_U8_UDS_SESSION_PROGRAMMING ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

// Test changeSessionWithRelevanceCheck where f_session_p is nullptr
TEST_F( UTSessionController, changeSessionWithRelevanceCheckNullptr )
{
   EXPECT_EQ( DIA_FAILED, mpTestObj->SessionController::changeSessionWithRelevanceCheck( nullptr, DIA_C_U8_UDS_SESSION_PROGRAMMING ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

// Test changeSessionWithRelevanceCheck where needToTrigger becomes true
TEST_F( UTSessionController, changeSessionNeedToTriggerBecomesTrue )
{
   EXPECT_EQ( DIA_FAILED, mpTestObj->SessionController::changeSessionWithRelevanceCheck( mpSessionExtended, DIA_C_U8_UDS_SESSION_PROGRAMMING ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

// Test vOnSessionUpdate with m_pFSM being nullptr. Only for coverage.
TEST_F( UTSessionController, vOnSessionUpdateNullptr )
{
   Session session( DIA_C_U8_UDS_SESSION_PROGRAMMING, *mpMockEngineServer );

   mpTestObj->SessionController::vOnSessionUpdate( session );
}

// ----------------------------------------------------------------------------------------------------------------- //

// Test vAddListener with the same listener twice
TEST_F( UTSessionController, vAddListenerSameListenerTwice )
{
   dia_IMockSessionListener oMockSessionListener;

   mpTestObj->SessionController::addListener( &oMockSessionListener );
   mpTestObj->SessionController::addListener( &oMockSessionListener );
}

// ----------------------------------------------------------------------------------------------------------------- //

// Test vRemoveListener with non-existing listener
TEST_F( UTSessionController, vRemoveListenerNonExistingListener )
{
   dia_IMockSessionListener oMockSessionListener;

   mpTestObj->SessionController::removeListener( &oMockSessionListener );
   EXPECT_EQ( 0U, mpTestObj->SessionController::getSupportedSession().size() );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
