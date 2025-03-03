/*
 * (C) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dataidentifier_typed_interface_float_app.h"

namespace ara {

namespace diag {

namespace dataidentifier_typed_interface {

dataidentifier_typed_interface_float_app::dataidentifier_typed_interface_float_app( ara::core::String context, DataIdentifierReentrancyType reentrancyType )
   : DataIdentifier_Typed_Interface_float( ara::core::InstanceSpecifier( context ), reentrancyType )
{
}

ara::core::Future<DataIdentifier_Typed_Interface_float::Output> dataidentifier_typed_interface_float_app::Read( const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<DataIdentifier_Typed_Interface_float::Output, ara::core::ErrorCode> promise;
   DataIdentifier_Typed_Interface_float::Output                                           return_val {};

   return_val.data1 = static_cast<float>( 1.1 );
   return_val.data2 = static_cast<float>( 1.1 );
   return_val.data3 = static_cast<float>( 1.1 );

   promise.set_value( return_val );

   return promise.get_future();
}

ara::core::Future<void> dataidentifier_typed_interface_float_app::Write( float data1, float data2, float data3, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   std::cout << "dataidentifier_typed_interface_float_app data1: " << data1 << "data2: " << data2 << "data3: " << data3 << std::endl;
   ara::core::Promise<void, ara::core::ErrorCode> promise;

   promise.set_value();

   return promise.get_future();
}

} // namespace dataidentifier_typed_interface

} // namespace diag

} // namespace ara
