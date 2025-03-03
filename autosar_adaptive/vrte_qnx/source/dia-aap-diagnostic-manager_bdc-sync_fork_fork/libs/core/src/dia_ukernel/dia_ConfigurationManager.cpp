/*!
 * \file
 *
 * \brief      Configuration Manager Class
 *
 * \details    Manager will handle different parser to add new items to uCore Configuration
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_core.h"
#include "dia_ConfigurationManager.h"
#include <dia_Profiler.h>

#ifdef DIA_ENABLE_DBG_TRACE
#include <dia_TraceConfigManagerParameters.h>
#endif

// 3rd library headers

// C++ standard library headers
#include <stdlib.h> // exit, EXIT_FAILURE


namespace dia {

namespace ukernel {

std::list<std::shared_ptr<ConfigurationParser>> ConfigurationManager::m_parsers;

//-----------------------------------------------------------------------------

DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( ConfigurationManager )

//-----------------------------------------------------------------------------

t_ConfigurationManagerFP g_getInstanceOfConfigurationManagerFP = ConfigurationManager::getInstance;
t_voidFP g_releaseInstanceOfConfigurationManagerFP = ConfigurationManager::deleteInstance;

//-----------------------------------------------------------------------------

void setConfigurationManagerFunctionPointers
(
   t_ConfigurationManagerFP getInstanceOfConfigurationManager,
   t_voidFP                 releaseInstanceOfConfigurationManager
)
{
   DIA_TR_SCOPE();
   g_getInstanceOfConfigurationManagerFP     = getInstanceOfConfigurationManager;
   g_releaseInstanceOfConfigurationManagerFP = releaseInstanceOfConfigurationManager;
}

//-----------------------------------------------------------------------------

void getConfigurationManagerFunctionPointers
(
   t_ConfigurationManagerFP& f_getInstanceOfConfigurationManager_fp,
   t_voidFP&                 f_releaseInstanceOfConfigurationManager_fp
)
{
   f_getInstanceOfConfigurationManager_fp     = g_getInstanceOfConfigurationManagerFP;
   f_releaseInstanceOfConfigurationManager_fp = g_releaseInstanceOfConfigurationManagerFP;
}

//-----------------------------------------------------------------------------

ConfigurationManager* getInstanceOfConfigurationManager()
{
   return g_getInstanceOfConfigurationManagerFP();
}

//-----------------------------------------------------------------------------

void releaseInstanceOfConfigurationManager()
{
   return g_releaseInstanceOfConfigurationManagerFP();
}

//-----------------------------------------------------------------------------

// global method to get access to a ConfigurationItem directly
// To make life for dev easier
std::shared_ptr<ConfigurationItem const> const queryConfigurationItem( std::vector<std::string> const& f_queryString )
{
   DIA_TR_SCOPE();
   std::shared_ptr<ConfigurationItem const> element { nullptr };

   ConfigurationManager const* const pConfigurationManager { getInstanceOfConfigurationManager() };

   if( nullptr != pConfigurationManager )
   {
      // Path to ConfigItem
      element = pConfigurationManager->queryConfigurationItem( f_queryString );
   }
   else
   {
      DIA_TR_WRN( "getInstanceOfConfigurationManager() returned a nullptr." );
   }

   return element;
}

//-----------------------------------------------------------------------------

ConfigurationManager::ConfigurationManager()   // : Manager<Configuration, UID>( "ConfigurationManager" )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

ConfigurationManager::~ConfigurationManager() noexcept
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

tDiaResult ConfigurationManager::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult ConfigurationManager::tearDown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult ConfigurationManager::addConfiguration( std::string const& f_nameString, std::unique_ptr<Configuration> f_config_up )
{
   DIA_TR_SCOPE();
   tDiaResult result { DIA_SUCCESS };

   if( nullptr != f_config_up )
   {
      DIA_TR_INF( "Got Config with main Name    : %s", f_config_up->getName() );
      DIA_TR_INF( "Got Config with main Category: %s", f_config_up->getCategory() );

      // show details about the configuration (debug logging needs to be enalbed)
      f_config_up->traverse();
      DIA_TR_INF( "Adding new Configuration: %s", f_nameString );
      m_configurations.insert( std::pair<std::string, std::unique_ptr<Configuration>>( f_nameString, std::move( f_config_up ) ) );
   }
   else
   {
      DIA_TR_WRN( "Configuration is a nullptr!" );
      result = DIA_FAILED;
   }

   return result;
}

//-----------------------------------------------------------------------------

tDiaResult ConfigurationManager::loadConfigurations()
{
   DIA_TR_INF( "%u Configuration-Parser(s) found", m_parsers.size() );

   // iterate over all registered Configuration Parser
   //  - for each parser:
   //    parse configuration and add to our internal Configuration Tree
   for( auto const& parser : m_parsers )
   {
      if( nullptr != parser )
      {
         DIA_METERING_POINT( dia::ukernel::METERPT_LOAD_CONFIG_ENTER, parser->getName() );
         std::unique_ptr<Configuration> config;
         parser->parseConfiguration( config );
         DIA_METERING_POINT( dia::ukernel::METERPT_LOAD_CONFIG_EXIT, parser->getName() );

         if( nullptr != config )
         {
            addConfiguration( parser->getName(), std::move( config ) );
         }
         else
         {
            DIA_TR_ERR( "Parser returned a nullptr." );

            return DIA_E_INVALID_POINTER;
         }
      }
      else
      {
         DIA_TR_ERR( "Parser is a nullptr." );

         return DIA_E_INVALID_POINTER;
      }
   }

   #ifdef DIA_ENABLE_DBG_TRACE
   TraceParameters( "DoIP", "UDS", "uCore" );
   TraceParameters( "DoIp_FlatCfg", "UDS2", "UCore2" );
   #endif

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

std::shared_ptr<ConfigurationItem const> const ConfigurationManager::queryConfigurationItem( std::vector<std::string> const& f_queryString ) const
{
   DIA_TR_SCOPE();
   std::shared_ptr<ConfigurationItem const> result;

   // search in our complete repo (could contain multiple configurations)
   for( auto const& child : m_configurations )
   {
      if( nullptr != child.second )
      {
         DIA_DBG_TR_INF( "Checking %s for search item.", child.first );
         std::shared_ptr<ConfigurationItem const> tmp_result { child.second->queryConfigItem( f_queryString ) };

         if( nullptr == tmp_result )
         {
            DIA_TR_INF( "tmp_result is a nullptr in Configuration %s. Search string: %s", child.first, getAppendedSubstrings( f_queryString ) );
         }
         else
         {
            result = tmp_result;
            DIA_TR_INF( "Returning Item %s from Configuration %s", result->getName(), child.first );
            // \TODO: check if it is enough to return the first hit
            break;
         }
      }
   }

   if( nullptr == result )
   {
      DIA_TR_INF( "result is a nullptr in all configurations. Search string: %s", getAppendedSubstrings( f_queryString ) );
   }

   return result;
}

//-----------------------------------------------------------------------------

std::string ConfigurationManager::getAppendedSubstrings( std::vector<std::string> const& f_substrings ) const
{
   std::string overallString;

   for( auto const& v : f_substrings )
   {
      overallString += v + " ";
   }

   if( !overallString.empty() )
   {
      // remove final blank, because this shall only be put as delimiter between existing substrings
      overallString.pop_back();
   }

   return overallString;
}

} // namespace ukernel

} // namespace dia
