#ifndef DATAIDENTIFIER_TYPED_INTERFACE_FLOAT_APP_H
#define DATAIDENTIFIER_TYPED_INTERFACE_FLOAT_APP_H

#include "ara/diag/dataidentifier_typed_interface/dataidentifier_typed_interface_float.h"

namespace ara {

namespace diag {

namespace dataidentifier_typed_interface {

class dataidentifier_typed_interface_float_app
   : public DataIdentifier_Typed_Interface_float
{
public:
   dataidentifier_typed_interface_float_app( ara::core::String context, DataIdentifierReentrancyType reentrancyType = { ara::diag::ReentrancyType::kNot, ara::diag::ReentrancyType::kNot, ara::diag::ReentrancyType::kNot } );

   ara::core::Future<Output> Read( const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler ) override;

   ara::core::Future<void> Write( float data1, float data2, float data3, const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler ) override;

private:
};

} // namespace dataidentifier_typed_interface

} // namespace diag

} // namespace ara

#endif // include protection
