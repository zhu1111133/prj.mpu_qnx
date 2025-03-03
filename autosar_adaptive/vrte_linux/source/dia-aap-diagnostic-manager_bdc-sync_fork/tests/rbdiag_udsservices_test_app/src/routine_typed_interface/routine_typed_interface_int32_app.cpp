/*
 * � 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "routine_typed_interface_int32_app.h"

namespace ara {

namespace diag {

namespace routine_typed_interface {

routine_typed_interface_int32_app::routine_typed_interface_int32_app( ara::core::String context )
   : Routine_Typed_Interface_int32( ara::core::InstanceSpecifier( context ) )
{
}

ara::core::Future<Routine_Typed_Interface_int32::StartOutput> routine_typed_interface_int32_app::Start(
   std::int32_t in1, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<Routine_Typed_Interface_int32::StartOutput, ara::core::ErrorCode> promise;
   Routine_Typed_Interface_int32::StartOutput                                           return_val {};

   return_val.out1 = 0x33;
   return_val.out2 = in1;

   std::cout << "routine_typed_interface_int32_app in1: " << in1 << std::endl;

   promise.set_value( return_val );

   return promise.get_future();
}

} // namespace routine_typed_interface

} // namespace diag

} // namespace ara
