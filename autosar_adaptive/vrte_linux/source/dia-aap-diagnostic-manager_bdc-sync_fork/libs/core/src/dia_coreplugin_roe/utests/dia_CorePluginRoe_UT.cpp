/*!
 * \file       dia_CorePluginRoe_UT.cpp
 *
 * \brief      CorePluginRoe UTs
 *
 * \details    Unit tests for CorePluginRoe
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

// project headers
#define CorePlugin   UTForCorePlugin
#define protected    public
#define private      public
#include "dia_CorePluginRoe.h"
#include "dia_ResponseOnEventManager.h"
#undef private
#undef protected
#undef CorePlugin

#include "mocks/dia_MockResponseOnEventManager.h"
#include <dia_MockConfigurationManager.h>
#include <dia_defsUds.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <memory>

using namespace testing;

namespace dia {

namespace roe {

class UTCorePluginRoe
   : public ::testing::Test
{
public:
   UTCorePluginRoe()
      : ::testing::Test()
   {
   }

protected:
   std::shared_ptr<CorePluginRoe> m_CorePluginRoe_sp { nullptr };

protected:
   void SetUp() override;
   void TearDown() override;

   // helper methods used to create a configuration tree with ROE configured/not configured depending on the tested scenario
   void createConfiguration_roeServiceAvailable( ukernel::ConfigurationManager* configMgr_p );
   void createConfiguration_roeServiceNotAvailable( ukernel::ConfigurationManager* configMgr_p );
};

void UTCorePluginRoe::createConfiguration_roeServiceAvailable( ukernel::ConfigurationManager* configMgr_p )
{
   ASSERT_NE( nullptr, configMgr_p );

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDCM_up { std::make_unique<ukernel::ConfigurationItem>( "DCM" ) };
   std::unique_ptr<ukernel::ConfigurationItem> serviceTableConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ServiceTable" ) };
   std::unique_ptr<ukernel::ConfigurationItem> rdbiServiceItem_up { std::make_unique<ukernel::ConfigurationItem>( "ReadDataByIdentifier" ) };
   std::unique_ptr<ukernel::ConfigurationItem> roeServiceItem_up { std::make_unique<ukernel::ConfigurationItem>( "ResponseOnEvent" ) };
   std::unique_ptr<ukernel::ConfigurationItem> nullServiceItem_up { nullptr };

   ASSERT_NE( nullptr, configurationItemDCM_up );
   ASSERT_NE( nullptr, serviceTableConfigItem_up );
   ASSERT_NE( nullptr, rdbiServiceItem_up );
   ASSERT_NE( nullptr, roeServiceItem_up );

   ASSERT_EQ( DIA_SUCCESS, roeServiceItem_up->setAttributeByID( std::string( "ServiceId" ), engine::defsUds::DIA_C_U8_UDS_SID_RESPONSE_ON_EVENT ) );

   // insert a null item to satisfy code coverage
   serviceTableConfigItem_up->m_children.insert( std::pair<std::string, std::shared_ptr<ukernel::ConfigurationItem>>( "WriteDataByIdentifier", std::move( nullServiceItem_up ) ) );

   ASSERT_EQ( DIA_SUCCESS, serviceTableConfigItem_up->addChild( rdbiServiceItem_up ) );
   ASSERT_EQ( DIA_SUCCESS, serviceTableConfigItem_up->addChild( roeServiceItem_up ) );
   ASSERT_EQ( DIA_SUCCESS, configurationItemDCM_up->addChild( serviceTableConfigItem_up ) );

   std::unique_ptr<ukernel::Configuration> cfg_up = std::make_unique<ukernel::Configuration>( "Test" );

   ASSERT_NE( nullptr, cfg_up );

   ASSERT_EQ( DIA_SUCCESS, cfg_up->addConfigItem( configurationItemDCM_up ) );
   ASSERT_EQ( DIA_SUCCESS, configMgr_p->addConfiguration( "TestConfig", std::move( cfg_up ) ) );
}

void UTCorePluginRoe::createConfiguration_roeServiceNotAvailable( ukernel::ConfigurationManager* configMgr_p )
{
   ASSERT_NE( nullptr, configMgr_p );

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDCM_up { std::make_unique<ukernel::ConfigurationItem>( "DCM" ) };
   std::unique_ptr<ukernel::ConfigurationItem> serviceTableConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ServiceTable" ) };
   std::unique_ptr<ukernel::ConfigurationItem> rdbiServiceItem_up { std::make_unique<ukernel::ConfigurationItem>( "ReadDataByIdentifier" ) };

   ASSERT_NE( nullptr, configurationItemDCM_up );
   ASSERT_NE( nullptr, serviceTableConfigItem_up );
   ASSERT_NE( nullptr, rdbiServiceItem_up );

   ASSERT_EQ( DIA_SUCCESS, rdbiServiceItem_up->setAttributeByID( std::string( "ServiceId" ), engine::defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER ) );

   ASSERT_EQ( DIA_SUCCESS, serviceTableConfigItem_up->addChild( rdbiServiceItem_up ) );
   ASSERT_EQ( DIA_SUCCESS, configurationItemDCM_up->addChild( serviceTableConfigItem_up ) );

   std::unique_ptr<ukernel::Configuration> cfg_up = std::make_unique<ukernel::Configuration>( "Test" );

   ASSERT_NE( nullptr, cfg_up );

   ASSERT_EQ( DIA_SUCCESS, cfg_up->addConfigItem( configurationItemDCM_up ) );
   ASSERT_EQ( DIA_SUCCESS, configMgr_p->addConfiguration( "TestConfig", std::move( cfg_up ) ) );
}

void UTCorePluginRoe::SetUp()
{
   m_CorePluginRoe_sp                    = std::make_shared<CorePluginRoe>();
   m_CorePluginRoe_sp->m_isROEConfigured = true;

   ASSERT_NE( nullptr, m_CorePluginRoe_sp );
}

void UTCorePluginRoe::TearDown()
{
   m_CorePluginRoe_sp = nullptr;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe setup success
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTCorePluginRoe, setup_success )
{
   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->setup() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe shutdown success
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTCorePluginRoe, shutdown_success )
{
   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->shutdown() );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, factoryMethodInstall success - ROE service is not configured in DEXT
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTCorePluginRoe, factoryMethodInstall_ROE_notConfigured )
{
   ukernel::ConfigurationManager* configMgr_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configMgr_p );

   createConfiguration_roeServiceNotAvailable( configMgr_p );

   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->factoryMethodInstall( 0x11U ) );

   ukernel::releaseInstanceOfConfigurationManager();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe factoryMethodInstall - getInstanceOfResponseOnEventManager returns nullptr
///
/// Expected result:
///    Return DIA_E_INVALID_POINTER

TEST_F( UTCorePluginRoe, factoryMethodInstall_nullptr )
{
   MockResponseOnEventManager::useMockSingleton         = true;
   MockResponseOnEventManager::preventSingletonCreation = true;

   ukernel::ConfigurationManager* configMgr_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configMgr_p );

   createConfiguration_roeServiceAvailable( configMgr_p );

   ASSERT_EQ( nullptr, getInstanceOfResponseOnEventManager() );
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_CorePluginRoe_sp->factoryMethodInstall( 0x11U ) );

   MockResponseOnEventManager::preventSingletonCreation = false;
   MockResponseOnEventManager::useMockSingleton         = false;

   ukernel::releaseInstanceOfConfigurationManager();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe factoryMethodInstall success
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTCorePluginRoe, factoryMethodInstall_success )
{
   ukernel::ConfigurationManager* configMgr_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configMgr_p );

   createConfiguration_roeServiceAvailable( configMgr_p );

   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->factoryMethodInstall( 0x11U ) );

   ukernel::releaseInstanceOfConfigurationManager();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, factoryMethodDeinstall success - ROE service is not configured in DEXT
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTCorePluginRoe, factoryMethodDeinstall_ROE_notConfigured )
{
   m_CorePluginRoe_sp->m_isROEConfigured = false;

   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->factoryMethodDeinstall( 0x11U ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, factoryMethodDeinstall success - releaseInstanceOfResponseOnEventManager
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTCorePluginRoe, factoryMethodDeinstall_success )
{
   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->factoryMethodDeinstall( 0x11U ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, factoryMethodDeactivate success - ROE service is not configured in DEXT
///
/// Expected result:
///    DIA_SUCCESS

TEST_F( UTCorePluginRoe, factoryMethodDeactivate_ROE_notConfigured )
{
   m_CorePluginRoe_sp->m_isROEConfigured = false;

   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->factoryMethodDeactivate( 0x11U ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, factoryMethodDeactivate success - deactivate the ROE manager!
///
/// Expected result:
///    Return DIA_SUCCESS

TEST_F( UTCorePluginRoe, factoryMethodDeactivate_success )
{
   std::shared_ptr<MockResponseOnEventManager> mock_mgr_sp { std::make_shared<MockResponseOnEventManager>() };

   ASSERT_NE( nullptr, mock_mgr_sp );
   EXPECT_CALL( *mock_mgr_sp, deactivate() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_CorePluginRoe_sp->m_manager_sp = mock_mgr_sp;
   ASSERT_NE( nullptr, m_CorePluginRoe_sp->m_manager_sp );

   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->factoryMethodDeactivate( 0x11U ) );

   m_CorePluginRoe_sp->m_manager_sp.reset();
   m_CorePluginRoe_sp->m_manager_sp = nullptr;

   mock_mgr_sp.reset();
   mock_mgr_sp = nullptr;

   ASSERT_EQ( nullptr, mock_mgr_sp );
   ASSERT_EQ( nullptr, m_CorePluginRoe_sp->m_manager_sp );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe factoryMethodDeactivate fail
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTCorePluginRoe, factoryMethodDeactivate_fail )
{
   std::shared_ptr<MockResponseOnEventManager> mock_mgr_sp { std::make_shared<MockResponseOnEventManager>() };

   ASSERT_NE( nullptr, mock_mgr_sp );
   EXPECT_CALL( *mock_mgr_sp, deactivate() ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   m_CorePluginRoe_sp->m_manager_sp = mock_mgr_sp;
   ASSERT_NE( nullptr, m_CorePluginRoe_sp->m_manager_sp );

   EXPECT_EQ( DIA_FAILED, m_CorePluginRoe_sp->factoryMethodDeactivate( 0x11U ) );

   m_CorePluginRoe_sp->m_manager_sp.reset();
   m_CorePluginRoe_sp->m_manager_sp = nullptr;

   mock_mgr_sp.reset();
   mock_mgr_sp = nullptr;

   ASSERT_EQ( nullptr, mock_mgr_sp );
   ASSERT_EQ( nullptr, m_CorePluginRoe_sp->m_manager_sp );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, factoryMethodActivate success - ROE service is not configured in DEXT
///
/// Expected result:
///    DIA_SUCCESS

TEST_F( UTCorePluginRoe, factoryMethodActivate_ROE_notConfigured )
{
   m_CorePluginRoe_sp->m_isROEConfigured = false;

   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->factoryMethodActivate( 0x11U ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, factoryMethodActivate - failed to load ROE configuration
///
/// Expected result:
///   Returns DIA_FAILED

TEST_F( UTCorePluginRoe, factoryMethodActivate_loadROEConfiguration_fail )
{
   ukernel::MockConfigurationManager::preventSingletonCreation = true;

   ASSERT_EQ( nullptr, ukernel::getInstanceOfConfigurationManager() );

   EXPECT_EQ( DIA_FAILED, m_CorePluginRoe_sp->loadROEConfiguration() );

   EXPECT_EQ( DIA_FAILED, m_CorePluginRoe_sp->factoryMethodActivate( 0x11U ) );

   ukernel::MockConfigurationManager::preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, factoryMethodActivate - failed to activate the ResponseOnEventManager
///
/// Expected result:
///    DIA_FAILED

TEST_F( UTCorePluginRoe, factoryMethodActivate_activate_fail )
{
   ukernel::ConfigurationManager* configMgr_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configMgr_p );

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDCM_up { std::make_unique<ukernel::ConfigurationItem>( "DCM" ) };
   std::unique_ptr<ukernel::ConfigurationItem> didLengthsConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ResponseOnEventInstances" ) };
   std::unique_ptr<ukernel::ConfigurationItem> diagDidTestItem_up { std::make_unique<ukernel::ConfigurationItem>( "Child1" ) };
   std::vector<uint8_t>                        eventWindowsTime { static_cast<uint8_t>( EventWindowType::infiniteTimeToResponse ) };

   ASSERT_NE( nullptr, configurationItemDCM_up );
   ASSERT_NE( nullptr, didLengthsConfigItem_up );
   ASSERT_NE( nullptr, diagDidTestItem_up );

   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "subFunction" ), static_cast<uint8_t>( ResponseOnEventType::onChangeOfDataIdentifier ) ) );
   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "responseOnEventSchedulerRate" ), 0.0F ) );
   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "eventWindows" ), eventWindowsTime ) );
   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "maxSupportedDidLength" ), (uint16_t) 0U ) );
   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "maxNumChangeOfDataIdentifierEvents" ), (uint16_t) 0U ) );

   ASSERT_EQ( DIA_SUCCESS, didLengthsConfigItem_up->addChild( diagDidTestItem_up ) );

   ASSERT_EQ( DIA_SUCCESS, configurationItemDCM_up->addChild( didLengthsConfigItem_up ) );

   std::unique_ptr<ukernel::Configuration> cfg_up = std::make_unique<ukernel::Configuration>( "Test" );

   ASSERT_NE( nullptr, cfg_up );
   ASSERT_EQ( DIA_SUCCESS, cfg_up->addConfigItem( configurationItemDCM_up ) );

   ASSERT_EQ( DIA_SUCCESS, configMgr_p->addConfiguration( "TestConfig", std::move( cfg_up ) ) );

   std::shared_ptr<MockResponseOnEventManager> mock_mgr_sp { std::make_shared<MockResponseOnEventManager>() };

   ASSERT_NE( nullptr, mock_mgr_sp );

   EXPECT_CALL( *mock_mgr_sp, activate() ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   m_CorePluginRoe_sp->m_manager_sp = mock_mgr_sp;
   ASSERT_NE( nullptr, m_CorePluginRoe_sp->m_manager_sp );

   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->loadROEConfiguration() );

   // test
   EXPECT_EQ( DIA_FAILED, m_CorePluginRoe_sp->factoryMethodActivate( 0x11U ) );

   m_CorePluginRoe_sp->m_manager_sp.reset();
   m_CorePluginRoe_sp->m_manager_sp = nullptr;

   mock_mgr_sp.reset();
   mock_mgr_sp = nullptr;

   ASSERT_EQ( nullptr, mock_mgr_sp );
   ASSERT_EQ( nullptr, m_CorePluginRoe_sp->m_manager_sp );

   ukernel::releaseInstanceOfConfigurationManager();
}


//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, factoryMethodActivate - successfully activated the ROE plugin
///
/// Expected result:
///    loadROEConfiguration Returns DIA_SUCCESS
///    factoryMethodActivate Returns DIA_SUCCESS

TEST_F( UTCorePluginRoe, factoryMethodActivate_success )
{
   ukernel::ConfigurationManager* configMgr_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configMgr_p );

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDCM_up { std::make_unique<ukernel::ConfigurationItem>( "DCM" ) };
   std::unique_ptr<ukernel::ConfigurationItem> didLengthsConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ResponseOnEventInstances" ) };
   std::unique_ptr<ukernel::ConfigurationItem> diagDidTestItem_up { std::make_unique<ukernel::ConfigurationItem>( "Child1" ) };
   std::vector<uint8_t>                        eventWindowsTime { static_cast<uint8_t>( EventWindowType::infiniteTimeToResponse ) };

   ASSERT_NE( nullptr, configurationItemDCM_up );
   ASSERT_NE( nullptr, didLengthsConfigItem_up );
   ASSERT_NE( nullptr, diagDidTestItem_up );

   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "subFunction" ), static_cast<uint8_t>( ResponseOnEventType::onChangeOfDataIdentifier ) ) );
   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "eventWindows" ), eventWindowsTime ) );
   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "maxSupportedDidLength" ), (uint16_t) 0U ) );
   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "maxNumChangeOfDataIdentifierEvents" ), (uint16_t) 0U ) );
   ASSERT_EQ( DIA_SUCCESS, diagDidTestItem_up->setAttributeByID( std::string( "responseOnEventSchedulerRate" ), 0.0F ) );

   ASSERT_EQ( DIA_SUCCESS, didLengthsConfigItem_up->addChild( diagDidTestItem_up ) );

   ASSERT_EQ( DIA_SUCCESS, configurationItemDCM_up->addChild( didLengthsConfigItem_up ) );

   std::unique_ptr<ukernel::Configuration> cfg_up = std::make_unique<ukernel::Configuration>( "Test" );

   ASSERT_NE( nullptr, cfg_up );
   ASSERT_EQ( DIA_SUCCESS, cfg_up->addConfigItem( configurationItemDCM_up ) );

   ASSERT_EQ( DIA_SUCCESS, configMgr_p->addConfiguration( "TestConfig", std::move( cfg_up ) ) );

   std::shared_ptr<MockResponseOnEventManager> mock_mgr_sp { std::make_shared<MockResponseOnEventManager>() };

   ASSERT_NE( nullptr, mock_mgr_sp );

   EXPECT_CALL( *mock_mgr_sp, activate() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   m_CorePluginRoe_sp->m_manager_sp = mock_mgr_sp;
   ASSERT_NE( nullptr, m_CorePluginRoe_sp->m_manager_sp );

   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->loadROEConfiguration() );

   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->factoryMethodActivate( 0x11U ) );

   m_CorePluginRoe_sp->m_manager_sp.reset();
   m_CorePluginRoe_sp->m_manager_sp = nullptr;

   mock_mgr_sp.reset();
   mock_mgr_sp = nullptr;

   ASSERT_EQ( nullptr, mock_mgr_sp );
   ASSERT_EQ( nullptr, m_CorePluginRoe_sp->m_manager_sp );

   ukernel::releaseInstanceOfConfigurationManager();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, isROEServiceConfigured - configurationManager is nullptr
///
/// Expected result:
///    Return false

TEST_F( UTCorePluginRoe, isROEServiceConfigured_configurationManager_nullptr )
{
   ukernel::MockConfigurationManager::preventSingletonCreation = true;

   ASSERT_EQ( nullptr, ukernel::getInstanceOfConfigurationManager() );

   EXPECT_EQ( false, m_CorePluginRoe_sp->isROEServiceConfigured() );

   ukernel::MockConfigurationManager::preventSingletonCreation = false;
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, isROEServiceConfigured - no ServiceTable node found in configuration
///
/// Expected result:
///    Return false

TEST_F( UTCorePluginRoe, isROEServiceConfigured_no_serviceTable_inConfiguration )
{
   ukernel::ConfigurationManager* configMgr_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configMgr_p );

   EXPECT_EQ( false, m_CorePluginRoe_sp->isROEServiceConfigured() );

   ukernel::releaseInstanceOfConfigurationManager();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, isROEServiceConfigured - no service found in the ServiceTable node
///
/// Expected result:
///    Return false

TEST_F( UTCorePluginRoe, isROEServiceConfigured_no_service_in_serviceTable )
{
   ukernel::ConfigurationManager* configMgr_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configMgr_p );

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDCM_up { std::make_unique<ukernel::ConfigurationItem>( "DCM" ) };
   std::unique_ptr<ukernel::ConfigurationItem> serviceTableConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ServiceTable" ) };

   ASSERT_NE( nullptr, configurationItemDCM_up );
   ASSERT_NE( nullptr, serviceTableConfigItem_up );

   ASSERT_EQ( DIA_SUCCESS, configurationItemDCM_up->addChild( serviceTableConfigItem_up ) );

   std::unique_ptr<ukernel::Configuration> cfg_up = std::make_unique<ukernel::Configuration>( "Test" );

   ASSERT_NE( nullptr, cfg_up );

   ASSERT_EQ( DIA_SUCCESS, cfg_up->addConfigItem( configurationItemDCM_up ) );
   ASSERT_EQ( DIA_SUCCESS, configMgr_p->addConfiguration( "TestConfig", std::move( cfg_up ) ) );

   EXPECT_EQ( false, m_CorePluginRoe_sp->isROEServiceConfigured() );

   ukernel::releaseInstanceOfConfigurationManager();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, isROEServiceConfigured - ROE service not found in configuration
///
/// Expected result:
///    Return false

TEST_F( UTCorePluginRoe, isROEServiceConfigured_ROE_not_configured )
{
   ukernel::ConfigurationManager* configMgr_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configMgr_p );

   createConfiguration_roeServiceNotAvailable( configMgr_p );

   EXPECT_EQ( false, m_CorePluginRoe_sp->isROEServiceConfigured() );

   ukernel::releaseInstanceOfConfigurationManager();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, isROEServiceConfigured - ROE service is found in configuration
///
/// Expected result:
///    Return true

TEST_F( UTCorePluginRoe, isROEServiceConfigured_ROE_configured )
{
   ukernel::ConfigurationManager* configMgr_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configMgr_p );

   createConfiguration_roeServiceAvailable( configMgr_p );

   EXPECT_EQ( true, m_CorePluginRoe_sp->isROEServiceConfigured() );

   ukernel::releaseInstanceOfConfigurationManager();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, loadROEConfiguration - could not find DCM
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTCorePluginRoe, loadROEConfiguration_could_not_find_DCM )
{
   ukernel::ConfigurationManager* configMgr_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configMgr_p );

   EXPECT_EQ( DIA_FAILED, m_CorePluginRoe_sp->loadROEConfiguration() );

   ukernel::releaseInstanceOfConfigurationManager();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, loadROEConfiguration - no ROE service instances found on the DCM
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTCorePluginRoe, loadROEConfiguration_no_RoEServiceInstances )
{
   ukernel::ConfigurationManager* configMgr_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configMgr_p );

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDCM_up { std::make_unique<ukernel::ConfigurationItem>( "DCM" ) };
   std::unique_ptr<ukernel::ConfigurationItem> roeConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ResponseOnEventInstances" ) };

   ASSERT_NE( nullptr, configurationItemDCM_up );
   ASSERT_NE( nullptr, roeConfigItem_up );

   ASSERT_EQ( DIA_SUCCESS, configurationItemDCM_up->addChild( roeConfigItem_up ) );

   std::unique_ptr<ukernel::Configuration> cfg_up = std::make_unique<ukernel::Configuration>( "Test" );

   ASSERT_NE( nullptr, cfg_up );

   ASSERT_EQ( DIA_SUCCESS, cfg_up->addConfigItem( configurationItemDCM_up ) );

   ASSERT_EQ( DIA_SUCCESS, configMgr_p->addConfiguration( "TestConfig", std::move( cfg_up ) ) );

   EXPECT_EQ( DIA_FAILED, m_CorePluginRoe_sp->loadROEConfiguration() );

   ukernel::releaseInstanceOfConfigurationManager();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, loadROEConfiguration - failed to update the ROE configuration
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTCorePluginRoe, loadROEConfiguration_updateROEConfiguration_fail )
{
   ukernel::ConfigurationManager* configMgr_p { ukernel::getInstanceOfConfigurationManager() };

   ASSERT_NE( nullptr, configMgr_p );

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDCM_up { std::make_unique<ukernel::ConfigurationItem>( "DCM" ) };
   std::unique_ptr<ukernel::ConfigurationItem> roeConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ResponseOnEventInstances" ) };
   std::unique_ptr<ukernel::ConfigurationItem> instanceItem_up { std::make_unique<ukernel::ConfigurationItem>( "ROE_instance" ) };

   ASSERT_NE( nullptr, configurationItemDCM_up );
   ASSERT_NE( nullptr, roeConfigItem_up );
   ASSERT_NE( nullptr, instanceItem_up );

   ASSERT_EQ( DIA_SUCCESS, roeConfigItem_up->addChild( instanceItem_up ) );

   ASSERT_EQ( DIA_SUCCESS, configurationItemDCM_up->addChild( roeConfigItem_up ) );

   std::unique_ptr<ukernel::Configuration> cfg_up = std::make_unique<ukernel::Configuration>( "Test" );

   ASSERT_NE( nullptr, cfg_up );

   ASSERT_EQ( DIA_SUCCESS, cfg_up->addConfigItem( configurationItemDCM_up ) );

   ASSERT_EQ( DIA_SUCCESS, configMgr_p->addConfiguration( "TestConfig", std::move( cfg_up ) ) );

   EXPECT_EQ( DIA_FAILED, m_CorePluginRoe_sp->loadROEConfiguration() );

   ukernel::releaseInstanceOfConfigurationManager();
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, updateROEConfiguration - failed to read the maxNumChangeOfDataIdentifierEvents
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTCorePluginRoe, updateROEConfiguration_maxNumChangeOfDataIdentifierEvents_fail )
{
   std::unique_ptr<ukernel::ConfigurationItem> roeConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ResponseOnEventInstances" ) };
   std::unique_ptr<ukernel::ConfigurationItem> instanceItem_up { std::make_unique<ukernel::ConfigurationItem>( "ROE_instance" ) };

   ASSERT_NE( nullptr, roeConfigItem_up );
   ASSERT_NE( nullptr, instanceItem_up );

   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "responseOnEventSchedulerRate" ), 0.0F ) );

   ASSERT_EQ( DIA_SUCCESS, roeConfigItem_up->addChild( instanceItem_up ) );

   EXPECT_EQ( DIA_FAILED, m_CorePluginRoe_sp->updateROEConfiguration( *roeConfigItem_up ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, updateROEConfiguration - failed to read the maxSupportedDidLength
///
/// Expected result:
///    Return DIA_FAILED

TEST_F( UTCorePluginRoe, updateROEConfiguration_maxSupportedDidLength_fail )
{
   std::unique_ptr<ukernel::ConfigurationItem> roeConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ResponseOnEventInstances" ) };
   std::unique_ptr<ukernel::ConfigurationItem> instanceItem_up { std::make_unique<ukernel::ConfigurationItem>( "ROE_instance" ) };

   ASSERT_NE( nullptr, roeConfigItem_up );
   ASSERT_NE( nullptr, instanceItem_up );

   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "maxNumChangeOfDataIdentifierEvents" ), (uint16_t) 0U ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "responseOnEventSchedulerRate" ), 0.0F ) );

   ASSERT_EQ( DIA_SUCCESS, roeConfigItem_up->addChild( instanceItem_up ) );

   EXPECT_EQ( DIA_FAILED, m_CorePluginRoe_sp->updateROEConfiguration( *roeConfigItem_up ) );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, updateROEConfiguration - set ROE configuration failed
///
/// Expected result:
/// Returns DIA_FAILED

TEST_F( UTCorePluginRoe, updateROEConfiguration_setRoEConfiguration_failed )
{
   float const          msResponseOnEventSchedulerRate { 300.0F };
   uint16_t const       maxNumChangeOfDataIdentifierEvents { 10U };
   uint16_t const       maxSupportedDIDLength { 4U };
   std::vector<uint8_t> eventWindowsTime { static_cast<uint8_t>( EventWindowType::infiniteTimeToResponse ) };

   std::unique_ptr<ukernel::ConfigurationItem> roeConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ResponseOnEventInstances" ) };
   std::unique_ptr<ukernel::ConfigurationItem> instanceItem_up { std::make_unique<ukernel::ConfigurationItem>( "ROE_instance" ) };

   ASSERT_NE( nullptr, roeConfigItem_up );
   ASSERT_NE( nullptr, instanceItem_up );

   // Child 1
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "subFunction" ), static_cast<uint8_t>( ResponseOnEventType::onChangeOfDataIdentifier ) ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "responseOnEventSchedulerRate" ), msResponseOnEventSchedulerRate ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "eventWindows" ), eventWindowsTime ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "maxSupportedDidLength" ), maxSupportedDIDLength ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "maxNumChangeOfDataIdentifierEvents" ), maxNumChangeOfDataIdentifierEvents ) );

   ASSERT_EQ( DIA_SUCCESS, roeConfigItem_up->addChild( instanceItem_up ) );

   std::shared_ptr<MockResponseOnEventManager> mock_mgr_sp { std::make_shared<MockResponseOnEventManager>() };

   ASSERT_NE( nullptr, mock_mgr_sp );

   mock_mgr_sp->m_isSetup = true;

   m_CorePluginRoe_sp->m_manager_sp = mock_mgr_sp;
   ASSERT_NE( nullptr, m_CorePluginRoe_sp->m_manager_sp );

   // test
   EXPECT_EQ( DIA_FAILED, m_CorePluginRoe_sp->updateROEConfiguration( *roeConfigItem_up ) );

   // check the ROE configuration
   EXPECT_EQ( 0U, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_msResponseOnEventSchedulerRate );
   EXPECT_EQ( 0U, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_maxNumChangeOfDataIdentifierEvents );
   EXPECT_EQ( 0U, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_maxSupportedDIDLength );
   EXPECT_EQ( false, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_isEventWindowTimeConfigured );
   EXPECT_EQ( EventWindowType::unknownWindowTime, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_eventWindowTime );

   m_CorePluginRoe_sp->m_manager_sp.reset();
   m_CorePluginRoe_sp->m_manager_sp = nullptr;

   mock_mgr_sp.reset();
   mock_mgr_sp = nullptr;

   ASSERT_EQ( nullptr, mock_mgr_sp );
   ASSERT_EQ( nullptr, m_CorePluginRoe_sp->m_manager_sp );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, updateROEConfiguration - subfunction stopResponseOnEvent success
///
/// Expected result:
/// Returns DIA_SUCCESS

TEST_F( UTCorePluginRoe, updateROEConfiguration_subFunction_stopResponseOnEvent_success )
{
   float const          msResponseOnEventSchedulerRate { 300.0F };
   uint16_t const       maxNumChangeOfDataIdentifierEvents { 10U };
   uint16_t const       maxSupportedDIDLength { 4U };
   std::vector<uint8_t> eventWindowsTime { static_cast<uint8_t>( EventWindowType::infiniteTimeToResponse ) };

   std::unique_ptr<ukernel::ConfigurationItem> roeConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ResponseOnEventInstances" ) };
   std::unique_ptr<ukernel::ConfigurationItem> instanceItem_up { std::make_unique<ukernel::ConfigurationItem>( "ROE_instance" ) };
   std::unique_ptr<ukernel::ConfigurationItem> nullItem_up { nullptr };

   ASSERT_NE( nullptr, roeConfigItem_up );
   ASSERT_NE( nullptr, instanceItem_up );

   // Child 1
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "subFunction" ), static_cast<uint8_t>( ResponseOnEventType::stopResponseOnEvent ) ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "responseOnEventSchedulerRate" ), msResponseOnEventSchedulerRate ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "eventWindows" ), eventWindowsTime ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "maxSupportedDidLength" ), maxSupportedDIDLength ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "maxNumChangeOfDataIdentifierEvents" ), maxNumChangeOfDataIdentifierEvents ) );

   // insert a null item to satisfy code coverage
   roeConfigItem_up->m_children.insert( std::pair<std::string, std::shared_ptr<ukernel::ConfigurationItem>>( "xROE_instance", std::move( nullItem_up ) ) );
   ASSERT_EQ( DIA_SUCCESS, roeConfigItem_up->addChild( instanceItem_up ) );

   std::shared_ptr<MockResponseOnEventManager> mock_mgr_sp { std::make_shared<MockResponseOnEventManager>() };

   ASSERT_NE( nullptr, mock_mgr_sp );

   mock_mgr_sp->m_isSetup = false;

   m_CorePluginRoe_sp->m_manager_sp = mock_mgr_sp;
   ASSERT_NE( nullptr, m_CorePluginRoe_sp->m_manager_sp );

   // test
   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->updateROEConfiguration( *roeConfigItem_up ) );

   // check the ROE configuration
   EXPECT_EQ( static_cast<uint32_t>( msResponseOnEventSchedulerRate ), m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_msResponseOnEventSchedulerRate );
   EXPECT_EQ( maxNumChangeOfDataIdentifierEvents, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_maxNumChangeOfDataIdentifierEvents );
   EXPECT_EQ( maxSupportedDIDLength, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_maxSupportedDIDLength );
   EXPECT_EQ( false, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_isEventWindowTimeConfigured );
   EXPECT_EQ( EventWindowType::unknownWindowTime, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_eventWindowTime );

   m_CorePluginRoe_sp->m_manager_sp.reset();
   m_CorePluginRoe_sp->m_manager_sp = nullptr;

   mock_mgr_sp.reset();
   mock_mgr_sp = nullptr;

   ASSERT_EQ( nullptr, mock_mgr_sp );
   ASSERT_EQ( nullptr, m_CorePluginRoe_sp->m_manager_sp );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, updateROEConfiguration - subfunction onChangeOfDataIdentifier: eventWindows not found in configuration
///
/// Expected result:
/// Returns DIA_SUCCESS

TEST_F( UTCorePluginRoe, updateROEConfiguration_onChangeOfDataIdentifier_eventWindows_notFound )
{
   float const    msResponseOnEventSchedulerRate { 300.0F };
   uint16_t const maxNumChangeOfDataIdentifierEvents { 10U };
   uint16_t const maxSupportedDIDLength { 4U };

   std::unique_ptr<ukernel::ConfigurationItem> roeConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ResponseOnEventInstances" ) };
   std::unique_ptr<ukernel::ConfigurationItem> instanceItem_up { std::make_unique<ukernel::ConfigurationItem>( "ROE_instance" ) };

   ASSERT_NE( nullptr, roeConfigItem_up );
   ASSERT_NE( nullptr, instanceItem_up );

   // Child 1
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "subFunction" ), static_cast<uint8_t>( ResponseOnEventType::onChangeOfDataIdentifier ) ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "responseOnEventSchedulerRate" ), msResponseOnEventSchedulerRate ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "maxSupportedDidLength" ), maxSupportedDIDLength ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "maxNumChangeOfDataIdentifierEvents" ), maxNumChangeOfDataIdentifierEvents ) );

   ASSERT_EQ( DIA_SUCCESS, roeConfigItem_up->addChild( instanceItem_up ) );

   std::shared_ptr<MockResponseOnEventManager> mock_mgr_sp { std::make_shared<MockResponseOnEventManager>() };

   ASSERT_NE( nullptr, mock_mgr_sp );

   mock_mgr_sp->m_isSetup = false;

   m_CorePluginRoe_sp->m_manager_sp = mock_mgr_sp;
   ASSERT_NE( nullptr, m_CorePluginRoe_sp->m_manager_sp );

   // test
   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->updateROEConfiguration( *roeConfigItem_up ) );

   // check the ROE configuration
   EXPECT_EQ( static_cast<uint32_t>( msResponseOnEventSchedulerRate ), m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_msResponseOnEventSchedulerRate );
   EXPECT_EQ( maxNumChangeOfDataIdentifierEvents, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_maxNumChangeOfDataIdentifierEvents );
   EXPECT_EQ( maxSupportedDIDLength, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_maxSupportedDIDLength );
   EXPECT_EQ( false, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_isEventWindowTimeConfigured );
   EXPECT_EQ( EventWindowType::unknownWindowTime, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_eventWindowTime );

   m_CorePluginRoe_sp->m_manager_sp.reset();
   m_CorePluginRoe_sp->m_manager_sp = nullptr;

   mock_mgr_sp.reset();
   mock_mgr_sp = nullptr;

   ASSERT_EQ( nullptr, mock_mgr_sp );
   ASSERT_EQ( nullptr, m_CorePluginRoe_sp->m_manager_sp );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, updateROEConfiguration - subfunction onChangeOfDataIdentifier: eventWindows is empty
///
/// Expected result:
/// Returns DIA_SUCCESS

TEST_F( UTCorePluginRoe, updateROEConfiguration_onChangeOfDataIdentifier_eventWindows_isEmpty )
{
   float const          msResponseOnEventSchedulerRate { 300.0F };
   uint16_t const       maxNumChangeOfDataIdentifierEvents { 10U };
   uint16_t const       maxSupportedDIDLength { 4U };
   std::vector<uint8_t> eventWindowsTime {};

   std::unique_ptr<ukernel::ConfigurationItem> roeConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ResponseOnEventInstances" ) };
   std::unique_ptr<ukernel::ConfigurationItem> instanceItem_up { std::make_unique<ukernel::ConfigurationItem>( "ROE_instance" ) };

   ASSERT_NE( nullptr, roeConfigItem_up );
   ASSERT_NE( nullptr, instanceItem_up );

   // Child 1
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "subFunction" ), static_cast<uint8_t>( ResponseOnEventType::onChangeOfDataIdentifier ) ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "responseOnEventSchedulerRate" ), msResponseOnEventSchedulerRate ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "eventWindows" ), eventWindowsTime ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "maxSupportedDidLength" ), maxSupportedDIDLength ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "maxNumChangeOfDataIdentifierEvents" ), maxNumChangeOfDataIdentifierEvents ) );

   ASSERT_EQ( DIA_SUCCESS, roeConfigItem_up->addChild( instanceItem_up ) );

   std::shared_ptr<MockResponseOnEventManager> mock_mgr_sp { std::make_shared<MockResponseOnEventManager>() };

   ASSERT_NE( nullptr, mock_mgr_sp );

   mock_mgr_sp->m_isSetup = false;

   m_CorePluginRoe_sp->m_manager_sp = mock_mgr_sp;
   ASSERT_NE( nullptr, m_CorePluginRoe_sp->m_manager_sp );

   // test
   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->updateROEConfiguration( *roeConfigItem_up ) );

   // check the ROE configuration
   EXPECT_EQ( static_cast<uint32_t>( msResponseOnEventSchedulerRate ), m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_msResponseOnEventSchedulerRate );
   EXPECT_EQ( maxNumChangeOfDataIdentifierEvents, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_maxNumChangeOfDataIdentifierEvents );
   EXPECT_EQ( maxSupportedDIDLength, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_maxSupportedDIDLength );
   EXPECT_EQ( false, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_isEventWindowTimeConfigured );
   EXPECT_EQ( EventWindowType::unknownWindowTime, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_eventWindowTime );

   m_CorePluginRoe_sp->m_manager_sp.reset();
   m_CorePluginRoe_sp->m_manager_sp = nullptr;

   mock_mgr_sp.reset();
   mock_mgr_sp = nullptr;

   ASSERT_EQ( nullptr, mock_mgr_sp );
   ASSERT_EQ( nullptr, m_CorePluginRoe_sp->m_manager_sp );
}

//------------------------------------------------------------------------------------------------------------------ //
/// Description:
///    Test CorePluginRoe, updateROEConfiguration - subfunction onChangeOfDataIdentifier success
///
/// Expected result:
/// Returns DIA_SUCCESS

TEST_F( UTCorePluginRoe, updateROEConfiguration_onChangeOfDataIdentifier_success )
{
   float const          msResponseOnEventSchedulerRate { 300.0F };
   uint16_t const       maxNumChangeOfDataIdentifierEvents { 10U };
   uint16_t const       maxSupportedDIDLength { 4U };
   std::vector<uint8_t> eventWindowsTime { static_cast<uint8_t>( EventWindowType::powerWindowTime ) };

   std::unique_ptr<ukernel::ConfigurationItem> roeConfigItem_up { std::make_unique<ukernel::ConfigurationItem>( "ResponseOnEventInstances" ) };
   std::unique_ptr<ukernel::ConfigurationItem> instanceItem_up { std::make_unique<ukernel::ConfigurationItem>( "ROE_instance" ) };

   ASSERT_NE( nullptr, roeConfigItem_up );
   ASSERT_NE( nullptr, instanceItem_up );

   // Child 1
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "subFunction" ), static_cast<uint8_t>( ResponseOnEventType::onChangeOfDataIdentifier ) ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "responseOnEventSchedulerRate" ), msResponseOnEventSchedulerRate ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "eventWindows" ), eventWindowsTime ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "maxSupportedDidLength" ), maxSupportedDIDLength ) );
   ASSERT_EQ( DIA_SUCCESS, instanceItem_up->setAttributeByID( std::string( "maxNumChangeOfDataIdentifierEvents" ), maxNumChangeOfDataIdentifierEvents ) );

   ASSERT_EQ( DIA_SUCCESS, roeConfigItem_up->addChild( instanceItem_up ) );

   std::shared_ptr<MockResponseOnEventManager> mock_mgr_sp { std::make_shared<MockResponseOnEventManager>() };

   ASSERT_NE( nullptr, mock_mgr_sp );

   mock_mgr_sp->m_isSetup = false;

   m_CorePluginRoe_sp->m_manager_sp = mock_mgr_sp;
   ASSERT_NE( nullptr, m_CorePluginRoe_sp->m_manager_sp );

   // test
   EXPECT_EQ( DIA_SUCCESS, m_CorePluginRoe_sp->updateROEConfiguration( *roeConfigItem_up ) );

   // check the ROE configuration
   EXPECT_EQ( static_cast<uint32_t>( msResponseOnEventSchedulerRate ), m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_msResponseOnEventSchedulerRate );
   EXPECT_EQ( maxNumChangeOfDataIdentifierEvents, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_maxNumChangeOfDataIdentifierEvents );
   EXPECT_EQ( maxSupportedDIDLength, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_maxSupportedDIDLength );
   EXPECT_EQ( true, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_isEventWindowTimeConfigured );
   EXPECT_EQ( EventWindowType::powerWindowTime, m_CorePluginRoe_sp->m_manager_sp->m_configuration.m_eventWindowTime );

   m_CorePluginRoe_sp->m_manager_sp.reset();
   m_CorePluginRoe_sp->m_manager_sp = nullptr;

   mock_mgr_sp.reset();
   mock_mgr_sp = nullptr;

   ASSERT_EQ( nullptr, mock_mgr_sp );
   ASSERT_EQ( nullptr, m_CorePluginRoe_sp->m_manager_sp );
}

} // namespace roe

} // namespace dia
