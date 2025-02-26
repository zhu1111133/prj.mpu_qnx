/*
 * (C) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dataidentifier_typed_interface_uint8_app.h"

namespace ara {

namespace diag {

namespace dataidentifier_typed_interface {

dataidentifier_typed_interface_uint8_app::dataidentifier_typed_interface_uint8_app( ara::core::String context, DataIdentifierReentrancyType reentrancyType )
   : DataIdentifier_Typed_Interface_uint8( ara::core::InstanceSpecifier( context ), reentrancyType )
{
}

ara::core::Future<DataIdentifier_Typed_Interface_uint8::Output> dataidentifier_typed_interface_uint8_app::Read( const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<DataIdentifier_Typed_Interface_uint8::Output, ara::core::ErrorCode> promise;
   DataIdentifier_Typed_Interface_uint8::Output                                           return_val {};

   return_val.data1 = 0x01;
   return_val.data2 = 0x02;

   promise.set_value( return_val );

   return promise.get_future();
}

ara::core::Future<void> dataidentifier_typed_interface_uint8_app::Write( std::uint8_t data1, std::uint8_t data2, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   std::cout << "dataidentifier_typed_interface_uint8_app data1: " << static_cast<std::uint32_t>( data1 ) << "data2: " << static_cast<std::uint32_t>( data2 ) << std::endl;
   ara::core::Promise<void, ara::core::ErrorCode> promise;

   promise.set_value();

   return promise.get_future();
}

} // namespace dataidentifier_typed_interface

} // namespace diag

} // namespace ara
