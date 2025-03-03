/*
 * (C) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dataidentifier_typed_interface_int8_app.h"

namespace ara {

namespace diag {

namespace dataidentifier_typed_interface {

dataidentifier_typed_interface_int8_app::dataidentifier_typed_interface_int8_app( ara::core::String context, DataIdentifierReentrancyType reentrancyType )
   : DataIdentifier_Typed_Interface_int8( ara::core::InstanceSpecifier( context ), reentrancyType )
{
}

ara::core::Future<DataIdentifier_Typed_Interface_int8::Output> dataidentifier_typed_interface_int8_app::Read( const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<DataIdentifier_Typed_Interface_int8::Output, ara::core::ErrorCode> promise;
   DataIdentifier_Typed_Interface_int8::Output                                           return_val {};

   return_val.data1 = 0x02;
   return_val.data2 = 0x03;

   promise.set_value( return_val );

   return promise.get_future();
}

ara::core::Future<void> dataidentifier_typed_interface_int8_app::Write( std::int8_t data1, std::int8_t data2, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   std::cout << "dataidentifier_typed_interface_int8_app data1: " << static_cast<std::int32_t>( data1 ) << " data2 : " << static_cast<std::int32_t>( data2 ) << std::endl;
   ara::core::Promise<void, ara::core::ErrorCode> promise;

   promise.set_value();

   return promise.get_future();
}

} // namespace dataidentifier_typed_interface

} // namespace diag

} // namespace ara
