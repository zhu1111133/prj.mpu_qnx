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
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <generics/dia_UTSetupEngine.h>
#include "dia_ServiceHandlerGenericSessionControl.h"
#include <dia_MockSessionController.h>
#include <dia_MockSession.h>
#include <dia_MockEngineServer.h>
#include <dia_MockEngineConfiguration.h>
#include "dia_EngineFeatureToggle.h"

namespace dia {

using namespace engine::defsUds;
namespace engine {

constexpr uint8_t DIA_C_U8_UTSETUPENGINE_DEFAULT_SESSION_ID = 0;

class dia_UTServiceHandlerGenericSessionControl
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
public:
   tDiaResult fakeQuerySession( engine::Session** f_session_pp, uint8_t /*f_sessionId*/ )
   {
      tDiaResult retCode { DIA_SUCCESS };

      DIA_TR_INF( "Entered fakeQuerySession() " );

      if( nullptr == f_session_pp )
      {
         retCode = DIA_E_INVALID_POINTER;
      }
      else
      {
//         mpMockSession = new dia_MockSession(mFakeSessionID,*mpSetupMockEngine);
         *f_session_pp = mpMockSession;
      }
      DIA_TR_INF( "retCode = 0x%08x", retCode );

      return retCode;
   }

   tDiaResult fakeQuerySessionWithReturningNullptr( engine::Session** f_session_pp, uint8_t /*f_sessionId*/ )
   {
      tDiaResult retCode { DIA_FAILED };

      DIA_TR_INF( "Entered fakeQuerySessionWithReturningNullptr() " );

      if( nullptr == f_session_pp )
      {
         retCode = DIA_E_INVALID_POINTER;
      }
      else
      {
         *f_session_pp = nullptr;
      }
      DIA_TR_INF( "retCode = 0x%08x", retCode );

      return retCode;
   }

   tDiaResult fakeSessionResponseParameters( std::vector<uint8_t>& responseData )
   {
      DIA_TR_INF( "Entered fakeSessionResponseParameters() " );
      responseData.clear();
      std::vector<uint8_t>::iterator iter = mFakeSessionResponseData.begin();

      for( ; iter != mFakeSessionResponseData.end(); ++iter )
      {
         DIA_TR_INF( "Entered fakeSessionResponseParameters() --- 0x%02x", *iter );
         responseData.push_back( *iter );
      }

      return DIA_SUCCESS;
   }

