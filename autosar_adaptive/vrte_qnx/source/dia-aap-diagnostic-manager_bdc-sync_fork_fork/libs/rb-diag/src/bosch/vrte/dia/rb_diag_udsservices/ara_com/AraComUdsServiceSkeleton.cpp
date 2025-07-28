//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "AraComUdsServiceSkeleton.h"

#include <ara/com/types.h>
#include <ara/core/promise.h>
#include <ara/core/span.h>
#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace {

static constexpr unsigned long OFFER_INCREMENT_STEP { 1U };
static constexpr unsigned long OFFERED_ONCE { 1U };

}

AraComUdsServiceSkeleton::AraComUdsServiceSkeleton( const ara::core::InstanceSpecifier& f_instanceSpecifier, const ara::diag::internal::PrivateApi& )
   :   ServiceHandlerSkeleton( f_instanceSpecifier ),
       IUdsServiceSkeleton{},
       m_handlers{},
       m_offerCount{ 0U }
{
}

// RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A8-4-11", "PWI #51869" )
void AraComUdsServiceSkeleton::registerHandler( const ara::core::InstanceSpecifier&                                        ara_diag_instance_specifier,
                                                std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> handler )
{
   auto result { m_handlers.emplace( ara_diag_instance_specifier, handler ) };

   if( !result.second )
   {
      // a handler has been registered already
      auto registered_service_handler { result.first->second.lock() };

      if( !registered_service_handler )
      {
         // registered_service_handler not assigned or expired
         // use provided new handler
         m_handlers[ara_diag_instance_specifier] = handler;
      }
      else if( registered_service_handler.get() != handler.get() )
      {
         // the previously registered handler differs from the current one
         {
            bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Error: the previously registered handler differs from the current one";
         }
      }
      else
      {
         // to resolve SCA issue
      }
   }
}

void AraComUdsServiceSkeleton::offer()
{
   auto count { m_offerCount.fetch_add( OFFER_INCREMENT_STEP ) };

   if( OFFERED_ONCE > count )
   {
      auto result { OfferService() };

      if( !result.HasValue() )
      {
         bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "AraComUdsServiceSkeleton::offer failed!";
      }
   }
}

void AraComUdsServiceSkeleton::stopOffer()
{
   auto count { m_offerCount.fetch_sub( OFFER_INCREMENT_STEP ) };

   if( OFFERED_ONCE == count )
   {
      StopOfferService();
   }
}

std::shared_ptr<bosch::vrte::dia::rb_diag_udsservices::IUdsServiceHandler> AraComUdsServiceSkeleton::lookupHandler( const ara::core::InstanceSpecifier& ara_diag_instance_specifier )
{
   auto it { m_handlers.find( ara_diag_instance_specifier ) };

   if( it != m_handlers.end() )
   {
      return it->second.lock();
   }
   else
   {
      return nullptr;
   }
}

// RULECHECKER_comment(4, 1, check_expensive_to_copy_in_parameter, "because of COM-API", true);
// RULECHECKER_comment(7, 1, check_parameter_name_match, "see PWI #27098", false);
// RULECHECKER_comment(1, 1, check_max_parameters, "refactored with WI #43213", true);
ara::core::Future<servicehandler::Outputprocess> AraComUdsServiceSkeleton::process(
   const servicehandler::ByteVectorType        ara_diag_instance_specifier,
   uint32_t                                    request_id,
   const servicehandler::UdsServiceRequestType f_requestType,
   const servicehandler::ByteVectorType        f_requestData,
   const servicehandler::MetaInfoType          f_metaInfo )
{
   constexpr uint32_t startRequestId { 0U };

   if( startRequestId == request_id )
   {
      // If the daemon has been restarted, the ongoing requests (if any) should be cancelled.
      initRequestIds();
      request_id++;
   }

   ara::core::String instance_specifier { ara_diag_instance_specifier.begin(), ara_diag_instance_specifier.end() };

   COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A18-5-8", "PWI #51870" )
   auto handler { lookupHandler( ara::core::InstanceSpecifier( instance_specifier ) ) };

   if( !handler )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Instance not yet offered or instance specifier incorrect:: " << instance_specifier;

      servicehandler::Outputprocess outputProcess {};
      outputProcess.response_code = servicehandler::UDSNegativeResponseCode::kGeneralReject;
      ara::core::Promise<servicehandler::Outputprocess> promise {};
      promise.set_value( outputProcess );

      return promise.get_future();
   }

   ara::core::Span<const uint8_t> requestData { f_requestData.data(), f_requestData.size() };

   auto serviceResponseFuture { handler->process( request_id, static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType>( f_requestType ), requestData, ara::diag::MetaInfo{ f_metaInfo } ) };

   return serviceResponseFuture.then( AraComUdsServiceSkeleton::onServiceResponseFutureReady );
}

void AraComUdsServiceSkeleton::initRequestIds()
{
   for(auto const& element : m_handlers)
   {
      COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A18-5-8", "PWI #51870" )
      auto handler { element.second.lock() };

      if( handler != nullptr )
      {
         handler->initRequestId();
      }
   }
}

// RULECHECKER_comment(3, 1, check_expensive_to_copy_in_parameter, "because of COM-API", true);
// RULECHECKER_comment(4, 1, check_parameter_name_match, "see PWI #27098", false);
void AraComUdsServiceSkeleton::cancel(
   const servicehandler::ByteVectorType ara_diag_instance_specifier,
   const uint32_t                       request_id )
{
   ara::core::String instance_specifier { ara_diag_instance_specifier.begin(), ara_diag_instance_specifier.end() };

   COVERITY_FALSE_POSITIVE( "AUTOSAR C++14 A18-5-8", "PWI #51870" )
   auto handler { lookupHandler( ara::core::InstanceSpecifier( instance_specifier ) ) };

   if( handler )
   {
      handler->cancel( request_id );
   }
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<servicehandler::Outputprocess> AraComUdsServiceSkeleton::onServiceResponseFutureReady( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> serviceResponseFuture )
{
   bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse { serviceResponseFuture.get() };
   servicehandler::Outputprocess                          outputProcess {};

   outputProcess.response_code = static_cast<servicehandler::UDSNegativeResponseCode>( serviceResponse.getResponseCode() );
   outputProcess.response_data = std::move( serviceResponse.getResponseData() );

   return ara::core::Result<servicehandler::Outputprocess>::FromValue( std::move( outputProcess ) );
}

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch
