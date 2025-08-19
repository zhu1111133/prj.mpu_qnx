/*!
 * \file
 *
 * \brief      UT for Configuration
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_Configuration.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers


namespace dia {

namespace ukernel {

class UTConfiguration
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::string const              m_ConfigName { "UT_TestConfig" };
   std::shared_ptr<Configuration> m_TestObj { std::make_shared<Configuration>( m_ConfigName ) };
};

// ------------------------------------------------------------------------------------------------

void UTConfiguration::SetUp()
{
   ////////////////////
   // DEM
   ////////////////////
   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDEM { std::make_unique<ukernel::ConfigurationItem>( "DEM" ) };

   // Memory
   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDEM_EventMemoryConfig { std::make_unique<ukernel::ConfigurationItem>(
                                                                                           "EventMemoryConfigurationData" ) };

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemDEM_EventMemoryConfig_Mem1 { std::make_unique<ukernel::ConfigurationItem>(
                                                                                                "Memory1" ) };

   configurationItemDEM_EventMemoryConfig_Mem1->setAttributeByID( "MemoryId", "TestEventMemory" );
   configurationItemDEM_EventMemoryConfig_Mem1->setAttributeByID( "UdsMemoryId", 0x01 );
   configurationItemDEM_EventMemoryConfig_Mem1->setAttributeByID( "ProtocolId", 0x01 );
   configurationItemDEM_EventMemoryConfig_Mem1->setAttributeByID( "StatusAvailabilityMask", 0x7F );
   configurationItemDEM_EventMemoryConfig_Mem1->setAttributeByID( "FileName", "/diaglog.log" );

   // Records
   std::unique_ptr<ukernel::ConfigurationItem> configurationItemRecordData { std::make_unique<ukernel::ConfigurationItem>( "EventRecordData" ) };

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemRecord1 { std::make_unique<ukernel::ConfigurationItem>( "0x00000001" ) };

   configurationItemRecord1->setAttributeByID( "ITC", 0x00000001 );
   configurationItemRecord1->setAttributeByID( "DTC", 0x300002 );
   configurationItemRecord1->setAttributeByID( "TripCounterAlgorithm", 3U );
   configurationItemRecord1->setAttributeByID( "TripCounter", 0U );
   configurationItemRecord1->setAttributeByID( "OperationCycle", "Ignition" );
   configurationItemRecordData->addChild( configurationItemRecord1 );

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemRecord2 { std::make_unique<ukernel::ConfigurationItem>( "0x00000002" ) };

   configurationItemRecord2->setAttributeByID( "ITC", 0x00000002 );
   configurationItemRecord2->setAttributeByID( "DTC", 0x300011 );
   configurationItemRecord2->setAttributeByID( "TripCounterAlgorithm", 3U );
   configurationItemRecord2->setAttributeByID( "TripCounter", 0U );
   configurationItemRecord2->setAttributeByID( "OperationCycle", "Ignition" );
   configurationItemRecordData->addChild( configurationItemRecord2 );

   std::unique_ptr<ukernel::ConfigurationItem> configurationItemRecord3 { std::make_unique<ukernel::ConfigurationItem>( "0x00000003" ) };

   configurationItemRecord3->setAttributeByID( "ITC", 0x00000003 );
   configurationItemRecord3->setAttributeByID( "DTC", 0x300012 );
   configurationItemRecord3->setAttributeByID( "TripCounterAlgorithm", 3U );
   configurationItemRecord3->setAttributeByID( "TripCounter", 0U );
   configurationItemRecord3->setAttributeByID( "OperationCycle", "Ignition" );
   configurationItemRecordData->addChild( configurationItemRecord3 );

   configurationItemDEM_EventMemoryConfig_Mem1->addChild( configurationItemRecordData );

   configurationItemDEM_EventMemoryConfig->addChild( configurationItemDEM_EventMemoryConfig_Mem1 );
   configurationItemDEM->addChild( configurationItemDEM_EventMemoryConfig );

   m_TestObj->addConfigItem( configurationItemDEM );

   m_TestObj->traverse();
}

// ------------------------------------------------------------------------------------------------

void UTConfiguration::TearDown()
{
   m_TestObj = nullptr;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfiguration, getCategory )
{
   ASSERT_EQ( m_ConfigName, m_TestObj->getCategory() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfiguration, queryItem_exists )
{
   std::vector<std::string> queryString { "DEM", "EventMemoryConfigurationData" };

   std::shared_ptr<ConfigurationItem const> const queryItem = m_TestObj->queryConfigItem( queryString );

   ASSERT_NE( nullptr, queryItem );
   ASSERT_EQ( std::string( "EventMemoryConfigurationData" ), queryItem->getName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfiguration, queryItem_doesNotExist )
{
   std::vector<std::string>                       queryString { "DEM", "ThisNodeDoesNotExist" };
   std::shared_ptr<ConfigurationItem const> const queryItem = m_TestObj->queryConfigItem( queryString );

   ASSERT_EQ( nullptr, queryItem );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfiguration, queryConfigItem_doesNotExist2 )
{
   std::vector<std::string>                       queryString {};
   std::shared_ptr<ConfigurationItem const> const queryItem = m_TestObj->queryConfigItem( queryString );

   ASSERT_EQ( nullptr, queryItem );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfiguration, queryItem_emptyString )
{
   std::vector<std::string>                       queryString { "" };
   std::shared_ptr<ConfigurationItem const> const queryItem = m_TestObj->queryConfigItem( queryString );

   ASSERT_EQ( nullptr, queryItem );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfiguration, addConfigItem_newElement )
{
   std::string const nameNewElement { "newElement" };

   std::unique_ptr<ukernel::ConfigurationItem> new_configItem { std::make_unique<ukernel::ConfigurationItem>( nameNewElement ) };

   tDiaResult const result { m_TestObj->addConfigItem( new_configItem ) };

   ASSERT_EQ( DIA_SUCCESS, result );

   std::vector<std::string>                       queryString { nameNewElement };
   std::shared_ptr<ConfigurationItem const> const queryItem = m_TestObj->queryConfigItem( queryString );

   ASSERT_NE( nullptr, queryItem );
   ASSERT_EQ( std::string( nameNewElement ), queryItem->getName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfiguration, addConfigItem_newElementTwice )
{
   std::string const nameNewElement { "newElement" };

   std::unique_ptr<ukernel::ConfigurationItem> new_configItem { std::make_unique<ukernel::ConfigurationItem>( nameNewElement ) };

   tDiaResult const result { m_TestObj->addConfigItem( new_configItem ) };

   ASSERT_EQ( DIA_SUCCESS, result );
   m_TestObj->traverse();

   std::vector<std::string>                       queryString { nameNewElement };
   std::shared_ptr<ConfigurationItem const> const queryItem = m_TestObj->queryConfigItem( queryString );

   ASSERT_NE( nullptr, queryItem );
   ASSERT_EQ( std::string( nameNewElement ), queryItem->getName() );

   m_TestObj->traverse();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTConfiguration, addConfigItem_noSearchString )
{
   std::string const nameNewElement {};

   std::unique_ptr<ukernel::ConfigurationItem> new_configItem { std::make_unique<ukernel::ConfigurationItem>( nameNewElement ) };

   tDiaResult const result { m_TestObj->addConfigItem( new_configItem ) };

   ASSERT_EQ( DIA_SUCCESS, result );

   std::vector<std::string>                       queryString { nameNewElement };
   std::shared_ptr<ConfigurationItem const> const queryItem = m_TestObj->queryConfigItem( queryString );

   ASSERT_NE( nullptr, queryItem );
   ASSERT_EQ( std::string( nameNewElement ), queryItem->getName() );

   m_TestObj->traverse();
}

// ------------------------------------------------------------------------------------------------

// This test is for addConfigItem( std::unique_ptr<ConfigurationItem>& f_configItem_up ) for the case that f_configItem_up is a nullptr
TEST_F( UTConfiguration, addConfigItem_nullptr )
{
   std::unique_ptr<ukernel::ConfigurationItem> configItem_up { nullptr };
   tDiaResult const                            result { m_TestObj->addConfigItem( configItem_up ) };

   EXPECT_EQ( DIA_FAILED, result );
}

// ------------------------------------------------------------------------------------------------

class MyMockConfiguration
   : public Configuration
{
public:
   MyMockConfiguration( std::string const& f_name )
      : Configuration( f_name )
   {
   }

   void addNullptrConfigItem()
   {
      std::string itemName { "dummy" };

      m_configItems_up.insert( std::pair<std::string, std::shared_ptr<ukernel::ConfigurationItem>>( itemName, nullptr ) );
   }
};

// This test is for coverage of Configuration::queryConfigItem( std::vector<std::string> const& f_queryString, uint32_t const f_queryStringIdx )
// for the case that the warning message "m_configItems_up contains a nullptr as content in this Configuration." is printed
TEST_F( UTConfiguration, queryConfigItemNullptr )
{
   MyMockConfiguration testObject( "MockConfiguration" );

   testObject.addNullptrConfigItem();

   std::vector<std::string>                       queryString { "dummy" };
   std::shared_ptr<ConfigurationItem const> const queryItem = testObject.queryConfigItem( queryString, 0U );

   ASSERT_EQ( nullptr, queryItem );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of Configuration::queryConfigItem( std::vector<std::string> const& f_queryString, uint32_t const f_queryStringIdx )
// for the case that the warning message "Node >> %s << is unknown in Configuration %s. Returning nullptr." is printed
TEST_F( UTConfiguration, queryConfigItemUnknownNode )
{
   MyMockConfiguration testObject( "MockConfiguration" );

   testObject.addNullptrConfigItem();
   std::vector<std::string>                       queryString { "dummy", "dummy2" };
   std::shared_ptr<ConfigurationItem const> const queryItem = testObject.queryConfigItem( queryString );

   ASSERT_EQ( nullptr, queryItem );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of traverse() for the case that confs.second is nullptr
TEST_F( UTConfiguration, traverseNullptr )
{
   MyMockConfiguration testObject( "MockConfiguration" );

   testObject.addNullptrConfigItem();

   testObject.traverse();
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of toString()
TEST_F( UTConfiguration, test_toString )
{
   std::string const result { m_TestObj->toString() };

   ASSERT_EQ( std::string( "" ), result );
}

} // namespace ukernel

} // namespace dia