   void setFakeSessionID( uint8_t id )
   {
      mFakeSessionID = id;
   }

protected:
   void SetUp() override;
   void TearDown() override;


protected:
   //dia_MockApplication* mpMockApplication;
   std::shared_ptr<ServiceHandlerGenericSessionControl> mpTestObj;
   engine::dia_MockSessionController*                   mpMockSessionController;
   engine::MockEngineServerConfiguration*               mpMockEngineServerConfiguration;
   engine::dia_MockEngineServer*                        mpMockEngineServer;
   engine::dia_MockSession*                             mpMockSession;
   uint8_t                                              mFakeSessionID;
   std::vector<uint8_t>                                 mFakeSessionResponseData;
};

//-----------------------------------------------------------------------------

void dia_UTServiceHandlerGenericSessionControl::SetUp( void )
{
   //mpMockApplication = dia_MockApplication::getInstance();

//   mpConfigManager = (dia_MockConfigManager*) getInstanceOfConfigManager();
//   EXPECT_NE((dia_MockConfigManager*) 0, mpConfigManager);
   mpMockEngineServerConfiguration = new engine::MockEngineServerConfiguration;
   std::vector<uint8_t> sessions { DIA_C_U8_UTSETUPENGINE_DEFAULT_SESSION_ID };

   mpMockEngineServerConfiguration->loadSessions( sessions );

   //, mpMockEngineServerConfiguration->getSessionTimingParameters()

   mpMockEngineServer = new engine::dia_MockEngineServer( "dia_MockEngineServer", *mpMockEngineServerConfiguration );

   mpMockSessionController = new engine::dia_MockSessionController( *mpMockEngineServer );
   mpMockSession           = new engine::dia_MockSession( 0x60U, *mpMockEngineServer );
   mFakeSessionID          = 0x60U;
   mFakeSessionResponseData.clear();
   mpTestObj = std::make_shared<ServiceHandlerGenericSessionControl>();
   SetupEngine( mpTestObj );
   mpTestObj->setEngine( *mpMockEngineServer );
}

//-----------------------------------------------------------------------------

void dia_UTServiceHandlerGenericSessionControl::TearDown( void )
{
   TearDownEngine();

   //dia_MockApplication::deleteInstance();
   delete mpMockSessionController;
   mpMockSessionController = nullptr;
   delete mpMockSession;
   mpMockSession = nullptr;
   delete mpMockEngineServer;
   mpMockEngineServer = nullptr;
   delete mpMockEngineServerConfiguration;
   mpMockEngineServerConfiguration = nullptr;
}

//-----------------------------------------------------------------------------

/// Description:
///    ProcessRequest_ok
///
/// Expected result:
///    Should process request successfully and Msg buffer should hold the positive response parameters
TEST_F( dia_UTServiceHandlerGenericSessionControl, vProcessRequest_ok )
{
   setMsg( std::vector<uint8_t>{ 0x10U, 0x60U } );

   // create the test object

   EXPECT_CALL( *mpMockEngineServer, isSessionSupported( An<uint8_t>() ) ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mpMockEngineServer, setSession( An<uint8_t>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( mpMockSessionController ) );
   EXPECT_CALL( *mpMockEngineServer, querySession( An<engine::Session**>(), An<uint8_t>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericSessionControl::fakeQuerySession ) );
   EXPECT_CALL( *mpMockSession, getResponseParameters( An<std::vector<uint8_t>&>() ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mpMockSessionController, addListener( An<engine::ISessionListener*>() ) ).Times( 1 );

   if( !engine::FeatureToggle::FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF )
   {
      EXPECT_CALL( *mpMockSessionController, removeListener( An<engine::ISessionListener*>() ) ).Times( 1 );
   }

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x50U, 0x60U } );

   // increase coverage for function makeLookupKeys
   std::vector<engine::LookupKey*> keys {};

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->makeLookupKeys( keys ) );
   EXPECT_EQ( 1U, keys.size() );
}

//-----------------------------------------------------------------------------

