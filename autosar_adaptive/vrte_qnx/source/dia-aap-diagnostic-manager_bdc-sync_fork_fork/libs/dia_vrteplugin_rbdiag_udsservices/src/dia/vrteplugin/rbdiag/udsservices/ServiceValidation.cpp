//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "VrteInternalNrcMapping.hpp"
#include <dia_InterfaceManager.h>
#include "ServiceValidation.h"
#include <dia_EngineUds.h>
#include "dia_EngineManager.h"

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

ServiceValidation::ServiceValidation(
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> process_proxy,
   ara::core::String                                                                 ara_diag_instance_specifier )
   : IUdsServiceListener(),
     m_processProxy( std::move( process_proxy ) ),
     m_araDiagInstanceSpecifier( std::move( ara_diag_instance_specifier ) )
{
}

ServiceValidation::~ServiceValidation()
{
}

tDiaResult ServiceValidation::validatePermissionCheck( engine::MessageBuffer const& f_MsgBuffer )
{
   DIA_TR_SCOPE();

   if( nullptr == m_processProxy )
   {
      DIA_TR_ERR( "m_processProxy is null." );

      return dia::DIA_FAILED;
   }

   uint8_t const*                                           pRequestData = f_MsgBuffer.u8GetBuffer();
   uint32_t const                                           length       = f_MsgBuffer.u32GetDataLength();
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Validate, ara::core::Span<const uint8_t>( pRequestData, length ), f_MsgBuffer.getMessage() );

   m_processProxy->process( this, m_araDiagInstanceSpecifier, udsServiceRequest );

   return dia::DIA_SUCCESS;
}

tDiaResult ServiceValidation::confirmPermissionCheck( uint8_t const f_ConfirmationStatusType, const std::shared_ptr<ukernel::Message>& f_message_sp )
{
   DIA_TR_SCOPE();

   if( nullptr == m_processProxy )
   {
      DIA_TR_ERR( "m_processProxy is null." );

      return dia::DIA_FAILED;
   }

   std::array<std::uint8_t, 1> const                        requestData { f_ConfirmationStatusType };
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation, ara::core::Span<const std::uint8_t>( requestData ), f_message_sp );

   m_processProxy->process( nullptr, m_araDiagInstanceSpecifier, udsServiceRequest );

   return dia::DIA_SUCCESS;
}

tDiaResult ServiceValidation::onTimeoutCommon()
{
   DIA_TR_SCOPE();

   if( nullptr == m_processProxy )
   {
      DIA_TR_ERR( "m_processProxy is null." );

      return dia::DIA_FAILED;
   }
   std::array<std::uint8_t, 1> const                        requestData { 0x02U }; // MessageBufferUDS::enConfirmationStatusType::EN_RES_NEG_OK
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Confirmation, ara::core::Span<const std::uint8_t>( requestData ) );

   m_processProxy->process( nullptr, m_araDiagInstanceSpecifier, udsServiceRequest );

   return dia::DIA_SUCCESS;
}

tDiaResult ServiceValidation::onCancelCommon()
{
   DIA_TR_SCOPE();

   if( nullptr == m_processProxy )
   {
      DIA_TR_ERR( "m_processProxy is null." );
   }
   else
   {
      m_processProxy->cancel( m_araDiagInstanceSpecifier );
   }
   vCancellationConfirmed();

   return ( nullptr == m_processProxy ) ? dia::DIA_FAILED : dia::DIA_SUCCESS;
}

void ServiceValidation::onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = dia::DIA_SUCCESS;

   // Need to response to dia::engine when Validate() is called
   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse == serviceResponse.getResponseCode() )
   {
      DIA_TR_INF( "Positive response received" );
      retCode = dia::DIA_SUCCESS;
   }
   else
   {
      DIA_TR_INF( "Negative response received response_code=0x%0x", static_cast<uint8_t>( serviceResponse.getResponseCode() ) );
      retCode = VrteNrcInternalMapping::getInternalNrc( serviceResponse.getResponseCode() );
   }
   callPermissionCheckListener( retCode );
}

void ServiceValidation::vCancellationConfirmed()
{
   DIA_TR_SCOPE();
   auto               engineMgr_p = engine::getInstanceOfEngineManager();
   engine::EngineUds* engineUds_p { nullptr };

   if( nullptr != engineMgr_p )
   {
      engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineUds_p );
   }
   else
   {
      DIA_TR_WRN( "engineMgr_p is nullptr." );
   }

   if( !engineUds_p )
   {
      DIA_TR_ERR( "Failed: queryEngineUdsServer()" );

      return;
   }

   engineUds_p->vEmit( new ukernel::EventCancellationConfirmed() );
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
