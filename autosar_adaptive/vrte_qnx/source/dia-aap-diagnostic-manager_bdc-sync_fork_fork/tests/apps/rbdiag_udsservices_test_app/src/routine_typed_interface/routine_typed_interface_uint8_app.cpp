/*
 * � 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "routine_typed_interface_uint8_app.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"

namespace ara {

namespace diag {

namespace routine_typed_interface {

routine_typed_interface_uint8_app::routine_typed_interface_uint8_app( ara::core::String context )
   : Routine_Typed_Interface_uint8( ara::core::InstanceSpecifier( context ) )
{
}

ara::core::Future<Routine_Typed_Interface_uint8::StartOutput> routine_typed_interface_uint8_app::Start( std::uint8_t in1,
                                                                                                        const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<Routine_Typed_Interface_uint8::StartOutput, ara::core::ErrorCode> promise;
   Routine_Typed_Interface_uint8::StartOutput                                           return_val {};

   return_val.out1 = 0x33U;
   return_val.out2 = in1;
   const auto error_trigger = 0x88U;

   std::cout << "routine_typed_interface_uint8_app in1: " << static_cast<uint32_t>( in1 ) << std::endl;

   if( in1 == error_trigger )
   {
      promise.SetError( ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported );

      return promise.get_future();
   }
   promise.set_value( return_val );

   return promise.get_future();
}

}

} // namespace diag

} // namespace ara
