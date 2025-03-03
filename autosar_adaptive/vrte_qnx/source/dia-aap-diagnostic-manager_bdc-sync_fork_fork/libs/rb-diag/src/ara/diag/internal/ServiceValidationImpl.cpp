//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "ServiceValidationImpl.h"
#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

namespace ara {

namespace diag {

ServiceValidation::Impl::Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, ServiceValidation* interface_obj )
   : AraUdsServiceHandler( ara_diag_instance_specifier ),
     interfaceObj( interface_obj ),
     serviceValidationValidateSkeleton( nullptr ),
     serviceValidationConfirmationSkeleton( nullptr )
{
   // create validation service skeletons
   auto& skeleton_factory { AbstractUdsServiceSkeletonFactory::getConcreteFactory() };

   serviceValidationValidateSkeleton     = skeleton_factory.getSkeleton( ara_diag_instance_specifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate );
   serviceValidationConfirmationSkeleton = skeleton_factory.getSkeleton( ara_diag_instance_specifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation );

   if( ( nullptr == serviceValidationValidateSkeleton ) ||
       ( nullptr == serviceValidationConfirmationSkeleton ) )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "SkeletonFactory returned nullptr!" );
   }
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
void ServiceValidation::Impl::implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler )
{
   serviceValidationValidateSkeleton->registerHandler( m_ara_diag_instance_specifier, f_handler );
   serviceValidationConfirmationSkeleton->registerHandler( m_ara_diag_instance_specifier, f_handler );
}

void ServiceValidation::Impl::implOffer()
{
   serviceValidationValidateSkeleton->offer();
   serviceValidationConfirmationSkeleton->offer();
}

void ServiceValidation::Impl::implStopOffer()
{
   serviceValidationValidateSkeleton->stopOffer();
   serviceValidationConfirmationSkeleton->stopOffer();
}

// RULECHECKER_comment(7, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(1, 6, check_parameter_name_match, "f_cancellationHandler is not used here, see PWI #27098", false);
// RULECHECKER_comment(1, 1, check_max_parameters, "refactored with WI #43213", true);
ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> ServiceValidation::Impl::implProcess(
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType,
   ara::core::Span<const uint8_t>                               f_requestData,
   const ara::diag::MetaInfo&                                   f_metaInfo,
   ara::diag::CancellationHandler )
{
   if( f_requestData.empty() )
   {
      { bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Error: request data is empty"; }
      auto serviceResponsePromise { ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode>() };
      serviceResponsePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );

      return serviceResponsePromise.get_future();
   }

   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate == f_requestType )
   {
      ara::core::Span<const std::uint8_t> requestData { f_requestData.data(), f_requestData.size() };
      auto                                validateOperationOutputFuture { interfaceObj->Validate( requestData, f_metaInfo ) };

      // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
      return validateOperationOutputFuture.then( [this](ara::core::Future<void> f_validateOperationOutputFuture) -> ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>
            {
               return onValidateOperationOutputFutureReady( std::forward<decltype( f_validateOperationOutputFuture )>( f_validateOperationOutputFuture ) );
            } );
   }
   else if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation == f_requestType )
   {
      ara::diag::ConfirmationStatusType status { static_cast<ara::diag::ConfirmationStatusType>( f_requestData.front() ) };

      auto confirmationOperationOutputFuture { interfaceObj->Confirmation( status, f_metaInfo ) };

      // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
      return confirmationOperationOutputFuture.then( [this](ara::core::Future<void> f_confirmationOperationOutputFuture) -> ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>
            {
               return onConfirmationOperationOutputFutureReady( std::forward<decltype( f_confirmationOperationOutputFuture )>( f_confirmationOperationOutputFuture ) );
            } );
   }
   else
   {
      { bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Error: request not supported"; }

      auto serviceResponsePromise { ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode>() };
      serviceResponsePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );

      return serviceResponsePromise.get_future();
   }
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> ServiceValidation::Impl::onValidateOperationOutputFutureReady( ara::core::Future<void> validateOperationOutputFuture )
{
   const ara::core::Result<void, ara::core::ErrorCode> validateOperationResult { validateOperationOutputFuture.GetResult() };

   if( validateOperationResult )
   {
      return bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   }

   const core::ErrorCode error { validateOperationResult.Error() };

   if( error.Domain() == ara::diag::GetDiagUdsNrcDomain() )
   {
      return bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( error.Value() ) );
   }

   return bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> ServiceValidation::Impl::onConfirmationOperationOutputFutureReady( ara::core::Future<void> confirmationOperationOutputFuture )
{
   const ara::core::Result<void, ara::core::ErrorCode> confirmationOperationResult { confirmationOperationOutputFuture.GetResult() };

   if( confirmationOperationResult )
   {
      return bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse );
   }

   const core::ErrorCode error { confirmationOperationResult.Error() };

   if( error.Domain() == ara::diag::GetDiagUdsNrcDomain() )
   {
      return bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( error.Value() ) );
   }

   return bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
}

} // namespace diag

} // namespace ara
