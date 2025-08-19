#ifndef DATAIDENTIFIER_TYPED_INTERFACE_INT16_APP_H
#define DATAIDENTIFIER_TYPED_INTERFACE_INT16_APP_H

#include "ara/diag/dataidentifier_typed_interface/dataidentifier_typed_interface_int16.h"

namespace ara {

namespace diag {

namespace dataidentifier_typed_interface {

class dataidentifier_typed_interface_int16_app
   : public DataIdentifier_Typed_Interface_int16
{
public:
   dataidentifier_typed_interface_int16_app( ara::core::String context, DataIdentifierReentrancyType reentrancyType = { ara::diag::ReentrancyType::kNot, ara::diag::ReentrancyType::kNot, ara::diag::ReentrancyType::kNot } );

   ara::core::Future<Output> Read( const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler ) override;

   ara::core::Future<void> Write( std::int16_t data1, std::int16_t data2, std::int16_t data3, std::int16_t data4, const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler ) override;

private:
};

} // namespace dataidentifier_typed_interface

} // namespace diag

} // namespace ara

#endif // include protection
