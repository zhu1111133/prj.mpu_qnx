/*!
 * \file
 *
 * \brief      unit test for SrvHandleGenericEcuReset
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <limits.h>
#include "gtest/gtest.h"
#include "generics/dia_UTSetupEngine.h"
#include "dia_ServiceHandlerGenericECUReset.h"
#include <dia_MockFactory.h>
#include "dia_defsUds.h"
#include <dia_InterfaceManager.h>
#include "dia_MockEcuResetManager.h"
#include "dia_MockEngineManager.h"
#include "dia_MockMicroCore.h"
#include "dia_MockEcuResetStrategy.h"

using namespace ::testing;

namespace dia {

namespace ecureset {

constexpr uint8_t DIA_C_U8_UTSETUPENGINE_DEFAULT_SESSION_ID { 0U };

class UTServiceHandlerGenericECUReset
   : public ServiceHandlerGenericECUReset
{
public:
   void vOnEcuResetPositiveUpdate( uint8_t resetType, uint8_t powerDownTime = (uint8_t) 0xFF ) override
   {
      ServiceHandlerGenericECUReset::vOnEcuResetPositiveUpdate( resetType, powerDownTime );
   }

   void vOnEcuResetNegativeUpdate( tDiaResult nrc ) override
   {
      ServiceHandlerGenericECUReset::vOnEcuResetNegativeUpdate( nrc );
   }
};

class dia_UTServiceHandlerGenericECUReset
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
public:
   dia::tDiaResult fakeQueryEcuResetStrategyByResetTypeSuccess( const ecureset::ResetType                    f_TypeOfReset,
                                                                std::shared_ptr<ecureset::EcuResetStrategy>& f_pEcuResetStrategy );

   const std::map<UID, std::shared_ptr<EcuResetStrategy>>& fakeEcuResetStrategies() const
   {
      return m_fakeStrategy;
   }

protected:
   virtual void SetUp( void );
   virtual void TearDown( void );

protected:
   std::map<UID, std::shared_ptr<EcuResetStrategy>> m_fakeStrategy {};
   MockEcuResetManager*                             mpMockEcuResetManager { nullptr };
   engine::dia_MockEngineServer*                    mpMockEngineServer;
   engine::MockEngineServerConfiguration*           mpMockConfig;
   std::shared_ptr<UTServiceHandlerGenericECUReset> mpTestObj;
   engine::dia_MockSession*                         mpMockSession;
   ukernel::MicroCore*                              mpMicroCore { nullptr };
   std::shared_ptr<ecureset::MockEcuResetStrategy>  mpMockEcuResetStrategy;
};

dia::tDiaResult dia_UTServiceHandlerGenericECUReset::fakeQueryEcuResetStrategyByResetTypeSuccess( const ecureset::ResetType f_TypeOfReset, std::shared_ptr<ecureset::EcuResetStrategy>& f_pEcuResetStrategy )
{
   (void) f_TypeOfReset;
   f_pEcuResetStrategy = mpMockEcuResetStrategy;

   return dia::DIA_SUCCESS;
}

//-----------------------------------------------------------------------------
void dia_UTServiceHandlerGenericECUReset::SetUp( void )
{
   mpMockConfig = new engine::MockEngineServerConfiguration;
   std::vector<uint8_t> sessions { DIA_C_U8_UTSETUPENGINE_DEFAULT_SESSION_ID };

   mpMockConfig->loadSessions( sessions );
   mpMockEngineServer = new engine::dia_MockEngineServer( "dia_MockEngineServer", *mpMockConfig );
   mpMockSession      = new engine::dia_MockSession( 0x60U, *mpMockEngineServer );

   setEcuResetManagerFunctionPointers( UTgetInstanceOfEcuResetManager, UTreleaseInstanceOfEcuResetManager );
   MockEcuResetManager::preventSingletonCreation = false;
   mpMockEcuResetManager                         = (MockEcuResetManager*) getInstanceOfEcuResetManager();
   ukernel::getInstanceOfInterfaceManager()->setInterface<IEcuResetManager>( mpMockEcuResetManager );

   mpTestObj = std::make_shared<UTServiceHandlerGenericECUReset>();
   SetupEngine( mpTestObj );
   ASSERT_NE( nullptr, mpTestObj );
   mpTestObj->setEngine( *mpMockEngineServer );
   ukernel::MockFactory* l_Factory = (ukernel::MockFactory*) ukernel::getInstanceOfFactory();

   mpMicroCore            = ukernel::createInstanceOfMicroCore( *l_Factory );
   mpMockEcuResetStrategy = std::make_shared<ecureset::MockEcuResetStrategy>( "MockEcuResetStrategyImmediate", 0x01U );
}

//-----------------------------------------------------------------------------

void dia_UTServiceHandlerGenericECUReset::TearDown( void )
{
   mpTestObj.reset();
   releaseInstanceOfEcuResetManager();
   ukernel::getInstanceOfInterfaceManager()->unsetInterface<IEcuResetManager>( mpMockEcuResetManager );

   ukernel::MockMicroCore::deleteInstance();
   ukernel::releaseInstanceOfMicroCore();
   ukernel::releaseInstanceOfFactory();

   delete mpMockSession;
   delete mpMockEngineServer;
   delete mpMockConfig;

   TearDownEngine();
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for vProcessRequest functionality when pMicroCore is nullptr
///
/// Expected result:
///    dispaly error message
TEST_F( dia_UTServiceHandlerGenericECUReset, vProcessRequest_pMicroCore_Nullptr )
{
   dia::ukernel::MockMicroCore::preventSingletonCreation = true;
   std::vector<tArgsType>   vecArgs;
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   mpTestObj->vProcessRequest( vecArgs );
   dia::ukernel::MockMicroCore::preventSingletonCreation = false;
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for makeLookupKeys functionality
///
TEST_F( dia_UTServiceHandlerGenericECUReset, makeLookupKeys )
{
   releaseInstanceOfEcuResetManager();
   ukernel::getInstanceOfInterfaceManager()->unsetInterface<IEcuResetManager>( mpMockEcuResetManager );

   std::vector<engine::LookupKey*> vecArgs;
   static uint8_t                  buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS        msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );

   EXPECT_EQ( DIA_FAILED, mpTestObj->makeLookupKeys( vecArgs ) );
   EXPECT_EQ( 0U, vecArgs.size() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericECUReset, makeLookupKeys_returns_DIA_SUCCESS )
{
   std::vector<engine::LookupKey*> vecArgs;
   static uint8_t                  buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS        msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   EXPECT_CALL( *mpMockEcuResetManager, getEcuResetStrategies() )
   .WillOnce( Invoke( this, &dia_UTServiceHandlerGenericECUReset::fakeEcuResetStrategies ) );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->makeLookupKeys( vecArgs ) );
   EXPECT_EQ( 0U, vecArgs.size() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericECUReset, makeLookupKeys_someEntries_returns_DIA_SUCCESS )
{
   std::vector<engine::LookupKey*> vecArgs;
   static uint8_t                  buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS        msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   m_fakeStrategy[0U] = nullptr;
   m_fakeStrategy[1U] = mpMockEcuResetStrategy;
   EXPECT_CALL( *mpMockEcuResetManager, getEcuResetStrategies() )
   .WillOnce( Invoke( this, &dia_UTServiceHandlerGenericECUReset::fakeEcuResetStrategies ) );

   EXPECT_EQ( DIA_SUCCESS, mpTestObj->makeLookupKeys( vecArgs ) );
   EXPECT_EQ( 1U, vecArgs.size() );
   // second call does not make a difference
   EXPECT_EQ( DIA_SUCCESS, mpTestObj->makeLookupKeys( vecArgs ) );
   EXPECT_EQ( 1U, vecArgs.size() );
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for postProcessRequest functionality
///
TEST_F( dia_UTServiceHandlerGenericECUReset, postProcessRequest_Without_interface )
{
   dia::ukernel::MockMicroCore::preventSingletonCreation = true;
   releaseInstanceOfEcuResetManager();
   ukernel::getInstanceOfInterfaceManager()->unsetInterface<IEcuResetManager>( mpMockEcuResetManager );
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   mpTestObj->postProcessRequest();
   dia::ukernel::MockMicroCore::preventSingletonCreation = false;
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTServiceHandlerGenericECUReset, postProcessRequest_With_interface_queryEcuResetStrategyByResetType_fails )
{
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   mpTestObj->postProcessRequest();
}

//-----------------------------------------------------------------------------
TEST_F( dia_UTServiceHandlerGenericECUReset, postProcessRequest_With_interface_queryEcuResetStrategyByResetType_succeeds )
{
   MockEcuResetManager mockEcuResetManager;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterface<ecureset::IEcuResetManager>( &mockEcuResetManager ) );
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   EXPECT_CALL( mockEcuResetManager, queryEcuResetStrategyByResetType( An<ecureset::ResetType>(), An<std::shared_ptr<ecureset::EcuResetStrategy>&>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &dia_UTServiceHandlerGenericECUReset::fakeQueryEcuResetStrategyByResetTypeSuccess ) );

   mpTestObj->postProcessRequest();
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for vProcessRequest functionality when message length is invalid
///
/// Expected result:
///    dispaly error message and negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericECUReset, vProcessRequest_InvalidDataLength )
{
   std::vector<tArgsType>   vecArgs;
   static uint8_t           buffer[] { 0x11U, 0x01U, 0x02U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   mpTestObj->vProcessRequest( vecArgs );
   uint8_t* pResult = msg.u8GetBuffer();

   ASSERT_EQ( 3U, msg.u32GetDataLength() );
   ASSERT_EQ( 0x7FU, pResult[0U] );
   ASSERT_EQ( 0x11U, pResult[1U] );
   ASSERT_EQ( 0x13U, pResult[2U] );
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for vProcessRequest functionality when pInterface  is nullptr
///
/// Expected result:
///    dispaly error message and negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericECUReset, vProcessRequest_pInterface_Nullptr )
{
   std::vector<tArgsType>   vecArgs;
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   mpTestObj->vProcessRequest( vecArgs );
   uint8_t* pResult = msg.u8GetBuffer();

   ASSERT_EQ( 3U, msg.u32GetDataLength() );
   ASSERT_EQ( 0x7FU, pResult[0U] );
   ASSERT_EQ( 0x11U, pResult[1U] );
   ASSERT_EQ( 0x22U, pResult[2U] );
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for vProcessRequest functionality when queryEcuResetStrategyByResetType fail
///
/// Expected result:
///    dispaly error message and negtive message is given correctly
TEST_F( dia_UTServiceHandlerGenericECUReset, vProcessRequest_queryEcuResetStrategyByResetType_Fail )
{
   ecureset::MockEcuResetManager m_MockEcuResetManager;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
   std::vector<tArgsType>   vecArgs;
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   mpTestObj->vProcessRequest( vecArgs );
   uint8_t* pResult = msg.u8GetBuffer();

   ASSERT_EQ( 3U, msg.u32GetDataLength() );
   ASSERT_EQ( 0x7FU, pResult[0U] );
   ASSERT_EQ( 0x11U, pResult[1U] );
   ASSERT_EQ( 0x22U, pResult[2U] );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for vProcessRequest functionality without error
///
/// Expected result:
///    handleRequest will be called
TEST_F( dia_UTServiceHandlerGenericECUReset, vProcessRequest_OK )
{
   ecureset::MockEcuResetManager m_MockEcuResetManager;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
   std::vector<tArgsType>   vecArgs;
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   EXPECT_CALL( m_MockEcuResetManager, queryEcuResetStrategyByResetType( An<ecureset::ResetType>(), An<std::shared_ptr<ecureset::EcuResetStrategy>&>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &dia_UTServiceHandlerGenericECUReset::fakeQueryEcuResetStrategyByResetTypeSuccess ) );
   EXPECT_CALL( *( mpMockEcuResetStrategy.get() ), handleRequest() ).Times( 1 );
   mpTestObj->vProcessRequest( vecArgs );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for vOnEcuResetPositiveUpdate  functionality without error
///
/// Expected result:
///    positive message will be given correctly.
TEST_F( dia_UTServiceHandlerGenericECUReset, vOnEcuResetPositiveUpdate_RESET_ENABLE_RAPID_SHUTDOWN_OK )
{
   std::vector<tArgsType>   vecArgs;
   uint8_t                  resetType { engine::defsUds::DIA_C_U8_UDS_RESET_ENABLE_RAPID_SHUTDOWN };
   uint8_t                  powerDownTime { 2U };
   static uint8_t           buffer[] { 0x11U, 0x04U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   mpTestObj->vOnEcuResetPositiveUpdate( resetType, powerDownTime );
   uint8_t* pResult = msg.u8GetBuffer();

   ASSERT_EQ( 3U, msg.u32GetDataLength() );
   ASSERT_EQ( 0x51U, pResult[0U] );
   ASSERT_EQ( 0x04U, pResult[1U] );
   ASSERT_EQ( 0x02U, pResult[2U] );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericECUReset, vOnEcuResetPositiveUpdate_RESET_SOFT_OK )
{
   std::vector<tArgsType>   vecArgs;
   uint8_t                  resetType { engine::defsUds::DIA_C_U8_UDS_RESET_SOFT };
   uint8_t                  powerDownTime { 2U };
   static uint8_t           buffer[] { 0x11U, 0x04U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   mpTestObj->vOnEcuResetPositiveUpdate( resetType, powerDownTime );
   uint8_t* pResult = msg.u8GetBuffer();

   ASSERT_EQ( 2U, msg.u32GetDataLength() );
   ASSERT_EQ( 0x51U, pResult[0U] );
   ASSERT_EQ( 0x04U, pResult[1U] );
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for vOnEcuResetNegativeUpdate functionality without error
///
/// Expected result:
///    negtive message will be given correctly.
TEST_F( dia_UTServiceHandlerGenericECUReset, vOnEcuResetNegativeUpdate_OK )
{
   std::vector<tArgsType>   vecArgs;
   tDiaResult               DIA_E_CONDITIONS_NOT_CORRECT { 0x00010110U };
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   mpTestObj->vOnEcuResetNegativeUpdate( DIA_E_CONDITIONS_NOT_CORRECT );
   uint8_t* pResult = msg.u8GetBuffer();

   ASSERT_EQ( 3U, msg.u32GetDataLength() );
   ASSERT_EQ( 0x7FU, pResult[0U] );
   ASSERT_EQ( 0x11U, pResult[1U] );
   ASSERT_EQ( 0x22U, pResult[2U] );
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for vOnEcuResetNegativeUpdate functionality with pMicroCore as nullptr
///
/// Expected result:
///    display error message.
TEST_F( dia_UTServiceHandlerGenericECUReset, vOnEcuResetNegativeUpdate_pMicroCore_Nullptr )
{
   dia::ukernel::MockMicroCore::preventSingletonCreation = true;
   std::vector<tArgsType>   vecArgs;
   tDiaResult               DIA_E_CONDITIONS_NOT_CORRECT { 0x00010110U };
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   mpTestObj->vOnEcuResetNegativeUpdate( DIA_E_CONDITIONS_NOT_CORRECT );
   dia::ukernel::MockMicroCore::preventSingletonCreation = false;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericECUReset, vOnSendResponse_pMicroCore_Nullptr )
{
   dia::ukernel::MockMicroCore::preventSingletonCreation = true;
   std::vector<tArgsType>   vecArgs;
   tDiaResult               DIA_E_CONDITIONS_NOT_CORRECT { 0x00010110U };
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   mpTestObj->vProcessRequest( vecArgs );
   mpTestObj->onSendResponse( DIA_E_CONDITIONS_NOT_CORRECT, nullptr );
   dia::ukernel::MockMicroCore::preventSingletonCreation = false;
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for onSendResponse functionality with positive response.
///
/// Expected result:
///    positive message will be given correctly.
TEST_F( dia_UTServiceHandlerGenericECUReset, onSendResponse_positive_response )
{
   ecureset::MockEcuResetManager m_MockEcuResetManager;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
   std::vector<tArgsType>   vecArgs;
   tDiaResult               resultCode { DIA_SUCCESS };
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   EXPECT_CALL( m_MockEcuResetManager, queryEcuResetStrategyByResetType( An<ecureset::ResetType>(), An<std::shared_ptr<ecureset::EcuResetStrategy>&>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &dia_UTServiceHandlerGenericECUReset::fakeQueryEcuResetStrategyByResetTypeSuccess ) );
   EXPECT_CALL( *( mpMockEcuResetStrategy.get() ), handleRequest() ).Times( 1 );
   mpTestObj->vProcessRequest( vecArgs );
   mpTestObj->onSendResponse( resultCode, std::shared_ptr<ecureset::EcuResetStrategy>{} );
   uint8_t* pResult = msg.u8GetBuffer();

   ASSERT_EQ( 2U, msg.u32GetDataLength() );
   ASSERT_EQ( 0x51U, pResult[0U] );
   ASSERT_EQ( 0x01U, pResult[1U] );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for onSendResponse functionality with negtive response.
///
/// Expected result:
///    negtive message will be given correctly.
TEST_F( dia_UTServiceHandlerGenericECUReset, onSendResponse_negtive_response )
{
   ecureset::MockEcuResetManager m_MockEcuResetManager;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
   std::vector<tArgsType>   vecArgs;
   tDiaResult               resultCode { 0x00010110U };
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   EXPECT_CALL( m_MockEcuResetManager, queryEcuResetStrategyByResetType( An<ecureset::ResetType>(), An<std::shared_ptr<ecureset::EcuResetStrategy>&>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &dia_UTServiceHandlerGenericECUReset::fakeQueryEcuResetStrategyByResetTypeSuccess ) );
   EXPECT_CALL( *( mpMockEcuResetStrategy.get() ), handleRequest() ).Times( 1 );
   mpTestObj->vProcessRequest( vecArgs );
   mpTestObj->onSendResponse( resultCode, std::shared_ptr<ecureset::EcuResetStrategy>{} );
   uint8_t* pResult = msg.u8GetBuffer();

   ASSERT_EQ( 3U, msg.u32GetDataLength() );
   ASSERT_EQ( 0x7FU, pResult[0U] );
   ASSERT_EQ( 0x11U, pResult[1U] );
   ASSERT_EQ( 0x22U, pResult[2U] );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for vOnCancel functionality when pEcuResetStrategy is nullptr
///
/// Expected result:
///    display error message
TEST_F( dia_UTServiceHandlerGenericECUReset, vOnCancel_pEcuResetStrategy_nullptr )
{
   ecureset::MockEcuResetManager m_MockEcuResetManager;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
   std::vector<tArgsType>   vecArgs;
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   EXPECT_CALL( m_MockEcuResetManager, queryEcuResetStrategyByResetType( An<ecureset::ResetType>(), An<std::shared_ptr<ecureset::EcuResetStrategy>&>() ) )
   .Times( 2 )
   .WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericECUReset::fakeQueryEcuResetStrategyByResetTypeSuccess ) );
   EXPECT_CALL( *( mpMockEcuResetStrategy.get() ), handleRequest() ).Times( 1 );
   mpTestObj->vProcessRequest( vecArgs );
   mpMockEcuResetStrategy = nullptr;
   mpTestObj->vOnCancel();
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for vOnCancel functionality when pInterface is nullptr
///
/// Expected result:
///    display error message
TEST_F( dia_UTServiceHandlerGenericECUReset, vOnCancel_pInterface_nullptr )
{
   ecureset::MockEcuResetManager m_MockEcuResetManager;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
   std::vector<tArgsType>   vecArgs;
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   EXPECT_CALL( m_MockEcuResetManager, queryEcuResetStrategyByResetType( An<ecureset::ResetType>(), An<std::shared_ptr<ecureset::EcuResetStrategy>&>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &dia_UTServiceHandlerGenericECUReset::fakeQueryEcuResetStrategyByResetTypeSuccess ) );
   EXPECT_CALL( *( mpMockEcuResetStrategy.get() ), handleRequest() ).Times( 1 );
   mpTestObj->vProcessRequest( vecArgs );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
   mpTestObj->vOnCancel();
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericECUReset, vOnCancel_mpInstance_nullptr )
{
   ecureset::MockEcuResetManager m_MockEcuResetManager;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
   std::vector<tArgsType>   vecArgs;
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );

   mpTestObj->vOnCancel();
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for vOnCancel functionality without error
///
/// Expected result:
///    vOnEcuResetCancel will be called
TEST_F( dia_UTServiceHandlerGenericECUReset, vOnCancel_OK )
{
   ecureset::MockEcuResetManager m_MockEcuResetManager;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
   std::vector<tArgsType>   vecArgs;
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   EXPECT_CALL( m_MockEcuResetManager, queryEcuResetStrategyByResetType( An<ecureset::ResetType>(), An<std::shared_ptr<ecureset::EcuResetStrategy>&>() ) )
   .Times( 2 )
   .WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericECUReset::fakeQueryEcuResetStrategyByResetTypeSuccess ) );
   EXPECT_CALL( *( mpMockEcuResetStrategy.get() ), handleRequest() ).Times( 1 );
   mpTestObj->vProcessRequest( vecArgs );
   EXPECT_CALL( *( mpMockEcuResetStrategy.get() ), vOnEcuResetCancel() ).Times( 1 );
   mpTestObj->vOnCancel();
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
}

//-----------------------------------------------------------------------------
/// Description:
///    Test for onSendCancellationConfirmed functionality without error
///
/// Expected result:
///    display message "Send cancellation confirmed response"
TEST_F( dia_UTServiceHandlerGenericECUReset, onSendCancellationConfirmed_OK )
{
   ecureset::MockEcuResetManager m_MockEcuResetManager;

   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
   std::vector<tArgsType>   vecArgs;
   static uint8_t           buffer[] { 0x11U, 0x01U };
   engine::MessageBufferUDS msg( &buffer[0U], uint16_t( sizeof buffer ), nullptr );

   EXPECT_CALL( *mpMockEngineServer, getMessageBuffer() ).WillRepeatedly( Return( &msg ) );
   EXPECT_CALL( m_MockEcuResetManager, queryEcuResetStrategyByResetType( An<ecureset::ResetType>(), An<std::shared_ptr<ecureset::EcuResetStrategy>&>() ) )
   .Times( 2 )
   .WillRepeatedly( Invoke( this, &dia_UTServiceHandlerGenericECUReset::fakeQueryEcuResetStrategyByResetTypeSuccess ) );
   EXPECT_CALL( *( mpMockEcuResetStrategy.get() ), handleRequest() ).Times( 1 );
   mpTestObj->vProcessRequest( vecArgs );

   EXPECT_CALL( *( mpMockEcuResetStrategy.get() ), vOnEcuResetCancel() ).Times( 1 );
   mpTestObj->vOnCancel();

   mpTestObj->onSendCancellationConfirmed( std::shared_ptr<ecureset::EcuResetStrategy>{} );
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterface<ecureset::IEcuResetManager>( &m_MockEcuResetManager ) );
}

} // namespace ecureset

} // namespace dia
