//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "GenericDataIdentifierImpl.h"
#include "ara/diag/diag_uds_nrc_error_domain.h"

#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

namespace ara {

namespace diag {

using bosch::vrte::dia::rb_diag_common::Logger;
using bosch::vrte::dia::rb_diag_udsservices::ServiceResponse;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode;

GenericDataIdentifier::Impl::Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, GenericDataIdentifier* interface_obj )
   : AraUdsServiceHandler{ ara_diag_instance_specifier },
     interfaceObj{ interface_obj },
     readDataByIdentifierSkeleton{ nullptr },
     writeDataByIdentifierSkeleton{ nullptr }
{
   // create generic data identifier service skeletons
   auto& skeleton_factory { AbstractUdsServiceSkeletonFactory::getConcreteFactory() };

   readDataByIdentifierSkeleton  = skeleton_factory.getSkeleton( ara_diag_instance_specifier, UdsServiceRequestType::ReadDataByIdentifier );
   writeDataByIdentifierSkeleton = skeleton_factory.getSkeleton( ara_diag_instance_specifier, UdsServiceRequestType::WriteDataByIdentifier );
}

void GenericDataIdentifier::Impl::implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler )
{
   readDataByIdentifierSkeleton->registerHandler( m_ara_diag_instance_specifier, f_handler );
   writeDataByIdentifierSkeleton->registerHandler( m_ara_diag_instance_specifier, f_handler );
}

void GenericDataIdentifier::Impl::implOffer()
{
   readDataByIdentifierSkeleton->offer();
   writeDataByIdentifierSkeleton->offer();
}

void GenericDataIdentifier::Impl::implStopOffer()
{
   readDataByIdentifierSkeleton->stopOffer();
   writeDataByIdentifierSkeleton->stopOffer();
}

// RULECHECKER_comment(1, 1, check_max_parameters, "refactored with WI #43213", true);
ara::core::Future<ServiceResponse> GenericDataIdentifier::Impl::implProcess(
   UdsServiceRequestType          f_requestType,
   ara::core::Span<const uint8_t> f_requestData,
   const ara::diag::MetaInfo&     f_metaInfo,
   ara::diag::CancellationHandler f_cancellationHandler )
{
   constexpr std::size_t DATA_IDENTIFIER_OFFSET_MSB { 1U };
   constexpr std::size_t DATA_IDENTIFIER_OFFSET_LSB { 2U };
   constexpr std::size_t DATA_IDENTIFIER_MSG_MIN_LENGTH { 3U }; // SID + DID_MSB + DID_LSB
   constexpr std::size_t DATA_IDENTIFIER_BYTE_SHIFT { 8U };

   if( DATA_IDENTIFIER_MSG_MIN_LENGTH > f_requestData.size() )
   {
      Logger::getLogger().LogError() << __func__ << ": request data size is too small.";

      auto serviceResponsePromise { ara::core::Promise<ServiceResponse, ara::core::ErrorCode>() };

      serviceResponsePromise.set_value( ServiceResponse( UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat ) );

      return serviceResponsePromise.get_future();
   }

   std::uint16_t dataIdentifier { static_cast<std::uint16_t>( f_requestData[DATA_IDENTIFIER_OFFSET_MSB] ) };

   dataIdentifier = static_cast<std::uint16_t>( static_cast<std::uint16_t>( dataIdentifier << DATA_IDENTIFIER_BYTE_SHIFT ) | static_cast<std::uint16_t>( f_requestData[DATA_IDENTIFIER_OFFSET_LSB] ) );

   if( UdsServiceRequestType::ReadDataByIdentifier == f_requestType )
   {
      auto readOperationOutputFuture { interfaceObj->Read( dataIdentifier, f_metaInfo, std::move( f_cancellationHandler ) ) };

      return readOperationOutputFuture.then( GenericDataIdentifier::Impl::onReadOperationOutputFutureReady );
   }

   if( UdsServiceRequestType::WriteDataByIdentifier == f_requestType )
   {
      constexpr std::size_t WDBI_MSG_MIN_LENGTH { 4U }; // SID + DID_MSB + DID_LSB + DATA_RECORD

      if( WDBI_MSG_MIN_LENGTH > f_requestData.size() )
      {
         Logger::getLogger().LogError() << __func__ << ": request data size for WDBI service is too small.";

         auto serviceResponsePromise { ara::core::Promise<ServiceResponse, ara::core::ErrorCode>() };

         serviceResponsePromise.set_value( ServiceResponse( UdsServiceNegativeResponseCode::kIncorrectMessageLengthOrInvalidFormat ) );

         return serviceResponsePromise.get_future();
      }

      // skip first bytes of request data including DID
      constexpr std::size_t               WDBI_MSG_DATA_OFFSET { 3U };
      ara::core::Span<const std::uint8_t> data { &f_requestData[WDBI_MSG_DATA_OFFSET], f_requestData.size() - WDBI_MSG_DATA_OFFSET };

      auto writeOperationOutputFuture { interfaceObj->Write( dataIdentifier, data, f_metaInfo, std::move( f_cancellationHandler ) ) };

      return writeOperationOutputFuture.then( GenericDataIdentifier::Impl::onWriteOperationOutputFutureReady );
   }

   Logger::getLogger().LogError() << "Error: request not supported";

   auto serviceResponsePromise { ara::core::Promise<ServiceResponse, ara::core::ErrorCode>() };

   serviceResponsePromise.set_value( ServiceResponse( UdsServiceNegativeResponseCode::kGeneralReject ) );

   return serviceResponsePromise.get_future();
}

/**
 * \brief called after the application ReadDataByIdentifier() is called
 */
ara::core::Result<ServiceResponse> GenericDataIdentifier::Impl::onReadOperationOutputFutureReady( ara::core::Future<GenericDataIdentifier::OperationOutput> readOperationOutputFuture )
{
   ara::core::Result<ara::diag::GenericDataIdentifier::OperationOutput, ara::core::ErrorCode> readOperationResult { readOperationOutputFuture.GetResult() };

   if( readOperationResult )
   {
      ServiceResponse serviceResponse { std::move( readOperationResult ).Value().responseData };

      return ara::core::Result<ServiceResponse>::FromValue( std::move( serviceResponse ) );
   }

   const core::ErrorCode          error { readOperationResult.Error() };
   UdsServiceNegativeResponseCode responseCode;

   if( error.Domain() == ara::diag::GetDiagUdsNrcDomain() )
   {
      responseCode = static_cast<UdsServiceNegativeResponseCode>( error.Value() );
   }
   else
   {
      /*how to log error message ?*/
      responseCode = UdsServiceNegativeResponseCode::kGeneralReject;
   }
   ServiceResponse serviceResponse { responseCode };

   return ara::core::Result<ServiceResponse>::FromValue( std::move( serviceResponse ) );
}

ara::core::Result<ServiceResponse> GenericDataIdentifier::Impl::onWriteOperationOutputFutureReady( ara::core::Future<void> writeOperationOutputFuture )
{
   const ara::core::Result<void, ara::core::ErrorCode> writeOperationResult { writeOperationOutputFuture.GetResult() };
   UdsServiceNegativeResponseCode                      responseCode;

   if( writeOperationResult )
   {
      responseCode = UdsServiceNegativeResponseCode::kPositiveResponse;
   }
   else
   {
      const core::ErrorCode error { writeOperationResult.Error() };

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
