//! @copyright 2024 ETAS GmbH. All rights reserved.

#include "LogTransferApp.h"
#include <ara/core/initialization.h>
#include <ara/core/instance_specifier.h>
#include <ara/core/promise.h>
#include <ara/core/string_view.h>

std::promise<void> m_TerminateProcessPromise;

int main()
{
   // Initialize the xAAP framework
   ara::core::Initialize();

   // Create the context of the port which can be used to build the instance specifier.
   auto executableShortName { ara::core::String( "LogTransferApp" ) };                          // This is specified in the execution manifest of the LogTransferApp
   auto rootSwComponentShortName { ara::core::String( "LogTransferProcess_RootSwComponent" ) }; // This is specified in the execution manifest of the LogTransferApp
   auto instanceSpecifierSeparator { ara::core::String( "/" ) };

   // Build the context of the component using the executable short name and the RootSwComponent short name
   auto context { executableShortName + instanceSpecifierSeparator + rootSwComponentShortName };

   etas::vrte::dia::example::logtransferapp::LogTransferApp logTransferApp( context ); // The pPortPrototype is appended to the context to create the instance specifier.

   // Offer the service
   logTransferApp.Offer();

   // Wait until termination.
   auto waitForTerminateProcessFuture { m_TerminateProcessPromise.get_future() };

   waitForTerminateProcessFuture.get();

   // Deinitialize the xAAP framework before exiting
   ara::core::Deinitialize();

   return 0;
}
