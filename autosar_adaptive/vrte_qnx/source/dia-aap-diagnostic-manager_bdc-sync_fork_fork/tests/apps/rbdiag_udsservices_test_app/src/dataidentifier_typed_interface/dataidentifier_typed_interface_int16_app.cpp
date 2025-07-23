/*
 * (C) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dataidentifier_typed_interface_int16_app.h"

namespace ara {

namespace diag {

namespace dataidentifier_typed_interface {

dataidentifier_typed_interface_int16_app::dataidentifier_typed_interface_int16_app( ara::core::String context, DataIdentifierReentrancyType reentrancyType )
   : DataIdentifier_Typed_Interface_int16( ara::core::InstanceSpecifier( context ), reentrancyType )
{
}

ara::core::Future<DataIdentifier_Typed_Interface_int16::Output> dataidentifier_typed_interface_int16_app::Read( const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<DataIdentifier_Typed_Interface_int16::Output, ara::core::ErrorCode> promise;
   DataIdentifier_Typed_Interface_int16::Output                                           return_val {};

   return_val.data1 = 0x0506;
   return_val.data2 = 0x0708;
   return_val.data3 = 0x090A;
   return_val.data4 = 0x0B0C;

   promise.set_value( return_val );

   return promise.get_future();
}

ara::core::Future<void> dataidentifier_typed_interface_int16_app::Write( std::int16_t data1, std::int16_t data2, std::int16_t data3, std::int16_t data4, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   std::cout << "dataidentifier_typed_interface_int16_app data1: " << data1 << "data2: " << data2 << "data3: " << data3 << "data4: " << data4 << std::endl;
   ara::core::Promise<void, ara::core::ErrorCode> promise;

   promise.set_value();

   return promise.get_future();
}

} // namespace dataidentifier_typed_interface

} // namespace diag

} // namespace ara
