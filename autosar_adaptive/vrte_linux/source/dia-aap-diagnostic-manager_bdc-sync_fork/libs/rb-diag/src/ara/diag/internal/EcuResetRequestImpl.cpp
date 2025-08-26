//! @copyright 2021-2023 ETAS GmbH. All rights reserved.

#include "EcuResetRequestImpl.h"

#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

#include "ara/diag/diag_error_domain.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace ara {

namespace diag {

static constexpr uint8_t RESET_REQ_TYPE_OFFSET = 0U;
#if 0 // Not yet supported in VRTE
static constexpr uint8_t ENABLE_RAPID_SHUTDOWN_OFFSET = 0U;
#endif
static constexpr uint8_t HARD_RESET     = 1U;
static constexpr uint8_t KEYOFFON_RESET = 2U;
static constexpr uint8_t SOFT_RESET     = 3U;

EcuResetRequest::Impl::Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, EcuResetRequest* interface_obj )
   : AraUdsServiceHandler( ara_diag_instance_specifier ),
     interfaceObj( interface_obj ),
     resetRequestSkeleton{},
     executeResetSkeleton{}
{
   auto& skeleton_factory = AbstractUdsServiceSkeletonFactory::getConcreteFactory();

   resetRequestSkeleton = skeleton_factory.getSkeleton( ara_diag_instance_specifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest );
   executeResetSkeleton = skeleton_factory.getSkeleton( ara_diag_instance_specifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset );
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
void EcuResetRequest::Impl::implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler )
{
   resetRequestSkeleton->registerHandler( m_ara_diag_instance_specifier, f_handler );
   executeResetSkeleton->registerHandler( m_ara_diag_instance_specifier, f_handler );
}

void EcuResetRequest::Impl::implOffer()
{
   resetRequestSkeleton->offer();
   executeResetSkeleton->offer();
}

void EcuResetRequest::Impl::implStopOffer()
{
   resetRequestSkeleton->stopOffer();
   executeResetSkeleton->stopOffer();
}

ResetRequestType EcuResetRequest::Impl::extractResetType( std::uint8_t resetType )
{
   ResetRequestType requestResetType;

   switch( resetType )
   {
      case HARD_RESET:
      {
         requestResetType = ara::diag::ResetRequestType::kHardReset;
         break;
      }

      case KEYOFFON_RESET:
      {
         requestResetType = ara::diag::ResetRequestType::kKeyOffOnReset;
         break;
      }

      case SOFT_RESET:
      {
         requestResetType = ara::diag::ResetRequestType::kSoftReset;
         break;
      }

      default:
      {
         requestResetType = ara::diag::ResetRequestType::kCustomReset;
         break;
      }
   }

   return requestResetType;
}

// TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
// RULECHECKER_comment(5, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(1, 1, check_max_parameters, "refactored with WI #43213", true);
ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> EcuResetRequest::Impl::implProcess(
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType,
   ara::core::Span<const uint8_t>                               f_requestData,
   const ara::diag::MetaInfo&                                   f_metaInfo,
   ara::diag::CancellationHandler                               f_cancellationHandler )
{
   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest == f_requestType )
   {
      ResetRequestType             resetType;
      ara::core::Optional<uint8_t> customResetId { 0U };

      resetType = extractResetType( f_requestData[RESET_REQ_TYPE_OFFSET] );

      if( ara::diag::ResetRequestType::kCustomReset == resetType )
      {
         customResetId = f_requestData[RESET_REQ_TYPE_OFFSET];
      }

      auto requestResetOutputFuture = interfaceObj->RequestReset( resetType, customResetId, f_metaInfo, std::move( f_cancellationHandler ) );

      return requestResetOutputFuture.then( EcuResetRequest::Impl::onResetOperationResultFutureReady );
   }

   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset == f_requestType )
   {
      interfaceObj->ExecuteReset( f_metaInfo );
      auto serviceResponsePromise = ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode>();
      serviceResponsePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse ) );

      return serviceResponsePromise.get_future();
   }

#if 0 // Not yet supported in VRTE
   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EnableRapidShutdown == f_requestType )
   {
      bool enable { false };

      if( f_requestData[ENABLE_RAPID_SHUTDOWN_OFFSET] == 1U )
      {
         enable = true;
      }
      auto enableRapidShutdownOutputFuture = interfaceObj->EnableRapidShutdown( enable, f_metaInfo, std::move( f_cancellationHandler ) );

      return enableRapidShutdownOutputFuture.then( EcuResetRequestImpl::onEnableRapidShutdownResultFutureReady );
   }
#endif

   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Error: request not supported";
   auto serviceResponsePromise = ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode>();

   serviceResponsePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );

   return serviceResponsePromise.get_future();
}

///
// \brief Callback function called by the application after RequestReset()
//
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> EcuResetRequest::Impl::onResetOperationResultFutureReady( ara::core::Future<void> requestResetOutputFuture )
{
   const ara::core::Result<void, ara::core::ErrorCode> requestResetOperationResult = requestResetOutputFuture.GetResult();

   if( requestResetOperationResult )
   {
      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse ) );
   }

   const core::ErrorCode error = requestResetOperationResult.Error();

   if( error.Domain() != ara::diag::GetDiagDomain() )
   {
      // Return Error Code kGeneralReject if received error code is not from g_DiagUdsNrcErrorDomain
      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
   }

   auto errorValue = static_cast<DiagErrc>( error.Value() );

   if( ( errorValue == DiagErrc::kRejected ) ||
       ( errorValue == DiagErrc::kRequestFailed ) ||
       ( errorValue == DiagErrc::kCustomResetTypeNotSupported ) ||
       ( errorValue == DiagErrc::kResetTypeNotSupported ) )
   {
      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kConditionsNotCorrect ) );
   }

   return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
}

#if 0 // Not yet supported in VRTE
///
// \brief Callback function called by the application after EnableRapidShutdown()
//
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false); enableRapidShutdownOutputFuture
ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> EcuResetRequestImpl::onEnableRapidShutdownResultFutureReady( ara::core::Future<void> enableRapidShutdownOutputFuture )
{
   const ara::core::Result<void, ara::core::ErrorCode> enableRapidShutdownOperationResult = enableRapidShutdownOutputFuture.GetResult();

   if( enableRapidShutdownOperationResult )
   {
      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse ) );
   }

   const core::ErrorCode error = enableRapidShutdownOperationResult.Error();

   if( error.Domain() != ara::diag::GetDiagDomain() )
   {
      // Return Error Code kGeneralReject if received error code is not from g_DiagUdsNrcErrorDomain
      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
   }

   auto errorValue = static_cast<DiagErrc>( error.Value() );

   if( ( errorValue == DiagErrc::kRejected ) ||
       ( errorValue == DiagErrc::kResetTypeNotSupported ) )
   {
      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kConditionsNotCorrect ) );
   }

   return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
}
#endif

} // namespace diag

} // namespace ara
