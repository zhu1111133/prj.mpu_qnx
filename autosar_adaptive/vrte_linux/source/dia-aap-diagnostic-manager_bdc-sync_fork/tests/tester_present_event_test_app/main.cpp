/*!
 * \file
 *
 * \brief      TesterPresentEventTestApp BT app: main
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    tester_present_event_test_app
 *
 * \copyright (c) 2023 ETAS GmbH. All rights reserved.
 */

#include <ara/core/initialization.h>
#include <ara/core/result.h>
#include <ara/exec/execution_client.h>
#include <ara/runtime.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>
#include <iostream>
#include <stdio.h>
#include <string.h>
#include <thread>
#include <future>
#include "TesterPresentEventTestApp.h"
#include <signal.h>

std::promise<void> m_TerminateProcessPromise;

static void sigHandler( int /*f_sig*/ )
{
   // caught SIGINT or SIGTERM, now exit gracefully

   printf( "Caught SIGTERM! \n" );

   m_TerminateProcessPromise.set_value();
}

int main( int argc, char** argv )
{
   ara::core::Result<void> result;

   result = ara::core::Initialize();

   if( !result )
   {
      std::cout << "ara::core::Initialize() fail:" << result.Error() << std::endl;
      exit( EXIT_FAILURE );
   }
   struct sigaction act;
   uint32_t         portNum = 13050U;

   sigemptyset( &act.sa_mask );
   act.sa_handler = sigHandler;
   act.sa_flags   = 0;

   if( -1 == sigaction( SIGINT, &act, NULL ) )
   {
      printf( "Calling sigaction() failed \n" );
      exit( EXIT_FAILURE );
   }

   if( -1 == sigaction( SIGTERM, &act, NULL ) )
   {
      printf( "Calling sigaction() failed \n" );
      exit( EXIT_FAILURE );
   }

   bosch::vrte::exm::ExecutionClientExt exm;
   std::string                          processIdentifier( exm.GetProcessIdentifier() );

   (void) ara::Runtime::GetInstance( "/TesterPresentEventTestApp" );

   ara::diag::test::TesterPresentEventApp TesterPresentEventApp_obj;
   TesterPresentEventApp_obj.RegisterToTesterPresentEvent();
   ara::exec::ExecutionClient exeClient;
   auto                       execStatus = exeClient.ReportExecutionState( ara::exec::ExecutionState::kRunning );

   if( !execStatus )
   {
      std::cout << "Could not report TesterPresentEventTestApp as Running to ExM\n" << std::endl;
   }
   else
   {
      std::cout << "Reported TesterPresentEventTestApp as Running to ExM\n" << std::endl;
   }

   // Wait the main thread until sigterm
   auto waitForTerminateProcessFuture { m_TerminateProcessPromise.get_future() };
   waitForTerminateProcessFuture.get();
   std::cout << "TesterPresentEventApp App deinitialized.\n" << std::endl;

   result = ara::core::Deinitialize();

   if( !result )
   {
      std::cout << "ara::core::Deinitialize() fail:" << result.Error() << std::endl;
      exit( EXIT_FAILURE );
   }

   return( EXIT_SUCCESS );
}
