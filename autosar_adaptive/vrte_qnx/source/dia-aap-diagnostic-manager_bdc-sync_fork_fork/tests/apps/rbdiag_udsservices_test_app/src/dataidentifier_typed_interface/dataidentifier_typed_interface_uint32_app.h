#ifndef DATAIDENTIFIER_TYPED_INTERFACE_UINT32_APP_H
#define DATAIDENTIFIER_TYPED_INTERFACE_UINT32_APP_H

#include "ara/diag/dataidentifier_typed_interface/dataidentifier_typed_interface_uint32.h"

namespace ara {

namespace diag {

namespace dataidentifier_typed_interface {

class dataidentifier_typed_interface_uint32_app
   : public DataIdentifier_Typed_Interface_uint32
{
public:
   dataidentifier_typed_interface_uint32_app( ara::core::String context, DataIdentifierReentrancyType reentrancyType = { ara::diag::ReentrancyType::kNot, ara::diag::ReentrancyType::kNot, ara::diag::ReentrancyType::kNot } );

   ara::core::Future<Output> Read( const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler ) override;

   ara::core::Future<void> Write( std::uint32_t data1, std::uint32_t data2, std::uint32_t data3, const ara::diag::MetaInfo& meta_info, ara::diag::CancellationHandler cancellation_handler ) override;

private:
};

} // namespace dataidentifier_typed_interface

} // namespace diag

} // namespace ara

#endif // include protection
