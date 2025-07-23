//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "GenericRoutineImpl.h"
#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

namespace ara {

namespace diag {

GenericRoutine::Impl::Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, GenericRoutine* interface_obj )
   : AraUdsServiceHandler{ ara_diag_instance_specifier },
     interfaceObj( interface_obj ),
     routineControlStartSkeleton{ nullptr },
     routineControlStopSkeleton{ nullptr },
     routineControlRequestResultSkeleton{ nullptr }
{
   // create generic data identifier service skeletons
   auto& skeleton_factory { AbstractUdsServiceSkeletonFactory::getConcreteFactory() };

   routineControlStartSkeleton         = skeleton_factory.getSkeleton( ara_diag_instance_specifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart );
   routineControlStopSkeleton          = skeleton_factory.getSkeleton( ara_diag_instance_specifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop );
   routineControlRequestResultSkeleton = skeleton_factory.getSkeleton( ara_diag_instance_specifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult );
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
void GenericRoutine::Impl::implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler )
{
   routineControlStartSkeleton->registerHandler( m_ara_diag_instance_specifier, f_handler );
   routineControlStopSkeleton->registerHandler( m_ara_diag_instance_specifier, f_handler );
   routineControlRequestResultSkeleton->registerHandler( m_ara_diag_instance_specifier, f_handler );
}

void GenericRoutine::Impl::implOffer()
{
   routineControlStartSkeleton->offer();
   routineControlStopSkeleton->offer();
   routineControlRequestResultSkeleton->offer();
}

void GenericRoutine::Impl::implStopOffer()
{
   routineControlStartSkeleton->stopOffer();
   routineControlStopSkeleton->stopOffer();
   routineControlRequestResultSkeleton->stopOffer();
}

// RULECHECKER_comment(6, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(1, 1, check_max_parameters, "refactored with WI #43213", true);
ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericRoutine::Impl::implProcess(
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType,
   ara::core::Span<const uint8_t>                               f_requestData,
   const ara::diag::MetaInfo&                                   f_metaInfo,
   ara::diag::CancellationHandler                               f_cancellationHandler
   )
{
   static constexpr std::size_t ROUTINE_CONTROL_MSG_DATA_OFFSET { 2U };
   static constexpr std::size_t ROUTINE_IDENTIFIER_OFFSET_MSB { 0U };
   static constexpr std::size_t ROUTINE_IDENTIFIER_OFFSET_LSB { 1U };
   static constexpr std::size_t ROUTINE_IDENTIFIER_BYTE_SHIFT { 8U };

   if( ROUTINE_CONTROL_MSG_DATA_OFFSET > f_requestData.size() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": request data size is too small";

      auto serviceResponsePromise { ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode>() };

      serviceResponsePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat ) );

      return serviceResponsePromise.get_future();
   }

   std::uint16_t routineIdentifier { static_cast<uint16_t>( f_requestData[ROUTINE_IDENTIFIER_OFFSET_MSB] ) };

   routineIdentifier = static_cast<uint16_t>( static_cast<uint16_t>( routineIdentifier << ROUTINE_IDENTIFIER_BYTE_SHIFT ) | static_cast<uint16_t>( f_requestData[ROUTINE_IDENTIFIER_OFFSET_LSB] ) );

   // skip first 2 bytes of request data RID
   ara::core::Span<const std::uint8_t> data { &f_requestData[ROUTINE_CONTROL_MSG_DATA_OFFSET], f_requestData.size() - ROUTINE_CONTROL_MSG_DATA_OFFSET };

   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStart == f_requestType )
   {
      auto routineControlStartOutputFuture { interfaceObj->Start( routineIdentifier, data, f_metaInfo, std::move( f_cancellationHandler ) ) };

      return routineControlStartOutputFuture.then( GenericRoutine::Impl::onRoutineControlStartOperationOutputFutureReady );
   }

   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlStop == f_requestType )
   {
      auto routineControlStopOutputFuture { interfaceObj->Stop( routineIdentifier, data, f_metaInfo, std::move( f_cancellationHandler ) ) };

      return routineControlStopOutputFuture.then( GenericRoutine::Impl::onRoutineControlStopOperationOutputFutureReady );
   }

   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::RoutineControlRequestResult == f_requestType )
   {
      auto routineControlRequestResultOutputFuture { interfaceObj->RequestResults( routineIdentifier, data, f_metaInfo, std::move( f_cancellationHandler ) ) };

      return routineControlRequestResultOutputFuture.then( GenericRoutine::Impl::onRoutineControlRequestResultOperationOutputFutureReady );
   }

   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Error: request not supported";

   auto serviceResponsePromise { ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode>() };

   serviceResponsePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );

   return serviceResponsePromise.get_future();
}

/**
 * \brief called after the application RoutineControlStart() is called
 */
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericRoutine::Impl::onRoutineControlStartOperationOutputFutureReady( ara::core::Future<GenericRoutine::OperationOutput> routineControlStartOutputFuture )
{
   ara::core::Result<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> routineControlStartOperationResult { routineControlStartOutputFuture.GetResult() };

   if( routineControlStartOperationResult )
   {
      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse { std::move( routineControlStartOperationResult ).Value().responseData };

      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
   }

   const core::ErrorCode                                                 error { routineControlStartOperationResult.Error() };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode responseCode;

   if( error.Domain() == ara::diag::GetDiagUdsNrcDomain() )
   {
      responseCode = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( error.Value() );
   }
   else
   {
      responseCode = bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject;
   }
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse { responseCode };

   return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
}

/**
 * \brief called after the application RoutineControlStop() is called
 */
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericRoutine::Impl::onRoutineControlStopOperationOutputFutureReady( ara::core::Future<GenericRoutine::OperationOutput> routineControlStopOutputFuture )
{
   ara::core::Result<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> routineControlStopOperationResult { routineControlStopOutputFuture.GetResult() };

   if( routineControlStopOperationResult )
   {
      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse { std::move( routineControlStopOperationResult ).Value().responseData };

      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
   }

   const core::ErrorCode                                                 error { routineControlStopOperationResult.Error() };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode responseCode;

   if( error.Domain() == ara::diag::GetDiagUdsNrcDomain() )
   {
      responseCode = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( error.Value() );
   }
   else
   {
      responseCode = bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject;
   }
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse { responseCode };

   return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
}

/**
 * \brief called after the application RoutineControlRequestResult() is called
 */
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericRoutine::Impl::onRoutineControlRequestResultOperationOutputFutureReady( ara::core::Future<GenericRoutine::OperationOutput> routineControlRequestResultOutputFuture )
{
   ara::core::Result<ara::diag::GenericRoutine::OperationOutput, ara::core::ErrorCode> routineControlRequestResultOperationResult { routineControlRequestResultOutputFuture.GetResult() };

   if( routineControlRequestResultOperationResult )
   {
      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse { std::move( routineControlRequestResultOperationResult ).Value().responseData };

      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
   }

   const core::ErrorCode                                                 error { routineControlRequestResultOperationResult.Error() };
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode responseCode;

   if( error.Domain() == ara::diag::GetDiagUdsNrcDomain() )
   {
      responseCode = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( error.Value() );
   }
   else
   {
      responseCode = bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject;
   }
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse { responseCode };

   return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
}

} //namespace diag

} //namespace ara
