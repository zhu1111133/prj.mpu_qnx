//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <memory>

#include <dia_MicroCore.h>
#include <dia_EngineManager.h>
#include <dia_EngineUds.h>
#include <dia_DemEventMemoryManager.h>
#include <dia_ProtoFactory.h>
#include "dia_ConfigurationManager.h"
#include "dia_defsUds.h"
#include "dia_DemEventMemoryConfiguration.h"
#include "dia_Event.h"
#include <dia_DemSnapshotDataCollectionStrategyVRTE.h>
#include <dia_EngineUds.h>
#include <dia_EngineBodyUDS.h>


using ::testing::_;
using ::testing::An;
using ::testing::AnyNumber;
using ::testing::DoAll;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgReferee;
using namespace dia::engine::defsUds;
namespace dia {

extern std::vector<std::vector<dem::EventRecordData_v1>>               eventRecordDefinitionTable;
extern std::vector<std::shared_ptr<dem::EventMemoryConfigurationData>> eventMemoryConfig;
namespace ukernel {

MicroCore* MicroCore::mpInstance { nullptr };
MicroCore* getInstanceOfMicroCore()
{
   return MicroCore::getInstance();
}

} // namespace ukernel

namespace engine {

EngineManager* EngineManager::mpInstance { nullptr };
EngineManager* getInstanceOfEngineManager()
{
   return EngineManager::getInstance();
}

EngineUds::EngineUds( const char* name, EngineServerConfiguration& config )
   : EngineServer( name, config )
{
}

EngineUds::~EngineUds()
{
}

tDiaResult EngineUds::postEvent( ukernel::Event* /*pEvent*/ )
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

EngineBodyUDS* EngineBodyUDS::m_instance_p { nullptr };

EngineBodyUDS* EngineBodyUDS::getInstance()
{
   if( nullptr == m_instance_p )
   {
      EngineBodyUDS::m_instance_p = new EngineBodyUDS();
   }

   return EngineBodyUDS::m_instance_p;
}

} // namespace engine

namespace dem {

EventMemoryManager* EventMemoryManager::mpInstance { nullptr };
EventMemoryManager* getInstanceOfEventMemoryManager()
{
   return EventMemoryManager::getInstance();
}

SnapshotDataCollectionStrategyVRTE* getInstanceOfSnapshotDataCollectionStrategyVRTE()
{
   return SnapshotDataCollectionStrategyVRTE::getInstance();
}

SnapshotDataCollectionStrategyVRTE::~SnapshotDataCollectionStrategyVRTE()
{
}

SnapshotDataCollectionStrategyVRTE::SnapshotDataCollectionStrategyVRTE()
   : SnapshotDataCollectionStrategy( "SnapshotDataCollectionStrategyVRTE" )
{
   DIA_TR_SCOPE();
}

tDiaResult SnapshotDataCollectionStrategyVRTE::setup()
{
   return DIA_SUCCESS;
}

tDiaResult SnapshotDataCollectionStrategyVRTE::collectSnapshotData( EventRecord const&, std::list<std::shared_ptr<SnapshotDataRecord>>& )
{
   return DIA_SUCCESS;
}

} // namespace dem

} // namespace dia

