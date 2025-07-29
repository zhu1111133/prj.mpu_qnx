//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <memory>

#include "dia_ConfigurationManager.h"
#include "dia_defsUds.h"
#include "dia_DemEventMemoryConfiguration.h"
#include "dia_Event.h"
#include <dia_DemEventMemoryManager.h>
#include <dia_EngineBodyUDS.h>
#include <dia_EngineManager.h>
#include <dia_EngineUds.h>
#include <dia_EngineUds.h>
#include <dia_MicroCore.h>
#include <dia_PropertyManager.h>
#include <dia_ProtoFactory.h>
#include <dia_ServiceHandlerGenericClearDiagnosticInformation.h>
#include <dia_ServiceHandlerGenericControlFaultMemory.h>
#include <dia_ServiceHandlerGenericECUReset.h>
#include <dia_ServiceHandlerGenericIdentRead.h>
#include <dia_ServiceHandlerGenericIdentWrite.h>
#include <dia_ServiceHandlerGenericReadFaultMemory.h>
#include <dia_ServiceHandlerGenericRoutineCtrl.h>
#include <dia_ServiceHandlerGenericSecurityAccess.h>
#include <dia_ServiceHandlerGenericSessionControl.h>
#include <dia_ServiceHandlerGetActiveDiagnosticSession.h>
#include <dia_ServiceHandlerResponseOnEvent.h>
#include <dia_ServiceHandlerTesterPresent.h>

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

namespace ukernel {

MicroCore* MicroCore::mpInstance { nullptr };
MicroCore* getInstanceOfMicroCore()
{
   return MicroCore::getInstance();
}

void releaseInstanceOfMicroCore()
{
   MicroCore::deleteInstance();
}

} // namespace ukernel

namespace engine {

EngineManager* EngineManager::mpInstance { nullptr };
EngineManager* getInstanceOfEngineManager()
{
   return EngineManager::getInstance();
}

void releaseInstanceOfEngineManager()
{
   EngineManager::deleteInstance();
}

EngineUds::EngineUds( const char* name, EngineServerConfiguration& config )
   : EngineServer( name, config )
{
   m_instance_p.reset( this );
}

EngineUds::~EngineUds()
{
}

tDiaResult EngineUds::postEvent( ukernel::Event* /*pEvent*/ )
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

std::unique_ptr<EngineUds> EngineUds::m_instance_p = nullptr;

void EngineUds::deleteInstance()
{
   m_instance_p.reset();
}

std::unique_ptr<EngineBodyUDS> EngineBodyUDS::m_instance_p = nullptr;

EngineBodyUDS* EngineBodyUDS::getInstance()
{
   if( !m_instance_p )
   {
      m_instance_p = std::make_unique<EngineBodyUDS>();
   }

   return m_instance_p.get();
}

void EngineBodyUDS::deleteInstance()
{
   m_instance_p.reset();
}

std::unique_ptr<EngineConfiguration> EngineConfiguration::m_instance_p = nullptr;
void EngineConfiguration::deleteInstance()
{
   m_instance_p.reset();
}

std::unique_ptr<ServiceHandlerGenericIdentRead> ServiceHandlerGenericIdentRead::m_instance_p = nullptr;
void ServiceHandlerGenericIdentRead::deleteInstance()
{
   m_instance_p.reset();
}

std::unique_ptr<ServiceHandlerGenericIdentWrite> ServiceHandlerGenericIdentWrite::m_instance_p = nullptr;
void ServiceHandlerGenericIdentWrite::deleteInstance()
{
   m_instance_p.reset();
}

std::unique_ptr<ServiceHandlerGenericSessionControl> ServiceHandlerGenericSessionControl::m_instance_p = nullptr;
void ServiceHandlerGenericSessionControl::deleteInstance()
{
   m_instance_p.reset();
}

std::unique_ptr<ServiceHandlerGetActiveDiagnosticSession> ServiceHandlerGetActiveDiagnosticSession::m_instance_p = nullptr;
void ServiceHandlerGetActiveDiagnosticSession::deleteInstance()
{
   m_instance_p.reset();
}

std::unique_ptr<ServiceHandlerTesterPresent> ServiceHandlerTesterPresent::m_instance_p = nullptr;
void ServiceHandlerTesterPresent::deleteInstance()
{
   m_instance_p.reset();
}

} // namespace engine

namespace dem {

EventMemoryManager* EventMemoryManager::mpInstance { nullptr };
EventMemoryManager* getInstanceOfEventMemoryManager()
{
   return EventMemoryManager::getInstance();
}

void releaseInstanceOfEventMemoryManager()
{
   return EventMemoryManager::deleteInstance();
}

} // namespace dem

