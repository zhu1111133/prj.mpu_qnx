/*
 * (C) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dataidentifier_typed_interface_vector_uint16_app.h"

namespace ara {

namespace diag {

namespace dataidentifier_typed_interface {

dataidentifier_typed_interface_vector_uint16_app::dataidentifier_typed_interface_vector_uint16_app( ara::core::String context )
   : DataIdentifier_Typed_Interface_vector_uint16( ara::core::InstanceSpecifier( context ) )
{
}

ara::core::Future<DataIdentifier_Typed_Interface_vector_uint16::Output> dataidentifier_typed_interface_vector_uint16_app::Read( const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<DataIdentifier_Typed_Interface_vector_uint16::Output, ara::core::ErrorCode> promise;
   DataIdentifier_Typed_Interface_vector_uint16::Output                                           return_val {};

   return_val.data1    = 0x01;
   return_val.data2[0] = 0x0203;
   return_val.data2[1] = 0x0405;
   return_val.data3.push_back( 0xAAAA );
   return_val.data3.push_back( 0xBBBB );

   promise.set_value( return_val );

   return promise.get_future();
}

ara::core::Future<void> dataidentifier_typed_interface_vector_uint16_app::Write( uint8_t data1, Int16Type2 data2, UInt16TypeVector1 data3, const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   std::cout << "dataidentifier_typed_interface_uint8_app data1: " << data1 << std::endl;
   std::cout << "DataIdentifier_Typed_Interface_array_int16 data2: " << data2[0] << " " << data2[1] << " " << data2[2] << " " << data2[3] << std::endl;
   std::cout << "DataIdentifier_Typed_Interface_array_int16 data3: ";

   for(auto i = data3.begin(); i != data3.end(); ++i)
   {
      std::cout << *i << " ";
   }
   ara::core::Promise<void, ara::core::ErrorCode> promise;

   promise.set_value();

   return promise.get_future();
}

} // namespace dataidentifier_typed_interface

} // namespace diag

} // namespace ara
