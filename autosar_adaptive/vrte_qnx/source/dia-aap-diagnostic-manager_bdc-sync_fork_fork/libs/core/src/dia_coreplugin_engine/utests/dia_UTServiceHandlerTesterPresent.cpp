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
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_ServiceHandlerTesterPresent.h>
#include "dia_MessageBufferUDS.h"
#include "generics/dia_UTSetupEngine.h"
#include "dia_MockEngineManager.h"

namespace dia {

using namespace engine::defsUds;
namespace engine {

constexpr uint8_t DIA_C_U8_UTSETUPENGINE_DEFAULT_SESSION_ID = 0;

class UTServiceHandlerTesterPresent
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
   std::shared_ptr<ServiceHandlerTesterPresent> m_TestObj;
   engine::MockEngineServerConfiguration*       mpMockEngineServerConfiguration;
   engine::dia_MockEngineServer*                mpMockEngineServer;
   engine::dia_MockSession*                     mpMockSession;
};

// ----------------------------------------------------------------------------------------------------------------- //

dia::tDiaResult UTServiceHandlerTesterPresent::fakeQueryEngineServerFail( dia::UID uid, dia::engine::EngineServer** engine )
{
   (void) uid;
   *engine = mpMockEngineServer;

   return dia::DIA_FAILED;
}

// ----------------------------------------------------------------------------------------------------------------- //

dia::tDiaResult UTServiceHandlerTesterPresent::fakeQueryEngineServerSuccess( dia::UID uid, dia::engine::EngineServer** engine )
{
   (void) uid;
   *engine = mpMockEngineServer;

   return dia::DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTServiceHandlerTesterPresent::SetUp()
{
   mpMockEngineServerConfiguration = new engine::MockEngineServerConfiguration;
   std::vector<uint8_t> sessions { DIA_C_U8_UTSETUPENGINE_DEFAULT_SESSION_ID };

   mpMockEngineServerConfiguration->loadSessions( sessions );
   mpMockEngineServer = new engine::dia_MockEngineServer( "dia_MockEngineServer", *mpMockEngineServerConfiguration );
   mpMockSession      = new engine::dia_MockSession( 0x60U, *mpMockEngineServer );
   m_TestObj          = std::make_shared<ServiceHandlerTesterPresent>();
   SetupEngine( m_TestObj );
   m_TestObj->setEngine( *mpMockEngineServer );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTServiceHandlerTesterPresent::TearDown()
{
   delete mpMockEngineServerConfiguration;
   mpMockEngineServerConfiguration = nullptr;
   delete mpMockEngineServer;
   mpMockEngineServer = nullptr;
   delete mpMockSession;
   mpMockSession = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceHandlerTesterPresent, vTesterPresentWithoutSuppression )
{
   dia::engine::MockEngineManager* l_pEngineManagerMock = (dia::engine::MockEngineManager*) dia::engine::getInstanceOfEngineManager();

   static uint8_t           buffer[] = { 0x3Eu, 0x00u };
   engine::MessageBufferUDS msg( &buffer[0], uint16_t( sizeof buffer ), 0 );

   EXPECT_CALL( *l_pEngineManagerMock, queryEngineServer( _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   std::vector<tArgsType> dummy;

   m_TestObj->vProcessRequest( dummy );
   uint8_t* pResult = msg.u8GetBuffer();

   // check on positive response in MessageBuffer
   ASSERT_EQ( 2u, msg.u32GetDataLength() );
   ASSERT_EQ( 0x7Eu, pResult[0] );
   ASSERT_EQ( 0x00u, pResult[1] );
   dia::engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceHandlerTesterPresent, vTesterPresentWithSuppression )
{
   dia::engine::MockEngineManager* l_pEngineManagerMock = (dia::engine::MockEngineManager*) dia::engine::getInstanceOfEngineManager();

   static uint8_t           buffer[] = { 0x3Eu, 0x80u };
   engine::MessageBufferUDS msg( &buffer[0], uint16_t( sizeof buffer ), 0 );

   EXPECT_CALL( *l_pEngineManagerMock, queryEngineServer( _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   std::vector<tArgsType> dummy;

   m_TestObj->vProcessRequest( dummy );
   uint8_t* pResult = msg.u8GetBuffer();

   // check on positive response in MessageBuffer
   ASSERT_EQ( 2u, msg.u32GetDataLength() );
   ASSERT_EQ( 0x7Eu, pResult[0] );
   ASSERT_EQ( 0x00u, pResult[1] );
   dia::engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceHandlerTesterPresent, vTesterPresentSubfunctionNotSupported )
{
   dia::engine::MockEngineManager* l_pEngineManagerMock = (dia::engine::MockEngineManager*) dia::engine::getInstanceOfEngineManager();

   static uint8_t           buffer[] = { 0x3Eu, 0x12u };
   engine::MessageBufferUDS msg( &buffer[0], uint16_t( sizeof buffer ), 0 );

   EXPECT_CALL( *l_pEngineManagerMock, queryEngineServer( _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   std::vector<tArgsType> dummy;

   m_TestObj->vProcessRequest( dummy );
   uint8_t* pResult = msg.u8GetBuffer();

   // check on negative response in MessageBuffer
   ASSERT_EQ( 3u, msg.u32GetDataLength() );
   ASSERT_EQ( 0x7Fu, pResult[0] );
   ASSERT_EQ( 0x3Eu, pResult[1] );
   ASSERT_EQ( 0x12u, pResult[2] );
   dia::engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceHandlerTesterPresent, vTesterPresentInvalidLength )
{
   dia::engine::MockEngineManager* l_pEngineManagerMock = (dia::engine::MockEngineManager*) dia::engine::getInstanceOfEngineManager();

   static uint8_t           buffer[] = { 0x3Eu };
   engine::MessageBufferUDS msg( &buffer[0], uint16_t( sizeof buffer ), 0 );

   EXPECT_CALL( *l_pEngineManagerMock, queryEngineServer( _, _ ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   std::vector<tArgsType> dummy;

   m_TestObj->vProcessRequest( dummy );
   uint8_t* pResult = msg.u8GetBuffer();

   // check on negative response in MessageBuffer
   ASSERT_EQ( 3u, msg.u32GetDataLength() );
   ASSERT_EQ( 0x7Fu, pResult[0] );
   ASSERT_EQ( 0x3Eu, pResult[1] );
   ASSERT_EQ( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, pResult[2] );
   dia::engine::releaseInstanceOfEngineManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTServiceHandlerTesterPresent, makeLookupKeys )
{
   std::vector<engine::LookupKey*> keys;

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->makeLookupKeys( keys ) );
}

} // namespace engine

} // namespace dia
