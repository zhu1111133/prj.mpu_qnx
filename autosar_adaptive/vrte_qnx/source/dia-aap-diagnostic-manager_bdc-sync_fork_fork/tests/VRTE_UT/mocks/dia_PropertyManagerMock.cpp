//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "dia_PropertyManager.h"

namespace dia {

namespace props {

std::unique_ptr<PropertyManager> PropertyManager::mPropertyMng = nullptr;

bool PropertyManager::isReturnNullPtrForGetInstance = false;

props::PropertyManager* getInstanceOfPropertyManager()
{
   props::PropertyManager* PropertyManager_ptr = nullptr;

   if( false == PropertyManager::isReturnNullPtrForGetInstance )
   {
      PropertyManager_ptr = props::PropertyManager::getInstance();
   }

   return PropertyManager_ptr;
}

void releaseInstanceOfPropertyManager()
{
   props::PropertyManager::deleteInstance();
}

} // namespace ukernel

} // namespace dia
