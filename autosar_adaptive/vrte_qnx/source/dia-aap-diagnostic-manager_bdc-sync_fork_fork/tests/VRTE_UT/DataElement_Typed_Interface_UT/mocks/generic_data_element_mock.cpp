/*
 * generic_data_identifier_mock.cpp
 *
 *  Created on: 27.08.2021
 *      Author: bot6abt
 */
#include <bosch/vrte/dia/generic_data_element.h>
#include "GenericDataElementImpl_mock.h"
#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/core/promise.h>
#include <ara/core/span.h>

namespace bosch {

namespace vrte {

namespace dia {

GenericDataElement::GenericDataElement( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, ara::diag::ReentrancyType )
   : m_impl( std::make_unique<Impl>( ara_diag_instance_specifier, this ) )
{
}

ara::core::Future<GenericDataElement::OperationOutput> GenericDataElement::ReadGenericDataElement( const ara::diag::MetaInfo&,
                                                                                                   ara::diag::CancellationHandler )
{
   ara::core::Promise<GenericDataElement::OperationOutput, ara::core::ErrorCode> promise;

   promise.SetError( ara::diag::DiagUdsNrcErrc::kGeneralReject );

   return promise.get_future();
}

} // namespace dia

} // namespace vrte

} // namespace bosch
