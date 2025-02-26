/*!
 * \file
 *
 * \brief      UT for Configuration Manager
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

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_ConfigurationManager.h>
#include <dia_ConfigurationParser.h>
#include <dia_Profiler.h>

namespace dia {

namespace ukernel {

// ----------------------------------------------------------------------------------------------------------------- //

class ConfigurationParserImpl
   : public ConfigurationParser
{
public:
   ConfigurationParserImpl( std::string const& f_name )
      : ConfigurationParser( f_name )
   {
   }

   ~ConfigurationParserImpl() override
   {
   }

   tDiaResult parseConfiguration( std::unique_ptr<Configuration>& f_cfg_up ) override
   {
      DIA_TR_SCOPE();
      DIA_TR_INF( "Parsing Configuration File" );

      std::string                    configName { "ROOT_Config" };
      std::unique_ptr<Configuration> configuration { std::make_unique<Configuration>( configName ) };

      f_cfg_up = std::move( configuration );

      return DIA_SUCCESS;
   }
};

// ----------------------------------------------------------------------------------------------------------------- //

class UTConfigurationManager
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   ConfigurationManager* m_pManagerPtr;

protected:
   // std::string const              m_ConfigName{ "UT_TestConfig" };
   // std::shared_ptr<Configuration> m_TestObj{ std::make_shared<Configuration>( m_ConfigName ) };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTConfigurationManager::SetUp()
{
   auto spConfigParser = std::make_shared<ConfigurationParserImpl>( "MyParser" );

   ConfigurationManager::addConfigurationParser( spConfigParser );

   m_pManagerPtr = getInstanceOfConfigurationManager();

   ASSERT_NE( nullptr, m_pManagerPtr );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTConfigurationManager::TearDown()
{
   releaseInstanceOfConfigurationManager();
}

// ----------------------------------------------------------------------------------------------------------------- //

//! Scan and install a given folder which does not exists
TEST_F( UTConfigurationManager, addConfiguration )
{
   // create new configuration for this extension
   std::string const              configName { "TEMP_Config2" };
   std::unique_ptr<Configuration> configuration { std::make_unique<Configuration>( configName ) };

   std::unique_ptr<ConfigurationItem> configurationItem1 { std::make_unique<ConfigurationItem>( "DiagnosticCommonProps" ) };

   configurationItem1->setAttributeByID( "ClearDtcLimitation", "clearAllDtcs" );
   configurationItem1->setAttributeByID( "MaxNumberOfRequestCorrectlyReceivedResponsePending", 20 );

   configuration->addConfigItem( configurationItem1 );

   m_pManagerPtr->addConfiguration( "TEMP_Config2", std::move( configuration ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationManager, queryConfigurationItem_exists )
{
   // create new configuration for this extension
   std::string const              configName { "TEMP_Config2" };
   std::unique_ptr<Configuration> configuration { std::make_unique<Configuration>( configName ) };

   std::string const nameNewElement { "DiagnosticCommonProps" };

   std::unique_ptr<ConfigurationItem> configurationItem1 { std::make_unique<ConfigurationItem>( nameNewElement ) };

   configurationItem1->setAttributeByID( "ClearDtcLimitation", "clearAllDtcs" );
   configurationItem1->setAttributeByID( "MaxNumberOfRequestCorrectlyReceivedResponsePending", 20 );

   configuration->addConfigItem( configurationItem1 );

   m_pManagerPtr->addConfiguration( "Config2", std::move( configuration ) );

   std::vector<std::string>                       queryString { nameNewElement };
   std::shared_ptr<ConfigurationItem const> const queryItem1 = m_pManagerPtr->queryConfigurationItem( queryString );
   std::shared_ptr<ConfigurationItem const> const queryItem2 = queryConfigurationItem( queryString );

   ASSERT_NE( nullptr, queryItem1 );
   ASSERT_EQ( queryItem1, queryItem2 );
   ASSERT_EQ( std::string( nameNewElement ), queryItem1->getName() );
   ASSERT_EQ( std::string( nameNewElement ), queryItem2->getName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationManager, queryConfigurationItem_doesNotExist )
{
   std::string const nameNewElement { "DiagnosticCommonProps" };

   std::vector<std::string>                       queryString { nameNewElement };
   std::shared_ptr<ConfigurationItem const> const queryItem1 = m_pManagerPtr->queryConfigurationItem( queryString );
   std::shared_ptr<ConfigurationItem const> const queryItem2 = queryConfigurationItem( queryString );

   ASSERT_EQ( nullptr, queryItem1 );
   ASSERT_EQ( nullptr, queryItem2 );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is for coverage of ConfigurationManager::addConfiguration( std::string const& f_nameString, std::unique_ptr<Configuration> f_config_up )
// for the case that f_config_up is a nullptr
TEST_F( UTConfigurationManager, addConfiguration_nullptr )
{
   EXPECT_EQ( DIA_FAILED, m_pManagerPtr->addConfiguration( "TEMP_Config2", nullptr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is for coverage of ConfigurationManager::loadConfigurations()
// for the case that the method generates the trace "Parser is a nullptr."
TEST_F( UTConfigurationManager, loadConfigurations_nullptr_usecase_1 )
{
   class MyMockConfigurationManager
      : public ConfigurationManager
   {
public:
      // Constructor that takes a name and passes it to the base class constructor
      MyMockConfigurationManager()
         : ConfigurationManager()
      {
      }

      static void addNullParser()
      {
         // Add a nullptr parser to the ConfigurationManager
         ConfigurationManager::m_parsers.push_back( nullptr );
      }

      static void cleanup()
      {
         // Remove the nullptr parser from the ConfigurationManager
         ConfigurationManager::m_parsers.pop_back();
      }
   };

   // Call the addNullParser method, which should add a nullptr parser to the ConfigurationManager
   MyMockConfigurationManager::addNullParser();

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_pManagerPtr->loadConfigurations() );

   MyMockConfigurationManager::cleanup();
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is for coverage of ConfigurationManager::loadConfigurations() for the case that a parser returns a nullptr
TEST_F( UTConfigurationManager, loadConfigurations_nullptr_usecase_2 )
{
   // Define a mock configuration parser that inherits from the ConfigurationParser class
   class MyMockConfigurationParser
      : public ConfigurationParser
   {
public:
      // Constructor that takes a name and passes it to the base class constructor
      MyMockConfigurationParser( std::string const& f_name )
         : ConfigurationParser( f_name )
      {
      }

      // Override the parseConfiguration method to return a nullptr configuration
      tDiaResult parseConfiguration( std::unique_ptr<Configuration>& f_cfg_up ) override
      {
         // Set the configuration pointer to nullptr
         f_cfg_up = nullptr;

         // Return success
         return DIA_SUCCESS;
      }
   };

   auto mockConfigParser_sp = std::make_shared<MyMockConfigurationParser>( "MyParser" );

   // Add the mock configuration parser to the ConfigurationManager
   ConfigurationManager::addConfigurationParser( mockConfigParser_sp );

   // Call the loadConfigurations method, which should use the mock configuration parser
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_pManagerPtr->loadConfigurations() );

   // same call with Meterpoint active
   bool measuringActive { Profiler::isActivated() };

   if( measuringActive )
   {
      Profiler::deactivate();
   }
   else
   {
      Profiler::activate();
   }

   // Call the loadConfigurations method, which should use the mock configuration parser
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_pManagerPtr->loadConfigurations() );

   // set to original values
   if( measuringActive )
   {
      Profiler::activate();
   }
   else
   {
      Profiler::deactivate();
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is for coverage of ConfigurationManager::addConfigurationParser() with nullptr argument
TEST_F( UTConfigurationManager, addConfigurationParser_argument_nullptr )
{
   std::shared_ptr<ConfigurationParser> parser_sp { nullptr };

   EXPECT_FALSE( ConfigurationManager::addConfigurationParser( parser_sp ) );
}

} // namespace ukernel

} // namespace dia
