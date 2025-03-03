/*
 * (C) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DATAELEMENT_TYPED_INTERFACE_ARRAY_UINT8_APP_H
#define DATAELEMENT_TYPED_INTERFACE_ARRAY_UINT8_APP_H

#include "ara/diag/dataelement_typed_interface/dataelement_typed_interface_array_uint8.h"

namespace ara {

namespace diag {

namespace dataelement_typed_interface {

class dataelement_typed_interface_array_uint8_app
   : public DataElement_Typed_Interface_array_uint8
{
public:
   dataelement_typed_interface_array_uint8_app( ara::core::String context, ara::diag::ReentrancyType reentrancyType = ara::diag::ReentrancyType::kNot );

   ara::core::Future<Output> Read( const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler ) override;

private:
   std::string dataElementInstanceSpecifier;
};

} // namespace dataelement_typed_interface

} // namespace diag

} // namespace ara

#endif // include protection
