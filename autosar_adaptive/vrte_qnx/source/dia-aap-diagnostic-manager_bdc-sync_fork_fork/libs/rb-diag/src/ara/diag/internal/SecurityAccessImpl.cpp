//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "SecurityAccessImpl.h"
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace ara {

namespace diag {

using bosch::vrte::dia::rb_diag_common::Logger;
using bosch::vrte::dia::rb_diag_udsservices::ServiceResponse;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode;

SecurityAccess::Impl::Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, SecurityAccess* interface_obj )
   : AraUdsServiceHandler( ara_diag_instance_specifier ),
     interfaceObj{ interface_obj },
     getSeedSkeleton(),
     compareKeySkeleton()
{
   // create security access service skeletons
   auto& skeleton_factory { AbstractUdsServiceSkeletonFactory::getConcreteFactory() };

   getSeedSkeleton    = skeleton_factory.getSkeleton( ara_diag_instance_specifier, UdsServiceRequestType::GetSeed );
   compareKeySkeleton = skeleton_factory.getSkeleton( ara_diag_instance_specifier, UdsServiceRequestType::CompareKey );
}

void SecurityAccess::Impl::implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler )
{
   getSeedSkeleton->registerHandler( m_ara_diag_instance_specifier, f_handler );
   compareKeySkeleton->registerHandler( m_ara_diag_instance_specifier, f_handler );
}

void SecurityAccess::Impl::implOffer()
{
   getSeedSkeleton->offer();
   compareKeySkeleton->offer();
}

void SecurityAccess::Impl::implStopOffer()
{
   getSeedSkeleton->stopOffer();
   compareKeySkeleton->stopOffer();
}

// RULECHECKER_comment(1, 1, check_max_parameters, "refactored with WI #43213", true);
ara::core::Future<ServiceResponse> SecurityAccess::Impl::implProcess(
   UdsServiceRequestType          f_requestType,
   ara::core::Span<const uint8_t> f_requestData,
   const ara::diag::MetaInfo&     f_metaInfo,
   ara::diag::CancellationHandler f_cancellationHandler )
{
   static constexpr std::size_t SECURITY_ACCESS_MSG_DATA_OFFSET { 0U };

   if( f_requestType == UdsServiceRequestType::GetSeed )
   {
      ara::core::Span<const std::uint8_t> securityAccessDataRecord {};

      if( SECURITY_ACCESS_MSG_DATA_OFFSET < f_requestData.size() )
      {
         // no need to skip any bytes because request data contains only securityAccessDataRecord bytes (if any)
         securityAccessDataRecord = { &f_requestData[SECURITY_ACCESS_MSG_DATA_OFFSET],
                                      f_requestData.size() - SECURITY_ACCESS_MSG_DATA_OFFSET };
      }

      auto getSeedOutputFuture { interfaceObj->GetSeed( securityAccessDataRecord, f_metaInfo, std::move( f_cancellationHandler ) ) };

      return getSeedOutputFuture.then( SecurityAccess::Impl::onGetSeedOutputFutureReady );
   }

   if( f_requestType == UdsServiceRequestType::CompareKey )
   {
      ara::core::Span<const std::uint8_t> key {};

      if( SECURITY_ACCESS_MSG_DATA_OFFSET < f_requestData.size() )
      {
         // As f_requestData just contains key value, so no byte needs to be skipped.
         key = { &f_requestData[SECURITY_ACCESS_MSG_DATA_OFFSET], f_requestData.size() - SECURITY_ACCESS_MSG_DATA_OFFSET };
      }

      auto compareKeyOutputFuture { interfaceObj->CompareKey( key, f_metaInfo, std::move( f_cancellationHandler ) ) };

      return compareKeyOutputFuture.then( SecurityAccess::Impl::onCompareKeyOutputFutureReady );
   }

   Logger::getLogger().LogError() << "Error: request not supported";

   auto serviceResponsePromise { ara::core::Promise<ServiceResponse, ara::core::ErrorCode>() };

   serviceResponsePromise.set_value( ServiceResponse( UdsServiceNegativeResponseCode::kGeneralReject ) );

   return serviceResponsePromise.get_future();
}

/**
 * \brief called after the application GetSeed is called
 */
ara::core::Result<ServiceResponse> SecurityAccess::Impl::onGetSeedOutputFutureReady( ara::core::Future<ara::core::Span<std::uint8_t>> getSeedOutputFuture )
{
   ara::core::Result<ara::core::Span<std::uint8_t>, ara::core::ErrorCode> getSeedOperationResult { getSeedOutputFuture.GetResult() };

   if( getSeedOperationResult )
   {
      // @dynmalloc - ara::core::Vector uses heap
      ServiceResponse serviceResponse { ara::core::Vector<std::uint8_t>( getSeedOperationResult->begin(), getSeedOperationResult->end() ) };

      return ara::core::Result<ServiceResponse>::FromValue( std::move( serviceResponse ) );
   }

   const core::ErrorCode          error { getSeedOperationResult.Error() };
   UdsServiceNegativeResponseCode responseCode;

   if( error.Domain() == ara::diag::GetDiagUdsNrcDomain() )
   {
      responseCode = static_cast<UdsServiceNegativeResponseCode>( error.Value() );
   }
   else
   {
      responseCode = UdsServiceNegativeResponseCode::kGeneralReject;
   }
   ServiceResponse serviceResponse { responseCode };

   return ara::core::Result<ServiceResponse>::FromValue( std::move( serviceResponse ) );
}

/**
 * \brief called after the application CompareKey is called
 */
ara::core::Result<ServiceResponse> SecurityAccess::Impl::onCompareKeyOutputFutureReady( ara::core::Future<KeyCompareResultType> compareKeyOutputFuture )
{
   const ara::core::Result<KeyCompareResultType, ara::core::ErrorCode> compareKeyOperationResult { compareKeyOutputFuture.GetResult() };
   UdsServiceNegativeResponseCode                                      responseCode;

   if( compareKeyOperationResult )
   {
      if( compareKeyOperationResult.Value() == KeyCompareResultType::kKeyValid )
      {
         responseCode = UdsServiceNegativeResponseCode::kPositiveResponse;
      }
      else
      {
         responseCode = UdsServiceNegativeResponseCode::kInvalidKey;
      }
   }
   else
   {
      const core::ErrorCode error { compareKeyOperationResult.Error() };

      if( error.Domain() == ara::diag::GetDiagUdsNrcDomain() )
      {
         responseCode = static_cast<UdsServiceNegativeResponseCode>( error.Value() );
      }
      else
      {
         responseCode = UdsServiceNegativeResponseCode::kGeneralReject;
      }
   }
   ServiceResponse serviceResponse { responseCode };

   return ara::core::Result<ServiceResponse>::FromValue( std::move( serviceResponse ) );
}

} // namespace diag

} // namespace ara
