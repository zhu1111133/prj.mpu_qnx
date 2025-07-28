/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "dia_MockDemEngine.h"
#include "dia_MockDemEngineManager.h"
#include "dia_MockDemEventMemory.h"
#include "dia_MockDemEventMemoryConfiguration.h"
#include "dia_MockDemEventMemoryManager.h"
#include <dia_MockPropertyManager.h>
#include "dia_MockPersistenceManager.h"

#include "dia_DemEngine.h"
#include "dia_InterfaceManager.h"
#include "dia_IDemListener.h"
#include <dia_utilities.h>

#include <vector>

using namespace ::testing;

namespace dia {

namespace dem {

class UTDemEngine
   : public ::testing::Test,
     public IDemListenerImpl
{
public:
   using MockEventMemoryItem = std::shared_ptr<MockDemEventMemory>;

   // mock methods
   MOCK_METHOD1( vProcessRequest, void ( const std::vector<tArgsType>& vecArgs ) );
   MOCK_METHOD0( vOnClearResult, void() );
   MOCK_METHOD1( vOnClearError, void ( tDiaResult errCode ) );

   //! Error response
   MOCK_METHOD1( vOnError, void ( tDiaResult const& errCode ) );
   //! response on reading a given FDC counter using  DTC
   MOCK_METHOD2( vOnGetFDCByDTCResult, void ( uint32_t const, int8_t & ) );
   //! response on reading a given FDC counter using  ITC
   MOCK_METHOD2( vOnGetFDCByITCResult, void ( uint32_t const, int8_t & ) );

   //! response on reading a the status of a requested DTC
   MOCK_METHOD3( vOnGetStatusByDTCResult, void ( uint16_t const, uint32_t const, uint8_t const& ) );
   //! response on reading a the status of a requested TC
   MOCK_METHOD2( vOnGetStatusByITCResult, void ( uint32_t const, uint8_t const& ) );
   //! response on getting no of DTC using status mask
   MOCK_METHOD2( vOnGetNumberOfDTCByStatusMaskResult, void ( uint8_t const, uint32_t const ) );
   //! response on getting snapshot data by DTC
   MOCK_METHOD4( vOnGetSnapShotDataByDTCNumberResult, void ( uint16_t const, uint32_t const, uint8_t const, std::vector<std::shared_ptr<dem::SnapshotDataRecord>> const& ) );

   void UnsetInterfaceNotifier()
   {
      std::unique_ptr<IDemNotifier> pNotifier { std::make_unique<IDemNotifier>() };

      ukernel::getInstanceOfInterfaceManager()->unsetInterfaceNotifier<IDemListener, IDemNotifier>( pNotifier.get() );

      IDemListener* testListener_p { nullptr };

      ukernel::queryListener<IDemListener>( &testListener_p );
      ASSERT_EQ( nullptr, testListener_p );
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<MockDemEngine>       m_mockDemEngine_sp { nullptr };
   EventMemoryManager*                  m_demEventMemoryManager_p { nullptr };
   props::MockPropertyManager*          m_propertyManager_p { nullptr };
   persistence::MockPersistenceManager* m_mockPersistenceManager_p { nullptr };
   MockDemEngineManager*                m_mockDemEngineManager_p { nullptr };

   // holds Test Data for Memory Configuration
   MockMemoryData      m_MemoryData;
   MockEventMemoryItem m_MockEventMemories[2];
};

// ----------------------------------------------------------------------------

tDiaResult fakePropertyUTClearDTCLimitation( uint32_t /*f_propId*/, props::tPropBackendU8& f_propValue_r )
{
   f_propValue_r = 0x1U; /* Clear DTC limitation enabled*/

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------

void UTDemEngine::SetUp()
{
   m_mockDemEngineManager_p = new MockDemEngineManager();
   m_mockDemEngine_sp       = { std::make_shared<MockDemEngine>( "MockDemEngine", m_mockDemEngineManager_p ) };
   ASSERT_NE( nullptr, m_mockDemEngine_sp );

   if( !FeatureToggle::FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG )
   {
      m_propertyManager_p = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();
      EXPECT_CALL( *m_propertyManager_p, getProperty( dia::props::DIA_PROP_CLEAR_DTC_LIMITATION, An<props::tPropBackendU8&>() ) ).WillOnce( Invoke( fakePropertyUTClearDTCLimitation ) );
   }

   MockDemEventMemoryManager::useMockSingleton = true;
   m_demEventMemoryManager_p                   = UTgetInstanceOfEventMemoryManager();
   ASSERT_NE( nullptr, m_demEventMemoryManager_p );

   //Create and configure memory 0
   auto memoryConfig = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[0] );

   m_MockEventMemories[0] = std::move( std::make_shared<MockDemEventMemory>( std::move( memoryConfig ) ) );
   EXPECT_EQ( DIA_SUCCESS, m_MockEventMemories[0]->mockAddEventRecords() );

   //Create and configure memory 1
   memoryConfig           = std::make_unique<MockDemEventMemoryConfiguration>( m_MemoryData.m_MockEventMemoryConfigs[5] );
   m_MockEventMemories[1] = std::move( std::make_shared<MockDemEventMemory>( std::move( memoryConfig ) ) );
   EXPECT_EQ( DIA_SUCCESS, m_MockEventMemories[1]->mockAddEventRecords() );

   // enable and create PersistenceManager mocking
   persistence::MockPersistenceManager::useMockSingleton = true;
   m_mockPersistenceManager_p                            = { static_cast<persistence::MockPersistenceManager*>( persistence::getInstanceOfPersistenceManager() ) };
   ASSERT_NE( nullptr, m_mockPersistenceManager_p );
}

// ----------------------------------------------------------------------------

void UTDemEngine::TearDown()
{
   m_mockDemEngine_sp->DemEngine::tearDown();
   m_mockDemEngine_sp = nullptr;

   if( !FeatureToggle::FEATURE_DEM_EVENT_MEMORY_MANAGER_READ_CLEAR_DTC_LIMITATION_FROM_CONFIG )
   {
      props::releaseInstanceOfPropertyManager();
      m_propertyManager_p = nullptr;
   }

   UTreleaseInstanceOfEventMemoryManager();
   m_demEventMemoryManager_p                   = nullptr;
   MockDemEventMemoryManager::useMockSingleton = false;

   // destroy and disable PersistenceManager mocking
   persistence::releaseInstanceOfPersistenceManager();
   m_mockPersistenceManager_p                            = nullptr;
   persistence::MockPersistenceManager::useMockSingleton = false;

   delete m_mockDemEngineManager_p;
   m_mockDemEngineManager_p = nullptr;
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEngine, demEngineSetup )
{
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::setup() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEngine, demEngineSetup_SetupIsRunning )
{
   //SetupIsRunning flag is set to true
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::setup() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEngine, pluginStartControl )
{
   std::vector<tArgsType> args;

   ukernel::utils::sleep_ms( 500U );
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEngine, handleClearDTC_ClearError )
{
   std::vector<tArgsType> args;

   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   EXPECT_CALL( *this, vOnClearError( DIA_E_OUT_OF_RANGE ) );
   std::vector<uint16_t> memIDs { 1U };

   m_mockDemEngine_sp->mock_callhandlerDTC( memIDs, 0xFFU ); //Invalid DTC Mask
   ukernel::utils::sleep_ms( 500U );                         // 500ms
   ukernel::unsetInterfaceListener<IDemListener>( this );
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEngine, handleClearDTCWithThreeEntries_ClearError )
{
   std::vector<tArgsType> args;

   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   dem::getInstanceOfEventMemoryManager()->setClearDTCLimitation( false ); // to test that processClearRequest goes into other branch

   // with m_ClearDTCLimitation == false, the method returns DIA_E_OUT_OF_RANGE
   EXPECT_CALL( *this, vOnClearError( DIA_E_OUT_OF_RANGE ) );
   std::vector<uint16_t> memIDs { 0U, 1U, 2U };

   m_mockDemEngine_sp->mock_callhandlerDTC( memIDs, 0xFFU ); //Invalid DTC Mask
   ukernel::utils::sleep_ms( 500U );                         // 500ms
   ukernel::unsetInterfaceListener<IDemListener>( this );
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );

   // set m_ClearDTCLimitation to true again, to not influence other test cases
   dem::getInstanceOfEventMemoryManager()->setClearDTCLimitation( true );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEngine, handleClearDTCNoEntries_ClearError )
{
   std::vector<tArgsType> args;

   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   // This function is not called since there is nothing to be done with empty memIDs: EXPECT_CALL(*this, vOnClearError(DIA_E_OUT_OF_RANGE));
   std::vector<uint16_t> memIDs;

   m_mockDemEngine_sp->mock_callhandlerDTC( memIDs, 0xFFU ); //Invalid DTC Mask
   ukernel::utils::sleep_ms( 500U );                         // 500ms
   ukernel::unsetInterfaceListener<IDemListener>( this );
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEngine, handleClearDTC_ClearSuccess )
{
   const uint32_t                      DTCMask { DEM_CLEAR_ALL_DTC };
   MockDemEventMemoryManager*          mockEventMemoryManager_p { static_cast<MockDemEventMemoryManager*>( m_demEventMemoryManager_p ) };
   std::shared_ptr<MockDemEventMemory> mockEventMemory_sp { m_MockEventMemories[0] };
   std::vector<uint16_t>               memIDs { mockEventMemory_sp->getMemoryID() };

   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   EXPECT_EQ( DIA_FAILED, mockEventMemoryManager_p->addEventMemory( nullptr ) );
   EXPECT_EQ( DIA_SUCCESS, mockEventMemoryManager_p->addEventMemory( mockEventMemory_sp ) );

   EXPECT_CALL( *this, vOnClearResult() );
   EXPECT_CALL( *m_mockPersistenceManager_p, save( _, _, _ ) ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *mockEventMemoryManager_p, queryPluginByKey( _, _ ) )
   .WillRepeatedly(
      DoAll( SetArgReferee<1>( mockEventMemory_sp ), Return( DIA_SUCCESS ) )
      );

   m_mockDemEngine_sp->mock_callhandlerDTC( memIDs, DTCMask );

   ukernel::unsetInterfaceListener<IDemListener>( this );
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEngine, handleClearDTC_PersistDataByMemoryId_Fail )
{
   const uint32_t                      DTCMask { DEM_CLEAR_ALL_DTC };
   MockDemEventMemoryManager*          mockEventMemoryManager_p { static_cast<MockDemEventMemoryManager*>( m_demEventMemoryManager_p ) };
   std::shared_ptr<MockDemEventMemory> mockEventMemory_sp { m_MockEventMemories[0] };
   std::vector<uint16_t>               memIDs { mockEventMemory_sp->getMemoryID() };

   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   EXPECT_EQ( DIA_SUCCESS, mockEventMemoryManager_p->addEventMemory( mockEventMemory_sp ) );

   EXPECT_CALL( *this, vOnClearError( _ ) );
   EXPECT_CALL( *m_mockPersistenceManager_p, save( _, _, _ ) ).WillOnce( Return( DIA_FAILED ) );

   EXPECT_CALL( *mockEventMemoryManager_p, queryPluginByKey( _, _ ) )
   .WillRepeatedly(
      DoAll( SetArgReferee<1>( mockEventMemory_sp ), Return( DIA_SUCCESS ) )
      );

   m_mockDemEngine_sp->mock_callhandlerDTC( memIDs, DTCMask );

   ukernel::unsetInterfaceListener<IDemListener>( this );
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEngine, handleClearDTC_queryListener_Fail )
{
   const uint32_t                      DTCMask { DEM_CLEAR_ALL_DTC };
   MockDemEventMemoryManager*          mockEventMemoryManager_p { static_cast<MockDemEventMemoryManager*>( m_demEventMemoryManager_p ) };
   std::shared_ptr<MockDemEventMemory> mockEventMemory_sp { m_MockEventMemories[0] };
   std::vector<uint16_t>               memIDs { mockEventMemory_sp->getMemoryID() };

   UnsetInterfaceNotifier();

   EXPECT_EQ( DIA_SUCCESS, mockEventMemoryManager_p->addEventMemory( mockEventMemory_sp ) );

   EXPECT_CALL( *this, vOnClearResult() ).Times( 0 );
   EXPECT_CALL( *this, vOnClearError( _ ) ).Times( 0 );
   EXPECT_CALL( *m_mockPersistenceManager_p, save( _, _, _ ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockEventMemory_sp, clear( _ ) ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_CALL( *mockEventMemoryManager_p, queryPluginByKey( _, _ ) )
   .WillRepeatedly(
      DoAll( SetArgReferee<1>( mockEventMemory_sp ), Return( DIA_SUCCESS ) )
      );

   m_mockDemEngine_sp->mock_callhandlerDTC( memIDs, DTCMask );

   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
   Mock::AllowLeak( mockEventMemory_sp.get() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEngine, handleClearDTCTwoEntries_TwoDifferentReturnValues )
{
   const uint32_t                      DTCMask { DEM_CLEAR_ALL_DTC };
   MockDemEventMemoryManager*          mockEventMemoryManager_p { static_cast<MockDemEventMemoryManager*>( m_demEventMemoryManager_p ) };
   std::shared_ptr<MockDemEventMemory> mockEventMemory1 { m_MockEventMemories[0] };
   std::shared_ptr<MockDemEventMemory> mockEventMemory2 { m_MockEventMemories[1] };
   std::vector<uint16_t>               memIDs { mockEventMemory1->getMemoryID(), mockEventMemory2->getMemoryID() };

   ukernel::assignNotifier<IDemListener, IDemNotifier>();
   ukernel::setInterfaceListener<IDemListener>( this );

   EXPECT_EQ( DIA_SUCCESS, mockEventMemoryManager_p->addEventMemory( mockEventMemory1 ) );
   EXPECT_EQ( DIA_SUCCESS, mockEventMemoryManager_p->addEventMemory( mockEventMemory2 ) );

   EXPECT_CALL( *mockEventMemory1.get(), clear( _ ) ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_CALL( *mockEventMemory2.get(), clear( _ ) ).WillOnce( Return( DIA_E_OUT_OF_RANGE ) );

   EXPECT_CALL( *this, vOnClearError( DIA_FAILED ) );

   EXPECT_CALL( *mockEventMemoryManager_p, queryPluginByKey( _, _ ) )
   .WillOnce(
      DoAll( SetArgReferee<1>( mockEventMemory1 ), Return( DIA_SUCCESS ) ) )
   .WillOnce(
      DoAll( SetArgReferee<1>( mockEventMemory2 ), Return( DIA_SUCCESS ) )
      );

   m_mockDemEngine_sp->mock_callhandlerDTC( memIDs, DTCMask );

   ukernel::unsetInterfaceListener<IDemListener>( this );
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );

   Mock::AllowLeak( mockEventMemory1.get() );
   Mock::AllowLeak( mockEventMemory2.get() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTDemEngine, postEvent_InvalidPtr )
{
   ASSERT_EQ( DIA_E_ERROR, m_mockDemEngine_sp->mock_postEvent( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Get the status using DTC
///
/// Expected result:
///    Should call the listener function vOnGetStatusByDTCResult after processGetStatusByDTC
TEST_F( UTDemEngine, handleGetStatusByDTC )
{
   uint32_t dtc   = 0x300012U;
   uint8_t  memID = 0x01U;

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetStatusByDTC( An<uint16_t>(), An<uint32_t>(), An<uint8_t&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *this, vOnGetStatusByDTCResult( memID, dtc, An<uint8_t const&>() ) ).Times( 1 );

   m_mockDemEngine_sp->mock_handleGetStatusByDTC( memID, dtc );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Get the status using ITC
///
/// Expected result:
///    Should call the listener function vOnGetStatusByDTCResult after processGetStatusByITC
TEST_F( UTDemEngine, handleGetStatusByITC )
{
   uint32_t itc   = 0x00000003U;
   uint8_t  memID = 0x01U;

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetStatusByITC( An<uint16_t>(), An<uint32_t>(), An<uint8_t&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *this, vOnGetStatusByITCResult( itc, An<uint8_t const&>() ) ).Times( 1 );

   m_mockDemEngine_sp->mock_handleGetStatusByITC( memID, itc );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Get the Number of DTC by status mask
///
/// Expected result:
///    Should call the listener function vOnGetNumberOfDTCByStatusMaskResult after processGetNumberOfDTCByStatusMask
TEST_F( UTDemEngine, handleGetNumberOfDTCByStatusMask )
{
   uint8_t statusMask { 0x50U }; //Check for no of DTCs with initial Status value
   uint8_t memID { 0x01U };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetNumberOfDTCByStatusMask( An<uint16_t>(), An<uint8_t>(), An<uint32_t&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *this, vOnGetNumberOfDTCByStatusMaskResult( statusMask, An<uint32_t>() ) ).Times( 1 );

   m_mockDemEngine_sp->mock_handleGetNumberOfDTCByStatusMask( memID, statusMask );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

TEST_F( UTDemEngine, test_handleGetNumberOfDTCByStatusMask_memoryManager_nullptr )
{
   UTreleaseInstanceOfEventMemoryManager();
   MockDemEventMemoryManager::preventSingletonCreation = true;

   uint8_t statusMask { 0x50U }; //Check for no of DTCs with initial Status value
   uint8_t memID { 0x01U };

   EXPECT_CALL( *this, vOnGetNumberOfDTCByStatusMaskResult( statusMask, An<uint32_t>() ) ).Times( 0 );

   m_mockDemEngine_sp->call_handleGetNumberOfDTCByStatusMask( memID, statusMask );

   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );

   MockDemEventMemoryManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------

/// Description:
///    Get the Number of DTC by status mask with invalid listeners
///
/// Expected result:
///    After processGetNumberOfDTCByStatusMask no listeners available
TEST_F( UTDemEngine, handleGetNumberOfDTCByStatusMask_InvalidListeners )
{
   uint8_t statusMask { 0x50U }; //Check for no of DTCs with initial Status value
   uint8_t memID { 0x01U };

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetNumberOfDTCByStatusMask( An<uint16_t>(), An<uint8_t>(), An<uint32_t&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   UnsetInterfaceNotifier();

   m_mockDemEngine_sp->call_handleGetNumberOfDTCByStatusMask( memID, statusMask );

   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

/// Description:
///    Get the Number of DTC by status mask with valid listeners
///
/// Expected result:
///    vOnGetNumberOfDTCByStatusMaskResult is called
TEST_F( UTDemEngine, handleGetNumberOfDTCByStatusMask_ValidListeners )
{
   uint8_t statusMask { 0x50U }; //Check for no of DTCs with initial Status value
   uint8_t memID { 0x01U };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetNumberOfDTCByStatusMask( An<uint16_t>(), An<uint8_t>(), An<uint32_t&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *this, vOnGetNumberOfDTCByStatusMaskResult( _, _ ) ).Times( 1 );

   m_mockDemEngine_sp->call_handleGetNumberOfDTCByStatusMask( memID, statusMask );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Get the Number of DTC by status mask with processGetNumberOfDTCByStatusMask returning DIA_FAILED
///
/// Expected result:
///    processGetNumberOfDTCByStatusMask returns DIA_FAILED , return NRC to listener
TEST_F( UTDemEngine, handleGetNumberOfDTCByStatusMask_FailCase )
{
   uint8_t statusMask { 0x50U }; //Check for no of DTCs with initial Status value
   uint8_t memID { 0x01U };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetNumberOfDTCByStatusMask( An<uint16_t>(), An<uint8_t>(), An<uint32_t&>() ) ).WillRepeatedly( testing::Return( DIA_FAILED ) );
   EXPECT_CALL( *this, vOnError( An<tDiaResult const&>() ) ).Times( 1 );

   m_mockDemEngine_sp->call_handleGetNumberOfDTCByStatusMask( memID, statusMask );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Get the Number of DTC by status mask with invalid listeners and failed case
///
/// Expected result:
///    After processGetNumberOfDTCByStatusMask returns failed no listeners available
TEST_F( UTDemEngine, handleGetNumberOfDTCByStatusMask_FailCaseInvalidListeners )
{
   uint8_t statusMask { 0x50U }; //Check for no of DTCs with initial Status value
   uint8_t memID { 0x01U };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetNumberOfDTCByStatusMask( An<uint16_t>(), An<uint8_t>(), An<uint32_t&>() ) ).WillRepeatedly( testing::Return( DIA_FAILED ) );

   UnsetInterfaceNotifier();

   m_mockDemEngine_sp->call_handleGetNumberOfDTCByStatusMask( memID, statusMask );

   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

// ----------------------------------------------------------------------------

/// Description:
///    Get SnapshotData By DTC number
///
/// Expected result:
///    Should call the listener function vOnGetSnapShotDataByDTCNumberResult after processGetSnapShotDataByDTCNumber
TEST_F( UTDemEngine, handleGetSnapShotDataByDTCNumber )
{
   uint8_t  memID { 0x01U };
   uint32_t dtc { 0x300012U };
   uint8_t  DTCSnapshotRecordNumber { 1U };

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetSnapShotDataByDTCNumber( An<uint16_t>(), An<uint32_t>(), An<uint8_t>(), An<std::vector<std::shared_ptr<SnapshotDataRecord>>&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *this, vOnGetSnapShotDataByDTCNumberResult( memID, dtc, An<uint8_t>(), An<std::vector<std::shared_ptr<dem::SnapshotDataRecord>> const&>() ) ).Times( 1 );

   m_mockDemEngine_sp->mock_handleGetSnapShotDataByDTCNumber( memID, dtc, DTCSnapshotRecordNumber );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEngine, handleGetFDCByDTC )
{
   uint32_t dtc = 0x300012;

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetFDCByDTC( An<uint32_t>(), An<int8_t&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *this, vOnGetFDCByDTCResult( dtc, An<int8_t&>() ) ).Times( 1 );

   m_mockDemEngine_sp->mock_handleGetFDCByDTC( dtc );

//Add a sleep when reading the event records takes time
//   ukernel::utils::sleep_ms(1000U);
   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEngine, handleGetFDCByITC )
{
   uint32_t itc = 0x00000003;

   EXPECT_EQ( DIA_SUCCESS, ( ukernel::assignNotifier<IDemListener, IDemNotifier>() ) );
   EXPECT_EQ( DIA_SUCCESS, ukernel::setInterfaceListener<IDemListener>( this ) );

   EXPECT_CALL( *( (MockDemEventMemoryManager*) m_demEventMemoryManager_p ), processGetFDCByITC( An<uint32_t>(), An<int8_t&>() ) ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *this, vOnGetFDCByITCResult( itc, An<int8_t&>() ) ).Times( 1 );

   m_mockDemEngine_sp->mock_handleGetFDCByITC( itc );

   EXPECT_EQ( DIA_SUCCESS, ukernel::unsetInterfaceListener<IDemListener>( this ) );
   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

// ----------------------------------------------------------------------------

TEST_F( UTDemEngine, schedulePersistEventMemory )
{
   std::vector<uint16_t> const memIds { 1U };

   m_mockDemEngine_sp->mock_callprocessPersistEventMemory( memIds );

   ASSERT_EQ( DIA_SUCCESS, m_mockDemEngine_sp->DemEngine::tearDown() );
}

} // namespace dem

} // namespace dia
