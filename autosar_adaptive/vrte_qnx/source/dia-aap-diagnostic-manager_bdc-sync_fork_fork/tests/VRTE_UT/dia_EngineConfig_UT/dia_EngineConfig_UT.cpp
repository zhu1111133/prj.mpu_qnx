//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <memory>
#include <dia_EngineConfig.h>
#include "dia_EngineServerConfiguration.h"
#include "mocks/dia_ConfigurationManager.h"
#include "mocks/dia_PropertyManager.h"

using ::testing::_;
using ::testing::DoAll;
using ::testing::Matcher;
using ::testing::Return;
using ::testing::SetArgReferee;

constexpr uint32_t DIA_UID_SECURITY_LEVEL_NOT_ACTIVE = 0x7A210DACU;
constexpr uint8_t  DIA_C_U8_RUNLEVEL_1               = 0x01U;

extern std::vector<dia::engine::EngineServerConfiguration::ServiceInfo>     serviceInfoInternalRep;
extern std::vector<dia::engine::EngineServerConfiguration::ServiceDataItem> serviceDataInfoInternalRep;

class dia_EngineConfig_UT
   : public testing::Test
{
public:
   virtual ~dia_EngineConfig_UT()
   {
   }

   dia::ukernel::ConfigurationManagerMock           configurationManagerMock;
   dia::props::PropertyManagerMock                  propertyManagerMock;
   dia::ukernel::ConfigurationManager               configManager;
   dia::props::PropertyManager                      propertyManager;
   std::shared_ptr<dia::ukernel::ConfigurationItem> pConfigItem;

protected:
   virtual void SetUp()
   {
      pConfigItem = std::make_shared<dia::ukernel::ConfigurationItem>();
   }

   virtual void TearDown()
   {
   }
};

