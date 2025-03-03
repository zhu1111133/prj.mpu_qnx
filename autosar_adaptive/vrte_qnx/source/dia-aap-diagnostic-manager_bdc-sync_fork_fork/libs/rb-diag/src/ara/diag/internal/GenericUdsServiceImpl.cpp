//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "GenericUdsServiceImpl.h"
#include <ara/diag/diag_uds_nrc_error_domain.h>
#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>


namespace ara {

namespace diag {

GenericUDSService::Impl::Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, GenericUDSService* interface_obj )
   : AraUdsServiceHandler{ ara_diag_instance_specifier },
     interfaceObj{ interface_obj },
     genericServiceSkeleton{ nullptr }
{
   // create download service skeletons
   auto& skeleton_factory { AbstractUdsServiceSkeletonFactory::getConcreteFactory() };

   genericServiceSkeleton = skeleton_factory.getSkeleton( ara_diag_instance_specifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService );
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
void GenericUDSService::Impl::implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler )
{
   genericServiceSkeleton->registerHandler( m_ara_diag_instance_specifier, f_handler );
}

void GenericUDSService::Impl::implOffer()
{
   genericServiceSkeleton->offer();
}

void GenericUDSService::Impl::implStopOffer()
{
   genericServiceSkeleton->stopOffer();
}

// RULECHECKER_comment(6, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(1, 1, check_max_parameters, "refactored with WI #43213", true);
ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericUDSService::Impl::implProcess(
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType,
   ara::core::Span<const uint8_t>                               f_requestData,
   const ara::diag::MetaInfo&                                   f_metaInfo,
   ara::diag::CancellationHandler                               f_cancellationHandler )
{
   static constexpr std::size_t GENERIC_UDS_SERVICE_MSG_DATA_OFFSET { 1U };

   if( GENERIC_UDS_SERVICE_MSG_DATA_OFFSET > f_requestData.size() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": request data size is too small";

      auto serviceResponsePromise { ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode>() };

      serviceResponsePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat ) );

      return serviceResponsePromise.get_future();
   }

   static constexpr std::size_t GENERIC_UDS_SERVICE_SID_OFFSET_MSB { 0U };

   std::uint8_t                        sid { f_requestData[GENERIC_UDS_SERVICE_SID_OFFSET_MSB] };
   ara::core::Span<const std::uint8_t> data { &f_requestData[GENERIC_UDS_SERVICE_MSG_DATA_OFFSET], f_requestData.size() - GENERIC_UDS_SERVICE_MSG_DATA_OFFSET };

   if( f_requestType == bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService )
   {
      auto genericServiceOutputFuture { interfaceObj->HandleMessage( sid, data, f_metaInfo, std::move( f_cancellationHandler ) ) };

      return genericServiceOutputFuture.then( Impl::onGenericServiceOutputFutureReady );
   }
   else
   {
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Error: request not supported";
      }
      auto serviceResponsePromise { ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode>() };
      serviceResponsePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );

      return serviceResponsePromise.get_future();
   }
}

/**
 * \brief called after the application GenericService is called
 */
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericUDSService::Impl::onGenericServiceOutputFutureReady( ara::core::Future<GenericUDSService::OperationOutput> genericServiceOutputFuture )
{
   ara::core::Result<GenericUDSService::OperationOutput, ara::core::ErrorCode> genericServiceOperationResult { genericServiceOutputFuture.GetResult() };

   if( genericServiceOperationResult )
   {
      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse { std::move( genericServiceOperationResult ).Value().responseData };

      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
   }

   bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode responseCode;
   const core::ErrorCode                                                 error { genericServiceOperationResult.Error() };

   if( error.Domain() == ara::diag::GetDiagUdsNrcDomain() )
   {
      responseCode = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( error.Value() );
   }
   else
   {
      responseCode = bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject;
   }
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse ServiceResponse { responseCode };

   return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( ServiceResponse ) );
}

} // namespace diag

} // namespace ara
