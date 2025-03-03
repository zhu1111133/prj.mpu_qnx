//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/diag/diag_error_domain.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "EcuResetRequestAppl.h"
#include "TestApps_fileParser.hpp"
#include <ara/com/types.h>
#include <ara/core/promise.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <string>
#include <thread>

namespace ara {

namespace diag {

namespace swc1 {

static constexpr int RESET_TYPE_ENABLE_POWER_SHUTDOWN  = 4;
static constexpr int RESET_TYPE_DISABLE_POWER_SHUTDOWN = 5;
//vehicleManufacturerSpecific : 0x40 to 0x5F
//vehicleManufacturerSpecific : 0x60 to 0x7E
static constexpr int RESET_TYPE_VALID_CUSTOM_RESET_START = 0x40U;
static constexpr int RESET_TYPE_VALID_CUSTOM_RESET_END   = 0x7EU;

EcuResetRequestAppl::EcuResetRequestAppl( ara::core::String context )
   : EcuResetRequest( ara::core::InstanceSpecifier( ara::core::String( context ) ) )
{
}

EcuResetRequestAppl::~EcuResetRequestAppl()
{
}

ara::core::Future<void> EcuResetRequestAppl::EnableRapidShutdown( bool enable, const MetaInfo&, CancellationHandler )
{
   std::cout << "EcuResetRequestAppl::EnableRapidShutdown enable: " << enable << std::endl;

   ara::core::Promise<void> promise {};

   promise.set_value();

   return promise.get_future();
}

ara::core::Future<void> EcuResetRequestAppl::RequestReset( ara::diag::ResetRequestType resetType, ara::core::Optional<uint8_t> id,
                                                           const ara::diag::MetaInfo& metaInfo, ara::diag::CancellationHandler cancellation_handler )
{
   ara::core::Promise<void, ara::core::ErrorCode> promise;
   std::uint8_t                                   idVal = id.value_or( 255 );

   std::cout << "EcuResetRequestAppl::RequestReset resetType: " << static_cast<std::uint32_t>( resetType ) << " idVal : " << static_cast<std::uint32_t>( idVal ) << std::endl;

   auto testerAddress = metaInfo.GetValue( "kSA" ).value_or( ara::core::String {} );

   std::cout << "EcuResetRequestAppl::RequestReset - Tester Source Address : " << testerAddress << std::endl;

   ara::diag::swc1::MetaInfoUtil::setMetaInfoOfLastUdsRequest( metaInfo );

   ara::diag::DiagErrc lResponseValue;
   auto                testerHelper     = ara::diag::test::TestAppHelper::getInstanceOfTesterHelper();
   bool                isResultPositive = false;

   // Store the id of cancellation_handler to identify this session(cancellation_handler API test)
   uint8_t idOfCancellationHandler = m_cancellationHandlerTest->assignId();

   std::cout << "EcuResetRequestAppl::idOfCancellationHandler " << static_cast<uint32_t>( idOfCancellationHandler ) << std::endl;

   cancellation_handler.SetNotifier( [this, idOfCancellationHandler]()
            {
               std::cout << "EcuResetRequestAppl::onCancelNotify() : Called" << std::endl;
               // Notify that callback registered using SetNotifier is called
               m_cancellationHandlerTest->callbackNotification( idOfCancellationHandler );
            } );

   // Notify IsCanceled value ( This request have not received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

   isResultPositive = testerHelper->getResponseValue<ara::diag::DiagErrc>( lResponseValue, &cancellation_handler );

   // Notify IsCanceled value ( Whether this request have received a cancellation )
   m_cancellationHandlerTest->setIsCanceled( idOfCancellationHandler, cancellation_handler.IsCanceled() );

   if( isResultPositive )
   {
      promise.set_value();
   }
   else
   {
      promise.SetError( lResponseValue );
   }

   return promise.get_future();
}

void EcuResetRequestAppl::ExecuteReset( const ara::diag::MetaInfo& metaInfo )
{
   int retVal = EXIT_SUCCESS;

   std::cout << "EcuResetRequestAppl::ExecuteReset " << std::endl;

   ara::diag::swc1::MetaInfoUtil::setMetaInfoOfLastUdsRequest( metaInfo );

   std::ofstream file( "/opt/vrte/dia-diagnostic-manager/logs/MetaInfo.log" );

   if( file.is_open() )
   {
      file << ara::diag::swc1::MetaInfoUtil::getMetaInfoOfLastUdsRequest();
      file.close();
   }
   else
   {
      std::cout << "Error in saving metaInfo to log file" << std::endl;
   }

   // sleep for 1s, that it is possible to
   // test at least once for an NRC 0x78 before the rb-dm shuts down
   std::this_thread::sleep_for( std::chrono::milliseconds( 1000 ) );
   #if defined ( __QNX__ )
   retVal = system( "slay rb-dm" );
   #else
   retVal = system( "kill $(pidof rb-dm)" );
   #endif

   if( EXIT_SUCCESS != retVal )
   {
      std::cout << "Error while terminating rb-dm" << std::endl;
   }

   #if defined ( __QNX__ )
   std::string waitForDmShutdownCmd = "pidin | grep -c rb-dm > /dev/null";
   # else
   std::string waitForDmShutdownCmd = "ps | grep -v grep | grep -c rb-dm > /dev/null";
   #endif

   // Poll on the output of pidin/ps until it returns an error code implying that the process is not found anymore.
   // Wait maximum for 1 min for a successful termination of process.
   bool           rbDmShutDown   = false;
   uint32_t       attemptCounter = 0;
   const uint32_t maxAttempts    = 600; // 100ms * 600 = 60000 ms = 60s = 1min

   while( !rbDmShutDown )
   {
      retVal = system( waitForDmShutdownCmd.c_str() );

      if( retVal == 0 )
      {
         std::cout << "Waiting for rb-dm to shutdown" << std::endl;
         std::this_thread::sleep_for( std::chrono::milliseconds( 100 ) );
         attemptCounter++;

         if( attemptCounter > maxAttempts )
         {
            std::cout << "Failed to shutdown rb-dm. Proceeding for shutdown" << std::endl;
            break;
         }
      }
      else
      {
         std::cout << "rb-dm to shutdown successful" << std::endl;
         rbDmShutDown = true;
      }
   }

   // The sync is necessary to take care that all file changes are really written to the filesystem (flush)
   retVal = system( "sync" );

   if( EXIT_SUCCESS != retVal )
   {
      std::cout << "Error while sync" << std::endl;
   }

   // Move all the log files to folder /opt/vrte/dia-diagnostic-manager/logs/log_<time_stamp>. This ensures that the log persists after restart and can be downloaded later.
   auto currentEpoch = std::time( nullptr );
   auto dirName      = "/opt/vrte/dia-diagnostic-manager/logs/log_" + std::to_string( currentEpoch );
   auto command      = "mkdir " + dirName + " && find /tmp/ -name '*.log' -exec mv -v {} " + dirName + " \\;"; // copy all the log files to the new directory

   retVal = system( command.c_str() );

   if( EXIT_SUCCESS != retVal )
   {
      std::cout << "Error while moving log file" << std::endl;
   }

   // Copy the content of the persistent memory files to the logs-folder
   std::string command1 = "cp -R /opt/vrte/dia-diagnostic-manager/per/var /opt/vrte/dia-diagnostic-manager/logs";
   retVal = system( command1.c_str() );

   if( EXIT_SUCCESS != retVal )
   {
      std::cout << "Error while moving var folder" << std::endl;
   }

#if defined ( __QNX__ )
   retVal = system( "/sbin/shutdown -S reboot" );
   #else
   // rb-dm is already terminated with SIGTERM. We kill the remaining apps with a SIGKILL as we do not expect them to persist anything on shutdown.
   // The service 'vrte-start' is stopped explicitly with a SIGKILL signal because shutdown tries to stop the service with a SIGTERM.
   // If the apps do not end successfully on time, then systemd waits for 45s before sending a SIGKILL. This is a long time to wait for a shutdown
   retVal = system( "/sbin/reboot -f" );
   #endif

   if( EXIT_SUCCESS != retVal )
   {
      std::cout << "OS Restart unsuccessful" << std::endl;
   }
}

void EcuResetRequestAppl::setCancellationHandlerTest( CancellationHandlerTest* cancellation_handler_test )
{
   m_cancellationHandlerTest = cancellation_handler_test;
}

} // namespace swc1

} // namespace diag

} // namespace ara
