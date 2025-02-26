#ifndef DATAIDENTIFIER_TYPED_INTERFACE_VECTOR_UINT16_APP_H
#define DATAIDENTIFIER_TYPED_INTERFACE_VECTOR_UINT16_APP_H

#include "ara/diag/dataidentifier_typed_interface/dataidentifier_typed_interface_vector_uint16.h"

namespace ara {

namespace diag {

namespace dataidentifier_typed_interface {

class dataidentifier_typed_interface_vector_uint16_app
   : public DataIdentifier_Typed_Interface_vector_uint16
{
public:
   dataidentifier_typed_interface_vector_uint16_app( ara::core::String context );

   ara::core::Future<Output> Read( const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler ) override;

   ara::core::Future<void> Write( uint8_t data1, Int16Type2 data2, UInt16TypeVector1 data3, const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler ) override;

private:
};

} // namespace dataidentifier_typed_interface

} // namespace diag

} // namespace ara

#endif // include protection
