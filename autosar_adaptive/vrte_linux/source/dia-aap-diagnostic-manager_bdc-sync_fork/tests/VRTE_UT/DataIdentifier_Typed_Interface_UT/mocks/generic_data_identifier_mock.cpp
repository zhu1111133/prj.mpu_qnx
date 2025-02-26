/*
 * generic_data_identifier_mock.cpp
 *
 *  Created on: 07.01.2021
 *      Author: tva9kor
 */

#include <ara/diag/generic_data_identifier.h>
#include "GenericDataIdentifierImpl_mock.h"
#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/core/promise.h>

namespace ara {

namespace diag {

// default definition for destructor
GenericDataIdentifier::~GenericDataIdentifier() = default;

GenericDataIdentifier::GenericDataIdentifier( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, DataIdentifierReentrancyType )
   : m_impl( std::make_shared<Impl>( ara_diag_instance_specifier, this ) )
{
}

ara::core::Future<void> GenericDataIdentifier::Write( std::uint16_t, ara::core::Span<const std::uint8_t>, const MetaInfo&,
                                                      ara::diag::CancellationHandler )
{
   ara::core::Promise<void, ara::core::ErrorCode> promise;

   promise.SetError( ara::diag::DiagUdsNrcErrc::kGeneralReject );

   return promise.get_future();
}

} //namespace diag

} //namespace ara
