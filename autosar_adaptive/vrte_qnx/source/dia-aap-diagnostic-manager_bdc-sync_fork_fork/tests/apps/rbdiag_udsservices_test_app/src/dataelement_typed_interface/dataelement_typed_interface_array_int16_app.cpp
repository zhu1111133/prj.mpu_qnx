/*
 * (C) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dataelement_typed_interface_array_int16_app.h"

namespace ara {

namespace diag {

namespace dataelement_typed_interface {

dataelement_typed_interface_array_int16_app::dataelement_typed_interface_array_int16_app( ara::core::String context, ReentrancyType reentrancyType )
   : DataElement_Typed_Interface_array_int16( ara::core::InstanceSpecifier( context ), reentrancyType )
{
}

ara::core::Future<DataElement_Typed_Interface_array_int16::Output> dataelement_typed_interface_array_int16_app::Read( const ara::diag::MetaInfo&, ara::diag::CancellationHandler )
{
   ara::core::Promise<DataElement_Typed_Interface_array_int16::Output, ara::core::ErrorCode> promise;
   DataElement_Typed_Interface_array_int16::Output                                           return_val {};

   return_val.data1[0] = 0x2000;
   return_val.data1[1] = 0x2001;
   return_val.data1[2] = 0x2002;
   return_val.data1[3] = 0x2003;
   return_val.data1[4] = 0x2004;
   return_val.data1[5] = 0x2005;
   return_val.data1[6] = 0x2006;
   return_val.data1[7] = 0x2007;
   return_val.data1[8] = 0x2008;
   return_val.data1[9] = 0x2009;

   promise.set_value( return_val );

   return promise.get_future();
}

} // namespace dataelement_typed_interface

} // namespace diag

} // namespace ara
