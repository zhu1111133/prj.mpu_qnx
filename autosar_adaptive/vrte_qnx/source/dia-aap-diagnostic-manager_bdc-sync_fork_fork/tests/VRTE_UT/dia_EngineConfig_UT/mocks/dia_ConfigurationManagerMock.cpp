//! @copyright 2024 ETAS GmbH. All rights reserved.

#include "dia_ConfigurationManager.h"

namespace dia {

namespace ukernel {

ConfigurationManager* ConfigurationManager::mConfigmng;

ConfigurationManager* ConfigurationManager::getInstance() // to get valid ConfigurationManager* to check in EXPECT_CALL
{
   if( nullptr == mConfigmng )
   {
      mConfigmng = new ConfigurationManager();
   }

   return mConfigmng;
}

ukernel::ConfigurationManager* getInstanceOfConfigurationManager()
{
   return ConfigurationManagerMock::GetDelegatee().getInstanceOfConfigurationManager();
}

} // namespace ukernel

} // namespace dia
