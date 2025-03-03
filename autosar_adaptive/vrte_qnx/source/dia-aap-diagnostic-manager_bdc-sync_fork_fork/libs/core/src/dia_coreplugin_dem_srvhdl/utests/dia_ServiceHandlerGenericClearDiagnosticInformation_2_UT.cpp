/*!
 * \file
 *
 * \brief
 *
 * \details This file contains UTs will fully mocked environment.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_srvhdl_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_ServiceHandlerGenericClearDiagnosticInformation.h>
#include <generics/dia_UTSetupEngine.h>

#include <dia_EngineBodyUDS.h>
#include <dia_DiagSession.h>
#include <dia_MockDemEventMemory.h>
#include <dia_MockEngineManager.h>
#include <dia_MockEngineServerConfiguration.h>
#include <dia_MockEngineServer.h>
#include <dia_MockSessionController.h>
#include <dia_MockServiceDispatcher.h>
#include <dia_MockServiceHandler.h>
#include <dia_MockMessageBufferUDS.h>
#include <dia_MockEngineUds.h>
#include <interfaces/dia_MockIDem.h>

using namespace ::testing;

namespace dia {

using namespace engine::defsUds;
namespace dem_srvhdl {

// ----------------------------------------------------------------------------

class UTServiceHandlerGenericClearDiagnosticInformation2
   : public testing::Test,
     public engine::dia_UTSetupEngine
{
public:
   UTServiceHandlerGenericClearDiagnosticInformation2()
      : testing::Test(),
        m_MockEngineServer( "MyMockEngineServer", m_MockEngineServerConfiguration )
   {
   }

   tDiaResult fakeQueryEngineServer( UID f_Uid, engine::EngineServer** f_Engine );
   engine::SessionController* fakeGetSessionController() const;

   tDiaResult fakeResponseEvent( std::shared_ptr<ukernel::Event> f_event_sp )
   {
      if( nullptr != f_event_sp )
      {
         f_event_sp->execute();
      }

      return DIA_SUCCESS;
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<ServiceHandlerGenericClearDiagnosticInformation> m_spTestObject { nullptr };


   engine::MockEngineServerConfiguration m_MockEngineServerConfiguration;
   engine::dia_MockEngineServer          m_MockEngineServer;
   engine::MockEngineManager*            m_pMockEngineManager { nullptr };
   engine::dia_MockSessionController*    m_pMockSessionController { nullptr };
   engine::MockServiceDispatcher*        m_pMockServiceDispatcher { nullptr };
   engine::dia_MockServiceHandler*       m_pMockServiceHandler { nullptr };
   engine::dia_MockEngineUds*            m_mockEngineUds_p { nullptr };
};

// ----------------------------------------------------------------------------

void UTServiceHandlerGenericClearDiagnosticInformation2::SetUp()
{
   m_spTestObject = std::make_shared<ServiceHandlerGenericClearDiagnosticInformation>();
   ASSERT_NE( nullptr, m_spTestObject );

   m_spTestObject->setEngine( m_MockEngineServer );
   SetupEngine( m_spTestObject );

   engine::MockEngineManager::s_settings.m_preventSingletonCreation = false;

   m_pMockEngineManager = static_cast<engine::MockEngineManager*>( engine::getInstanceOfEngineManager() );
   ASSERT_NE( nullptr, m_pMockEngineManager );
   EXPECT_CALL( *m_pMockEngineManager, queryEngineServer( An<uint32_t>(), An<engine::EngineServer**>() ) ).WillRepeatedly( Invoke( this, &UTServiceHandlerGenericClearDiagnosticInformation2::fakeQueryEngineServer ) );
   EXPECT_CALL( m_MockEngineServer, getSessionController() ).WillRepeatedly( Invoke( this, &UTServiceHandlerGenericClearDiagnosticInformation2::fakeGetSessionController ) );
   EXPECT_CALL( *m_pMockEngineManager, queryEngine( An<UID>(), An<engine::Engine**>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   std::vector<uint8_t>                supportedSessions       = { engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT, engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED };
   engine::t_SessionTimingParameterMap sessionTimingParameters =
   {
      { engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT,     engine::SessionTimingParameter( 50U, 5000U, 10U, 500U ) },
      { engine::defsUds::DIA_C_U8_UDS_SESSION_PROGRAMMING, engine::SessionTimingParameter( 50U, 5000U, 10U, 500U ) },
      { engine::defsUds::DIA_C_U8_UDS_SESSION_EXTENDED,    engine::SessionTimingParameter( 50U, 5000U, 10U, 500U ) }
   };

   m_MockEngineServerConfiguration.loadSessions( supportedSessions );
   m_pMockSessionController = new engine::dia_MockSessionController( m_MockEngineServer );
   ASSERT_NE( nullptr, m_pMockSessionController );
   EXPECT_CALL( *m_pMockSessionController, addListener( An<engine::ISessionListener*>() ) ).Times( AtLeast( 0 ) );
   tDiaResult result { m_pMockSessionController->loadSessions( supportedSessions, sessionTimingParameters ) };

   EXPECT_EQ( DIA_SUCCESS, result );

   m_pMockServiceDispatcher = new engine::MockServiceDispatcher();
   ASSERT_NE( nullptr, m_pMockServiceDispatcher );

   m_pMockServiceHandler = new engine::dia_MockServiceHandler();
   ASSERT_NE( nullptr, m_pMockServiceHandler );

   // specify expect calls
   EXPECT_CALL( m_MockEngineServer, getDispatcher() ).WillRepeatedly( Return( m_pMockServiceDispatcher ) );
   EXPECT_CALL( *m_pMockServiceDispatcher, getServiceHandler( nullptr ) ).WillRepeatedly( Return( m_pMockServiceHandler ) );
   EXPECT_CALL( *m_pMockSessionController, removeListener( An<engine::ISessionListener*>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   // prepare session
   m_mockEngineUds_p = new engine::dia_MockEngineUds( "UT", m_MockEngineServerConfiguration );
   ASSERT_NE( nullptr, m_mockEngineUds_p );
}

// ----------------------------------------------------------------------------

void UTServiceHandlerGenericClearDiagnosticInformation2::TearDown()
{
   // cleanup session
   m_mockEngineUds_p->setDiagMsgBuffer( nullptr );
   delete m_mockEngineUds_p;
   m_mockEngineUds_p = nullptr;

   delete m_pMockServiceHandler;
   m_pMockServiceHandler = nullptr;

   delete m_pMockServiceDispatcher;
   m_pMockServiceDispatcher = nullptr;

   delete m_pMockSessionController;
   m_pMockSessionController = nullptr;

   engine::releaseInstanceOfEngineManager();

   engine::EngineBodyUDS::deleteInstance();
   m_spTestObject.reset();

   engine::MockEngineManager::s_settings.m_preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------

//! method for invoking method queryEngineServer() of MockEngineManager
//!
//! \param[in]  f_Uid    -- unused
//! \param[out] f_Engine -- will be filled with a pointer to m_MockEngineServer
//!
//! \return always DIA_SUCCESS
//!
tDiaResult UTServiceHandlerGenericClearDiagnosticInformation2::fakeQueryEngineServer( UID /*f_uid*/, engine::EngineServer** f_Engine )
{
   DIA_TR_SCOPE();

   *f_Engine = &m_MockEngineServer;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------


//! method for invoking method getSessionController() of dia_MockEngineServer
//!
//! \return returns a pointer to m_pMockSessionController
//!
engine::SessionController* UTServiceHandlerGenericClearDiagnosticInformation2::fakeGetSessionController() const
{
   DIA_TR_SCOPE();

   return m_pMockSessionController;
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vOnProcessRequest functionality (good case) when the request length has exactly minimal length.
///
/// Expected result:
///    clearDTC() was called inside
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation2, vOnProcessRequest_MsgLenEqualMinLen )
{
   const uint8_t                 byteBuffer[] { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU, 0xFFU, 0xFFU };
   engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   m_mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );
   m_spTestObject->setMsgBuffer( mockDiagMsgBuffer_p );

   ukernel::MockIDem demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );

   // call to be tested method
   EXPECT_CALL( demInterfaceMock, clearDTC( An<std::vector<uint16_t> const&>(), An<uint32_t>() ) ).Times( 1 );
   std::vector<tArgsType> vecArgs {};

   m_spTestObject->vProcessRequest( vecArgs );

   // cleanup
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vOnProcessRequest functionality (good case) when the request length is greater than minimal length.
///
/// Expected result:
///    clearDTC() was called inside
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation2, vOnProcessRequest_MsgLenGreaterMinLen )
{
   const uint8_t                 byteBuffer[] { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU, 0xFFU, 0xFFU, 0x99U };
   engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   m_mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );
   m_spTestObject->setMsgBuffer( mockDiagMsgBuffer_p );

   ukernel::MockIDem demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );

   // call to be tested method
   EXPECT_CALL( demInterfaceMock, clearDTC( An<std::vector<uint16_t> const&>(), An<uint32_t>() ) ).Times( 1 );
   std::vector<tArgsType> vecArgs {};

   m_spTestObject->vProcessRequest( vecArgs );

   // cleanup
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vOnProcessRequest functionality when the request length is zero.
///
/// Expected result:
///    vEmit() was called inside, Error message '--- too less arguments' (must be checked manually)
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation2, vOnProcessRequest_MsgLenZero )
{
   const uint8_t                 byteBuffer[] { 0x00U };
   engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   m_mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );
   m_spTestObject->setMsgBuffer( mockDiagMsgBuffer_p );

   ukernel::MockIDem demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );

   auto mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );

   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Invoke( this, &UTServiceHandlerGenericClearDiagnosticInformation2::fakeResponseEvent ) );
   // call to be tested method
   EXPECT_CALL( m_MockEngineServer, postEvent( An<dia::ukernel::Event*>() ) ).Times( 1 );
   std::vector<tArgsType> vecArgs {};

   m_spTestObject->vProcessRequest( vecArgs );

   // cleanup
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vOnProcessRequest functionality with vecArgs has elements.
///
/// Expected result:
///    clearDTC() was called inside
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation2, vOnProcessRequest_vecArgsHasElements )
{
   const uint8_t                 byteBuffer[] { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU, 0xFFU, 0xFFU };
   engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   m_mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );
   m_spTestObject->setMsgBuffer( mockDiagMsgBuffer_p );

   ukernel::MockIDem demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );

   // call to be tested method
   EXPECT_CALL( demInterfaceMock, clearDTC( An<std::vector<uint16_t> const&>(), An<uint32_t>() ) ).Times( 1 );

   tArgsType              dummy { 0 };
   std::vector<tArgsType> vecArgs { dummy };

   m_spTestObject->vProcessRequest( vecArgs );

   // cleanup
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vOnProcessRequest functionality when the call of clearDTC() failed.
///
/// Expected result:
///    clearDTC() was called once and returned DIA_FAILED, vEmit() was called inside.
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation2, vOnProcessRequest_ClearDTCFailed )
{
   const uint8_t                 byteBuffer[] { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU, 0xFFU, 0xFFU };
   engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   m_mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );
   m_spTestObject->setMsgBuffer( mockDiagMsgBuffer_p );

   ukernel::MockIDem demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );

   // call to be tested method
   auto mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );

   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Invoke( this, &UTServiceHandlerGenericClearDiagnosticInformation2::fakeResponseEvent ) );

   EXPECT_CALL( m_MockEngineServer, postEvent( An<dia::ukernel::Event*>() ) ).Times( 1 );
   EXPECT_CALL( demInterfaceMock, clearDTC( An<std::vector<uint16_t> const&>(), An<uint32_t>() ) ).WillOnce( Return( DIA_FAILED ) );
   std::vector<tArgsType> vecArgs {};

   m_spTestObject->vProcessRequest( vecArgs );

   // cleanup
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vOnProcessRequest functionality bad case: QueryInterface failed.
///
/// Expected result:
///    vEmit() was called inside, Error message 'Query Interface IDem failed.' (must be checked manually)
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation2, vOnProcessRequest_QueryInterfaceFailedError )
{
   const uint8_t                 byteBuffer[] { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU, 0xFFU, 0xFFU };
   engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   m_mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );
   m_spTestObject->setMsgBuffer( mockDiagMsgBuffer_p );

   auto mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );

   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Invoke( this, &UTServiceHandlerGenericClearDiagnosticInformation2::fakeResponseEvent ) );
   // call to be tested method
   EXPECT_CALL( m_MockEngineServer, postEvent( An<dia::ukernel::Event*>() ) ).Times( 1 );
   std::vector<tArgsType> vecArgs {};

   m_spTestObject->vProcessRequest( vecArgs );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vOnClearResult
