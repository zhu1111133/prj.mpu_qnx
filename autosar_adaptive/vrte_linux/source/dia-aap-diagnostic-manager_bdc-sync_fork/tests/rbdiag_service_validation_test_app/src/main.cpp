/*!
 * \file
 *
 * \brief      Test For Service Validation
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    tests/rbdiag_service_validation_test_app
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <ara/runtime.h>
#include <ara/exec/execution_client.h>
#include <ara/core/string.h>
#include <bosch/vrte/exm/ExecutionClientExt.hpp>
#include <thread>
#include <chrono>
#include <csignal>
#include <cstdio>
#include <iostream>
#include <map>

#include "ServiceValidationApp.h"
#include "ValidationRoutineControlServiceAppl.h"

#include <ara/core/initialization.h>

constexpr uint8_t ID_VALIDATION_MANUFACTURER = 0x01U;
constexpr uint8_t ID_VALIDATION_SUPPLIER     = 0x02U;
constexpr uint8_t ID_VALIDATION_CHECKROUTINE = 0x03U;

int txKillswitch = 0;

void SigHandler( int /*sig*/ )
{
   std::cout << "rbdiag_service_validation_test_app::SigHandler Caught SIGTERM " << std::endl;

   txKillswitch = 1;
}

int main( void )
{
   auto result = ara::core::Initialize();

   if( !result )
   {
      std::cout << "rbdiag_service_validation_test_app::main ara::core::Initialize() fail:" << result.Error() << std::endl;
   }
   struct sigaction act;

   sigemptyset( &act.sa_mask );
   act.sa_handler = SigHandler;
   act.sa_flags   = 0;

   if( -1 == sigaction( SIGINT, &act, nullptr ) )
   {
      std::cout << "rbdiag_service_validation_test_app::main Calling sigaction() failed " << std::endl;
      exit( EXIT_FAILURE );
   }

   if( -1 == sigaction( SIGTERM, &act, nullptr ) )
   {
      std::cout << "rbdiag_service_validation_test_app::main Calling sigaction() failed " << std::endl;
      exit( EXIT_FAILURE );
   }

   bosch::vrte::exm::ExecutionClientExt exm;
   std::string                          processIdentifier( exm.GetProcessIdentifier() );

   ara::Runtime::GetInstance( "/" + processIdentifier );

   // create service validation
   std::map<ara::core::String, uint8_t> instanceSpecifierMap = {
      { "RbdiagServiceValidationTestApp/RootSwComponentPrototype_0/manufacturerValidation/validation",                                  ID_VALIDATION_MANUFACTURER },
      { "RbdiagServiceValidationTestApp/RootSwComponentPrototype_0/supplierValidation/validation",                                      ID_VALIDATION_SUPPLIER     },
      { "RbdiagServiceValidationTestApp/RootSwComponentPrototype_0/validationRoutineControlServiceAppl/specificValidationCheckRoutine", ID_VALIDATION_CHECKROUTINE },
   };

   std::shared_ptr<ara::diag::swc1::ServiceValidationAppl>               manufacturerServiceValidationAppl;
   std::shared_ptr<ara::diag::swc1::ServiceValidationAppl>               supplierServiceValidationAppl;
   std::shared_ptr<ara::diag::swc1::ValidationRoutineControlServiceAppl> validationRoutineControlServiceAppl;

   for( auto const& instanceSpecifierMapElement : instanceSpecifierMap )
   {
      switch( instanceSpecifierMapElement.second )
      {
         case ID_VALIDATION_MANUFACTURER:
         {
            std::cout << "rbdiag_service_validation_test_app::main ServiceValidation Manufacturer InstanceSpecifier : "
                      << instanceSpecifierMapElement.first << std::endl;
            manufacturerServiceValidationAppl = std::make_shared<ara::diag::swc1::ServiceValidationAppl>( instanceSpecifierMapElement.first );
            manufacturerServiceValidationAppl->Offer();
            std::cout << "rbdiag_service_validation_test_app::main ServiceValidation Manufacturer offered " << std::endl;
         }
         break;

         case ID_VALIDATION_SUPPLIER:
         {
            std::cout << "rbdiag_service_validation_test_app::main ServiceValidation Supplier InstanceSpecifier : " << instanceSpecifierMapElement.first
                      << std::endl;
            supplierServiceValidationAppl = std::make_shared<ara::diag::swc1::ServiceValidationAppl>( instanceSpecifierMapElement.first );
            supplierServiceValidationAppl->Offer();
            std::cout << "rbdiag_service_validation_test_app::main ServiceValidation Supplier offered " << std::endl;
         }
         break;

         case ID_VALIDATION_CHECKROUTINE:
         {
            std::cout << "rbdiag_service_validation_test_app::main ServiceValidation CheckRoutine InstanceSpecifier : "
                      << instanceSpecifierMapElement.first << std::endl;
            validationRoutineControlServiceAppl =
               std::make_shared<ara::diag::swc1::ValidationRoutineControlServiceAppl>( instanceSpecifierMapElement.first, manufacturerServiceValidationAppl, supplierServiceValidationAppl );
            validationRoutineControlServiceAppl->Offer();
            std::cout << "rbdiag_service_validation_test_app::main ServiceValidation CheckRoutine offered " << std::endl;
         }
         break;

         default:
            std::cout << "rbdiag_service_validation_test_app::main instanceSpecifierMap empty!! " << std::endl;
            break;
      }
   }

   ara::exec::ExecutionClient exeClient;
   auto                       execStatus = exeClient.ReportExecutionState( ara::exec::ExecutionState::kRunning );

   if( !execStatus )
   {
      std::cout << "rbdiag_service_validation_test_app::main Could not report CombinationApplication as Running to ExM" << std::endl;
   }
   else
   {
      std::cout << "rbdiag_service_validation_test_app::main Reported CombinationApplication as Running to ExM" << std::endl;
   }

   std::cout << std::flush;

   while( 0 == txKillswitch )
   {
      std::this_thread::sleep_for( std::chrono::milliseconds( 1000 ) );
   }

   manufacturerServiceValidationAppl->StopOffer();
   supplierServiceValidationAppl->StopOffer();
   validationRoutineControlServiceAppl->StopOffer();

   result = ara::core::Deinitialize();

   if( !result )
   {
      std::cout << "rbdiag_service_validation_test_app::main ara::core::Deinitialize() fail:" << result.Error() << std::endl;
   }

   return 0;
}
