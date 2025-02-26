#include "routine_typed_interface_array_int16_app.h"
namespace ara {

namespace diag {

namespace routine_typed_interface {

routine_typed_interface_array_int16_app::routine_typed_interface_array_int16_app( ara::core::String context )
   : Routine_Typed_Interface_array_int16( ara::core::InstanceSpecifier( context ) )
{
}

/**
 * \brief Prints the input int16 array of 10 elements(size is configured in DEXT) and then adds to the 2 out params 0x33 and the input array back.
 * \param in1 the array of 10 int16 elements sent from the Canoe. Ex:0x01 0x02 0x03 0x04 0x05 0x06 0x07 0x08 0x09 0xA 0xB 0xC 0xD 0xE 0xF 0x10 0x11 0x12 0x13 0x14
 * \return the promise with the data
 */
ara::core::Future<Routine_Typed_Interface_array_int16::StartOutput> routine_typed_interface_array_int16_app::Start(
   ArrayOfInt16Type in1, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<Routine_Typed_Interface_array_int16::StartOutput, ara::core::ErrorCode> promise;
   Routine_Typed_Interface_array_int16::StartOutput                                           return_value;

   return_value.out1 = 0x33;
   return_value.out2 = in1;

   std::cout << "routine_typed_interface_array_int16_app size: " << std::dec << in1.size() << std::endl;

   for( auto&& value : in1 )
   {
      std::cout << "routine_typed_interface_array_int16_app value: " << value << std::endl;
   }
   std::cout << std::endl;
   promise.set_value( return_value );

   return promise.get_future();
}

} // namespace routine_typed_interface

} // namespace diag

} // namespace ara
