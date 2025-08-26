//! @copyright 2024 ETAS GmbH. All rights reserved.

#include <ara/core/promise.h>
#include "EcuResetRequest.h"
#include "VrteInternalNrcMapping.hpp"
#include <ara/core/instance_specifier.h>
#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>
#include <dia/vrte/rbdiag/diagnosticservices/MetaInfoUtil.h>
#include <dia/vrte/rbdiag/diagnosticservices/UdsServiceRequest.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

using bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UdsServiceRequestType;
using bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode;
using bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::proxy::EcuResetHandlerProxy;
using bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactory;

EcuResetRequest::EcuResetRequest( const std::string& f_resetName, dia::ecureset::ResetType f_resetType )
   : dia::ecureset::EcuResetStrategyImmediate( f_resetName, f_resetType ),
     m_processProxy( CAraComProxyFactory::getSingleProxyHandle( ara::core::InstanceSpecifier( "rb_dm/rb_dm_RootSwComponent/dia_vrteplugin_rbdiag_udsservices/rEcuResetHandler__" + f_resetName ) ) )
{
}

EcuResetRequest::~EcuResetRequest() = default;


dia::tDiaResult EcuResetRequest::activate()
{
   DIA_TR_SCOPE();
   dia::ecureset::EcuResetManager* ecuResetManager = dia::ecureset::getInstanceOfEcuResetManager();

   return ecuResetManager->addEcuResetStrategy( shared_from_this() );
}

dia::tDiaResult EcuResetRequest::deactivate()
{
   return dia::DIA_SUCCESS;
}

std::uint32_t EcuResetRequest::getRequestId()
{
   std::uint32_t base_id = m_requestId.load();
   std::uint32_t request_id;

   // increment m_requestId atomically (without using 0)
   NONCOVERED_BRANCH( UT cannot cover true state because it depends on a race condition )

   do
   {
      request_id = ( UINT32_MAX == base_id ) ? 1U : ( base_id + 1U );
   } while( !m_requestId.compare_exchange_weak( base_id, request_id ) );

   // for first request to app set request_id to 0 to tell app to reinitialize
   // needed if rb-dm is restarted but not the app
   if( base_id == 0U )
   {
      request_id = 0U;
   }

   return request_id;
}

void EcuResetRequest::vFsmPreProcessReset( void* )
{
   DIA_TR_SCOPE();

   std::array<std::uint8_t, 1>                              requestData { getResetType() };
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest, ara::core::Span<const std::uint8_t>( requestData ), m_message_sp );

   auto metaInfo { dia::vrte::rbdiag::diagnosticservices::MetaInfoUtil::createMetaInfoFromMessage( udsServiceRequest.getMessage() ) };

   auto proxyFuture { m_processProxy.processReset( getRequestId(), UdsServiceRequestType::EcuResetRequest, getResetType(), std::move( metaInfo ) ) };

   proxyFuture.then( [this](auto f_proxyFuture)
               {
                  this->onProxyFuturePreProcessReset( std::forward<decltype( f_proxyFuture )>( f_proxyFuture ) );
               } );
}

void EcuResetRequest::vFsmProcessReset( void* )
{
   DIA_TR_SCOPE();

   std::array<std::uint8_t, 1>                              requestData { getResetType() };
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset, ara::core::Span<const std::uint8_t>( requestData ), m_message_sp );

   auto metaInfo { dia::vrte::rbdiag::diagnosticservices::MetaInfoUtil::createMetaInfoFromMessage( udsServiceRequest.getMessage() ) };

   auto proxyFuture { m_processProxy.processReset( getRequestId(), UdsServiceRequestType::ExecuteReset, getResetType(), std::move( metaInfo ) ) };

   proxyFuture.then( [this](auto f_proxyFuture)
               {
                  this->onProxyFutureProcessReset( std::forward<decltype( f_proxyFuture )>( f_proxyFuture ) );
               } );
}

void EcuResetRequest::vFsmCancelProcessing( void* )
{
   DIA_TR_SCOPE();
   m_processProxy.cancelReset( m_requestId );
   acceptEvent( dia::ecureset::dia_EcuResetImmediateFSM::evProcessingCanceled, nullptr, DIA_E_NO_ERROR );
}

tDiaResult EcuResetRequest::getErrorCode( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset, ara::core::ErrorCode> f_proxyFuture )
{
   auto       outputProcessResult { f_proxyFuture.GetResult() };
   tDiaResult errorCode { DIA_E_NO_ERROR };

   if( !outputProcessResult.HasValue() )
   {
      errorCode = VrteNrcInternalMapping::getInternalNrc( UdsServiceNegativeResponseCode::kGeneralReject );
   }
   else
   {
      auto outputProcess { std::move( outputProcessResult ).Value() };

      if( bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::UDSNegativeResponseCode::kPositiveResponse != outputProcess.response_code )
      {
         errorCode = VrteNrcInternalMapping::getInternalNrc( static_cast<UdsServiceNegativeResponseCode>( outputProcess.response_code ) );
      }
   }

   return errorCode;
}

void EcuResetRequest::onProxyFuturePreProcessReset( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset, ara::core::ErrorCode> f_proxyFuture )
{
   DIA_TR_SCOPE();

   auto errorCode { getErrorCode( std::move( f_proxyFuture ) ) };

   acceptEvent( ( DIA_E_NO_ERROR == errorCode )?
                dia::ecureset::dia_EcuResetImmediateFSM::evPreProcessingDone:
                dia::ecureset::dia_EcuResetImmediateFSM::evPreProcessingFailed,
                nullptr, errorCode );
}

void EcuResetRequest::onProxyFutureProcessReset( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::servicehandler::OutputprocessReset, ara::core::ErrorCode> f_proxyFuture )
{
   DIA_TR_SCOPE();

   auto errorCode { getErrorCode( std::move( f_proxyFuture ) ) };

   acceptEvent( ( DIA_E_NO_ERROR == errorCode )?
                dia::ecureset::dia_EcuResetImmediateFSM::evProcessingDone:
                dia::ecureset::dia_EcuResetImmediateFSM::evProcessingFailed,
                nullptr, errorCode );
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