/// Test loadConfiguration_ConfigManagerNullPtr functionality.
/// Verify that the call is discarded on loadconfiguration when configmanager nullptr.
TEST_F( dia_EngineConfig_UT, loadConfiguration_ConfigManagerNullPtr )
{
   EXPECT_CALL( configurationManagerMock, getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( configManager, queryConfigurationItem( _ ) ).Times( 0 );
   dia_EngineConfig engineConfig;
}

/// Test loadConfiguration_serviceInfoConfigNullptr functionality.
/// Verify that the call is discarded on loadconfiguration when serviceinfo config nullptr.
TEST_F( dia_EngineConfig_UT, loadConfiguration_serviceInfoConfigNullptr )
{
   EXPECT_CALL( configurationManagerMock, getInstanceOfConfigurationManager() ).Times( 3 ).WillOnce( Return( &configManager ) ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( configManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( pConfigItem ) );
   EXPECT_CALL( *pConfigItem, getNumberOfChildren() ).Times( 2 ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *pConfigItem, getChildren( _ ) ).Times( 1 ).WillOnce( Return( nullptr ) );
   dia_EngineConfig engineConfig;
}


/// Test loadConfiguration_serviceDataConfigNullptr functionality.
/// Verify that the call is discarded on loadconfiguration when servicedata config nullptr.
TEST_F( dia_EngineConfig_UT, loadConfiguration_serviceDataConfigNullptr )
{
   std::shared_ptr<dia::ukernel::ConfigurationItem> pConfigItem1 = std::make_shared<dia::ukernel::ConfigurationItem>();

   EXPECT_CALL( configurationManagerMock, getInstanceOfConfigurationManager() ).Times( 3 ).WillOnce( Return( &configManager ) ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( configManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( pConfigItem ) );
   EXPECT_CALL( *pConfigItem, getNumberOfChildren() ).Times( 2 ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *pConfigItem, getChildren( _ ) ).Times( 1 ).WillOnce( Return( pConfigItem1 ) );
   EXPECT_CALL( *pConfigItem1, getNumberOfChildren() ).Times( 2 ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *pConfigItem1, getChildren( _ ) ).Times( 1 ).WillOnce( Return( nullptr ) );
   uint8_t sid = 0x22U;

   EXPECT_CALL( *pConfigItem1, getAttributeByID( _, Matcher<uint8_t&>( _ ) ) ).Times( 1 )
   .WillOnce( DoAll( SetArgReferee<1>( sid ), Return( dia::DIA_SUCCESS ) ) );

   dia_EngineConfig engineConfig;
}


/// Test loadConfiguration_readMapFailed functionality.
/// Verify that the call for loadconfiguration when loadConfiguration_readMapFailed.
TEST_F( dia_EngineConfig_UT, loadConfiguration_readMapFailed )
{
   uint8_t                                           sid             = 0x22U;
   uint16_t                                          subFuncId       = 0xF109;
   uint8_t                                           runLevel        = DIA_C_U8_RUNLEVEL_1;
   uint16_t                                          didLen          = 0x01;
   std::vector<uint8_t>                              allowedSessions = { 0x01, 0x02, 0x03, 0x04, 0x05 };
   std::vector<uint32_t>                             reqSecaLvls { DIA_UID_SECURITY_LEVEL_NOT_ACTIVE };
   std::shared_ptr<dia::ukernel::ConfigurationItem>  pConfigItem1 = std::make_shared<dia::ukernel::ConfigurationItem>();
   std::shared_ptr<dia::ukernel::ConfigurationItem>  pConfigItem2 = std::make_shared<dia::ukernel::ConfigurationItem>();
   std::map<uint16_t, std::pair<uint32_t, uint32_t>> byteLengthMap;

   EXPECT_CALL( configurationManagerMock, getInstanceOfConfigurationManager() ).Times( 3 ).WillOnce( Return( &configManager ) ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( configManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( pConfigItem ) );
   EXPECT_CALL( *pConfigItem, getNumberOfChildren() ).Times( 2 ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *pConfigItem, getChildren( _ ) ).Times( 1 ).WillOnce( Return( pConfigItem1 ) );
   EXPECT_CALL( *pConfigItem1, getNumberOfChildren() ).Times( 2 ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *pConfigItem1, getChildren( _ ) ).Times( 1 ).WillOnce( Return( pConfigItem2 ) );
   EXPECT_CALL( *pConfigItem1, getAttributeByID( _, Matcher<uint8_t&>( _ ) ) ).Times( 1 )
   .WillOnce( DoAll( SetArgReferee<1>( sid ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *pConfigItem2, getAttributeByID( _, Matcher<uint8_t&>( _ ) ) ).Times( 1 )
   .WillOnce( DoAll( SetArgReferee<1>( runLevel ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *pConfigItem2, getAttributeByID( _, Matcher<uint16_t&>( _ ) ) ).Times( 2 )
   .WillOnce( DoAll( SetArgReferee<1>( subFuncId ), Return( dia::DIA_SUCCESS ) ) )
   .WillOnce( DoAll( SetArgReferee<1>( didLen ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *pConfigItem2, getAttributeByID( _, Matcher<std::vector<uint8_t>&>( _ ) ) ).Times( 1 ).WillOnce( DoAll( SetArgReferee<1>( allowedSessions ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *pConfigItem2, getAttributeByID( _, Matcher<std::vector<uint32_t>&>( _ ) ) ).Times( 1 ).WillOnce( DoAll( SetArgReferee<1>( reqSecaLvls ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *pConfigItem2, getAttributeByID( _, Matcher<std::map<uint16_t, std::pair<uint32_t, uint32_t>>&>( _ ) ) ).Times( 2 )
   .WillRepeatedly( DoAll( SetArgReferee<1>( byteLengthMap ), Return( dia::DIA_FAILED ) ) );

   dia_EngineConfig engineConfig;
}


/// Test loadConfiguration_readMapSuccess functionality.
/// Verify that the call for loadconfiguration when loadConfiguration_readMapSuccess.
TEST_F( dia_EngineConfig_UT, loadConfiguration_readMapSuccess )
{
   uint8_t                                           sid             = 0x22U;
   uint16_t                                          subFuncId       = 0xF109;
   uint8_t                                           runLevel        = DIA_C_U8_RUNLEVEL_1;
   uint16_t                                          didLen          = 0x01;
   std::vector<uint8_t>                              allowedSessions = { 0x01, 0x02, 0x03, 0x04, 0x05 };
   std::vector<uint32_t>                             reqSecaLvls { DIA_UID_SECURITY_LEVEL_NOT_ACTIVE };
   std::shared_ptr<dia::ukernel::ConfigurationItem>  pConfigItem1 = std::make_shared<dia::ukernel::ConfigurationItem>();
   std::shared_ptr<dia::ukernel::ConfigurationItem>  pConfigItem2 = std::make_shared<dia::ukernel::ConfigurationItem>();
   std::map<uint16_t, std::pair<uint32_t, uint32_t>> byteLengthMap;

   byteLengthMap[subFuncId] = std::make_pair<uint32_t, uint32_t>( 1U, 5U );

   EXPECT_CALL( configurationManagerMock, getInstanceOfConfigurationManager() ).Times( 3 ).WillOnce( Return( &configManager ) ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( configManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( pConfigItem ) );
   EXPECT_CALL( *pConfigItem, getNumberOfChildren() ).Times( 2 ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *pConfigItem, getChildren( _ ) ).Times( 1 ).WillOnce( Return( pConfigItem1 ) );
   EXPECT_CALL( *pConfigItem1, getNumberOfChildren() ).Times( 2 ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *pConfigItem1, getChildren( _ ) ).Times( 1 ).WillOnce( Return( pConfigItem2 ) );
   EXPECT_CALL( *pConfigItem1, getAttributeByID( _, Matcher<uint8_t&>( _ ) ) ).Times( 1 )
   .WillOnce( DoAll( SetArgReferee<1>( sid ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *pConfigItem2, getAttributeByID( _, Matcher<uint8_t&>( _ ) ) ).Times( 1 )
   .WillOnce( DoAll( SetArgReferee<1>( runLevel ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *pConfigItem2, getAttributeByID( _, Matcher<uint16_t&>( _ ) ) ).Times( 2 )
   .WillOnce( DoAll( SetArgReferee<1>( subFuncId ), Return( dia::DIA_SUCCESS ) ) )
   .WillOnce( DoAll( SetArgReferee<1>( didLen ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *pConfigItem2, getAttributeByID( _, Matcher<std::vector<uint8_t>&>( _ ) ) ).Times( 1 ).WillOnce( DoAll( SetArgReferee<1>( allowedSessions ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *pConfigItem2, getAttributeByID( _, Matcher<std::vector<uint32_t>&>( _ ) ) ).Times( 1 ).WillOnce( DoAll( SetArgReferee<1>( reqSecaLvls ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( *pConfigItem2, getAttributeByID( _, Matcher<std::map<uint16_t, std::pair<uint32_t, uint32_t>>&>( _ ) ) ).Times( 2 )
   .WillRepeatedly( DoAll( SetArgReferee<1>( byteLengthMap ), Return( dia::DIA_SUCCESS ) ) );

   dia_EngineConfig engineConfig;
}


/// Test loadConfiguration_configItemNullPtr functionality.
/// Verify that the call for loadconfiguration when loadConfiguration_configItemNullPtr.
TEST_F( dia_EngineConfig_UT, loadConfiguration_configItemNullPtr )
{
   EXPECT_CALL( configurationManagerMock, getInstanceOfConfigurationManager() ).Times( 3 ).WillOnce( Return( &configManager ) ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( configManager, queryConfigurationItem( _ ) ).Times( 1 ).WillOnce( Return( nullptr ) );
   dia_EngineConfig engineConfig;
}


/// Test loadDiagCommonProperties_success functionality.
/// Verify that the call for loadDiagCommonProperties
TEST_F( dia_EngineConfig_UT, loadDiagCommonProperties_success )
{
   uint16_t p2CountMax = 50U;

   EXPECT_CALL( configurationManagerMock, getInstanceOfConfigurationManager() ).Times( 3 )
   .WillOnce( Return( &configManager ) )
   .WillOnce( Return( &configManager ) )
   .WillOnce( Return( nullptr ) );
   EXPECT_CALL( configManager, queryConfigurationItem( _ ) ).Times( 2 ).WillOnce( Return( nullptr ) ).WillOnce( Return( pConfigItem ) );
   EXPECT_CALL( *pConfigItem, getAttributeByID( _, Matcher<uint16_t&>( _ ) ) ).Times( 1 ).WillOnce( DoAll( SetArgReferee<1>( p2CountMax ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( propertyManagerMock, getInstanceOfPropertyManager() ).Times( 1 ).WillOnce( Return( &propertyManager ) );
   EXPECT_CALL( propertyManager, setProperty( _, _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   dia_EngineConfig engineConfig;
}


/// Test loadDiagCommonProperties_getAttributeByIDFails functionality.
/// Verify that the call for loadDiagCommonProperties when getAttributeByID fails
TEST_F( dia_EngineConfig_UT, loadDiagCommonProperties_getAttributeByIDFails )
{
   uint16_t p2CountMax = 50U;

   EXPECT_CALL( configurationManagerMock, getInstanceOfConfigurationManager() ).Times( 3 )
   .WillOnce( Return( &configManager ) )
   .WillOnce( Return( &configManager ) )
   .WillOnce( Return( nullptr ) );
   EXPECT_CALL( configManager, queryConfigurationItem( _ ) ).Times( 2 ).WillOnce( Return( nullptr ) ).WillOnce( Return( pConfigItem ) );
   EXPECT_CALL( *pConfigItem, getAttributeByID( _, Matcher<uint16_t&>( _ ) ) ).Times( 1 ).WillOnce( DoAll( SetArgReferee<1>( p2CountMax ), Return( dia::DIA_FAILED ) ) );

   dia_EngineConfig engineConfig;
}


/// Test loadDiagCommonProperties_setPropertyFails functionality.
/// Verify that the call for loadDiagCommonProperties when setproperty fails
TEST_F( dia_EngineConfig_UT, loadDiagCommonProperties_setPropertyFails )
{
   uint16_t p2CountMax = 50U;

   EXPECT_CALL( configurationManagerMock, getInstanceOfConfigurationManager() ).Times( 3 )
   .WillOnce( Return( &configManager ) )
   .WillOnce( Return( &configManager ) )
   .WillOnce( Return( nullptr ) );
   EXPECT_CALL( configManager, queryConfigurationItem( _ ) ).Times( 2 ).WillOnce( Return( nullptr ) ).WillOnce( Return( pConfigItem ) );
   EXPECT_CALL( *pConfigItem, getAttributeByID( _, Matcher<uint16_t&>( _ ) ) ).Times( 1 ).WillOnce( DoAll( SetArgReferee<1>( p2CountMax ), Return( dia::DIA_SUCCESS ) ) );
   EXPECT_CALL( propertyManagerMock, getInstanceOfPropertyManager() ).Times( 1 ).WillOnce( Return( &propertyManager ) );
   EXPECT_CALL( propertyManager, setProperty( _, _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_FAILED ) );

   dia_EngineConfig engineConfig;
}


/// Test loadManufacturerSupplierConfigurationsuccess functionality.
/// Verify that the call for loadManufacturerSupplierConfiguration is success
TEST_F( dia_EngineConfig_UT, loadManufacturerSupplierConfigurationsuccess )
{
   bool permissionCheckManufacturerValue = false;

   EXPECT_CALL( configurationManagerMock, getInstanceOfConfigurationManager() ).Times( 3 ).WillRepeatedly( Return( &configManager ) );
   EXPECT_CALL( configManager, queryConfigurationItem( _ ) ).Times( 3 )
   .WillOnce( Return( nullptr ) )
   .WillOnce( Return( nullptr ) )
   .WillOnce( Return( pConfigItem ) );
   EXPECT_CALL( *pConfigItem, getAttributeByID( _, Matcher<bool&>( _ ) ) ).Times( 2 ).WillRepeatedly( DoAll( SetArgReferee<1>( permissionCheckManufacturerValue ), Return( dia::DIA_SUCCESS ) ) );

   dia_EngineConfig engineConfig;
}


/// Test loadManufacturerSupplierConfiguration_queryConfigurationItemFails functionality.
/// Verify that the call for loadManufacturerSupplierConfiguration when queryConfigurationItem Fails
TEST_F( dia_EngineConfig_UT, loadManufacturerSupplierConfiguration_queryConfigurationItemFails )
{
   EXPECT_CALL( configurationManagerMock, getInstanceOfConfigurationManager() ).Times( 3 ).WillRepeatedly( Return( &configManager ) );
   EXPECT_CALL( configManager, queryConfigurationItem( _ ) ).Times( 3 ).WillRepeatedly( Return( nullptr ) );

   dia_EngineConfig engineConfig;
}


/// Test loadConfigurationInternal_Service_InfoandDataEmpty functionality.
/// Verify that the call for loadConfigurationInternal_Service_InfoandDataEmpty.
TEST_F( dia_EngineConfig_UT, loadConfigurationInternal_Service_InfoandDataEmpty )
{
   serviceInfoInternalRep.clear();
   serviceDataInfoInternalRep.clear();
   EXPECT_CALL( configurationManagerMock, getInstanceOfConfigurationManager() ).Times( 1 ).WillOnce( Return( nullptr ) );
   dia_EngineConfig engineConfig;
}
