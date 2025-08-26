/*
 * generic_routine.cpp
 *
 *  Created on: 28.10.2020
 *      Author: xza2abt
 */

#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <ara/diag/generic_routine.h>
#include <ara/diag/internal/GenericRoutineImpl.h>

namespace ara {

namespace diag {

// default definition for destructor
GenericRoutine::~GenericRoutine() noexcept = default;

// RULECHECKER_comment(1,1, check_parameter_name_match, "reentrancyType is not used here, see PWI #27098", false);
GenericRoutine::GenericRoutine( const ara::core::InstanceSpecifier& specifier, ReentrancyType )
   : m_impl( std::make_shared<Impl>( specifier, this ) )
{
   // register service
   m_impl->registerHandler( m_impl );
}

// RULECHECKER_comment(7, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
// RULECHECKER_comment(4, 1, check_member_function_missing_static, "defined by AUTOSAR, analyzed with PWI #35605", true);
// RULECHECKER_comment(3, 4, check_parameter_name_match, "routineId, requestData, cancellationHandler and metaInfo are not used here, see PWI #27098", false);
// RULECHECKER_comment(2, 1, check_max_parameters, "defined by AUTOSAR, analyzed with PWI #35605", true);
// RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Future<ara::diag::GenericRoutine::OperationOutput> GenericRoutine::Stop( std::uint16_t,
                                                                                    ara::core::Span<const std::uint8_t>,
                                                                                    const MetaInfo&,
                                                                                    ara::diag::CancellationHandler )
{
   ara::core::Promise<OperationOutput, ara::core::ErrorCode> promise {};

   promise.SetError( ara::diag::DiagUdsNrcErrc::kGeneralReject );

   return promise.get_future();
}

// RULECHECKER_comment(7, 1, check_cheap_to_copy_in_parameter, "defined by AUTOSAR, analyzed with PWI #35605", true);
// RULECHECKER_comment(4, 1, check_member_function_missing_static, "defined by AUTOSAR, analyzed with PWI #35605", true);
// RULECHECKER_comment(3, 4, check_parameter_name_match, "routineId, requestData, cancellationHandler and metaInfo are not used here, see PWI #27098", false);
// RULECHECKER_comment(2, 1, check_max_parameters, "defined by AUTOSAR, analyzed with PWI #35605", true);
// RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Future<ara::diag::GenericRoutine::OperationOutput> GenericRoutine::RequestResults( std::uint16_t,
                                                                                              ara::core::Span<const std::uint8_t>,
                                                                                              const MetaInfo&,
                                                                                              ara::diag::CancellationHandler )
{
   ara::core::Promise<OperationOutput, ara::core::ErrorCode> promise {};

   promise.SetError( ara::diag::DiagUdsNrcErrc::kGeneralReject );

   return promise.get_future();
}

ara::core::Result<void> GenericRoutine::Offer() const
{
   return m_impl->offer();
}

void GenericRoutine::StopOffer() const
{
   m_impl->stopOffer();
}

} //namespace diag

} //namespace ara
