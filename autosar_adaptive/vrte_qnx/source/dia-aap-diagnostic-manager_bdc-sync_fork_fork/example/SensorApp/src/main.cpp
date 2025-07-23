//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "CpuLoadComponent.h"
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
   auto executableShortName { ara::core::String( "SensorApp" ) };                   // This is specified in the execution manifest of the Sensor App
   auto rootSwComponentShortName { ara::core::String( "RootSwComponent_Sensor" ) }; // This is specified in the execution manifest of the Sensor App
   auto instanceSpecifierSeparator { ara::core::String( "/" ) };

   // Build the context of the component using the executable short name and the RootSwComponent short name
   auto context { executableShortName + instanceSpecifierSeparator + rootSwComponentShortName };

   bosch::vrte::dia::example::sensorapp::CpuLoadComponent cpuUsage( context ); // The pPortPrototype is appended to the context to create the instance specifier.

   // Offer the service
   cpuUsage.OfferService();

   //Wait until termination..
   auto waitForTerminateProcessFuture { m_TerminateProcessPromise.get_future() };

   waitForTerminateProcessFuture.get();

   // Deinitialize the xAAP framework before exiting
   ara::core::Deinitialize();

   return 0;
}