///
/// Expected result:
///    vEmit() was called internally.
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation2, vOnClearResult )
{
   const uint8_t                 byteBuffer[] { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU, 0xFFU, 0xFFU };
   engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   m_mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );
   m_spTestObject->setMsgBuffer( mockDiagMsgBuffer_p );

   auto mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );

   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Invoke( this, &UTServiceHandlerGenericClearDiagnosticInformation2::fakeResponseEvent ) );
   // call to be tested method
   EXPECT_CALL( m_MockEngineServer, postEvent( An<dia::ukernel::Event*>() ) ).Times( 1 );
   m_spTestObject->vOnClearResult();
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vSendErrorCodeAsNRCViaUDSWorker
///
/// Expected result:
///    vEmit() was called internally.
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation2, vSendErrorCodeAsNRCViaUDSWorker )
{
   const uint8_t                 byteBuffer[] { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU, 0xFFU, 0xFFU };
   engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   m_mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );
   m_spTestObject->setMsgBuffer( mockDiagMsgBuffer_p );

   auto mockEngineManager_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_NE( nullptr, mockEngineManager_p );

   EXPECT_CALL( *mockEngineManager_p, postEvent( _ ) ).WillRepeatedly( Invoke( this, &UTServiceHandlerGenericClearDiagnosticInformation2::fakeResponseEvent ) );
   // call to be tested method
   EXPECT_CALL( m_MockEngineServer, postEvent( An<dia::ukernel::Event*>() ) ).Times( 1 );
   m_spTestObject->vSendErrorCodeAsNRCViaUDSWorker( 0xFF );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test vOnClearError DIA_E_INCOMPATIBLE_SIGNATURE