///<dt>Description</dt><dd>Test makeAdapters functionality.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST( ProtoFactory_UT, makeAdapters )
{
   auto     pProtoFactory = std::make_shared<dia::ProtoFactory>();
   uint32_t result        = pProtoFactory->makeAdapters();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

///<dt>Description</dt><dd>Test makeAdapters functionality.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST( ProtoFactory_UT, makeAdapters_usecase1 )
{
   std::string const configPath;
   auto              pProtoFactory = std::make_shared<dia::ProtoFactory>( configPath );
   uint32_t          result        = pProtoFactory->makeAdapters();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

///<dt>Description</dt><dd>Test of makeConfiguration function with success.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST( ProtoFactory_UT, makeConfigurationsSucceed )
{
   auto     pProtoFactory = std::make_shared<dia::ProtoFactory>();
   uint32_t result        = pProtoFactory->makeConfigurations();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

///<dt>Description</dt><dd>Test of makeConfiguration function with with failure.</dd>
///<dt>Expected result</dt><dd>return DIA_FAILED.</dd>
TEST( ProtoFactory_UT, makeConfigurationsFail )
{
   auto pProtoFactory = std::make_shared<dia::ProtoFactory>();

   dia::ukernel::ConfigurationManager::isReturnAddConfigurationParserByFalse = true;
   uint32_t result = pProtoFactory->makeConfigurations();

   dia::ukernel::ConfigurationManager::isReturnAddConfigurationParserByFalse = false;
   ASSERT_EQ( dia::DIA_FAILED, result );
}

///<dt>Description</dt><dd>Test of makePlugins.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST( ProtoFactory_UT, makePlugins )
{
   auto     pProtoFactory = std::make_shared<dia::ProtoFactory>();
   uint32_t result        = pProtoFactory->makePlugins();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

///<dt>Description</dt><dd>Test of getFactoryMethod (and implicitly the addFactoryMethod of the constructor) with success.</dd>
///<dt>Expected result</dt><dd>return nullptr for non-existing methods and an existing pointer otherwise.</dd>
TEST( ProtoFactory_UT, GetFactoryMethod )
{
   auto pProtoFactory         = std::make_shared<dia::ProtoFactory>();
   auto existingFactoryMethod = pProtoFactory->getFactoryMethod( "makeEngines" );

   ASSERT_NE( nullptr, existingFactoryMethod );
   std::vector<std::string> emptyVec;

   ASSERT_EQ( dia::DIA_SUCCESS, existingFactoryMethod( emptyVec ) );
   existingFactoryMethod = pProtoFactory->getFactoryMethod( "makeProperties" );
   ASSERT_NE( nullptr, existingFactoryMethod );
   ASSERT_EQ( dia::DIA_SUCCESS, existingFactoryMethod( emptyVec ) );

   auto nonexistingFactoryMethod = pProtoFactory->getFactoryMethod( "MakeEngines" );

   ASSERT_EQ( nullptr, nonexistingFactoryMethod );
   nonexistingFactoryMethod = pProtoFactory->getFactoryMethod( "asdf" );
   ASSERT_EQ( nullptr, nonexistingFactoryMethod );
}

///<dt>Description</dt><dd>Test of makeEngines with success.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST( ProtoFactory_UT, makeEngines )
{
   auto     pProtoFactory = std::make_shared<dia::ProtoFactory>();
   uint32_t result        = pProtoFactory->makeEngines();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

///<dt>Description</dt><dd>Test of makeProperties with success.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST( ProtoFactory_UT, makeProperties )
{
   auto     pProtoFactory = std::make_shared<dia::ProtoFactory>();
   uint32_t result        = pProtoFactory->makeProperties();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

class ProtoFactory_fixture_UT
   : public testing::Test
{
public:
   ProtoFactory_fixture_UT()
   {
   }

   virtual void SetUp()
   {
      m_spProtoFactory                     = std::make_shared<dia::ProtoFactory>();
      m_spServicetableCfgItemMock          = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spServiceInfoCfgMock               = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spServiceDataCfgMock               = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spEventMemoryConfigurationDataMock = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spEventMemMock                     = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spEventRecordDataMock              = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spEventDataMock                    = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spTmpDebounceStrategyMock          = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spSnapshotMock                     = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spSnapshotConfiguredMock           = std::make_shared<dia::ukernel::ConfigurationItem>();
   }

   virtual void TearDown()
   {
      dia::engine::EngineManager::mpInstance         = nullptr;
      dia::ukernel::ConfigurationManager::mConfigmng = nullptr;
   }

   dia::tDiaResult fakeQueryEngineServerSuccess( dia::UID uid, dia::engine::EngineServer** engine )
   {
      (void) uid;

      *engine = &m_MockEngineServer;

      return dia::DIA_SUCCESS;
   }

   dia::tDiaResult fakeQueryEngineServerFail( dia::UID uid, dia::engine::EngineServer** engine )
   {
      (void) uid;
      *engine = &m_MockEngineServer;

      return dia::DIA_FAILED;
   }

   std::shared_ptr<dia::ProtoFactory>                  m_spProtoFactory;
   std::unique_ptr<dia::ukernel::ConfigurationManager> m_upConfigurationManager { dia::ukernel::getInstanceOfConfigurationManager() };
   std::shared_ptr<dia::ukernel::ConfigurationItem>    m_spServicetableCfgItemMock;
   std::shared_ptr<dia::ukernel::ConfigurationItem>    m_spServiceInfoCfgMock;
   std::shared_ptr<dia::ukernel::ConfigurationItem>    m_spEventMemoryConfigurationDataMock;
   std::shared_ptr<dia::ukernel::ConfigurationItem>    m_spEventRecordDataMock;
   std::shared_ptr<dia::ukernel::ConfigurationItem>    m_spEventDataMock;
   std::shared_ptr<dia::ukernel::ConfigurationItem>    m_spEventMemMock;
   std::shared_ptr<dia::ukernel::ConfigurationItem>    m_spTmpDebounceStrategyMock;
   std::shared_ptr<dia::ukernel::ConfigurationItem>    m_spSnapshotMock;
   std::shared_ptr<dia::ukernel::ConfigurationItem>    m_spSnapshotConfiguredMock;
   dia::engine::EngineUds                              m_MockEngineServer;
   std::unique_ptr<dia::engine::EngineManager>         m_upMockEngineManager { dia::engine::getInstanceOfEngineManager() };
   std::shared_ptr<dia::ukernel::ConfigurationItem>    m_spServiceDataCfgMock;
};

///<dt>Description</dt><dd>Test of makeServiceHandlers for session control service with success.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST_F( ProtoFactory_fixture_UT, makeServiceHandlerSsessionControl )
{
   EXPECT_CALL( *m_upMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &ProtoFactory_fixture_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( *m_upConfigurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_spServicetableCfgItemMock ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getNumberOfChildren() ).Times( 2 ).WillOnce( Return( 1 ) ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getChildren( Matcher<uint32_t>( _ ) ) ).Times( 1 ).WillOnce( Return( m_spServiceInfoCfgMock ) );
   uint8_t sid { DIA_C_U8_UDS_SID_SESSION_CONTROL };

   EXPECT_CALL( *m_spServiceInfoCfgMock, getAttributeByIDint8( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( SetArgReferee<1>( sid ), Return( dia::DIA_SUCCESS ) ) );

   uint32_t result = m_spProtoFactory->makeServiceHandlers();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

///<dt>Description</dt><dd>Test of makeServiceHandlers for ecu reset service with success.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST_F( ProtoFactory_fixture_UT, makeServiceHandlerEcuReset )
{
   EXPECT_CALL( *m_upMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &ProtoFactory_fixture_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( *m_upConfigurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_spServicetableCfgItemMock ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getNumberOfChildren() ).Times( 2 ).WillOnce( Return( 1 ) ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getChildren( Matcher<uint32_t>( _ ) ) ).Times( 1 ).WillOnce( Return( m_spServiceInfoCfgMock ) );
   uint8_t sid { DIA_C_U8_UDS_SID_ECU_RESET };

   EXPECT_CALL( *m_spServiceInfoCfgMock, getAttributeByIDint8( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( SetArgReferee<1>( sid ), Return( dia::DIA_SUCCESS ) ) );

   uint32_t result = m_spProtoFactory->makeServiceHandlers();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

///<dt>Description</dt><dd>Test of makeServiceHandlers for clear diag info service with success.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST_F( ProtoFactory_fixture_UT, DISABLED_makeServiceHandlerClearDiagInfo )
{
   EXPECT_CALL( *m_upMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &ProtoFactory_fixture_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( *m_upConfigurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_spServicetableCfgItemMock ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getNumberOfChildren() ).Times( 2 ).WillOnce( Return( 1 ) ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getChildren( Matcher<uint32_t>( _ ) ) ).Times( 1 ).WillOnce( Return( m_spServiceInfoCfgMock ) );
   uint8_t sid { DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO };

   EXPECT_CALL( *m_spServiceInfoCfgMock, getAttributeByIDint8( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( SetArgReferee<1>( sid ), Return( dia::DIA_SUCCESS ) ) );

   uint32_t result = m_spProtoFactory->makeServiceHandlers();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

///<dt>Description</dt><dd>Test of makeServiceHandlers for Read DTC service with success.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST_F( ProtoFactory_fixture_UT, DISABLED_makeServiceHandlerReadDTC )
{
   EXPECT_CALL( *m_upMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &ProtoFactory_fixture_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( *m_upConfigurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_spServicetableCfgItemMock ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getNumberOfChildren() ).Times( 2 ).WillOnce( Return( 1 ) ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getChildren( Matcher<uint32_t>( _ ) ) ).Times( 1 ).WillOnce( Return( m_spServiceInfoCfgMock ) );
   uint8_t sid { DIA_C_U8_UDS_SID_READ_DTC_INFO };

   EXPECT_CALL( *m_spServiceInfoCfgMock, getAttributeByIDint8( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( SetArgReferee<1>( sid ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *m_spServiceInfoCfgMock, getNumberOfChildren() ).Times( 2 ).WillOnce( Return( 1 ) ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *m_spServiceInfoCfgMock, getChildren( Matcher<uint32_t>( _ ) ) ).Times( 1 ).WillOnce( Return( m_spServiceDataCfgMock ) );
   uint16_t subFuncId { 0 };

   EXPECT_CALL( *m_spServiceDataCfgMock, getAttributeByIDint16( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( SetArgReferee<1>( subFuncId ), Return( dia::DIA_SUCCESS ) ) );

   uint32_t result = m_spProtoFactory->makeServiceHandlers();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

///<dt>Description</dt><dd>Test of makeServiceHandlers for security access service with success.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST_F( ProtoFactory_fixture_UT, makeServiceHandlerSecurityAccess )
{
   EXPECT_CALL( *m_upMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &ProtoFactory_fixture_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( *m_upConfigurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_spServicetableCfgItemMock ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getNumberOfChildren() ).Times( 2 ).WillOnce( Return( 1 ) ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getChildren( Matcher<uint32_t>( _ ) ) ).Times( 1 ).WillOnce( Return( m_spServiceInfoCfgMock ) );
   uint8_t sid { DIA_C_U8_UDS_SID_SECURITY_ACCESS };

   EXPECT_CALL( *m_spServiceInfoCfgMock, getAttributeByIDint8( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( SetArgReferee<1>( sid ), Return( dia::DIA_SUCCESS ) ) );

   uint32_t result = m_spProtoFactory->makeServiceHandlers();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

///<dt>Description</dt><dd>Test of makeServiceHandlers for routine control service with success.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST_F( ProtoFactory_fixture_UT, makeServiceHandlerRoutineControl )
{
   EXPECT_CALL( *m_upMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &ProtoFactory_fixture_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( *m_upConfigurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_spServicetableCfgItemMock ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getNumberOfChildren() ).Times( 2 ).WillOnce( Return( 1 ) ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getChildren( Matcher<uint32_t>( _ ) ) ).Times( 1 ).WillOnce( Return( m_spServiceInfoCfgMock ) );
   uint8_t sid { DIA_C_U8_UDS_SID_ROUTINE_CONTROL };

   EXPECT_CALL( *m_spServiceInfoCfgMock, getAttributeByIDint8( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( SetArgReferee<1>( sid ), Return( dia::DIA_SUCCESS ) ) );

   uint32_t result = m_spProtoFactory->makeServiceHandlers();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

///<dt>Description</dt><dd>Test of makeServiceHandlers for default break case with success.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST_F( ProtoFactory_fixture_UT, makeServiceHandlerDefaultCase )
{
   EXPECT_CALL( *m_upMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &ProtoFactory_fixture_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( *m_upConfigurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_spServicetableCfgItemMock ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getNumberOfChildren() ).Times( 2 ).WillOnce( Return( 1 ) ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getChildren( Matcher<uint32_t>( _ ) ) ).Times( 1 ).WillOnce( Return( m_spServiceInfoCfgMock ) );
   uint8_t sid { DIA_C_U8_UDS_SID_INVALID };

   EXPECT_CALL( *m_spServiceInfoCfgMock, getAttributeByIDint8( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( SetArgReferee<1>( sid ), Return( dia::DIA_SUCCESS ) ) );

   uint32_t result = m_spProtoFactory->makeServiceHandlers();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

///<dt>Description</dt><dd>Test of makeServiceHandlers for control DTC setting service with success.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST_F( ProtoFactory_fixture_UT, DISABLED_makeServiceHandlerControlDTCSetting )
{
   EXPECT_CALL( *m_upMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &ProtoFactory_fixture_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( *m_upConfigurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_spServicetableCfgItemMock ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getNumberOfChildren() ).Times( 2 ).WillOnce( Return( 1 ) ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getChildren( Matcher<uint32_t>( _ ) ) ).Times( 1 ).WillOnce( Return( m_spServiceInfoCfgMock ) );
   uint8_t sid { DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING };

   EXPECT_CALL( *m_spServiceInfoCfgMock, getAttributeByIDint8( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( SetArgReferee<1>( sid ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *m_spServiceInfoCfgMock, getNumberOfChildren() ).Times( 2 ).WillOnce( Return( 1 ) ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *m_spServiceInfoCfgMock, getChildren( Matcher<uint32_t>( _ ) ) ).Times( 1 ).WillOnce( Return( m_spServiceDataCfgMock ) );
   uint16_t subFuncId { 0 };

   EXPECT_CALL( *m_spServiceDataCfgMock, getAttributeByIDint16( _, _ ) )
   .Times( 1 )
   .WillOnce( DoAll( SetArgReferee<1>( subFuncId ), Return( dia::DIA_SUCCESS ) ) );

   uint32_t result = m_spProtoFactory->makeServiceHandlers();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

///<dt>Description</dt><dd>Test of makeServiceHandlers fail with queryEngineServer.</dd>
///<dt>Expected result</dt><dd>return DIA_FAILED.</dd>
TEST_F( ProtoFactory_fixture_UT, makeServiceHandlerqueryEngineServerFailed )
{
   EXPECT_CALL( *m_upMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &ProtoFactory_fixture_UT::fakeQueryEngineServerFail ) );

   uint32_t result = m_spProtoFactory->makeServiceHandlers();

   ASSERT_EQ( dia::DIA_FAILED, result );
}

///<dt>Description</dt><dd>Test of vOnEventReportProcessed with retCode of DIA_SUCCESS.</dd>
///<dt>Expected result</dt><dd>display success info.</dd>
TEST( ProtoFactory_UT, vOnEventReportProcessedWithRetCodeDIA_SUCCESS )
{
   auto            pProtoFactory = std::make_shared<dia::ProtoFactory>();
   dia::tDiaResult retCode       = dia::DIA_SUCCESS;

   pProtoFactory->vOnEventReportProcessed( retCode );
}

///<dt>Description</dt><dd>Test of vOnEventReportProcessed with retCode of DIA_FAILED.</dd>
///<dt>Expected result</dt><dd>display fail info.</dd>
TEST( ProtoFactory_UT, vOnEventReportProcessedWithRetCodeDIA_FAILED )
{
   auto            pProtoFactory = std::make_shared<dia::ProtoFactory>();
   dia::tDiaResult retCode       = dia::DIA_FAILED;

   pProtoFactory->vOnEventReportProcessed( retCode );
}

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Test of makeEvents functionality with success.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST_F( ProtoFactory_fixture_UT, makeEvents )
{
   // TODO: Create test case

   uint32_t result { m_spProtoFactory->makeEvents() };

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

// ----------------------------------------------------------------------------

///<dt>Description</dt><dd>Test of handleEvent.</dd>
///<dt>Expected result</dt><dd>return DIA_SUCCESS.</dd>
TEST( ProtoFactory_UT, handleEvent )
{
   auto                                 pProtoFactory = std::make_shared<dia::ProtoFactory>();
   std::shared_ptr<dia::ukernel::Event> pEvent        = std::make_shared<dia::ukernel::Event>( std::string{ "Test" } );
   uint32_t                             result        = pProtoFactory->handleEvent( pEvent );

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}
