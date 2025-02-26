#ifndef DATAIDENTIFIER_TYPED_INTERFACE_BOOLEAN_APP_H
#define DATAIDENTIFIER_TYPED_INTERFACE_BOOLEAN_APP_H

#include "ara/diag/dataidentifier_typed_interface/dataidentifier_typed_interface_boolean.h"

namespace ara {

namespace diag {

namespace dataidentifier_typed_interface {

class dataidentifier_typed_interface_boolean_app
   : public DataIdentifier_Typed_Interface_boolean
{
public:
   dataidentifier_typed_interface_boolean_app( ara::core::String context, DataIdentifierReentrancyType reentrancyType = { ara::diag::ReentrancyType::kNot, ara::diag::ReentrancyType::kNot, ara::diag::ReentrancyType::kNot } );

   ara::core::Future<Output> Read( const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler ) override;

   ara::core::Future<void> Write( bool data1, bool data2, const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler ) override;

private:
};

} // namespace dataidentifier_typed_interface

} // namespace diag

} // namespace ara

#endif // include protection
