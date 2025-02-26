//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ara/diag/diag_uds_nrc_error_domain.h"
#include "GenericDataElementImpl.h"
#include <ara/core/promise.h>
#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_udsservices/UdsServiceRequestType.h>

namespace bosch {

namespace vrte {

namespace dia {

GenericDataElement::Impl::Impl( const ara::core::InstanceSpecifier& ara_diag_instance_specifier,
                                GenericDataElement*                 interface_obj )
   : AraUdsServiceHandler( ara_diag_instance_specifier ),
     interfaceObj( interface_obj ),
     readDataElementSkeleton{}
{
   // create generic data identifier service skeletons
   auto& skeleton_factory { AbstractUdsServiceSkeletonFactory::getConcreteFactory() };

   readDataElementSkeleton = skeleton_factory.getSkeleton( ara_diag_instance_specifier,
                                                           bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement );
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
void GenericDataElement::Impl::implRegisterHandler( std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> f_handler )
{
   readDataElementSkeleton->registerHandler( m_ara_diag_instance_specifier, f_handler );
}

void GenericDataElement::Impl::implOffer()
{
   readDataElementSkeleton->offer();
}

void GenericDataElement::Impl::implStopOffer()
{
   readDataElementSkeleton->stopOffer();
}

// RULECHECKER_comment(6, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(1, 1, check_max_parameters, "refactored with WI #43213", true);
ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericDataElement::Impl::implProcess(
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType f_requestType,
   ara::core::Span<const uint8_t>                               f_requestData,
   const ara::diag::MetaInfo&                                   f_metaInfo,
   ara::diag::CancellationHandler                               f_cancellationHandler )
{
   (void) f_requestData;

   if( f_requestType == bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement )
   {
      auto readOperationOutputFuture { interfaceObj->ReadGenericDataElement( f_metaInfo, std::move( f_cancellationHandler ) ) };

      return readOperationOutputFuture.then( GenericDataElement::Impl::onReadOperationOutputFutureReady );
   }
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Error: request not supported";

   auto serviceResponsePromise { ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse, ara::core::ErrorCode>() };

   serviceResponsePromise.set_value( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );

   return serviceResponsePromise.get_future();
}

///
// \brief called after the application ReadGenericDataElement() is called
//
// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> GenericDataElement::Impl::onReadOperationOutputFutureReady( ara::core::Future<GenericDataElement::OperationOutput> readOperationOutputFuture )
{
   ara::core::Result<bosch::vrte::dia::GenericDataElement::OperationOutput, ara::core::ErrorCode> readOperationResult { readOperationOutputFuture.GetResult() };

   if( readOperationResult )
   {
      bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse { std::move( readOperationResult ).Value().responseData };

      return ara::core::Result<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse>::FromValue( std::move( serviceResponse ) );
   }

   const ara::core::ErrorCode                                            error { readOperationResult.Error() };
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

} // namespace dia

} // namespace vrte

} // namespace bosch
