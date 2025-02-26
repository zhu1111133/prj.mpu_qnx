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
 */
#ifndef DIA_UCORE_DIA_MOCK_CONFIGURATION_MANAGER_REAL_MOCK_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_CONFIGURATION_MANAGER_REAL_MOCK_H_INCLUDED

#include "gmock/gmock.h"
#include <dia_ConfigurationManager.h>

using namespace dia::ukernel;
using namespace dia;

namespace dia {

namespace ukernel {

class MockConfigurationManagerRealMock;

MockConfigurationManagerRealMock* mockConfigurationManager_p = nullptr;

class MockConfigurationManagerRealMock
   : public ConfigurationManager
{
public:
   //mock methods
   MOCK_CONST_METHOD1( mock_queryConfigurationItem, std::shared_ptr<ConfigurationItem const> const ( std::vector<std::string> const& ) );
   std::shared_ptr<ConfigurationItem const> const queryConfigurationItem( std::vector<std::string> const& f_queryString ) const
   {
      if( nullptr == mockConfigurationManager_p )
      {
         DIA_TR_ERR( "Initialize mockConfigurationManager_p" );

         return nullptr;
      }

      return mockConfigurationManager_p->mock_queryConfigurationItem( f_queryString );
   }

   MOCK_METHOD2( mock_addConfiguration, tDiaResult( std::string const&, Configuration* ) );
   tDiaResult addConfiguration( std::string const& f_nameString, std::unique_ptr<Configuration> f_config_up )
   {
      if( nullptr == mockConfigurationManager_p )
      {
         DIA_TR_ERR( "Initialize mockConfigurationManager_p" );

         return DIA_E_ERROR;
      }

      return mockConfigurationManager_p->mock_addConfiguration( f_nameString, f_config_up.get() );
   }

   MOCK_METHOD0( mock_loadConfigurations, tDiaResult() );
   tDiaResult loadConfigurations()
   {
      if( nullptr == mockConfigurationManager_p )
      {
         DIA_TR_ERR( "Initialize mockConfigurationManager_p" );

         return DIA_E_ERROR;
      }

      return mockConfigurationManager_p->mock_loadConfigurations();
   }

   MOCK_CONST_METHOD1( mock_getAppendedSubstrings, std::string( std::vector<std::string> const& ) );
   std::string getAppendedSubstrings( std::vector<std::string> const& f_substrings ) const
   {
      if( nullptr == mockConfigurationManager_p )
      {
         DIA_TR_ERR( "Initialize mockConfigurationManager_p" );

         return "dummy";
      }

      return mockConfigurationManager_p->mock_getAppendedSubstrings( f_substrings );
   }

   MOCK_METHOD0( mock_getInstanceOfConfigurationManager, MockConfigurationManagerRealMock * ( ) );
   MOCK_METHOD0( mock_releaseInstanceOfConfigurationManager, void() );
};

// mocks for global functions under ConfigurationManager
ConfigurationManager* getInstanceOfConfigurationManager()
{
   if( nullptr == mockConfigurationManager_p )
   {
      DIA_TR_ERR( "Initialize mockConfigurationManager_p" );

      return nullptr;
   }

   return mockConfigurationManager_p->mock_getInstanceOfConfigurationManager();
}

void releaseInstanceOfConfigurationManager()
{
   if( nullptr == mockConfigurationManager_p )
   {
      DIA_TR_ERR( "Initialize mockConfigurationManager_p" );
   }

   return mockConfigurationManager_p->mock_releaseInstanceOfConfigurationManager();
}

std::shared_ptr<ConfigurationItem const> const ConfigurationManager::queryConfigurationItem( std::vector<std::string> const& f_queryString ) const
{
   if( nullptr == mockConfigurationManager_p )
   {
      DIA_TR_ERR( "Initialize mockConfigurationManager_p" );

      return nullptr;
   }

   return mockConfigurationManager_p->mock_queryConfigurationItem( f_queryString );
}

}

}

#endif // DIA_UCORE_DIA_MOCK_CONFIGURATION_MANAGER_REAL_MOCK_H_INCLUDED
