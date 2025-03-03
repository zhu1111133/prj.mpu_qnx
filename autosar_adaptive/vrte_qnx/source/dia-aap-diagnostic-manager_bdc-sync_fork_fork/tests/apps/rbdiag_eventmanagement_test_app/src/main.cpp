/*!
 * \file
 *
 * \brief      OperationCycle QT app: main
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    rbdiag_eventmanagement_test_app
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */

#include <ara/core/initialization.h>
#include <ara/core/result.h>
#include <ara/exec/execution_client.h>
#include <ara/runtime.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>
#include <DemTestAppGeneric.h>
#include <DemTestAppProtocolHandler.h>
#include <iostream>
#include <string.h>
#include <thread>

#include <signal.h>

std::promise<void> m_TerminateProcessPromise;

static void sigHandler( int /*f_sig*/ )
{
   // caught SIGINT or SIGTERM, now exit gracefully

   std::cout << "Caught SIGTERM! " << std::endl;

   m_TerminateProcessPromise.set_value();
}

int main( int argc, char** argv )
{
   ara::core::Result<void> result;

   result = ara::core::Initialize();

   if( !result )
   {
      std::cout << "ara::core::Initialize() fail: " << result.Error() << std::endl;
      exit( EXIT_FAILURE );
   }

   struct sigaction act;
   uint32_t         portNum = 0U;

   sigemptyset( &act.sa_mask );
   act.sa_handler = sigHandler;
   act.sa_flags   = 0;

   if( -1 == sigaction( SIGINT, &act, NULL ) )
   {
      std::cout << "Calling sigaction() failed" << std::endl;
      exit( EXIT_FAILURE );
   }

   if( -1 == sigaction( SIGTERM, &act, NULL ) )
   {
      std::cout << "Calling sigaction() failed" << std::endl;
      exit( EXIT_FAILURE );
   }
   bool        testappConfigAvailable = false;
   std::string testappConfigFilepath;

   if( argc > 1 )
   {
      for( int i = 0; i < argc; i++ )
      {
         std::string argument = argv[i];

         if( argument == "-c" )
         {
            testappConfigAvailable = true;
            testappConfigFilepath  = argv[++i];
         }
      }
   }

   if( testappConfigAvailable == false )
   {
      std::cerr << "!!ERROR!! Configuration file is not passed as argument to Dem TestApp daemon." << std::endl;
      exit( EXIT_FAILURE );
   }

   ara::diag::test::DemTestAppGeneric testappObj;

   testappObj.parseTestAppConfiguration( testappConfigFilepath, portNum );

   bosch::vrte::exm::ExecutionClientExt exm;
   std::string                          processIdentifier( exm.GetProcessIdentifier() );

   (void) ara::Runtime::GetInstance( "/" + processIdentifier );

   if( 0U != portNum )
   {
      testappObj.setupServiceInterfacewrappers();

      ara::diag::test::DemTestAppProtocolHandler* testappProtocolHandler = new ara::diag::test::DemTestAppProtocolHandler( portNum );
      testappProtocolHandler->startTCPServerProtcol();

      ara::exec::ExecutionClient exeClient;
      auto                       execStatus = exeClient.ReportExecutionState( ara::exec::ExecutionState::kRunning );

      if( !execStatus )
      {
         std::cout << "Could not report RbdiagEventmanagementTestApp as Running to ExM" << std::endl;;
      }
      else
      {
         std::cout << "Reported RbdiagEventmanagementTestApp as Running to ExM" << std::endl;;
      }

      // Wait the main thread until sigterm
      auto waitForTerminateProcessFuture { m_TerminateProcessPromise.get_future() };
      waitForTerminateProcessFuture.get();
      testappProtocolHandler->stopTCPServerProtcol();
      delete testappProtocolHandler;
      testappObj.deleteServiceInterfacewrappers();
   }

   result = ara::core::Deinitialize();

   if( !result )
   {
      std::cout << "ara::core::Deinitialize() fail:" << result.Error() << std::endl;
      exit( EXIT_FAILURE );
   }

   return( EXIT_SUCCESS );
}
