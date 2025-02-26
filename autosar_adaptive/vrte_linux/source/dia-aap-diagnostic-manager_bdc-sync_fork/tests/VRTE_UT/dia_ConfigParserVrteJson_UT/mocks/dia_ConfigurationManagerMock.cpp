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

ConfigurationManager*                           ConfigurationManager::mConfigmng = 0;
std::list<std::shared_ptr<ConfigurationParser>> ConfigurationManager::m_Parsers {};
bool                                            ConfigurationManager::isReturnNullPtrForGetInstance = false;

ukernel::ConfigurationManager* getInstanceOfConfigurationManager()
{
   ukernel::ConfigurationManager* ConfigurationManager_ptr = nullptr;

   if( false == ConfigurationManager::isReturnNullPtrForGetInstance )
   {
      ConfigurationManager_ptr = ukernel::ConfigurationManager::getInstance();
   }

   return ConfigurationManager_ptr;
}

} // namespace ukernel

} // namespace dia
