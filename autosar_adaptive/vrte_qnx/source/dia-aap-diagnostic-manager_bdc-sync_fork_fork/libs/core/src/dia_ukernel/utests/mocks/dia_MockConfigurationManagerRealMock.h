/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_CONFIGURATION_MANAGER_REAL_MOCK_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_CONFIGURATION_MANAGER_REAL_MOCK_H_INCLUDED

#include "gmock/gmock.h"
#include <dia_ConfigurationManager.h>

namespace dia {

namespace ukernel {

class MockConfigurationManagerRealMock;

class MockConfigurationManagerRealMock
   : public ConfigurationManager
{
public:
   //mock methods
   MOCK_CONST_METHOD1( mock_queryConfigurationItem, std::shared_ptr<ConfigurationItem const> const ( std::vector<std::string> const& ) );
   std::shared_ptr<ConfigurationItem const> const queryConfigurationItem( std::vector<std::string> const& f_queryString ) const
   {
      if( nullptr == s_mockConfigurationManager_p )
      {
         DIA_TR_ERR( "Initialize s_mockConfigurationManager_p" );

         return nullptr;
      }

      return s_mockConfigurationManager_p->mock_queryConfigurationItem( f_queryString );
   }

   MOCK_METHOD2( mock_addConfiguration, tDiaResult( std::string const&, Configuration* ) );
   tDiaResult addConfiguration( std::string const& f_nameString, std::unique_ptr<Configuration> f_config_up )
   {
      if( nullptr == s_mockConfigurationManager_p )
      {
         DIA_TR_ERR( "Initialize s_mockConfigurationManager_p" );

         return DIA_E_ERROR;
      }

      return s_mockConfigurationManager_p->mock_addConfiguration( f_nameString, f_config_up.get() );
   }

   MOCK_METHOD0( mock_loadConfigurations, tDiaResult() );
   tDiaResult loadConfigurations()
   {
      if( nullptr == s_mockConfigurationManager_p )
      {
         DIA_TR_ERR( "Initialize s_mockConfigurationManager_p" );

         return DIA_E_ERROR;
      }

      return s_mockConfigurationManager_p->mock_loadConfigurations();
   }

   MOCK_CONST_METHOD1( mock_getAppendedSubstrings, std::string( std::vector<std::string> const& ) );
   std::string getAppendedSubstrings( std::vector<std::string> const& f_substrings ) const
   {
      if( nullptr == s_mockConfigurationManager_p )
      {
         DIA_TR_ERR( "Initialize s_mockConfigurationManager_p" );

         return "dummy";
      }

      return s_mockConfigurationManager_p->mock_getAppendedSubstrings( f_substrings );
   }

   MOCK_METHOD0( mock_getInstanceOfConfigurationManager, MockConfigurationManagerRealMock * ( ) );
   MOCK_METHOD0( mock_releaseInstanceOfConfigurationManager, void() );

   static MockConfigurationManagerRealMock* s_mockConfigurationManager_p;
};

ConfigurationManager* UTgetInstanceOfConfigurationManagerRealMock();
void UTreleaseInstanceOfConfigurationManagerRealMock();

} // ukernel

} // dia

#endif // DIA_UCORE_DIA_MOCK_CONFIGURATION_MANAGER_REAL_MOCK_H_INCLUDED
