//! @copyright 2020-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "AraComUdsServiceHandlerWrapper.h"
#include <ara/core/instance_specifier.h>
#include <dia_MicroCore.h>
#include <dia_core.h>
#include <string>
#include <sstream>
#include <iomanip>
#include <ara/core/promise.h>
#include "MetaInfoUtil.h"

namespace dia {

namespace vrte {

namespace rbdiag {

namespace diagnosticservices {

namespace {

using bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode;
using bosch::vrte::dia::rb_diag_udsservices::ServiceResponse;
using bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::ServiceHandlerProxy;

}

AraComUdsServiceHandlerWrapper::AraComUdsServiceHandlerWrapper( ara::core::String process_short_name )
   : IUdsServiceHandlerWrapper(),
     m_processIdentifier( process_short_name )
{
}

AraComUdsServiceHandlerWrapper::~AraComUdsServiceHandlerWrapper() = default;


void AraComUdsServiceHandlerWrapper::subscribeService()
{
   DIA_TR_SCOPE();

   if( m_serviceHandlerProxy )
   {
      DIA_TR_DBG( "m_serviceHandlerProxy already valid" );

      return;
   }
   auto handles_result { bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::ServiceHandlerProxy::FindService( ara::core::InstanceSpecifier( "rb_dm/rb_dm_RootSwComponent/dia_vrteplugin_rbdiag_udsservices/rServiceHandler__" + m_processIdentifier ) ) };

   if( handles_result.HasValue() == false )
   {
      DIA_TR_ERR( "handles_result has no value!" );

      return;
   }
   auto handles = handles_result.Value();

   if( handles.empty() )
   {
      DIA_TR_ERR( "Find service yielded an empty list" );

      return;
   }

   auto handle = handles.front();

   m_serviceHandlerProxy = std::make_shared<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::ServiceHandlerProxy>( handle );
}

ara::core::Future<ServiceResponse> AraComUdsServiceHandlerWrapper::process(
   ara::core::String  ara_diag_instance_specifier,
   UdsServiceRequest& udsServiceRequest )
{
   DIA_TR_SCOPE();

   subscribeService();

   if( !m_serviceHandlerProxy )
   {
      ara::core::Promise<ServiceResponse> promise {};
      promise.set_value( ServiceResponse{ UdsServiceNegativeResponseCode::kGeneralReject } );

      return promise.get_future();
   }

   std::vector<std::uint8_t> requestData( udsServiceRequest.getData().begin(), udsServiceRequest.getData().end() );

   const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ByteVectorType instance_specifier(
      ara_diag_instance_specifier.begin(), ara_diag_instance_specifier.end() );

   std::uint32_t base_id = m_requestId.load();
   std::uint32_t request_id;

   // increment m_requestId atomically (without using 0)
   NONCOVERED_BRANCH( UT cannot cover true state because it depends on a race condition )

   do
   {
      if( UINT32_MAX == base_id )
      {
         request_id = 1U;
      }
      else
      {
         request_id = base_id + 1U;
      }
   } while( !m_requestId.compare_exchange_weak( base_id, request_id ) );

   // for first request to app set request_id to 0 to tell app to reinitialize
   // needed if rb-dm is restarted but not the app
   if( base_id == 0U )
   {
      request_id = 0U;
   }

   // obtain the MetaInfo
   auto metaInfo = MetaInfoUtil::createMetaInfoFromMessage( udsServiceRequest.getMessage() );

   bool                                                                       isFirstRequest {};
   ara::core::Promise<bosch::vrte::dia::rb_diag_udsservices::ServiceResponse> responsePromise {};
   auto                                                                       responseFuture = responsePromise.get_future();

   {
      std::lock_guard<std::mutex> lockProcessing { m_processingMutex };

      isFirstRequest = m_processingQueue.empty();

      m_processingQueue.emplace( ProcessingRequest{
                     std::move( instance_specifier ),
                     request_id,
                     static_cast<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType>( udsServiceRequest.getType() ),
                     std::move( requestData ),
                     std::move( metaInfo ),
                     std::move( responsePromise )
                  } );
   }

   if( isFirstRequest )
   {
      processNextRequest();
   }

   return responseFuture;
}

// This function is only ever called once at the same time
void AraComUdsServiceHandlerWrapper::processNextRequest()
{
   DIA_TR_SCOPE();

   if( m_processingQueue.empty() )
   {
      DIA_TR_ERR( "m_processingQueue is empty!" );

      return;
   }

   auto& processingRequest = m_processingQueue.front();

   std::uint32_t requestId { processingRequest.m_requestId };

   DIA_TR_DBG( "Calling serviceHandlerProxy.process(%u, ...)", requestId );

   auto proxyFuture = m_serviceHandlerProxy->process(
      std::move( processingRequest.m_instanceSpecifier ),
      requestId,
      processingRequest.m_requestType,
      std::move( processingRequest.m_requestData ),
      std::move( processingRequest.m_metaInfo ) );

   DIA_TR_DBG( "Returned from serviceHandlerProxy.process(%u, ...)", requestId );

   auto responseFuture = proxyFuture.then(
      std::bind( &AraComUdsServiceHandlerWrapper::onProxyFutureReady, this, std::placeholders::_1 ) );

   // Static variable to extend lifetime to the next call of this function.
   static ara::core::Future<void> responseFinished {};

   responseFinished = responseFuture.then( [this](auto responseFuture)
               {
                  DIA_TR_SCOPE();

                  bool isLastRequest{};
                  {
                     std::lock_guard<std::mutex> lockProcessing { m_processingMutex };

                     if( m_processingQueue.empty() )
                     {
                        DIA_TR_DBG( "Request was already cancelled and m_processingQueue is now empty" );

                        return;
                     }

                     auto& processingRequest = m_processingQueue.front();

                     processingRequest.m_responsePromise.SetResult( responseFuture.GetResult() );

                     m_processingQueue.pop();

                     isLastRequest = m_processingQueue.empty();
                  }

                  if( !isLastRequest )
                  {
                     dia::ukernel::MicroCore* pCore = dia::ukernel::getInstanceOfMicroCore();

                     if( nullptr == pCore )
                     {
                        DIA_TR_WRN( "pCore is a nullptr." );

                        // TODO Abort here
                        return;
                     }

                     auto processEvent = [this]()
                                         {
                                            processNextRequest();
                                         };
                     auto event = std::make_shared<dia::ukernel::Event>( std::string( "AraComUdsServiceHandlerWrapper::processNextRequest()" ), processEvent );
                     (void) pCore->postEvent( event );
                  }
               } );
}

ara::core::Result<ServiceResponse> AraComUdsServiceHandlerWrapper::onProxyFutureReady(
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> proxyFuture )
{
   DIA_TR_SCOPE();

   auto outputProcessResult = proxyFuture.GetResult();

   if( !outputProcessResult.HasValue() )
   {
      DIA_TR_WRN( "outputProcessResult has error: %s", ara::core::String{ outputProcessResult.Error().Message() }.c_str() );

      return ServiceResponse { UdsServiceNegativeResponseCode::kGeneralReject };
   }

   auto outputProcess = std::move( outputProcessResult ).Value();

   if( outputProcess.response_code != UDSNegativeResponseCode::kPositiveResponse )
   {
      return ServiceResponse( static_cast<UdsServiceNegativeResponseCode>( outputProcess.response_code ) );
   }

   return ServiceResponse { std::move( outputProcess.response_data ) };
}

void AraComUdsServiceHandlerWrapper::process(
   IUdsServiceListener* listener,
   ara::core::String    ara_diag_instance_specifier,
   UdsServiceRequest&   udsServiceRequest )
{
   DIA_TR_SCOPE();

   // Clean up future
   m_future_onProxyFutureReady = {};

   ara::core::Promise<void> cancel_continuation {};
   auto                     cancel_future = cancel_continuation.get_future();

   m_promise_cancelContinuation = std::move( cancel_continuation );

   m_future_onProxyFutureReady = process( ara_diag_instance_specifier, udsServiceRequest )
                                 .then(
      [this, listener, cancelFuture = std::move( cancel_future )](auto response_future)
               {
                  DIA_TR_SCOPE();

                  if( !cancelFuture.is_ready() )
                  {
                     auto response = response_future.get();

                     if( listener != nullptr )
                     {
                        listener->onServiceResponse( std::move( response ) );
                     }
                     else if( response.getResponseCode() != UdsServiceNegativeResponseCode::kPositiveResponse )
                     {
                        DIA_TR_INF( "Negative response received response_code=0x%0x", static_cast<uint8_t>( response.getResponseCode() ) );
                     }
                  }
                  else
                  {
                     DIA_TR_INF( "process was already canceled" );
                  }
               } );
}

void AraComUdsServiceHandlerWrapper::cancel( ara::core::String ara_diag_instance_specifier )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "ara_diag_instance_specifier=%s", ara_diag_instance_specifier.c_str() );

   auto requestId = m_requestId.load();

   m_future_onProxyFutureReady = ara::core::Future<void>();
   // Move out of the member variable to set it to a default constructed state
   std::move( m_promise_cancelContinuation ).set_value();
   subscribeService();

   if( m_serviceHandlerProxy )
   {
      DIA_TR_INF( "call m_serviceHandlerProxy->cancel()" );
      const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ByteVectorType instance_specifier( ara_diag_instance_specifier.begin(), ara_diag_instance_specifier.end() );
      m_serviceHandlerProxy->cancel(
         instance_specifier,
         requestId );
   }
   else
   {
      DIA_TR_WRN( "m_serviceHandlerProxy is invalid" );
   }
}

} // namespace diagnosticservices

} // namespace rbdiag

} // namespace vrte

} // namespace dia
