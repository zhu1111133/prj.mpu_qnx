/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "dia_MockInitialize_ukernel.h"

#include <dia_ThreadMonitor.h>
#include <dia_MockThreadMonitor.h>

#include <dia_StringComposer.h>
#include <dia_MockStringComposer.h>

#include <dia_RandomGenerator.h>
#include <dia_MockRandomGenerator.h>

#include <dia_HashCalculator.h>
#include <dia_MockHashCalculator.h>

#include <dia_PluginManager.h>
#include <dia_MockPluginManager.h>

#include <dia_InterfaceManager.h>
#include <dia_MockInterfaceManager.h>

#include <dia_MockApplicationStateManager.h>
#include <dia_MockMicroCore.h>

#include <dia_MockContextManager.h>
#include <dia_MockAdapterManager.h>

#include <dia_ConfigurationManager.h>
#include <dia_MockConfigurationManager.h>

namespace dia {

namespace ukernel {

/*
 * Initialize all function pointers for mocked classes of ukernel here
 */
void initializeMocks_ukernel()
{
   // initialize mock of plugin manager
   setPluginManagerFunctionPointers
   (
      UTgetInstanceOfPluginManager,
      UTreleaseInstanceOfPluginManager
   );

   // initialize mock of plugin manager
   setInterfaceManagerFunctionPointers
   (
      UTgetInstanceOfInterfaceManager,
      UTreleaseInstanceOfInterfaceManager
   );

   // initialize mock of ThreadMonitor
   setThreadMonitorFunctionPointers
   (
      UTcreateInstanceOfThreadMonitor,
      UTgetInstanceOfThreadMonitor,
      UTreleaseInstanceOfThreadMonitor,
      UTshutdownInstanceOfThreadMonitor
   );

   // initialize mock of StringComposer
   dia_setStringComposerFunctionPointers
   (
      dia_UTgetInstanceOfStringComposer,
      dia_UTreleaseInstanceOfStringComposer
   );

   // initialize mock of RandomGenerator
   setRandomGeneratorFunctionPointers
   (
      UTgetInstanceOfRandomGenerator,
      UTreleaseInstanceOfRandomGenerator
   );

   // initialize mock of HashCalculator
   setHashCalculatorFunctionPointers
   (
      UTgetInstanceOfHashCalculator,
      UTreleaseInstanceOfHashCalculator
   );

   // initialize mock of ApplicationStateManager
   setApplicationStateManagerFunctionPointers
   (
      UTgetInstanceOfApplicationStateManager,
      UTreleaseInstanceOfApplicationStateManager
   );

   // initialize mock of MicorCore
   setMicroCoreFunctionPointers
   (
      UTcreateInstanceOfMicroCore,
      UTgetInstanceOfMicroCore,
      UTreleaseInstanceOfMicroCore
   );

   setContextManagerFunctionPointers
   (
      UTgetInstanceOfContextManager,
      UTreleaseInstanceOfContextManager
   );

   setAdapterManagerFunctionPointers
   (
      UTgetInstanceOfAdapterManager,
      UTreleaseInstanceOfAdapterManager
   );

   setConfigurationManagerFunctionPointers
   (
      UTgetInstanceOfConfigurationManager,
      UTreleaseInstanceOfConfigurationManager
   );
}

// ------------------------------------------------------------------------------------------------

void resetSingletons()
{
   auto ctxtMgr_p { ukernel::getInstanceOfContextManager() };

   if( nullptr != ctxtMgr_p )
   {
      ctxtMgr_p->setShutdownMode( false );
      ctxtMgr_p->resetInstance();
   }
   // auto interfaceMgr_p { getInstanceOfInterfaceManager() };
   // if( nullptr != interfaceMgr_p )
   // {
   //    interfaceMgr_p->setShutdownMode( false );
   //    interfaceMgr_p->resetInstance();
   // }

   // auto pluginManager_p { getInstanceOfPluginManager() };
   // if( nullptr != pluginManager_p )
   // {
   //    pluginManager_p->setShutdownMode( false );
   //    pluginManager_p->resetInstance();
   // }

   auto adapterManager_p { getInstanceOfAdapterManager() };

   if( nullptr != adapterManager_p )
   {
      adapterManager_p->setShutdownMode( false );
      adapterManager_p->resetInstance();
   }

   auto appStateManager_p { getInstanceOfApplicationStateManager() };

   if( nullptr != appStateManager_p )
   {
      appStateManager_p->setShutdownMode( false );
      appStateManager_p->resetInstance();
   }
}

} // namespace ukernel

} // namespace dia
