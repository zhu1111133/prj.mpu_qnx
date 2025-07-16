//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "SecurityAccessImpl.h"
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

namespace ara {

namespace diag {

static constexpr std::size_t SECURITY_ACCESS_MSG_DATA_RECORD_OFFSET = 2U;
static constexpr std::size_t SECURITY_ACCESS_MSG_KEY_OFFSET         = 0U;

SecurityAccess::Impl::Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, SecurityAccess* interface_obj )
   : AraUdsServiceHandler( ara_diag_instance_specifier ),
     interfaceObj{ interface_obj },
     getSeedSkeleton(),
     compareKeySkeleton()
{
   // create security access service skeletons
   auto& skeleton_factory = AbstractUdsServiceSkeletonFactory::getConcreteFactory();

   getSeedSkeleton    = skeleton_factory.getSkeleton( ara_diag_instance_specifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed );
   compareKeySkeleton = skeleton_factory.getSkeleton( ara_diag_instance_specifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey );
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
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

// TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
// RULECHECKER_comment(6, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(1, 1, check_max_parameters, "refactored with WI #43213", true);
ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> SecurityAccess::Impl::implProcess(
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType,
   ara::core::Span<const uint8_t>                               f_requestData,
   const ara::diag::MetaInfo&                                   f_metaInfo,
   ara::diag::CancellationHandler                               f_cancellationHandler )
{
   if( f_requestType == bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GetSeed )
   {
      // skip first 2 bytes of request data of RequestSeed
      ara::core::Span<const std::uint8_t> securityAccessDataRecord( &f_requestData[SECURITY_ACCESS_MSG_DATA_RECORD_OFFSET],
                                                                    f_requestData.size() - SECURITY_ACCESS_MSG_DATA_RECORD_OFFSET );
      auto getSeedOutputFuture = interfaceObj->GetSeed( securityAccessDataRecord, f_metaInfo, std::move( f_cancellationHandler ) );

      return getSeedOutputFuture.then( SecurityAccess::Impl::onGetSeedOutputFutureReady );
   }

   if( f_requestType == bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::CompareKey )
   {
      // As f_requestData just contains key value, so no byte needs to be skipped.
      ara::core::Span<const std::uint8_t> key( &f_requestData[SECURITY_ACCESS_MSG_KEY_OFFSET], f_requestData.size() - SECURITY_ACCESS_MSG_KEY_OFFSET );
      auto                                compareKeyOutputFuture = interfaceObj->CompareKey( key, f_metaInfo, std::move( f_cancellationHandler ) );

      return compareKeyOutputFuture.then( SecurityAccess::Impl::onCompareKeyOutputFutureReady );
   }

   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Error: request not supported";
   auto serviceResponsePromise = ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode>();

   serviceResponsePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );

   return serviceResponsePromise.get_future();
}

/**
 * \brief called after the application GetSeed is called
 */
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> SecurityAccess::Impl::onGetSeedOutputFutureReady( ara::core::Future<ara::core::Span<std::uint8_t>> getSeedOutputFuture )
{
   ara::core::Result<ara::core::Span<std::uint8_t>, ara::core::ErrorCode> getSeedOperationResult = getSeedOutputFuture.GetResult();

   if( getSeedOperationResult )
   {
      // @dynmalloc - ara::core::Vector uses heap
      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( ara::core::Vector<std::uint8_t>( getSeedOperationResult->begin(), getSeedOperationResult->end() ) );

      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
   }

   const core::ErrorCode                                                 error = getSeedOperationResult.Error();
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode responseCode;

   if( error.Domain() == ara::diag::GetDiagUdsNrcDomain() )
   {
      responseCode = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( error.Value() );
   }
   else
   {
      responseCode = bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject;
   }
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( responseCode );

   return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
}

/**
 * \brief called after the application CompareKey is called
 */
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> SecurityAccess::Impl::onCompareKeyOutputFutureReady( ara::core::Future<KeyCompareResultType> compareKeyOutputFuture )
{
   const ara::core::Result<KeyCompareResultType, ara::core::ErrorCode>   compareKeyOperationResult = compareKeyOutputFuture.GetResult();
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode responseCode;

   if( compareKeyOperationResult )
   {
      if( compareKeyOperationResult.Value() == KeyCompareResultType::kKeyValid )
      {
         responseCode = bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse;
      }
      else
      {
         responseCode = bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kInvalidKey;
      }
   }
   else
   {
      const core::ErrorCode error = compareKeyOperationResult.Error();

      if( error.Domain() == ara::diag::GetDiagUdsNrcDomain() )
      {
         responseCode = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( error.Value() );
      }
      else
      {
         responseCode = bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject;
      }
   }
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( responseCode );

   return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
}

} // namespace diag

} // namespace ara
