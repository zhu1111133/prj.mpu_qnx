/*
 * � 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "routine_typed_interface_vector_uint16_app.h"
namespace ara {

namespace diag {

namespace routine_typed_interface {

routine_typed_interface_vector_uint16_app::routine_typed_interface_vector_uint16_app( ara::core::String context )
   : Routine_Typed_Interface_vector_uint16( ara::core::InstanceSpecifier( context ) )
{
}

ara::core::Future<Routine_Typed_Interface_vector_uint16::StartOutput> routine_typed_interface_vector_uint16_app::Start(
   VectorOfUInt16Type in1, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<Routine_Typed_Interface_vector_uint16::StartOutput, ara::core::ErrorCode> promise;
   Routine_Typed_Interface_vector_uint16::StartOutput                                           return_val {};

   return_val.out1 = 0x33;
   return_val.out2 = in1;
   std::cout << "routine_typed_interface_vector_uint16_app size: " << in1.size() << std::endl;

   for(auto&& value : in1)
   {
      std::cout << "routine_typed_interface_vector_uint16_app value: " << value << std::endl;
   }
   promise.set_value( return_val );

   return promise.get_future();
}

}

} // namespace diag

} // namespace ara
