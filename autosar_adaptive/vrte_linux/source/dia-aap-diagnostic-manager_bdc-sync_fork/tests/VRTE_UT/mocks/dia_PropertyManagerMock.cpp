/*!
 * \file
 *
 * \brief      Property Manager Class
 *
 * \details    Manager will handle different property bags to store variables
 *
 * \component  Diagnostics
 *
 * \ingroup    UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include "dia_PropertyManager.h"

namespace dia {
namespace props {

PropertyManager* PropertyManager::mPropertyMng = nullptr;

bool PropertyManager::isReturnNullPtrForGetInstance = false;

props::PropertyManager* getInstanceOfPropertyManager( )
{
    props::PropertyManager* PropertyManager_ptr = nullptr;
    if(false == PropertyManager::isReturnNullPtrForGetInstance)
    {
        PropertyManager_ptr = props::PropertyManager::getInstance();
    }
    return PropertyManager_ptr;
}

} // namespace ukernel
} // namespace dia


