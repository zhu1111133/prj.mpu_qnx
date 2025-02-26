/*!
 * \file
 *
 * \brief      Configuration Manager Class
 *
 * \details    Manager will handle different parser to add new items to uCore Configuration
 *
 * \component  Diagnostics
 *
 * \ingroup    UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include "dia_ConfigurationManager.h"

namespace dia {

namespace ukernel {

ConfigurationManager*                           ConfigurationManager::mConfigmng { nullptr };
std::list<std::shared_ptr<ConfigurationParser>> ConfigurationManager::m_Parsers {};
bool                                            ConfigurationManager::isReturnNullPtrForGetInstance { false };
bool                                            ConfigurationManager::isReturnAddConfigurationParserByFalse { false };

ukernel::ConfigurationManager* getInstanceOfConfigurationManager()
{
   ukernel::ConfigurationManager* configurationManager_p { nullptr };

   if( false == ConfigurationManager::isReturnNullPtrForGetInstance )
   {
      configurationManager_p = ukernel::ConfigurationManager::getInstance();
   }

   return configurationManager_p;
}

} // namespace ukernel

} // namespace dia
