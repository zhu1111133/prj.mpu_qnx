// @copyright 2023 ETAS GmbH. All rights reserved.

#include "AuthenticationApp.h"

int main()
{
   // Initialize the xAAP framework
   ara::core::Initialize();

   // Create the context of the port which can be used to build the instance specifier.
   auto executableShortName { ara::core::String( "AuthenticationExecutable" ) };            // This is specified in the execution manifest of the Sensor App
   auto rootSwComponentShortName { ara::core::String( "RootSwComponent_Authentication" ) }; // This is specified in the execution manifest of the Sensor App
   auto instanceSpecifierSeparator { ara::core::String( "/" ) };

   // Build the context of the component using the executable short name and the RootSwComponent short name
   auto context { executableShortName + instanceSpecifierSeparator + rootSwComponentShortName };

   etas::vrte::dia::example::AuthenticationApp::AuthenticationApp authenticationApp( context ); // The pPortPrototype is appended to the context to create the instance specifier.

   // Offer the service
   authenticationApp.Offer();

   // Wait until termination
   // ...

   // Deinitialize the xAAP framework before exiting
   ara::core::Deinitialize();

   return 0;
}
