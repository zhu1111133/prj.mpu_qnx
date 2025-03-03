/*
 * GenericDataIdentifier.cpp
 *
 *  Created on: 09.07.2020
 *      Author: SOG1WA3
 */

#include <ara/diag/generic_data_identifier.h>
#include <ara/diag/internal/GenericDataIdentifierImpl.h>
#include <ara/diag/diag_uds_nrc_error_domain.h>

#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace ara {

namespace diag {

// default definition for destructor
GenericDataIdentifier::~GenericDataIdentifier() = default;

// RULECHECKER_comment(1,1, check_parameter_name_match, "reentrancyType is not used here, see PWI #27098", false);
GenericDataIdentifier::GenericDataIdentifier( const ara::core::InstanceSpecifier& specifier, DataIdentifierReentrancyType )
   :   m_impl( std::make_shared<Impl>( specifier, this ) )
{
   // register service
   m_impl->registerHandler( m_impl );
   { bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogInfo() << "Generic Data Identifier constructor is called"; }//test log msg
}

/**
 * \brief this function shall never be reached. If the error is not returned then exception occurs "C++ exception with description "std::future_error: No associated state" thrown in the test body."
 * \return error
 */
// RULECHECKER_comment(5, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
// RULECHECKER_comment(4, 1, check_member_function_missing_static, "defined by AUTOSAR, analyzed with PWI #35605", true);
// RULECHECKER_comment(3, 2, check_parameter_name_match, "dataIdentifier, requestData, cancellationHandler and metaInfo are not used here, see PWI #27098", false);
// RULECHECKER_comment(2, 1, check_max_parameters, "defined by AUTOSAR, analyzed with PWI #35605", true);
// RULECHECKER_comment(1, 2, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Future<void> GenericDataIdentifier::Write( std::uint16_t, ara::core::Span<const std::uint8_t>, const MetaInfo&,
                                                      ara::diag::CancellationHandler )
{
   ara::core::Promise<void, ara::core::ErrorCode> promise {};

   promise.SetError( ara::diag::DiagUdsNrcErrc::kGeneralReject );

   return promise.get_future();
}

ara::core::Result<void> GenericDataIdentifier::Offer() const
{
   return m_impl->offer();
}

void GenericDataIdentifier::StopOffer() const
{
   m_impl->stopOffer();
}

} // namespace diag

} // namespace ara
