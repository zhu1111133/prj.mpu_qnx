//! @copyright 2019-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_DIA_CONFIGURATIONMANAGER_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DIA_CONFIGURATIONMANAGER_H_INCLUDED


#include "dia_core.h"
#include "dia_Manager.h"
#include "dia_Plugin.h"
#include "dia_ConfigurationParser.h"
#include "dia_Configuration.h"
#include "dia_ConfigurationItem.h"
#include <list>
#include "gmock/gmock.h"

namespace dia {

namespace ukernel {

class ConfigurationManager
{
public:
   virtual ~ConfigurationManager()
   {
   }

   MOCK_METHOD( std::shared_ptr<ConfigurationItem const> const, queryConfigurationItem, ( std::vector<std::string> const& f_queryString ), ( const ) );

   MOCK_METHOD( tDiaResult, addConfiguration, ( std::string const& f_nameString, std::unique_ptr<Configuration> f_config_up ) );

   // Not possible to mock static methods
   static bool addConfigurationParser( std::shared_ptr<ConfigurationParser> const& f_Parser )
   {
      DIA_TR_SCOPE();

      m_Parsers.push_back( f_Parser );

      return !isReturnAddConfigurationParserByFalse;
   }

   // definition of
   static ConfigurationManager* getInstance()
   {
      if( nullptr == mConfigmng )
      {
         mConfigmng = new ConfigurationManager();
      }

      return mConfigmng;
   }

   static void deleteInstance()
   {
      if( nullptr != mConfigmng )
      {
         delete mConfigmng;
      }
      mConfigmng = nullptr;
   }

   //! Constructor. Since we want a Singleton we made this constructor protected.
   ConfigurationManager()
   {
   }

   static ConfigurationManager* mConfigmng;
   //! Repo of parser which can be added to the Manager. The parsers are called within constructor.
   static std::list<std::shared_ptr<ConfigurationParser>> m_Parsers;
   //! Configuration Repo
   std::map<std::string, std::unique_ptr<Configuration>> m_Configurations;
   static bool                                           isReturnNullPtrForGetInstance;
   static bool                                           isReturnAddConfigurationParserByFalse;
};

extern ConfigurationManager* getInstanceOfConfigurationManager();

//void releaseInstanceOfConfigurationManager( );

class ConfigurationManagerHelper
{
public:
   //! Mock function returning DIA_SUCCESS
   template<class T>
   static tDiaResult readConfigValue( std::vector<std::string>, std::string const&, T& )
   {
      return DIA_SUCCESS;
   }
};

} // namespace ukernel

} // namespace dia


#endif // TESTS_VRTE_UT_MOCKS_DIA_CONFIGURATIONMANAGER_H_INCLUDED
