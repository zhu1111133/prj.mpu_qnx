//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_CONFIGURATIONMANAGER_H_INCLUDED
#define TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_CONFIGURATIONMANAGER_H_INCLUDED

#include "dia_ConfigurationItem.h"
#include "gmock/gmock.h"
#include <mock_delegatee.h>
#include <vector>
#include <memory>

namespace dia {

namespace ukernel {

class ConfigurationManager
{
public:
   ConfigurationManager()
   {
   }

   //std::shared_ptr<ConfigurationItem const> const queryConfigurationItem( std::vector<std::string> const& f_queryString ) const;
   MOCK_METHOD( const std::shared_ptr<ConfigurationItem const>, queryConfigurationItem, ( std::vector<std::string> const& f_queryString ), ( const ) );
   static ConfigurationManager* getInstance();

   static ConfigurationManager* mConfigmng;
};

extern ukernel::ConfigurationManager* getInstanceOfConfigurationManager();

class ConfigurationManagerMock
   : public MockDelegatee<ConfigurationManagerMock>
{
public:
   virtual ~ConfigurationManagerMock()
   {
   }

   static inline const char* GetMockName()
   {
      return "ConfigurationManagerMock";
   }

   static ukernel::ConfigurationManagerMock& GetDelegatee()
   {
      return MockDelegatee<ukernel::ConfigurationManagerMock>::GetDelegatee();
   }

   MOCK_METHOD( ukernel::ConfigurationManager*, getInstanceOfConfigurationManager, ( ) );
};

} // namespace ukernel

} // namespace dia

#endif // TESTS_VRTE_UT_DIA_ENGINECONFIG_UT_MOCKS_DIA_CONFIGURATIONMANAGER_H_INCLUDED
