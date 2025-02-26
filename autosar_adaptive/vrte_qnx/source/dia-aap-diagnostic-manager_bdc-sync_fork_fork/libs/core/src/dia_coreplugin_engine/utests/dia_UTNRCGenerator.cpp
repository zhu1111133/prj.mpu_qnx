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
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "gtest/gtest.h"

#include <dia_NRCGenerator.h>
#include <dia_MockMicroCore.h>
#include <dia_MockFactory.h>
#include "dia_MockEngineServerConfiguration.h"
#include "dia_MockEngineServer.h"
#include "dia_MockEngineManager.h"
#include "dia_MockMessageBufferUDS.h"

using namespace ::testing;

namespace dia {

namespace engine {

// ----------------------------------------------------------------------------------------------------------------- //

class UTNRCGenerator
   : public ::testing::Test
{
public:
   UTNRCGenerator()
      : ::testing::Test(),
        m_mockEngineServer( "MyMockEngineServer", m_mockEngineServerConfiguration )
   {
   }

   tDiaResult fakeQueryEngineServerSuccess( UID f_uid, EngineServer** f_engine_pp )
   {
      DIA_TR_SCOPE();
      (void) f_uid;
      DIA_TR_INF( "f_engine_pp is %p", f_engine_pp );
      *f_engine_pp = &m_mockEngineServer;

      return DIA_SUCCESS;
   }

   tDiaResult fakeQueryEngineServerFailed( UID f_uid, EngineServer** f_engine_pp )
   {
      DIA_TR_SCOPE();
      (void) f_uid;

      DIA_TR_INF( "f_engine_pp is %p", f_engine_pp );
      *f_engine_pp = &m_mockEngineServer;

      return DIA_FAILED;
   }

   MessageBuffer* fakeGetMessageBuffer() const
   {
      // We could use DIA_TR_VRB but even then, we create a huge amount of log messages
      // DIA_TR_INF("EngineServer::getMessageBuffer this=0x%08X", this);
      const uint8_t     byteBuffer[] { defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU };
      MessageBufferUDS* msgBuffer_p { new MessageBufferUDS( byteBuffer, sizeof( byteBuffer ) ) };

      return msgBuffer_p;
   }

protected:
   void SetUp() override;
   void TearDown() override;

   engine::MockEngineServerConfiguration m_mockEngineServerConfiguration;
   engine::dia_MockEngineServer          m_mockEngineServer;
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTNRCGenerator::SetUp()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTNRCGenerator::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTNRCGenerator, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   std::vector<tArgsType> testVector {};
   ukernel::Factory*      factory_p { ukernel::getInstanceOfFactory() };
   ukernel::MicroCore*    microCore_p { ukernel::createInstanceOfMicroCore( *factory_p ) };

   ASSERT_NE( nullptr, microCore_p );

   ServiceHandler* myTestServiceHandler_p { getInstanceOfNRCGenerator( DIA_SUCCESS ) };

   ASSERT_NE( nullptr, myTestServiceHandler_p );

   releaseInstanceOfNRCGenerator( DIA_SUCCESS );

   releaseInstanceOfNRCGenerator( DIA_FAILED );

   myTestServiceHandler_p = getInstanceOfNRCGenerator( DIA_SUCCESS );
   releaseInstancesOfNRCGenerator();

   microCore_p = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTNRCGenerator, test_getInstanceAndDeleteInstance )
{
   std::vector<tArgsType> testVector {};
   ukernel::Factory*      factory_p { ukernel::getInstanceOfFactory() };

   std::vector<ukernel::NRCConfig> aTestNRCMapping = {
      { DIA_E_CONDITIONS_NOT_CORRECT, defsUds::DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT },
      { DIA_E_SEQUENCE_ERROR,         defsUds::DIA_E_U8_UDS_SEQUENCE_ERROR         } };

   factory_p->loadNRCMappings( aTestNRCMapping );

   ukernel::MicroCore* microCore_p { ukernel::createInstanceOfMicroCore( *factory_p ) };

   ASSERT_NE( nullptr, microCore_p );

   ServiceHandler* myTestServiceHandler_p { getInstanceOfNRCGenerator( DIA_SUCCESS ) };

   ASSERT_NE( nullptr, myTestServiceHandler_p );

   auto handlerCondNotCorrect1 = ( static_cast<NRCGenerator*>( myTestServiceHandler_p ) )->getInstance( DIA_E_CONDITIONS_NOT_CORRECT );
   auto handlerCondNotCorrect2 = ( static_cast<NRCGenerator*>( myTestServiceHandler_p ) )->getInstance( DIA_E_CONDITIONS_NOT_CORRECT );
   auto handlerSeqError        = ( static_cast<NRCGenerator*>( myTestServiceHandler_p ) )->getInstance( DIA_E_SEQUENCE_ERROR );

   EXPECT_EQ( handlerCondNotCorrect1, handlerCondNotCorrect2 );
   EXPECT_NE( handlerCondNotCorrect1, handlerSeqError );

   releaseInstanceOfNRCGenerator( DIA_SUCCESS );

   releaseInstanceOfNRCGenerator( DIA_FAILED );

   myTestServiceHandler_p = getInstanceOfNRCGenerator( DIA_SUCCESS );
   releaseInstancesOfNRCGenerator();

   microCore_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTNRCGenerator, test_getInstanceWithoutUCore )
{
   ukernel::MockMicroCore::preventSingletonCreation = true;

   ServiceHandler* myTestServiceHandler_p { getInstanceOfNRCGenerator( DIA_SUCCESS ) };
   ASSERT_EQ( nullptr, myTestServiceHandler_p );

   ukernel::MockMicroCore::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTNRCGenerator, test_deleteInstanceWithoutUCore )
{
   ukernel::MockMicroCore::preventSingletonCreation = true;

   releaseInstancesOfNRCGenerator();

   ukernel::MockMicroCore::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTNRCGenerator, test_vProcessRequest )
{
   std::vector<tArgsType> testVector {};
   ukernel::Factory*      factory_p { ukernel::getInstanceOfFactory() };
   ukernel::MicroCore*    microCore_p { ukernel::createInstanceOfMicroCore( *factory_p ) };

   ASSERT_NE( nullptr, microCore_p );

   ServiceHandler* myTestServiceHandler_p { getInstanceOfNRCGenerator( DIA_SUCCESS ) };

   ASSERT_NE( nullptr, myTestServiceHandler_p );

   // ensure that getInstanceOfEngineManager() within function NRCGenerator::vProcessRequest is not nullptr
   auto mockEngineManager_p = static_cast<MockEngineManager*>( getInstanceOfEngineManager() );

   ASSERT_NE( nullptr, mockEngineManager_p );
   EXPECT_CALL( *mockEngineManager_p, queryEngineServer( DIA_UID_ENGINE_CUSTOMER_UDS, testing::An<EngineServer**>() ) ).WillOnce( Invoke( this, &UTNRCGenerator::fakeQueryEngineServerFailed ) ).WillOnce( Invoke( this, &UTNRCGenerator::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( m_mockEngineServer, getMessageBuffer() ).WillRepeatedly( Invoke( this, &UTNRCGenerator::fakeGetMessageBuffer ) );

   // with fakeQueryEngineServerFailed() the mpEngine is nullptr
   ( static_cast<NRCGenerator*>( myTestServiceHandler_p ) )->vProcessRequest( testVector );

   // with fakeQueryEngineServerSuccess() the mpEngine is not nullptr
   ( static_cast<NRCGenerator*>( myTestServiceHandler_p ) )->vProcessRequest( testVector );

   releaseInstanceOfNRCGenerator( DIA_SUCCESS );
   releaseInstanceOfEngineManager();

   mockEngineManager_p = nullptr;
   microCore_p = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace engine

} // namespace dia
