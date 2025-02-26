/*
 * (C) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dataelement_typed_interface_int32_app.h"

namespace ara {

namespace diag {

namespace dataelement_typed_interface {

dataelement_typed_interface_int32_app::dataelement_typed_interface_int32_app( ara::core::String context, ReentrancyType reentrancyType )
   : DataElement_Typed_Interface_int32( ara::core::InstanceSpecifier( context ), reentrancyType )
{
}

ara::core::Future<DataElement_Typed_Interface_int32::Output> dataelement_typed_interface_int32_app::Read( const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<DataElement_Typed_Interface_int32::Output, ara::core::ErrorCode> promise;
   DataElement_Typed_Interface_int32::Output                                           return_val {};

   return_val.data1 = 0xAABBCCDD;

   promise.set_value( return_val );

   return promise.get_future();
}

} // namespace dataelement_typed_interface

} // namespace diag

} // namespace ara
