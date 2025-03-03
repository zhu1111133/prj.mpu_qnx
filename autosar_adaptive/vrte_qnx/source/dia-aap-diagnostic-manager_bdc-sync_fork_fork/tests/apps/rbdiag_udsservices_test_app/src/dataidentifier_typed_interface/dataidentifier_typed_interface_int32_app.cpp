/*
 * (C) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dataidentifier_typed_interface_int32_app.h"

namespace ara {

namespace diag {

namespace dataidentifier_typed_interface {

dataidentifier_typed_interface_int32_app::dataidentifier_typed_interface_int32_app( ara::core::String context, DataIdentifierReentrancyType reentrancyType )
   : DataIdentifier_Typed_Interface_int32( ara::core::InstanceSpecifier( context ), reentrancyType )
{
}

ara::core::Future<DataIdentifier_Typed_Interface_int32::Output> dataidentifier_typed_interface_int32_app::Read( const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<DataIdentifier_Typed_Interface_int32::Output, ara::core::ErrorCode> promise;
   DataIdentifier_Typed_Interface_int32::Output                                           return_val {};

   return_val.data1 = 0xDDCCBBAA;
   return_val.data2 = 0x11223344;
   return_val.data3 = 0x55667788;
   return_val.data4 = 0x99AABBCC;

   promise.set_value( return_val );

   return promise.get_future();
}

ara::core::Future<void> dataidentifier_typed_interface_int32_app::Write( std::int32_t data1, std::int32_t data2, std::int32_t data3, std::int32_t data4, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   std::cout << "dataidentifier_typed_interface_int32_app data1: " << data1 << "data2: " << data2 << "data3: " << data3 << "data4: " << data4 << std::endl;
   ara::core::Promise<void, ara::core::ErrorCode> promise;

   promise.set_value();

   return promise.get_future();
}

} // namespace dataidentifier_typed_interface

} // namespace diag

} // namespace ara
