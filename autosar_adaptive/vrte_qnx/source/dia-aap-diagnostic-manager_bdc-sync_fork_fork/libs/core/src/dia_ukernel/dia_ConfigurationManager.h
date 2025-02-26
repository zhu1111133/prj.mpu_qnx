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
#ifndef DIA_UCORE_CONFIGURATION_MANAGER_H_INCLUDED
#define DIA_UCORE_CONFIGURATION_MANAGER_H_INCLUDED
// project headers
#include "dia_core.h"
#include "dia_Manager.h"
#include "dia_Plugin.h"
#include "dia_ConfigurationParser.h"
#include "dia_Configuration.h"

// 3rd library headers

// C++ standard library headers
#include <memory>
#include <string>


namespace dia {

namespace ukernel {

//! \startuml
//!   !include dia_ukernel/docs/model/ConfigurationManager/static_structure_configuration_management.plantuml!0
//! \enduml
class ConfigurationManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR_WITH_SETUP_AND_TEARDOWN( ConfigurationManager );

public:
   //! Destroy the Plugin Manager object
   virtual ~ConfigurationManager() noexcept;

   //! Get a configuration item identified by Tree-Path: e.g. { "ROOT_Config", "DEM", "EventRecordData"}
   //!
   //! \param[in] f_queryString -- Input search path for Configuration-Tree (will be changed during traversal --> NO const reference)
   //!
   //! \return std::shared_ptr<ConfigurationItem const> const
   //!
   virtual std::shared_ptr<ConfigurationItem const> const queryConfigurationItem( std::vector<std::string> const& f_queryString ) const;

   //! Add a new configuration to the Manager
   //!
   //! \param[in] f_nameString -- Name of the new configuration which shall be added
   //! \param[in] f_config_up  -- New configuration
   //!
   //! \return tDiaResult
   //!
   virtual tDiaResult addConfiguration( std::string const& f_nameString, std::unique_ptr<Configuration> f_config_up );

   //! Load all configurations via the provided configuration parsers.
   //!
   //! \return tDiaResult
   //!
   virtual tDiaResult loadConfigurations();

   //! Add new parser to the configuration manager
   //!
   //! \param[in] f_parser_sp -- Parser used to create a configuration tree
   //!
   //! \retval true -- after adding the parser
   //! \retval false -- if f_parser_sp is a nullptr
   //!
   //! \TODO: Should the parser be a unique_ptr?
   static bool addConfigurationParser( std::shared_ptr<ConfigurationParser> const& f_parser_sp )
   {
      DIA_TR_SCOPE();
      bool retValue { false };

      if( nullptr != f_parser_sp )
      {
         m_parsers.push_back( f_parser_sp );
         retValue = true;
      }

      return retValue;
   }

protected:
   //! Constructor. Since we want a Singleton we made this constructor protected.
   ConfigurationManager();

   //! Repo of parser which can be added to the Manager. The parsers are called within constructor.
   static std::list<std::shared_ptr<ConfigurationParser>> m_parsers;


   //! Get an overall string which appends all substrings of the vector with a blank in between
   //!
   //! \param[in] f_substrings -- vector of substrings which shall be put together into one big string
   //!
   //! \return std::string - overall string consisting of appended substrings
   //!
   virtual std::string getAppendedSubstrings( std::vector<std::string> const& f_substrings ) const;

private:
   //! Configuration Repo
   std::map<std::string, std::unique_ptr<Configuration>> m_configurations;
};

//! Get the element behind the search string (if available otherwise return nullptr)
//!
//! \param[in] f_queryString -- Search string
//!
//! \return Configuration Item if available, otherwise nullptr.
std::shared_ptr<ConfigurationItem const> const queryConfigurationItem( std::vector<std::string> const& f_queryString );

ConfigurationManager* getInstanceOfConfigurationManager();
void releaseInstanceOfConfigurationManager();

using t_ConfigurationManagerFP = ConfigurationManager * ( * ) ();
using t_voidFP                 = void ( * ) ();

extern t_ConfigurationManagerFP g_getInstanceOfConfigurationManagerFP;
extern t_voidFP                 g_releaseInstanceOfConfigurationManagerFP;

void setConfigurationManagerFunctionPointers
(
   t_ConfigurationManagerFP getInstanceOfConfigurationManager,
   t_voidFP                 releaseInstanceOfConfigurationManager
);

void getConfigurationManagerFunctionPointers
(
   t_ConfigurationManagerFP& f_getInstanceOfConfigurationManager_fp,
   t_voidFP&                 f_releaseInstanceOfConfigurationManager_fp
);

class ConfigurationManagerHelper
{
public:
   //! Read attribute from config tree
   //!
   //! \param[in] f_searchPath   -- Search path for configuration tree
   //! \param[in] f_attrIDString -- Name of the attribute we want to read
   //! \param[out] f_value       -- if attribute exists, we will assign variable with stored value
   //!
   //! \retval DIA_SUCCESS -- if attribute could be read
   //! \retval DIA_FAILED  -- otherwise
   template<class T>
   static tDiaResult readConfigValue( std::vector<std::string> f_searchPath, std::string const& f_attrIDString, T& f_value )
   {
      DIA_TR_SCOPE();

      tDiaResult                                 retVal { DIA_FAILED };
      ukernel::ConfigurationManager const* const configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

      if( nullptr != configurationManager_p )
      {
         // query configuration item
         auto const configItem_sp = configurationManager_p->queryConfigurationItem( f_searchPath );

         if( nullptr != configItem_sp )
         {
            retVal = configItem_sp->getAttributeByID( f_attrIDString, f_value );

            if( DIA_SUCCESS != retVal )
            {
               DIA_TR_INF( "%s not found in configuration.", f_attrIDString );
            }
         }
         else
         {
            DIA_TR_INF( "configItem_sp is a nullptr" );
         }
      }
      else
      {
         DIA_TR_ERR( "configurationManager_p is a nullptr" );
      }

      return retVal;
   }
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_CONFIGURATION_MANAGER_H_INCLUDED
