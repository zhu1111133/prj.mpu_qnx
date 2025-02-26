/*
 * � 2022 Robert Bosch GmbH. All rights reserved.
 */
#include "routine_typed_interface_uint8_uint16_app.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"

namespace ara {

namespace diag {

namespace routine_typed_interface {

routine_typed_interface_uint8_uint16_app::routine_typed_interface_uint8_uint16_app( ara::core::String context )
   : Routine_Typed_Interface_uint8_uint16( ara::core::InstanceSpecifier( context ) )
{
}

ara::core::Future<Routine_Typed_Interface_uint8_uint16::StartOutput> routine_typed_interface_uint8_uint16_app::Start( std::uint8_t in1, std::uint16_t in2,
                                                                                                                      const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<Routine_Typed_Interface_uint8_uint16::StartOutput, ara::core::ErrorCode> promise;
   Routine_Typed_Interface_uint8_uint16::StartOutput                                           return_val {};

   return_val.out1 = in1;
   return_val.out2 = in2;
   const auto error_trigger = 0x88U;

   std::cout << "routine_typed_interface_uint8_uint16_app in1: " << static_cast<uint32_t>( in1 ) << std::endl;
   std::cout << "routine_typed_interface_uint8_uint16_app in2: " << static_cast<uint32_t>( in2 ) << std::endl;

   if( in1 == error_trigger )
   {
      promise.SetError( ara::diag::DiagUdsNrcErrc::kSubfunctionNotSupported );

      return promise.get_future();
   }
   promise.set_value( return_val );

   return promise.get_future();
}

} // namepace routine_typed_interface

} // namespace diag

} // namespace ara