namespace security {

std::unique_ptr<ServiceHandlerGenericSecurityAccess> ServiceHandlerGenericSecurityAccess::m_instance_p = nullptr;
void ServiceHandlerGenericSecurityAccess::deleteInstance()
{
   m_instance_p.reset();
}

} // namespace security

namespace dem_srvhdl {

std::unique_ptr<ServiceHandlerGenericClearDiagnosticInformation> ServiceHandlerGenericClearDiagnosticInformation::m_instance_p = nullptr;
void ServiceHandlerGenericClearDiagnosticInformation::deleteInstance()
{
   m_instance_p.reset();
}

std::unique_ptr<ServiceHandlerGenericControlFaultMemory> ServiceHandlerGenericControlFaultMemory::m_instance_p = nullptr;
void ServiceHandlerGenericControlFaultMemory::deleteInstance()
{
   m_instance_p.reset();
}

std::unique_ptr<ServiceHandlerGenericReadFaultMemory> ServiceHandlerGenericReadFaultMemory::m_instance_p = nullptr;
void ServiceHandlerGenericReadFaultMemory::deleteInstance()
{
   m_instance_p.reset();
}

} // namespace dem_srvhdl

namespace ecureset {

std::unique_ptr<ServiceHandlerGenericECUReset> ServiceHandlerGenericECUReset::m_instance_p = nullptr;
void ServiceHandlerGenericECUReset::deleteInstance()
{
   m_instance_p.reset();
}

} // namespace ecureset

namespace routines {

std::unique_ptr<ServiceHandlerGenericRoutineCtrl> ServiceHandlerGenericRoutineCtrl::m_instance_p = nullptr;
void ServiceHandlerGenericRoutineCtrl::deleteInstance()
{
   m_instance_p.reset();
}

} // namespace routines

namespace roe {

std::unique_ptr<ServiceHandlerResponseOnEvent> ServiceHandlerResponseOnEvent::m_instance_p = nullptr;
void ServiceHandlerResponseOnEvent::deleteInstance()
{
   m_instance_p.reset();
}

} // namespace roe

} // namespace dia

class ProtoFactory_ReleaseInstances_fixture_UT
   : public testing::Test
{
public:
   ProtoFactory_ReleaseInstances_fixture_UT()
   {
   }

   virtual void TearDown()
   {
      dia::ukernel::releaseInstanceOfHashCalculator();
      dia::props::releaseInstanceOfPropertyManager();
      dia::ukernel::releaseInstanceOfMicroCore();
      dia::engine::releaseInstanceOfEngineManager();
      dia::engine::EngineBodyUDS::deleteInstance();
      dia::engine::EngineUds::deleteInstance();
      dia::engine::EngineConfiguration::deleteInstance();
   }
};

