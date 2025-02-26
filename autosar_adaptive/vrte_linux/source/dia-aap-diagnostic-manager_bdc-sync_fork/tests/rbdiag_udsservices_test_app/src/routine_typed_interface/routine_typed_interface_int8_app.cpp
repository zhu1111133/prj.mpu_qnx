/*
 * � 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "routine_typed_interface_int8_app.h"
namespace ara {

namespace diag {

namespace routine_typed_interface {

routine_typed_interface_int8_app::routine_typed_interface_int8_app( ara::core::String context )
   : Routine_Typed_Interface_int8( ara::core::InstanceSpecifier( context ) )
{
}

ara::core::Future<Routine_Typed_Interface_int8::StartOutput> routine_typed_interface_int8_app::Start(
   std::int8_t in1, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<Routine_Typed_Interface_int8::StartOutput, ara::core::ErrorCode> promise;
   Routine_Typed_Interface_int8::StartOutput                                           return_val {};

   return_val.out1 = 0x33;
   return_val.out2 = in1;

   std::cout << "routine_typed_interface_int8_app in1: " << static_cast<uint32_t>( in1 ) << std::endl;

   promise.set_value( return_val );

   return promise.get_future();
}

}

} // namespace diag

} // namespace ara