///
/// Expected result:
///    vEmit() was called internally.
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation2, vOnClearErrorIncompatibleSignature )
{
   const uint8_t                 byteBuffer[] { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU, 0xFFU, 0xFFU };
   engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (engine::MessageBuffer::enBufferState) 0, 0 ) };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   m_mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );
   m_spTestObject->setMsgBuffer( mockDiagMsgBuffer_p );

   // call to be tested method
   EXPECT_CALL( m_MockEngineServer, postEvent( An<dia::ukernel::Event*>() ) ).Times( 1 );
   m_spTestObject->vOnClearError( DIA_E_INCOMPATIBLE_SIGNATURE );
}

// ----------------------------------------------------------------------------

/// Description:
///    Test clearDTC - memory selection
///
/// Expected result:
///    clearDTC() was called internally with the given memoryId value.
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation2, vProcessRequest_clearDTC_memorySelectionAcknowledge )
{
   const uint8_t                 memorySelectionByte { 0x23U };
   const uint8_t                 byteBuffer[] { engine::defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO, 0xFFU, 0xFFU, 0xFFU, memorySelectionByte };
   engine::MockMessageBufferUDS* mockDiagMsgBuffer_p { new engine::MockMessageBufferUDS( byteBuffer, sizeof( byteBuffer ), nullptr, (engine::MessageBuffer::enBufferState) 0, 0 ) };
   const uint16_t                expectedMemoryId { static_cast<uint16_t>( memorySelectionByte | dia::dem::DEM_USER_DEFINED_MEMORY_ID ) };
   const std::vector<uint16_t>   expectedVecMemIds { expectedMemoryId };

   ASSERT_NE( nullptr, mockDiagMsgBuffer_p );
   m_mockEngineUds_p->setDiagMsgBuffer( mockDiagMsgBuffer_p );
   m_spTestObject->setMsgBuffer( mockDiagMsgBuffer_p );

   ukernel::MockIDem demInterfaceMock {};

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );

   // call to be tested method
   EXPECT_CALL( demInterfaceMock, clearDTC( expectedVecMemIds, An<uint32_t>() ) ).WillOnce( Return( DIA_SUCCESS ) );

   std::vector<tArgsType> vecArgs {};

   m_spTestObject->vProcessRequest( vecArgs );

   // cleanup
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    check the functionality of vOnTimeout
///
/// Expected result:
///
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation2, vOnTimeout )
{
   setMsg( std::vector<uint8_t>{ 0x14U, 0x01U, 0x02U, 0x03U } );
   m_spTestObject->vOnTimeout();

#if defined( DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT ) && ( 1 == DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT )
   uint8_t defaultNrc { DIA_E_U8_UDS_GENERAL_REJECT };
#else
   uint8_t defaultNrc { DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT };
#endif

   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x14U, defaultNrc } );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vSendPositiveResponseViaUDSWorker functionality where EngineManager is nullptr
