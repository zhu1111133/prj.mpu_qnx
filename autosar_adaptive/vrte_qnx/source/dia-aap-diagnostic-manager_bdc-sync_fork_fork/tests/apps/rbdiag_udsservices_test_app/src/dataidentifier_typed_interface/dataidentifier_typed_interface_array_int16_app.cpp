/*
 * (C) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dataidentifier_typed_interface_array_int16_app.h"

namespace ara {

namespace diag {

namespace dataidentifier_typed_interface {

dataidentifier_typed_interface_array_int16_app::dataidentifier_typed_interface_array_int16_app( ara::core::String context )
   : DataIdentifier_Typed_Interface_array_int16( ara::core::InstanceSpecifier( context ) )
{
}

ara::core::Future<DataIdentifier_Typed_Interface_array_int16::Output> dataidentifier_typed_interface_array_int16_app::Read( const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<DataIdentifier_Typed_Interface_array_int16::Output, ara::core::ErrorCode> promise;
   DataIdentifier_Typed_Interface_array_int16::Output                                           return_val {};

   return_val.data1[0] = 0x1000;
   return_val.data1[1] = 0x1001;
   return_val.data1[2] = 0x1002;
   return_val.data1[3] = 0x1003;
   return_val.data1[4] = 0x1004;
   return_val.data1[5] = 0x1005;
   return_val.data1[6] = 0x1006;
   return_val.data1[7] = 0x1007;
   return_val.data1[8] = 0x1008;
   return_val.data1[9] = 0x1009;

   promise.set_value( return_val );

   return promise.get_future();
}

ara::core::Future<void> dataidentifier_typed_interface_array_int16_app::Write( Int16TypeArray1 data1, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   std::cout << "DataIdentifier_Typed_Interface_array_int16 data1: " << data1[0] << " " << data1[1] << " " << data1[2] << " " << data1[3] << " " << data1[4] << " " << data1[5] << " " << data1[6] << " " << data1[7] << " " << data1[8] << " " << data1[9] << std::endl;
   ara::core::Promise<void, ara::core::ErrorCode> promise;

   promise.set_value();

   return promise.get_future();
}

} // namespace dataidentifier_typed_interface

} // namespace diag

} // namespace ara
