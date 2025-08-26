//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#include "GenericDataIdentifierImpl.h"

#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

#include "ara/diag/diag_uds_nrc_error_domain.h"

#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace ara {

namespace diag {

static constexpr std::size_t WDBI_MSG_DATA_OFFSET       = 3U;
static constexpr std::size_t DATA_IDENTIFIER_OFFSET_MSB = 1U;
static constexpr std::size_t DATA_IDENTIFIER_OFFSET_LSB = 2U;
static constexpr std::size_t BYTE_SHIFT                 = 8U;

GenericDataIdentifier::Impl::Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier, GenericDataIdentifier* interface_obj )
   : AraUdsServiceHandler{ ara_diag_instance_specifier },
     interfaceObj( interface_obj ),
     readDataByIdentifierSkeleton{ nullptr },
     writeDataByIdentifierSkeleton{ nullptr }
{
   // create generic data identifier service skeletons
   auto& skeleton_factory = AbstractUdsServiceSkeletonFactory::getConcreteFactory();

   readDataByIdentifierSkeleton  = skeleton_factory.getSkeleton( ara_diag_instance_specifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier );
   writeDataByIdentifierSkeleton = skeleton_factory.getSkeleton( ara_diag_instance_specifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier );
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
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

// TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
// RULECHECKER_comment(6, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(1, 1, check_max_parameters, "refactored with WI #43213", true);
ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericDataIdentifier::Impl::implProcess(
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType,
   ara::core::Span<const uint8_t>                               f_requestData,
   const ara::diag::MetaInfo&                                   f_metaInfo,
   ara::diag::CancellationHandler                               f_cancellationHandler )
{
   std::uint16_t dataIdentifier = static_cast<std::uint16_t>( f_requestData[DATA_IDENTIFIER_OFFSET_MSB] );

   dataIdentifier = static_cast<std::uint16_t>( static_cast<std::uint16_t>( dataIdentifier << BYTE_SHIFT ) | static_cast<std::uint16_t>( f_requestData[DATA_IDENTIFIER_OFFSET_LSB] ) );

   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier == f_requestType )
   {
      auto readOperationOutputFuture = interfaceObj->Read( dataIdentifier, f_metaInfo, std::move( f_cancellationHandler ) );

      return readOperationOutputFuture.then( GenericDataIdentifier::Impl::onReadOperationOutputFutureReady );
   }

   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier == f_requestType )
   {
      // skip first bytes of request data including DID
      ara::core::Span<const std::uint8_t> data( &f_requestData[WDBI_MSG_DATA_OFFSET], f_requestData.size() - WDBI_MSG_DATA_OFFSET );
      auto                                writeOperationOutputFuture = interfaceObj->Write( dataIdentifier, data, f_metaInfo, std::move( f_cancellationHandler ) );

      return writeOperationOutputFuture.then( GenericDataIdentifier::Impl::onWriteOperationOutputFutureReady );
   }

   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Error: request not supported";
   auto serviceResponsePromise = ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode>();

   serviceResponsePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );

   return serviceResponsePromise.get_future();
}

/**
 * \brief called after the application ReadDataByIdentifier() is called
 */
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericDataIdentifier::Impl::onReadOperationOutputFutureReady( ara::core::Future<GenericDataIdentifier::OperationOutput> readOperationOutputFuture )
{
   ara::core::Result<ara::diag::GenericDataIdentifier::OperationOutput, ara::core::ErrorCode> readOperationResult = readOperationOutputFuture.GetResult();

   if( readOperationResult )
   {
      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( std::move( readOperationResult ).Value().responseData );

      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
   }

   const core::ErrorCode                                                 error = readOperationResult.Error();
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode responseCode;

   if( error.Domain() == ara::diag::GetDiagUdsNrcDomain() )
   {
      responseCode = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( error.Value() );
   }
   else
   {
      /*how to log error message ?*/
      responseCode = bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject;
   }
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( responseCode );

   return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericDataIdentifier::Impl::onWriteOperationOutputFutureReady( ara::core::Future<void> writeOperationOutputFuture )
{
   const ara::core::Result<void, ara::core::ErrorCode>                   writeOperationResult = writeOperationOutputFuture.GetResult();
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode responseCode;

   if( writeOperationResult )
   {
      responseCode = bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse;
   }
   else
   {
      const core::ErrorCode error = writeOperationResult.Error();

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