///
/// Expected result:
///    increased coverage, no crash
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation2, vSendPositiveResponseViaUDSWorker_EngineManagernullptr )
{
   bool preventSingletonCreation { engine::MockEngineManager::s_settings.m_preventSingletonCreation };
   bool useMockSingleton { engine::MockEngineManager::s_settings.m_useMockSingleton };

   engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;
   engine::MockEngineManager::s_settings.m_useMockSingleton         = true;

   engine::MockEngineManager* mockEngineManager2_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_EQ( nullptr, mockEngineManager2_p );

   std::vector<uint8_t> buffer { 0x0U, 0x1U };

   m_spTestObject->vSendPositiveResponseViaUDSWorker( buffer );
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = preventSingletonCreation;
   engine::MockEngineManager::s_settings.m_useMockSingleton         = useMockSingleton;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vSendNegativeResponseViaUDSWorker functionality where EngineManager is nullptr
///
/// Expected result:
///    increased coverage, no crash
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation2, vSendNegativeResponseViaUDSWorker_EngineManagernullptr )
{
   bool preventSingletonCreation { engine::MockEngineManager::s_settings.m_preventSingletonCreation };
   bool useMockSingleton { engine::MockEngineManager::s_settings.m_useMockSingleton };

   engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;
   engine::MockEngineManager::s_settings.m_useMockSingleton         = true;

   engine::MockEngineManager* mockEngineManager2_p { (engine::MockEngineManager*) engine::getInstanceOfEngineManager() };

   ASSERT_EQ( nullptr, mockEngineManager2_p );

   m_spTestObject->vSendNegativeResponseViaUDSWorker( 0x1U );
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = preventSingletonCreation;
   engine::MockEngineManager::s_settings.m_useMockSingleton         = useMockSingleton;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for vSendErrorCodeAsNRCViaUDSWorker functionality where EngineManager is nullptr
///
/// Expected result:
///    increased coverage, no crash
TEST_F( UTServiceHandlerGenericClearDiagnosticInformation2, vSendErrorCodeAsNRCViaUDSWorker_EngineManagernullptr )
{
   bool preventSingletonCreation { engine::MockEngineManager::s_settings.m_preventSingletonCreation };
   bool useMockSingleton { engine::MockEngineManager::s_settings.m_useMockSingleton };

   engine::MockEngineManager::s_settings.m_preventSingletonCreation = true;
   engine::MockEngineManager::s_settings.m_useMockSingleton         = true;

   engine::MockEngineManager* mockEngineManager2_p { ( engine::MockEngineManager* ) engine::getInstanceOfEngineManager() };

   ASSERT_EQ( nullptr, mockEngineManager2_p );

   m_spTestObject->vSendErrorCodeAsNRCViaUDSWorker( 0x12 );
   engine::MockEngineManager::s_settings.m_preventSingletonCreation = preventSingletonCreation;
   engine::MockEngineManager::s_settings.m_useMockSingleton         = useMockSingleton;
}

// ----------------------------------------------------------------------------

} // namespace dem_srvhdl

} // namespace dia
