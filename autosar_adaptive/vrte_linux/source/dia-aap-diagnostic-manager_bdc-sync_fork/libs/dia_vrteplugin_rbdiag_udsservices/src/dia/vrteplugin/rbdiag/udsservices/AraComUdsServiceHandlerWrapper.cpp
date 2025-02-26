//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#include "AraComUdsServiceHandlerWrapper.h"
#include <bosch/vrte/dia/rb_diag_common/StringHasher.h>
#include <dia_core.h>
#include <string>
#include <sstream>
#include <iomanip>
using bosch::vrte::dia::rb_diag_common::StringHasher;

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

AraComUdsServiceHandlerWrapper::AraComUdsServiceHandlerWrapper( ara::core::String process_short_name )
   : IUdsServiceHandlerWrapper(),
     processIdentifier( process_short_name )
{
}

AraComUdsServiceHandlerWrapper::~AraComUdsServiceHandlerWrapper()
{
}

void AraComUdsServiceHandlerWrapper::subscribeService()
{
   DIA_TR_SCOPE();

   if( serviceHandlerProxy )
   {
      DIA_TR_INF( "AraComUdsServiceHandlerWrapper::SubscribeService::serviceHandlerProxy already valid" );

      return;
   }
   auto handles_result = bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::ServiceHandlerProxy::FindService( ara::com::InstanceIdentifier( StringHasher::hash( processIdentifier ) ) );

   if( handles_result.HasValue() == false )
   {
      DIA_TR_ERR( "AraComUdsServiceHandlerWrapper::SubscribeService::handles_result has no value!" );

      return;
   }
   auto handles = handles_result.Value();

   if( 0 != handles.size() )
   {
      auto handle = handles.front();
      serviceHandlerProxy = std::make_shared<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::ServiceHandlerProxy>( handle );
   }
   else
   {
      DIA_TR_ERR( "AraComUdsServiceHandlerWrapper::SubscribeService::Find service yielded an empty list" );
   }
}

void AraComUdsServiceHandlerWrapper::process(
   IUdsServiceListener* listener,
   ara::core::String    ara_diag_instance_specifier,
   UdsServiceRequest&   udsServiceRequest )
{
   DIA_TR_SCOPE();

   subscribeService();

   if( serviceHandlerProxy )
   {
      std::vector<std::uint8_t> requestData { udsServiceRequest.getData().begin(), udsServiceRequest.getData().end() };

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

      // obtain the MetaInfo
      auto metaInfo = createMetaInfoFromMessage( udsServiceRequest.getMessage() );

      auto proxyFuture = serviceHandlerProxy->process(
         instance_specifier,
         request_id,
         static_cast<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType>( udsServiceRequest.getType() ),
         std::move( requestData ),
         metaInfo );
      ara::core::Promise<void> cancel_continuation;
      m_promise_cancelContinuation = std::move( cancel_continuation );
      auto cancel_future = m_promise_cancelContinuation.get_future();
      m_future_onProxyFutureReady = proxyFuture.then(
         std::bind( &AraComUdsServiceHandlerWrapper::onProxyFutureReady, this, listener, std::move( cancel_future ), std::placeholders::_1 ) );
   }
   else
   {
      if( nullptr != listener )
      {
         bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject );
         listener->onServiceResponse( serviceResponse );
      }
      else
      {
         DIA_TR_WRN( "serviceHandlerProxy is invalid" );
      }
   }
}

void AraComUdsServiceHandlerWrapper::onProxyFutureReady(
   IUdsServiceListener*                                                                             listener,
   ara::core::Future<void>&                                                                         cancel_future,
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::Outputprocess> proxyFuture )
{
   DIA_TR_SCOPE();

   if( cancel_future.is_ready() )
   {
      DIA_TR_INF( "process was already canceled" );

      return;
   }

   auto outputProcess = proxyFuture.get();

   if( nullptr != listener )
   {
      auto respCode = static_cast<bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode>( outputProcess.response_code );

      if( respCode == bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse )
      {
         bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( std::move( outputProcess.response_data ) );
         listener->onServiceResponse( serviceResponse );
      }
      else
      {
         bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse( respCode );
         listener->onServiceResponse( serviceResponse );
      }
   }
   else if( bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode::kPositiveResponse != outputProcess.response_code )
   {
      DIA_TR_INF( "Negative response received response_code=0x%0x", static_cast<uint8_t>( outputProcess.response_code ) );
   }
}

void AraComUdsServiceHandlerWrapper::cancel( ara::core::String ara_diag_instance_specifier )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "ara_diag_instance_specifier=%s", ara_diag_instance_specifier.c_str() );

   m_promise_cancelContinuation.set_value();

   m_future_onProxyFutureReady  = ara::core::Future<void>();
   m_promise_cancelContinuation = ara::core::Promise<void>();

   subscribeService();

   if( serviceHandlerProxy )
   {
      DIA_TR_INF( "call serviceHandlerProxy->cancel()" );
      const bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::ByteVectorType instance_specifier( ara_diag_instance_specifier.begin(), ara_diag_instance_specifier.end() );
      serviceHandlerProxy->cancel(
         instance_specifier,
         m_requestId.load() );
   }
   else
   {
      DIA_TR_WRN( "serviceHandlerProxy is invalid" );
   }
}

bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType AraComUdsServiceHandlerWrapper::createMetaInfoFromMessage( std::shared_ptr<dia::ukernel::Message> f_message )
{
   DIA_TR_SCOPE();

   if( nullptr == f_message )
   {
      DIA_TR_INF( "AraComUdsServiceHandlerWrapper::createMetaInfoFromMessage: invalid message" );

      return bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType { '0', '0', '0', '0' };
   }

   uint64_t testerAddress;

   if( DIA_SUCCESS != f_message->getPropertyUInt64( "TesterAddress", testerAddress ) )
   {
      DIA_TR_ERR( "AraComUdsServiceHandlerWrapper::createMetaInfoFromMessage: TesterAddress retrieval failed" );

      return bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType { '0', '0', '0', '0' };
   }

   std::stringstream                                                            byteStream;
   char                                                                         byteChar = '0';
   auto                                                                         index    = 0;
   bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::MetaInfoType metaInfo;

   byteStream << std::setw( 4 ) << std::setfill( '0' ) << std::hex << std::uppercase << static_cast<uint16_t>( testerAddress );

   while( byteStream.get( byteChar ) )
   {
      metaInfo.m_SA[index] = byteChar;
      index++;
   }

   return metaInfo;
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
