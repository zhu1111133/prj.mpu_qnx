/*!
 * \file       dia_PluginManager.cpp
 *
 * \brief      Fake implementation of PluginManager
 *
 * \ingroup    mock
 *
 * \copyright  (c) 2018-2019 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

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

tDiaResult PluginManager::setup () { return DIA_SUCCESS;};                                                                    \
tDiaResult PluginManager::tearDown () {return DIA_SUCCESS;};

}
}
