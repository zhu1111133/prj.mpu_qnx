//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "dia_PluginManager.h"

namespace dia {
namespace ukernel {

DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( PluginManager )
bool PluginManager::isReturnNullPtrForGetInstanceOfPluginManager = false;

PluginManager* getInstanceOfPluginManager( )
{
    PluginManager* PluginManager_ptr = nullptr;
    if(false == PluginManager::isReturnNullPtrForGetInstanceOfPluginManager)
    {
        PluginManager_ptr = PluginManager::getInstance( );
    }
   return PluginManager_ptr;
}

// ----------------------------------------------------------------------------------------------------------------------------------------------- //

void releaseInstanceOfPluginManager( )
{
   return PluginManager::deleteInstance( );
}

tDiaResult PluginManager::setup () { return DIA_SUCCESS;}
tDiaResult PluginManager::tearDown () {return DIA_SUCCESS;}

}
}
