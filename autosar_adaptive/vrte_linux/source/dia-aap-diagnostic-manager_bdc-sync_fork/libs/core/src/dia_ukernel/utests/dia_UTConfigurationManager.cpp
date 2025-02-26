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
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_ConfigurationManager.h>
#include <dia_ConfigurationParser.h>

namespace dia {

namespace ukernel {

// ----------------------------------------------------------------------------------------------------------------- //

class ConfigurationParserImpl
   : public ukernel::ConfigurationParser
{
public:
   ConfigurationParserImpl( std::string const& f_Name )
      : ConfigurationParser( f_Name )
   {
   }

   ~ConfigurationParserImpl() override
   {
   }

   tDiaResult parseConfiguration( std::unique_ptr<ukernel::Configuration>& f_upCfg ) override
   {
      DIA_TR_SCOPE();
      DIA_TR_INF( "Parsing Configuration File" );

      std::string                             configName { "ROOT_Config" };
      std::unique_ptr<ukernel::Configuration> configuration { std::make_unique<ukernel::Configuration>( configName ) };

      f_upCfg = std::move( configuration );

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

   ukernel::ConfigurationManager::addConfigurationParser( spConfigParser );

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
   std::string const                       configName { "TEMP_Config2" };
   std::unique_ptr<ukernel::Configuration> configuration { std::make_unique<ukernel::Configuration>( configName ) };

   std::unique_ptr<ukernel::ConfigurationItem> configurationItem1 { std::make_unique<ukernel::ConfigurationItem>( "DiagnosticCommonProps" ) };

   configurationItem1->setAttributeByID( "clearDtcLimitation", "clearAllDtcs" );
   configurationItem1->setAttributeByID( "maxNumberOfRequestCorrectlyReceivedResponsePending", 20 );

   configuration->addConfigItem( configurationItem1 );

   m_pManagerPtr->addConfiguration( "TEMP_Config2", std::move( configuration ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTConfigurationManager, queryConfigurationItem_exists )
{
   // create new configuration for this extension
   std::string const                       configName { "TEMP_Config2" };
   std::unique_ptr<ukernel::Configuration> configuration { std::make_unique<ukernel::Configuration>( configName ) };

   std::string const nameNewElement { "DiagnosticCommonProps" };

   std::unique_ptr<ukernel::ConfigurationItem> configurationItem1 { std::make_unique<ukernel::ConfigurationItem>( nameNewElement ) };

   configurationItem1->setAttributeByID( "clearDtcLimitation", "clearAllDtcs" );
   configurationItem1->setAttributeByID( "maxNumberOfRequestCorrectlyReceivedResponsePending", 20 );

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

} // namespace ukernel

} // namespace dia