/// Description:
///    ProcessRequest_ok
///
/// Expected result:
///    Should process request successfully and Msg buffer should hold the positive response parameters
TEST_F( dia_UTServiceHandlerGenericSessionControl, vProcessRequest_ok_SessionControllerIsNullptr )
{
   setMsg( std::vector<uint8_t>{ 0x10U, 0x60U } );

   // create the test object

   EXPECT_CALL( *mpMockEngineServer, isSessionSupported( An<uint8_t>() ) ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mpMockEngineServer, setSession( An<uint8_t>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *mpMockEngineServer, querySession( An<engine::Session**>(), An<uint8_t>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericSessionControl::fakeQuerySession ) );
   EXPECT_CALL( *mpMockSession, getResponseParameters( An<std::vector<uint8_t>&>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x50U, 0x60U } );
}

//-----------------------------------------------------------------------------

/// Description:
///    ProcessRequest_ok
///
/// Expected result:
///    Should process request successfully and Msg buffer should hold the positive response parameters
TEST_F( dia_UTServiceHandlerGenericSessionControl, vProcessRequest_ok_SessionControllerIsNullptrAndQuerySessionReturningNullptr )
{
   setMsg( std::vector<uint8_t>{ 0x10U, 0x60U } );

   // create the test object

   EXPECT_CALL( *mpMockEngineServer, isSessionSupported( An<uint8_t>() ) ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mpMockEngineServer, setSession( An<uint8_t>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *mpMockEngineServer, querySession( An<engine::Session**>(), An<uint8_t>() ) ).WillOnce( Invoke( this, &dia_UTServiceHandlerGenericSessionControl::fakeQuerySessionWithReturningNullptr ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x50U, 0x60U } );
}

//-----------------------------------------------------------------------------

/// Description:
///    PostProcessRequest
///
/// Expected result:
///    Should set session successfully and Msg buffer should hold the correct positive response parameters
TEST_F( dia_UTServiceHandlerGenericSessionControl, postProcessRequest )
{
   setMsg( std::vector<uint8_t>{ 0x10U, 0x60U } );

   EXPECT_CALL( *mpMockEngineServer, setSession( An<uint8_t>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( mpMockSessionController ) );

   mpTestObj->postProcessRequest();

   if( engine::FeatureToggle::FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF )
   {
      // Since response is already sent out in the process request state, the message buffer is not altered here
      checkUdsResult( std::vector<uint8_t>{ 0x10U, 0x60U } );
   }
   else
   {
      checkUdsResult( std::vector<uint8_t>{ 0x50U, 0x60U } );
   }
}

//-----------------------------------------------------------------------------

/// Description:
///    ProcessRequest_invalidLength_tooLong
///
/// Expected result:
///    Should check request for length and negative response should be sent
TEST_F( dia_UTServiceHandlerGenericSessionControl, vProcessRequest_invalidLength_tooLong )
{
   setMsg( std::vector<uint8_t>{ 0x10U, 0x60U, 0x00U } ); // test case from customer

//   EXPECT_CALL(*mpMockEngineServer, isSessionSupported(An<uint8_t>())).WillRepeatedly(Return(true));
//   EXPECT_CALL(*mpMockEngineServer, setSession(An<uint8_t>())).WillRepeatedly(Return(DIA_SUCCESS));
//   EXPECT_CALL(*mpMockEngineServer, getSessionController()).WillRepeatedly(Return(mpMockSessionController));
//   EXPECT_CALL(*mpMockEngineServer, querySession(An<Session**>(),An<uint8_t>())).WillOnce(Invoke(this, &dia_UTServiceHandlerGenericSessionControl::fakeQuerySession));
//   EXPECT_CALL(*mpMockSessionController, addListener(An<ISessionListener*>())).Times(1);
//   EXPECT_CALL(*mpMockSessionController, removeListener(An<ISessionListener*>())).Times(1);
//EXPECT_CALL(*mpMockApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdResReadyAndQuit))).Times(1);

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( 0x10U, DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
}

//-----------------------------------------------------------------------------

/// Description:
///    ProcessRequest_invalidLength_tooShort
///
/// Expected result:
///    Should check request for length and negative response should be sent
TEST_F( dia_UTServiceHandlerGenericSessionControl, vProcessRequest_invalidLength_tooShort )
{
   setMsg( std::vector<uint8_t>{ 0x10U } ); // test case from a customer

//   EXPECT_CALL(*mpMockEngineServer, isSessionSupported(An<uint8_t>())).WillRepeatedly(Return(true));
//   EXPECT_CALL(*mpMockEngineServer, setSession(An<uint8_t>())).WillRepeatedly(Return(DIA_SUCCESS));
//   EXPECT_CALL(*mpMockEngineServer, getSessionController()).WillRepeatedly(Return(mpMockSessionController));
//   EXPECT_CALL(*mpMockEngineServer, querySession(An<Session**>(),An<uint8_t>())).WillOnce(Invoke(this, &dia_UTServiceHandlerGenericSessionControl::fakeQuerySession));
//   EXPECT_CALL(*mpMockSessionController, addListener(An<ISessionListener*>())).Times(1);
//   EXPECT_CALL(*mpMockSessionController, removeListener(An<ISessionListener*>())).Times(1);
//EXPECT_CALL(*mpMockApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdResReadyAndQuit))).Times(1);

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( 0x10U, DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
}

//-----------------------------------------------------------------------------

/// Description:
///    ProcessRequest_SessionNotSupported
///
/// Expected result:
///    Should check request for session support and negative response should be sent
TEST_F( dia_UTServiceHandlerGenericSessionControl, vProcessRequest_SessionNotSupported )
{
   setMsg( std::vector<uint8_t>{ 0x10U, 0x60U } );

   EXPECT_CALL( *mpMockEngineServer, isSessionSupported( An<uint8_t>() ) ).WillRepeatedly( Return( false ) );
//   EXPECT_CALL(*mpMockEngineServer, setSession(An<uint8_t>())).WillRepeatedly(Return(DIA_SUCCESS));
//   EXPECT_CALL(*mpMockEngineServer, getSessionController()).WillRepeatedly(Return(mpMockSessionController));
//   EXPECT_CALL(*mpMockEngineServer, querySession(An<Session**>(),An<uint8_t>())).WillOnce(Invoke(this, &dia_UTServiceHandlerGenericSessionControl::fakeQuerySession));
//   EXPECT_CALL(*mpMockSessionController, addListener(An<ISessionListener*>())).Times(1);
//   EXPECT_CALL(*mpMockSessionController, removeListener(An<ISessionListener*>())).Times(1);
//EXPECT_CALL(*mpMockApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdResReadyAndQuit))).Times(1);

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( 0x10U, DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED );
}

//-----------------------------------------------------------------------------

// TODO: refactor this UT, existing implementation is not working when Feature toggle is disabled
/// Description:
///    ProcessRequest_SetSessionFails_AsyncOperation
///
/// Expected result:
///    Response parameters are updated correctly and session change is processed asyncronously
//TEST_F(dia_UTServiceHandlerGenericSessionControl, vProcessRequest_SetSessionFails_AsyncOperation)
//{
//   setMsg(std::vector<uint8_t>{ 0x10U, 0x60U });
//
//   EXPECT_CALL(*mpMockEngineServer, isSessionSupported(An<uint8_t>())).WillRepeatedly(Return(true));
//   EXPECT_CALL(*mpMockEngineServer, getSessionController()).WillRepeatedly(Return(mpMockSessionController));
//   EXPECT_CALL(*mpMockSessionController, addListener(An<engine::ISessionListener*>())).Times(1);
//   EXPECT_CALL(*mpMockEngineServer, querySession(An<Session**>(),An<uint8_t>())).WillOnce(Invoke(this, &dia_UTServiceHandlerGenericSessionControl::fakeQuerySession));
//
//   if ( engine::FeatureToggle::FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF )
//   {
//      EXPECT_CALL(*mpMockEngineServer, setSession(An<uint8_t>())).Times(0);
//   }
//   else
//   {
//      EXPECT_CALL(*mpMockEngineServer, setSession(An<uint8_t>())).WillRepeatedly(Return(DIA_FAILED));
//   }
////   EXPECT_CALL(*mpMockSessionController, removeListener(An<ISessionListener*>())).Times(1);
//   //EXPECT_CALL(*mpMockApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdResReadyAndQuit))).Times(0);
//
//   mpTestObj->vProcessRequest(mVecArgs);
//
//   if ( engine::FeatureToggle::FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF )
//   {
//      // The response is first sent and the session is changed on TxCOnf
//      // Hence the message buffer contains the positive response
//      checkUdsResult( std::vector<uint8_t>{ 0x50U, 0x60U } );
//   }
//   else
//   {
//      // message buffer remains unchanged, as request is not yet processed
//      checkUdsResult( std::vector<uint8_t>{ 0x10U, 0x60U } );
//   }
//}

//-----------------------------------------------------------------------------

/// Description:
///    OnSessionChanged_NotifiedSessionNotRequested
///
/// Expected result:
///    Response parameters are updated correctly and session change notification is ignored as invalid new session is notified
TEST_F( dia_UTServiceHandlerGenericSessionControl, vOnSessionChanged_NotifiedSessionNotRequested )
{
   setMsg( std::vector<uint8_t>{ 0x10U, 0x60U } ); // 0xFF is the initial value

//   EXPECT_CALL(*mpMockEngineServer, isSessionSupported(An<uint8_t>())).WillRepeatedly(Return(true));
//   EXPECT_CALL(*mpMockEngineServer, setSession(An<uint8_t>())).WillRepeatedly(Return(DIA_FAILED));
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( mpMockSessionController ) );
//   EXPECT_CALL(*mpMockEngineServer, querySession(An<Session**>(),An<uint8_t>())).WillOnce(Invoke(this, &dia_UTServiceHandlerGenericSessionControl::fakeQuerySession));
//   EXPECT_CALL(*mpMockSessionController, addListener(An<ISessionListener*>())).Times(1);
   EXPECT_CALL( *mpMockSessionController, removeListener( An<engine::ISessionListener*>() ) ).Times( 1 );
   //EXPECT_CALL(*mpMockApplication, postMessage(SessionEventIdEq(DiagSession::enEvIdResReadyAndQuit))).Times(0);

   // notify a seesion that is currently not requested, so ignore notification
   mpTestObj->vOnSessionChanged( 0x01U, 0xFFU );

   mpTestObj->ISessionListenerImpl::vOnSessionChanged( 0x01U, 0xFFU ); // for coverage of empty implementation of base class

   // message buffer remains unchanged, as request is not yet processed
   checkUdsResult( std::vector<uint8_t>{ 0x10U, 0x60U } );
}

//-----------------------------------------------------------------------------

/// Description:
///    OnSessionChanged_NotifiedChangeToRequestedSession
///
/// Expected result:
///    Response parameters are updated correctly and session change notification is ignored as processing is not completed
TEST_F( dia_UTServiceHandlerGenericSessionControl, vOnSessionChanged_NotifiedChangeToRequestedSession )
{
   setMsg( std::vector<uint8_t>{ 0x10U, 0x60U } ); // 0xFF is the initial value

   //dia_MockSession session = dia_MockSession(0xFF,*mpMockEngineServer);
   //setFakeSessionID(0x60);
   delete mpMockSession;
   mpMockSession = new engine::dia_MockSession( 0x60U, *mpMockEngineServer );

   mFakeSessionResponseData.push_back( 0x01U );
   mFakeSessionResponseData.push_back( 0x02U );

   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( mpMockSessionController ) );
   // hpe2hi: changed according to current code, querySession will not be called
   // EXPECT_CALL(*mpMockEngineServer, querySession(An<Session**>(),0x60 /*An<uint8_t>()*/)).WillOnce(Invoke(this, &dia_UTServiceHandlerGenericSessionControl::fakeQuerySession));
   // hpe2hi: changed according to current code, getResponseParameters will not be called
   //   EXPECT_CALL(*mpMockSession, getResponseParameters(An<std::vector<uint8_t>&>())).WillOnce(Invoke(this, &dia_UTServiceHandlerGenericSessionControl::fakeSessionResponseParameters));
   EXPECT_CALL( *mpMockSessionController, removeListener( An<engine::ISessionListener*>() ) ).Times( 1 );

   // notify a session that is currently not processed, so ignore notification
   mpTestObj->vOnSessionChanged( 0x60U, 0xFFU );

   // message buffer remains unchanged, as request is not yet processed
   //   checkUdsResult(std::vector<uint8_t>{0x50, 0x60, 0x01, 0x02});
   // hpe2hi: changed to below according to comment:
   checkUdsResult( std::vector<uint8_t>{ 0x10U, 0x60U } );
}

//-----------------------------------------------------------------------------
/// Description:
///    vOnSessionChanged_SessionController_nullptr
///
/// Expected result:
///    Display error message
TEST_F( dia_UTServiceHandlerGenericSessionControl, vOnSessionChanged_SessionController_nullptr )
{
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( nullptr ) );
   mpTestObj->vOnSessionChanged( 0x60U, 0xFFU );
}

//-----------------------------------------------------------------------------
/// Description:
///    vOnSessionChanged_NewSessionIsSameWithOldSession
///
/// Expected result:
///    When Session change after TX feature is not activated, display error message and positive response given correctly. Otherwise post EventResReadyAndQuit
TEST_F( dia_UTServiceHandlerGenericSessionControl, vOnSessionChanged_NewSessionIsSameWithOldSession )
{
   setMsg( std::vector<uint8_t>{ 0x10U, 0x60U } ); // 0xFFU is the initial value

   mFakeSessionResponseData.push_back( 0x01U );
   mFakeSessionResponseData.push_back( 0x02U );
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( mpMockSessionController ) );
   EXPECT_CALL( *mpMockSessionController, removeListener( An<engine::ISessionListener*>() ) ).Times( 1 );

   if( engine::FeatureToggle::FEATURE_ENGINE_SESSION_CHANGE_AFTER_TX_CONF )
   {
      mpTestObj->vOnSessionChanged( 0xFFU, 0xFFU );
   }
   else
   {
      EXPECT_CALL( *mpMockEngineServer, querySession( An<engine::Session**>(), An<uint8_t>() ) )
      .WillOnce( Invoke( this, &dia_UTServiceHandlerGenericSessionControl::fakeQuerySession ) );
      EXPECT_CALL( *mpMockSession, getResponseParameters( An<std::vector<uint8_t>&>() ) )
      .WillOnce( Invoke( this, &dia_UTServiceHandlerGenericSessionControl::fakeSessionResponseParameters ) );
      mpTestObj->vOnSessionChanged( 0xFFU, 0xFFU );
      checkUdsResult( std::vector<uint8_t>{ 0x50U, 0x60U, 0x01U, 0x02U } );
   }
}

//-----------------------------------------------------------------------------
/// Description:
///    vOnTimeout
///
/// Expected result:
///
TEST_F( dia_UTServiceHandlerGenericSessionControl, vOnTimeout )
{
   setMsg( std::vector<uint8_t>{ 0x10U, 0x60U } ); // 0xFFU is the initial value
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( mpMockSessionController ) );
   EXPECT_CALL( *mpMockSessionController, removeListener( An<engine::ISessionListener*>() ) ).Times( 1 );
   EXPECT_CALL( *mpMockSessionController, onSetSessionTimeout() ).Times( 1 );
   mpTestObj->vOnTimeout();

#if defined( DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT ) && ( 1 == DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT )
   uint8_t defaultNrc { DIA_E_U8_UDS_GENERAL_REJECT };
#else
   uint8_t defaultNrc { DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT };
#endif

   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x10U, defaultNrc } );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericSessionControl, vOnTimeout_SessionController_nullptr )
{
   setMsg( std::vector<uint8_t>{ 0x10U, 0x60U } ); // 0xFFU is the initial value
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( nullptr ) );
   mpTestObj->vOnTimeout();
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericSessionControl, postProcessRequest_SessionController_nullptr )
{
   setMsg( std::vector<uint8_t>{ 0x10U, 0x60U } ); // 0xFFU is the initial value
   EXPECT_CALL( *mpMockEngineServer, getSessionController() ).WillRepeatedly( Return( nullptr ) );
   mpTestObj->postProcessRequest();
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericSessionControl, postProcessRequest_SetSession_Failed )
{
   setMsg( std::vector<uint8_t>{ 0x10U, 0x60U } ); // 0xFFU is the initial value
   EXPECT_CALL( *mpMockEngineServer, setSession( _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   mpTestObj->postProcessRequest();
}

//-----------------------------------------------------------------------------

// This test is for increasing the coverage. The functions do not have return values which could be tested
TEST_F( dia_UTServiceHandlerGenericSessionControl, sentResReadyAndQuitIfNotAlreadyDone_BothCases )
{
   // In first call it has not been called before
   mpTestObj->sentResReadAndQuitIfNotAlreadyDone();
   // In second call it has been called before
   mpTestObj->sentResReadAndQuitIfNotAlreadyDone();
}

//------------------------------------------------------------------------------
/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( dia_UTServiceHandlerGenericSessionControl, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   uint8_t                             initialSessionDummy { 0x01U };
   std::vector<uint8_t>                supportedSessions { 0x01U, 0x03U };
   std::vector<engine::LookupKey*>     keys;
   ServiceHandlerGenericSessionControl srvHandlerGenericSessionControl1( initialSessionDummy );
   ServiceHandlerGenericSessionControl srvHandlerGenericSessionControl2( supportedSessions );

   srvHandlerGenericSessionControl1.vOnSessionChanged( uint8_t{}, uint8_t{} );
   EXPECT_EQ( DIA_SUCCESS, srvHandlerGenericSessionControl1.makeLookupKeys( keys ) );
}

//------------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericSessionControl, testFunctionsWithoutValidmpEngine )
{
   uint8_t                             initialSessionDummy { 0x01U };
   std::vector<engine::LookupKey*>     keys {};
   ServiceHandlerGenericSessionControl srvHandlerGenericSessionControl( initialSessionDummy );

   srvHandlerGenericSessionControl.vOnSessionChanged( uint8_t{}, uint8_t{} );
   EXPECT_EQ( DIA_SUCCESS, srvHandlerGenericSessionControl.makeLookupKeys( keys ) );
   srvHandlerGenericSessionControl.postProcessRequest();

   std::vector<tArgsType> vecArgs {};

   const uint8_t     byteBuffer[] { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU };
   MessageBufferUDS* msgBuffer_p { new engine::MessageBufferUDS( byteBuffer, sizeof( byteBuffer ) ) };

   srvHandlerGenericSessionControl.setMsgBuffer( msgBuffer_p );
   srvHandlerGenericSessionControl.vProcessRequest( vecArgs );
   srvHandlerGenericSessionControl.vOnTimeout();
}

//------------------------------------------------------------------------------

//tVoid
//ServiceHandlerGenericSessionControl::vOnSessionChanged ( const uint8_t newSessionId, const uint8_t /*oldSessionId*/ )
//{
//   dia_tclFnctTrace trc("dia_ServiceHandlerGenericSessionControl::vOnSessionChanged"); //lint !e1788: reviewed by gib2hi
//
//   mpEngine->getSessionController()->removeListener(this);
//
//   if ( newSessionId == mSessionID )
//   {
//      std::vector<uint8_t> results;
//      results.push_back(oDiagMsgBuffer().u8GetSubServiceId());
//
//      Session* pSession = 0;
//      if ( mpEngine->querySession(&pSession,mSessionID) == DIA_SUCCESS )
//      {
//         if ( pSession ) (tVoid) pSession->getResponseParameters(results);
//      }
//
//      vSendPositiveResponse((uint16_t) (results.size()+1),&results);
//   }
//}
//
////------------------------------------------------------------------------------
//
//tDiaResult
//ServiceHandlerGenericSessionControl::makeLookupKeys ( std::vector<LookupKey*>& keys )
//{
//   dia_tclFnctTrace trc("dia_ServiceHandlerGenericSessionControl::makeLookupKeys"); //lint !e1788: reviewed by gib2hi
//
//   if ( mpEngine )
//   {
//      const std::vector<uint8_t>& supportedSessions = mpEngine->getConfiguration().getSessions();
//
//      for ( uint16_t i=0; i<supportedSessions.size(); i++ )
//      {
//         keys.push_back( new LookupKey( 0x10, (uint8_t) supportedSessions[i], DIA_C_U16_SRVDISPATCHER_KEY_LENGTH_NOT_USED) );
//      }
//   }
//
//   return DIA_SUCCESS;
//}

} // namespace engine

} // namespace dia
