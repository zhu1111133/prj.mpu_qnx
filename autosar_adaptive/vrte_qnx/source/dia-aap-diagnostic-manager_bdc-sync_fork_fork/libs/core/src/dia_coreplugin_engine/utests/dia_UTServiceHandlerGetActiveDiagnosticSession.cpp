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
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_ServiceHandlerGetActiveDiagnosticSession.h>
#include "dia_MessageBufferUDS.h"
#include "generics/dia_UTSetupEngine.h"
#include "dia_MockEngineManager.h"

namespace dia {

using namespace engine::defsUds;
namespace engine {

constexpr uint8_t DIA_C_U8_UTSETUPENGINE_DEFAULT_SESSION_ID = 0;

class UTServiceHandlerGetActiveDiagnosticSession
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
public:
   dia::tDiaResult fakeQueryEngineServerFail( dia::UID uid, dia::engine::EngineServer** engine );
   dia::tDiaResult fakeQueryEngineServerSuccess( dia::UID uid, dia::engine::EngineServer** engine );

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<ServiceHandlerGetActiveDiagnosticSession> m_TestObj;
   engine::MockEngineServerConfiguration*                    mpMockEngineServerConfiguration;
   engine::dia_MockEngineServer*                             mpMockEngineServer;
   engine::dia_MockSession*                                  mpMockSession;
};

dia::tDiaResult UTServiceHandlerGetActiveDiagnosticSession::fakeQueryEngineServerFail( dia::UID uid, dia::engine::EngineServer** engine )
{
   (void) uid;
   *engine = mpMockEngineServer;

   return dia::DIA_FAILED;
}

dia::tDiaResult UTServiceHandlerGetActiveDiagnosticSession::fakeQueryEngineServerSuccess( dia::UID uid, dia::engine::EngineServer** engine )
{
   (void) uid;
   *engine = mpMockEngineServer;

   return dia::DIA_SUCCESS;
}

void UTServiceHandlerGetActiveDiagnosticSession::SetUp()
{
   mpMockEngineServerConfiguration = new engine::MockEngineServerConfiguration;
   std::vector<uint8_t> sessions { DIA_C_U8_UTSETUPENGINE_DEFAULT_SESSION_ID };

   mpMockEngineServerConfiguration->loadSessions( sessions );
   mpMockEngineServer = new engine::dia_MockEngineServer( "dia_MockEngineServer", *mpMockEngineServerConfiguration );
   mpMockSession      = new engine::dia_MockSession( 0x60U, *mpMockEngineServer );
   m_TestObj          = std::make_shared<ServiceHandlerGetActiveDiagnosticSession>();
   SetupEngine( m_TestObj );
   m_TestObj->setEngine( *mpMockEngineServer );
}

void UTServiceHandlerGetActiveDiagnosticSession::TearDown()
{
   delete mpMockEngineServerConfiguration;
   mpMockEngineServerConfiguration = nullptr;
   delete mpMockEngineServer;
   mpMockEngineServer = nullptr;
   delete mpMockSession;
   mpMockSession = nullptr;
}

/// Description:
///    Test for vProcessRequest functionality when queryEngineServer return fail
///
/// Expected result:
///    Negative response are given correctly
TEST_F( UTServiceHandlerGetActiveDiagnosticSession, vProcessRequestWithQueryEngineServerReturnFail )
{
   dia::engine::MockEngineManager* l_pEngineManagerMock = (dia::engine::MockEngineManager*) dia::engine::getInstanceOfEngineManager();

   static uint8_t           buffer[] = { 0x22U, 0xD1U, 0x00U };
   engine::MessageBufferUDS msg( &buffer[0], uint16_t( sizeof buffer ), 0 );

   EXPECT_CALL( *l_pEngineManagerMock, queryEngineServer( _, _ ) ).WillRepeatedly( Return( DIA_FAILED ) );
   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   std::vector<tArgsType> dummy;

   m_TestObj->vProcessRequest( dummy );
   uint8_t* pResult = msg.u8GetBuffer();

   ASSERT_EQ( 3U, msg.u32GetDataLength() );
   ASSERT_EQ( 0x7FU, pResult[0] );
   ASSERT_EQ( 0x22U, pResult[1] );
   ASSERT_EQ( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT, pResult[2] );
   dia::engine::releaseInstanceOfEngineManager();
}

/// Description:
///    Test for vProcessRequest functionality when getActiveSession return nullptr
///
/// Expected result:
///    Negative response are given correctly
TEST_F( UTServiceHandlerGetActiveDiagnosticSession, vProcessRequestWithGetActiveSessionReturnNullptr )
{
   dia::engine::MockEngineManager* l_pEngineManagerMock = (dia::engine::MockEngineManager*) dia::engine::getInstanceOfEngineManager();

   static uint8_t           buffer[] = { 0x22U, 0xD1U, 0x00U };
   engine::MessageBufferUDS msg( &buffer[0], uint16_t( sizeof buffer ), 0 );

   EXPECT_CALL( *l_pEngineManagerMock, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &UTServiceHandlerGetActiveDiagnosticSession::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( *mpMockEngineServer, getActiveSession() ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   std::vector<tArgsType> dummy;

   m_TestObj->vProcessRequest( dummy );
   uint8_t* pResult = msg.u8GetBuffer();

   ASSERT_EQ( 3U, msg.u32GetDataLength() );
   ASSERT_EQ( 0x7FU, pResult[0] );
   ASSERT_EQ( 0x22U, pResult[1] );
   ASSERT_EQ( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT, pResult[2] );
   dia::engine::releaseInstanceOfEngineManager();
}

/// Description:
///    Test for vProcessRequest functionality with postive response
///
/// Expected result:
///    Positive response are given correctly
TEST_F( UTServiceHandlerGetActiveDiagnosticSession, vProcessRequestOK )
{
   dia::engine::MockEngineManager* l_pEngineManagerMock = (dia::engine::MockEngineManager*) dia::engine::getInstanceOfEngineManager();

   static uint8_t           buffer[] = { 0x22U, 0xD1U, 0x00U };
   engine::MessageBufferUDS msg( &buffer[0], uint16_t( sizeof buffer ), 0 );

   EXPECT_CALL( *l_pEngineManagerMock, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &UTServiceHandlerGetActiveDiagnosticSession::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( *mpMockEngineServer, getActiveSession() ).WillRepeatedly( Return( mpMockSession ) );
   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   std::vector<tArgsType> dummy;

   m_TestObj->vProcessRequest( dummy );
   uint8_t* pResult = msg.u8GetBuffer();

   ASSERT_EQ( 4U, msg.u32GetDataLength() );
   ASSERT_EQ( 0x62U, pResult[0] );
   ASSERT_EQ( 0xD1U, pResult[1] );
   ASSERT_EQ( 0x00U, pResult[2] );
   ASSERT_EQ( 0x60U, pResult[3] );
   dia::engine::releaseInstanceOfEngineManager();
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
