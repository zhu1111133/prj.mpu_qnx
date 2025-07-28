/*!
 * \file service_validation.cpp
 *
 * \brief ServiceValidation class
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup rb-diag
 *
 * \copyright (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <ara/diag/service_validation.h>
#include <ara/diag/internal/ServiceValidationImpl.h>
#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace ara {

namespace diag {

// default definition for destructor
ServiceValidation::~ServiceValidation() = default;

ServiceValidation::ServiceValidation( const ara::core::InstanceSpecifier& specifier )
   : m_impl( std::make_shared<Impl>( specifier, this ) )
{
   m_impl->registerHandler( m_impl );
}

// RULECHECKER_comment(4, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
// RULECHECKER_comment(2, 1, check_member_function_missing_static, "defined by AUTOSAR, analyzed with PWI #35605", true);
// RULECHECKER_comment(1, 2, check_parameter_name_match, "requestData and metaInfo are not used here, see PWI #27098", false);
ara::core::Future<void> ServiceValidation::Validate( ara::core::Span<const std::uint8_t> /* requestData */,
                                                     const MetaInfo& /*metaInfo*/ )
{
   ara::core::Promise<void, ara::core::ErrorCode> promise {};

   promise.set_value();

   return promise.get_future();
}

// RULECHECKER_comment(4, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
// RULECHECKER_comment(2, 1, check_member_function_missing_static, "defined by AUTOSAR, analyzed with PWI #35605", true);
// RULECHECKER_comment(1, 2, check_parameter_name_match, "status and metaInfo are not used here, see PWI #27098", false);
ara::core::Future<void> ServiceValidation::Confirmation( ara::diag::ConfirmationStatusType /* status */,
                                                         const MetaInfo& /*metaInfo*/ )
{
   ara::core::Promise<void, ara::core::ErrorCode> promise {};

   promise.set_value();

   return promise.get_future();
}

ara::core::Result<void> ServiceValidation::Offer() const
{
   return m_impl->offer();
}

void ServiceValidation::StopOffer() const
{
   m_impl->stopOffer();
}

} //namespace diag

} //namespace ara
