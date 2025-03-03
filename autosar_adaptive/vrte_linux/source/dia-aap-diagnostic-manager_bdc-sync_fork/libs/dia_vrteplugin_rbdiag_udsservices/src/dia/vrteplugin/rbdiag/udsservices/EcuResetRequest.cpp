//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#include "EcuResetRequest.h"
#include "VrteInternalNrcMapping.hpp"

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

EcuResetRequest::EcuResetRequest( const std::string& reset_name, dia::ecureset::ResetType reset_type, std::shared_ptr<IUdsServiceHandlerWrapper> process_proxy,
                                  ara::core::String ara_diag_instance_specifier )
   : dia::ecureset::EcuResetStrategyImmediate( reset_name, reset_type ),
     processProxy( process_proxy ),
     araDiagInstanceSpecifier( ara_diag_instance_specifier ),
     m_requestType( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest )
{
}

EcuResetRequest::~EcuResetRequest()
{
}

dia::tDiaResult EcuResetRequest::activate()
{
   DIA_TR_SCOPE();
   dia::ecureset::EcuResetManager* ecuResetManager = dia::ecureset::getInstanceOfEcuResetManager();

   return ecuResetManager->addEcuResetStrategy( this->getPtr() );
}

dia::tDiaResult EcuResetRequest::deactivate()
{
   return dia::DIA_SUCCESS;
}

void EcuResetRequest::vFsmPreProcessReset( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   m_requestType = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest;
   std::array<std::uint8_t, 1> requestData { this->getResetType() };
   UdsServiceRequest           udsServiceRequest( m_requestType, ara::core::Span<const std::uint8_t>( requestData ) );

   processProxy->process( this, araDiagInstanceSpecifier, udsServiceRequest );
}

void EcuResetRequest::vFsmProcessReset( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   m_requestType = bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ExecuteReset;
   std::array<std::uint8_t, 1> requestData { this->getResetType() };
   UdsServiceRequest           udsServiceRequest( m_requestType, ara::core::Span<const std::uint8_t>( requestData ) );

   processProxy->process( this, araDiagInstanceSpecifier, udsServiceRequest );
}

void EcuResetRequest::vFsmCancelProcessing( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   processProxy->cancel( araDiagInstanceSpecifier );
   acceptEvent( dia::ecureset::dia_EcuResetImmediateFSM::evProcessingCanceled, nullptr, DIA_E_NO_ERROR );
}

void EcuResetRequest::onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse )
{
   DIA_TR_SCOPE();

   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse == serviceResponse.getResponseCode() )
   {
      if( m_requestType == bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest )
      {
         acceptEvent( dia::ecureset::dia_EcuResetImmediateFSM::evPreProcessingDone, nullptr, DIA_E_NO_ERROR );
      }
      else
      {
         acceptEvent( dia::ecureset::dia_EcuResetImmediateFSM::evProcessingDone, nullptr, DIA_E_NO_ERROR );
      }
   }
   else
   {
      if( m_requestType == bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::EcuResetRequest )
      {
         auto error_code = VrteNrcInternalMapping::getInternalNrc( serviceResponse.getResponseCode() );
         acceptEvent( dia::ecureset::dia_EcuResetImmediateFSM::evPreProcessingFailed, nullptr, error_code );
      }
      else
      {
         auto error_code = VrteNrcInternalMapping::getInternalNrc( serviceResponse.getResponseCode() );
         acceptEvent( dia::ecureset::dia_EcuResetImmediateFSM::evProcessingFailed, nullptr, error_code );
      }
   }
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
