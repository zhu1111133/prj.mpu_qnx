//! @copyright 2023 ETAS GmbH. All rights reserved.

#include <ara/core/initialization.h>
#include <ara/exec/execution_client.h>
#include <ara/runtime.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>
#include "SafeExecutionTestRunner.h"

#include <iostream>
#include <rcheck/malloc.h>
#include <signal.h>
#include <string.h>
#include <thread>
#include <sys/trace.h>
#include <sys/resource.h>

std::promise<void>                  m_TerminateProcessPromise;
constexpr std::chrono::milliseconds DIA_STARTUP_DELAY { 2000 };

void sigHandler( int /*sig*/ )
{
   std::cout << "Caught SIGTERM" << std::endl;

   m_TerminateProcessPromise.set_value();
}

void setStackSizeLimit( int f_stackSizeLimitInKb )
{
   struct rlimit stackLimit;
   const rlim_t  stackSize = f_stackSizeLimitInKb * 1024; // Set the desired stack size limit in bytes

   if( getrlimit( RLIMIT_STACK, &stackLimit ) == 0 )
   {
      std::cout << "Current stack size limit: " << stackLimit.rlim_cur << " Bytes" << std::endl;

      stackLimit.rlim_cur = stackSize;
      stackLimit.rlim_max = stackSize;

      if( setrlimit( RLIMIT_STACK, &stackLimit ) != 0 )
      {
         std::cout << "Failed to set stack size limit" << std::endl;
      }
      else
      {
         std::cout << "Stack size limit is set to: " << stackLimit.rlim_max << " Bytes" << std::endl;
      }
   }
   else
   {
      std::cout << "Failed to retrieve stack size limit" << std::endl;
   }
}

int main( int argc, char** argv )
{
   if( argc < 2 )
   {
      std::cout << "Usage: program_name <Stack Size Limit in kB>" << std::endl;

      exit( EXIT_FAILURE );
   }
   int stackSizeLimitInKb = std::stoi( argv[1] );

   setStackSizeLimit( stackSizeLimitInKb );

   auto result = ara::core::Initialize();

   if( !result )
   {
      std::cout << "ara::core::Initialize() failed:" << result.Error() << std::endl;
      exit( EXIT_FAILURE );
   }

   struct sigaction act;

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

   bosch::vrte::exm::ExecutionClientExt exm;
   std::string                          processIdentifier( exm.GetProcessIdentifier() );

   (void) ara::Runtime::GetInstance( "/" + processIdentifier );

   ara::diag::test::SafeExecutionTestRunner testRunner;

   std::this_thread::sleep_for( DIA_STARTUP_DELAY );

   ara::exec::ExecutionClient exeClient;
   auto                       execStatus = exeClient.ReportExecutionState( ara::exec::ExecutionState::kRunning );

   if( !execStatus )
   {
      std::cout << "rbdiag_safe_execution_test_app::main: Could not report RbdiagSafeExecutionTestApp as Running to ExM" << std::endl;
   }
   else
   {
      std::cout << "rbdiag_safe_execution_test_app::main: Reported RbdiagSafeExecutionTestApp as Running to ExM" << std::endl;
   }

   auto waitForTerminateProcessFuture { m_TerminateProcessPromise.get_future() };

   TraceEvent( _NTO_TRACE_START );
   TraceEvent( _NTO_TRACE_INSERTUSRSTREVENT, 1U, "Safe Execution Test Start" );
   mallopt( MALLOC_TRACING, 1 );
   // Enable this once the problem with librcheck generating abort during the existing is resolved ( PWI 54594 )
   // mallopt( MALLOC_DUMP_LEAKS, 1 );
   testRunner.runTests(); // memory analysis for monitor and event is performed
   std::cout << "rbdiag_safe_execution_test_app::main: Application ready. Waiting for SIGTERM." << std::endl;
   waitForTerminateProcessFuture.get();
   TraceEvent( _NTO_TRACE_INSERTUSRSTREVENT, 2U, "Safe Execution Test Stop" );
   TraceEvent( _NTO_TRACE_FLUSHBUFFER );
   mallopt( MALLOC_TRACING, 0 );

   result = ara::core::Deinitialize();

   if( !result )
   {
      std::cout << "rbdiag_safe_execution_test_app::main: ara::core::Deinitialize() failed: " << result.Error() << std::endl;
      exit( EXIT_FAILURE );
   }

   return( EXIT_SUCCESS );
}
