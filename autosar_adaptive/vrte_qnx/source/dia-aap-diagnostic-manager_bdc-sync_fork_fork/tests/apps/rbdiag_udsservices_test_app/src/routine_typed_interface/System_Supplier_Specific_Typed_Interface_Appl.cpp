/*
   � 2021-2022 Robert Bosch GmbH. All rights reserved.
   � 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "System_Supplier_Specific_Typed_Interface_Appl.h"

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "../TestApps_fileParser.hpp"

namespace ara {

namespace diag {

namespace routine_typed_interface {

System_Supplier_Specific_Typed_Interface_Appl::System_Supplier_Specific_Typed_Interface_Appl( ara::core::String context )
   : System_Supplier_Specific_Typed_Interface( ara::core::InstanceSpecifier( context ) )
{
}

ara::core::Future<System_Supplier_Specific_Typed_Interface::StartOutput> System_Supplier_Specific_Typed_Interface_Appl::Start(
   StartReqSelectedGearType start_req_selected_gear, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<System_Supplier_Specific_Typed_Interface::StartOutput, ara::core::ErrorCode> promise;
   System_Supplier_Specific_Typed_Interface::StartOutput                                           return_val {};

   return_val.out1 = 0x33;
   return_val.out2 = start_req_selected_gear;
   std::cout << "System_Supplier_Specific_Typed_Interface_Appl start_req_selected_gear: " << static_cast<uint32_t>( start_req_selected_gear ) << std::endl;
   promise.set_value( return_val );

   return promise.get_future();
}

ara::core::Future<System_Supplier_Specific_Typed_Interface::StopOutput> System_Supplier_Specific_Typed_Interface_Appl::Stop(
   const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<System_Supplier_Specific_Typed_Interface::StopOutput, ara::core::ErrorCode> promise;
   System_Supplier_Specific_Typed_Interface::StopOutput                                           return_val;

   return_val.stop_resp_gear_signal   = 0x01;
   return_val.stop_resp_response_time = 0x02;

   // The call of getResponseValue(...) is necessary to use the feature to delay the answer on the request in BTs.
   ara::diag::DiagUdsNrcErrc lResponseValue;
   auto                      testerHelper { ara::diag::test::TestAppHelper::getInstanceOfTesterHelper() };

   (void) testerHelper->getResponseValue<ara::diag::DiagUdsNrcErrc>( lResponseValue );

   promise.set_value( return_val );

   return promise.get_future();
}

ara::core::Future<System_Supplier_Specific_Typed_Interface::RequestResultsOutput> System_Supplier_Specific_Typed_Interface_Appl::RequestResults(
   const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<System_Supplier_Specific_Typed_Interface::RequestResultsOutput, ara::core::ErrorCode> promise;
   System_Supplier_Specific_Typed_Interface::RequestResultsOutput                                           return_val;

   return_val.request_resp_gear_signal = 0x3;
   promise.set_value( return_val );

   return promise.get_future();
}

} // namespace routine_typed_interface

} // namespace diag

} // namespace ara