/// Test makeAdapters functionality.
/// Expected result: return DIA_SUCCESS.
TEST_F( ProtoFactory_ReleaseInstances_fixture_UT, makeAdapters )
{
   auto pProtoFactory = std::make_shared<dia::ProtoFactory>();

   uint32_t result = pProtoFactory->makeAdapters();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

/// Test of makeConfiguration function with success.
/// Expected result: return DIA_SUCCESS.
TEST_F( ProtoFactory_ReleaseInstances_fixture_UT, makeConfigurationsSucceed )
{
   auto     pProtoFactory = std::make_shared<dia::ProtoFactory>();
   uint32_t result        = pProtoFactory->makeConfigurations();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

/// Test of makeConfiguration function with with failure.
/// Expected result: return DIA_FAILED.
TEST_F( ProtoFactory_ReleaseInstances_fixture_UT, makeConfigurationsFail )
{
   auto pProtoFactory = std::make_shared<dia::ProtoFactory>();

   dia::ukernel::ConfigurationManager::isReturnAddConfigurationParserByFalse = true;
   uint32_t result = pProtoFactory->makeConfigurations();

   dia::ukernel::ConfigurationManager::isReturnAddConfigurationParserByFalse = false;

   ASSERT_EQ( dia::DIA_FAILED, result );
}

/// Test of makePlugins.
/// Expected result: return DIA_SUCCESS.
TEST_F( ProtoFactory_ReleaseInstances_fixture_UT, makePlugins )
{
   auto     pProtoFactory = std::make_shared<dia::ProtoFactory>();
   uint32_t result        = pProtoFactory->makePlugins();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

/// Test of getFactoryMethod (and implicitly the addFactoryMethod of the constructor) with success.
/// Expected result: return nullptr for non-existing methods and an existing pointer otherwise.
TEST_F( ProtoFactory_ReleaseInstances_fixture_UT, GetFactoryMethod )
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

/// Test of makeEngines with success.
/// Expected result: return DIA_SUCCESS.
TEST_F( ProtoFactory_ReleaseInstances_fixture_UT, makeEngines )
{
   auto     pProtoFactory = std::make_shared<dia::ProtoFactory>();
   uint32_t result        = pProtoFactory->makeEngines();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

/// Test of makeProperties with success.
/// Expected result: return DIA_SUCCESS.
TEST_F( ProtoFactory_ReleaseInstances_fixture_UT, makeProperties )
{
   auto     pProtoFactory = std::make_shared<dia::ProtoFactory>();
   uint32_t result        = pProtoFactory->makeProperties();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

/// Test of makeProperties with property manager is a null pointer.
/// Expected result: return DIA_FAILED.
TEST_F( ProtoFactory_ReleaseInstances_fixture_UT, makePropertiesPropertyManagerNullPointer )
{
   auto pProtoFactory = std::make_shared<dia::ProtoFactory>();

   dia::props::PropertyManager::isReturnNullPtrForGetInstance = true;
   uint32_t result = pProtoFactory->makeProperties();

   ASSERT_EQ( dia::DIA_FAILED, result );
}

/// Test of s_contributionLoad with success.
/// Expected result: return nullptr.
TEST_F( ProtoFactory_ReleaseInstances_fixture_UT, s_contributionLoad )
{
   ASSERT_EQ( nullptr, dia::ProtoFactory::s_contributionLoad() );
}

/// Test of s_contributionRemove with success.
/// Expected result: return DIA_SUCCESS.
TEST_F( ProtoFactory_ReleaseInstances_fixture_UT, s_contributionRemove )
{
   ASSERT_EQ( dia::DIA_SUCCESS, dia::ProtoFactory::s_contributionRemove() );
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
      m_spProtoFactory                                                  = std::make_shared<dia::ProtoFactory>();
      m_spServicetableCfgItemMock                                       = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spServiceInfoCfgMock                                            = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spServiceDataCfgMock                                            = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spEventMemoryConfigurationDataMock                              = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spEventMemMock                                                  = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spEventRecordDataMock                                           = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spEventDataMock                                                 = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spTmpDebounceStrategyMock                                       = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spSnapshotMock                                                  = std::make_shared<dia::ukernel::ConfigurationItem>();
      m_spSnapshotConfiguredMock                                        = std::make_shared<dia::ukernel::ConfigurationItem>();
      dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = false;
      dia::props::PropertyManager::isReturnNullPtrForGetInstance        = false;
   }

   virtual void TearDown()
   {
      dia::engine::EngineManager::mpInstance         = nullptr;
      dia::ukernel::ConfigurationManager::mConfigmng = nullptr;

      dia::ukernel::releaseInstanceOfMicroCore();
      dia::dem::releaseInstanceOfEventMemoryManager();
      dia::engine::ServiceHandlerTesterPresent::deleteInstance();
      dia::engine::ServiceHandlerGenericIdentRead::deleteInstance();
      dia::engine::ServiceHandlerGenericIdentWrite::deleteInstance();
      dia::engine::ServiceHandlerGenericSessionControl::deleteInstance();
      dia::engine::ServiceHandlerGetActiveDiagnosticSession::deleteInstance();
      dia::security::ServiceHandlerGenericSecurityAccess::deleteInstance();
      dia::dem_srvhdl::ServiceHandlerGenericClearDiagnosticInformation::deleteInstance();
      dia::dem_srvhdl::ServiceHandlerGenericControlFaultMemory::deleteInstance();
      dia::dem_srvhdl::ServiceHandlerGenericReadFaultMemory::deleteInstance();
      dia::roe::ServiceHandlerResponseOnEvent::deleteInstance();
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

/// Test of makeServiceHandlers for session control service with success.
/// Expected result: return DIA_SUCCESS.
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

/// Test of makeServiceHandlers for ecu reset service with success.
/// Expected result: return DIA_SUCCESS.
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

/// Test of makeServiceHandlers for clear diag info service with success.
/// Expected result: return DIA_SUCCESS.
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

/// Test of makeServiceHandlers for Read DTC service with success.
/// Expected result: return DIA_SUCCESS.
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

/// Test of makeServiceHandlers for security access service with success.
/// Expected result: return DIA_SUCCESS.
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

/// Test of makeServiceHandlers for routine control service with success.
/// Expected result: return DIA_SUCCESS.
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

/// Test of makeServiceHandlers for default break case with success.
/// Expected result: return DIA_SUCCESS.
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

/// Test of makeServiceHandlers for control DTC setting service with success.
/// Expected result: return DIA_SUCCESS.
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

/// Test of makeServiceHandlers for response on with success.
/// Expected result: return DIA_SUCCESS.
TEST_F( ProtoFactory_fixture_UT, makeServiceHandlerResponseOnEvent )
{
   EXPECT_CALL( *m_upMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &ProtoFactory_fixture_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( *m_upConfigurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_spServicetableCfgItemMock ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getNumberOfChildren() ).Times( 2 ).WillOnce( Return( 1 ) ).WillOnce( Return( 1 ) );
   EXPECT_CALL( *m_spServicetableCfgItemMock, getChildren( Matcher<uint32_t>( _ ) ) ).Times( 1 ).WillOnce( Return( m_spServiceInfoCfgMock ) );
   uint8_t sid { DIA_C_U8_UDS_SID_RESPONSE_ON_EVENT };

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

/// Test of makeServiceHandlers fail with queryEngineServer.
/// Expected result: return DIA_FAILED.
TEST_F( ProtoFactory_fixture_UT, makeServiceHandlerqueryEngineServerFailed )
{
   EXPECT_CALL( *m_upMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &ProtoFactory_fixture_UT::fakeQueryEngineServerFail ) );

   uint32_t result = m_spProtoFactory->makeServiceHandlers();

   ASSERT_EQ( dia::DIA_FAILED, result );
}

/// Test of makeServiceHandlers with service table config item is null pointer.
/// Expected result: return DIA_SUCCESS.
TEST_F( ProtoFactory_fixture_UT, makeServiceHandlerServiceTableConfigItemNullptr )
{
   EXPECT_CALL( *m_upMockEngineManager, queryEngineServer( dia::engine::DIA_UID_ENGINE_CUSTOMER_UDS, An<dia::engine::EngineServer**>() ) )
   .Times( 1 )
   .WillOnce( Invoke( this, &ProtoFactory_fixture_UT::fakeQueryEngineServerSuccess ) );
   EXPECT_CALL( *m_upConfigurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( nullptr ) );

   uint32_t result = m_spProtoFactory->makeServiceHandlers();

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

/// Test of vOnEventReportProcessed with retCode of DIA_SUCCESS.
/// Expected result: display success info.
TEST( ProtoFactory_UT, vOnEventReportProcessedWithRetCodeDIA_SUCCESS )
{
   auto            pProtoFactory = std::make_shared<dia::ProtoFactory>();
   dia::tDiaResult retCode       = dia::DIA_SUCCESS;

   pProtoFactory->vOnEventReportProcessed( retCode );
   dia::ukernel::releaseInstanceOfMicroCore();
}

/// Test of vOnEventReportProcessed with retCode of DIA_FAILED.
/// Expected result: display fail info.
TEST( ProtoFactory_UT, vOnEventReportProcessedWithRetCodeDIA_FAILED )
{
   auto            pProtoFactory = std::make_shared<dia::ProtoFactory>();
   dia::tDiaResult retCode       = dia::DIA_FAILED;

   pProtoFactory->vOnEventReportProcessed( retCode );
   dia::ukernel::releaseInstanceOfMicroCore();
}

/// Test of makeEvents functionality with success.
/// Expected result: return DIA_SUCCESS.
TEST_F( ProtoFactory_fixture_UT, makeEvents )
{
   EXPECT_CALL( *m_upConfigurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( m_spServicetableCfgItemMock ) );

   uint32_t result { m_spProtoFactory->makeEvents() };

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

/// Test of makeEvents functionality in case event memory configuration item is null pointer with success.
/// Expected result: return DIA_SUCCESS.
TEST_F( ProtoFactory_fixture_UT, makeEventsEventMemoryConfigItemNullptr )
{
   EXPECT_CALL( *m_upConfigurationManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( nullptr ) );

   uint32_t result { m_spProtoFactory->makeEvents() };

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}

/// Test of makeEvents functionality in case configuration manager is null pointer with success.
/// Expected result: return DIA_E_INVALID_POINTER.
TEST_F( ProtoFactory_fixture_UT, makeEventsConfigurationManagerNullptr )
{
   dia::ukernel::ConfigurationManager::isReturnNullPtrForGetInstance = true;

   uint32_t result { m_spProtoFactory->makeEvents() };

   ASSERT_EQ( dia::DIA_E_INVALID_POINTER, result );
}

/// Test of handleEvent.
/// Expected result: return DIA_SUCCESS.
TEST( ProtoFactory_UT, handleEvent )
{
   auto                                 pProtoFactory = std::make_shared<dia::ProtoFactory>();
   std::shared_ptr<dia::ukernel::Event> pEvent        = std::make_shared<dia::ukernel::Event>( std::string{ "Test" } );
   uint32_t                             result        = pProtoFactory->handleEvent( pEvent );

   ASSERT_EQ( dia::DIA_SUCCESS, result );
}
