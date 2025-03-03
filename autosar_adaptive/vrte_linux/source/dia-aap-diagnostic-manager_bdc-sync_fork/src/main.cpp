//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 * \Main entry point of the diagnostic manager (that is dcm and dem functionality).
 */
#include <chrono>
#include <iostream>
#include <sstream>
#include <thread>

#include <ara/core/initialization.h>
#include <ara/runtime.h>
#include <dia_core.h>
#include <dia_Factory.h>
#include <dia_Logger.h>
#include <dia_MicroCore.h>
#include <dia_Profiler.h>
#include <dia_ProtoFactory.h>
#include <dia_SetCoreAffinity.h>
#include <dia_Tracelogger.h>

#if defined ( __QNX__ )
#include <sys/trace.h> // for usage of TraceEvent
#endif

/**
 * \Main entry point of the diagnostic Manager.
 *
 * This function forwards all operation to the lifecycle methods of ara::diag::Runtime.
 */
using namespace dia;
#if defined( UNIT_TEST )
int main_ut( int argc, char** argv )
#else
int main( int argc, char** argv )
#endif
{
   dia::ukernel::Profiler::initializeFitnessFunctions();
   DIA_METERING_POINT( dia::ukernel::METERPT_APP_ENTER, METERPT_APP_NAME_DIAGNOSTIC_MANAGER );

   ara::core::Result<void> rt;

   // This TraceEvent event will be always generated when main() was entered. It could help the integration to evaluate startup performance
   // measurements.
#if defined ( __QNX__ )
   TraceEvent( _NTO_TRACE_INSERTUSRSTREVENT, DIA_TRC_QNX_EVENT_STARTUP_DM_BEGIN, "VRTE DiagnosticManager starting." );
#endif

   // Set core affinity so that the rb-dm always runs on a single core
   if( setCoreAffinitySingleCore() != DIA_SUCCESS )
   {
      std::cerr << "Failed to set affinity mask, that rb-dm runs only on one core!" << std::endl;

      return 1;
   }

   // enable for debug purposes (at this early point no trace adapter is available)
   //printf("VRTE DiagnosticManager starting.");

   rt = ara::core::Initialize();

   if( rt.HasValue() == false )
   {
      ara::core::ErrorCode ec = rt.Error();
      // Need to use direct output to stderr here because the logging framework will never be initialized properly.
      std::cerr << "Failed to initialize the AUTOSAR core: " << ec << std::endl;

      return( 1 );
   }

   if( ukernel::MicroCore::evaluateCommandLineArguments( argc, argv ) && ukernel::MicroCore::mConfigFilePathAvailable )
   {
      // tell the default trace adapter the LogMode, LogLevel etc. which was read from command line
      ukernel::Logger::evaluateCommandLineArguments();

      // setup ProtoFactory
      ProtoFactory* pFactory = new ProtoFactory( ukernel::MicroCore::mConfigFilePath );

      if( nullptr != pFactory )
      {
         // setup runtime (workaround)
         (void) ara::Runtime::GetInstance( "/rb-dm" ); // returns ara::Runtime&

         // setup uCore:
         ukernel::MicroCore* pMicroCore = ukernel::createInstanceOfMicroCore( *pFactory );

         if( nullptr != pMicroCore )
         {
            pMicroCore->join();
         }
         else
         {
            DIA_TR_FAT( "setup MicroCore failed." );

            // cleanup
            delete pFactory;
            pFactory = nullptr;
         }
      }
      else
      {
         DIA_TR_FAT( "setup ProtoFactory failed." );
      }
   }
   else
   {
      DIA_TR_FAT( "argument DMConfigFilePath (option '-c') not given." );
   }
   DIA_TR_INF( "VRTE DiagnosticManager exiting." );

   rt = ara::core::Deinitialize();

   if( rt.HasValue() == false )
   {
      ara::core::ErrorCode ec = rt.Error();
      std::ostringstream   ec_str;
      ec_str << ec;
      DIA_TR_FAT( "Failed to deinitialize the AUTOSAR core: %s", ec_str.str() );

      return( 1 );
   }

   DIA_METERING_POINT( dia::ukernel::METERPT_APP_EXIT, METERPT_APP_NAME_DIAGNOSTIC_MANAGER );
#ifndef UNIT_TEST
   if( ukernel::MicroCore::mGenerateFitnessReportOnShutdown || dia::ukernel::Profiler::getGenerateFitnessReportOnShutdown() )
   {
      dia::ukernel::Profiler::createFitnessReportCsvFile();
   }
#endif

   return( 0 );
}
