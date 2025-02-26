//! @copyright 2023 ETAS GmbH. All rights reserved.

#include "AuthenticationService.h"

#include <dia_defsUds.h>
#include <dia_EngineManager.h>
#include <dia_InterfaceManager.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace {

constexpr std::size_t DIA_C_AUTHENTICATION_SUBFUNCTION_POS { 1U };
constexpr uint32_t    DIA_C_RESPONSE_DATA_START_POSITION { 2U };
constexpr uint8_t     DIA_C_AUTHENTICATION_RETURN_PARAM_AUTHENTICATION_CONFIGURATION_APCE { 0x02U };
constexpr uint8_t     DIA_C_AUTHENTICATION_RETURN_PARAM_DEAUTHENTICATION_SUCCESSFUL { 0x10U };

//! Enum defining the different subfunctions of authentication service
enum class AuthenticationSubfunctions: uint8_t
{
   enDeAuthentication                = 0x00U,
   enVerifyCertificateUnidirectional = 0x01U,
   enVerifyCertificateBidirectional  = 0x02U,
   enProofOfOwnership                = 0x03U,
   enTransmitCertificate             = 0x04U,
   enAuthenticationConfiguration     = 0x08U
};

} // namespace

AuthenticationService::AuthenticationService( uint8_t f_subfunction, std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> f_processProxy, ara::core::String f_araDiagInstanceSpecifier, uint16_t f_certificateEvaluationId )
   : engine::ServiceHandlerUDSWithSPR( "AuthenticationService", engine::defsUds::DIA_C_U8_UDS_SID_AUTHENTICATION, f_subfunction ),
     IUdsServiceListener(),
     IActivatable(),
     m_processProxy{ f_processProxy },
     m_araDiagInstanceSpecifier{ f_araDiagInstanceSpecifier },
     m_certificateEvaluationId{ f_certificateEvaluationId }
{
}

AuthenticationService::~AuthenticationService() = default;

void AuthenticationService::processDeAuthentication()
{
   using IAuthenticationManagerAlias = dia::vrteplugin::rbdiag::udsservices::authentication::IAuthenticationManager;

   uint64_t testerAddr {};

   // Fetch tester address
   if( DIA_SUCCESS != oDiagMsgBuffer().getMessage()->getPropertyUInt64( "TesterAddress", testerAddr ) )
   {
      DIA_TR_WRN( "Cannot get the tester address from message" );
      onServiceResponse( { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject } );

      return;
   }

   if( DIA_FAILED == ukernel::queryInterface<IAuthenticationManagerAlias>( &m_authenticationManager_p ) || ( nullptr == m_authenticationManager_p ) )
   {
      DIA_TR_WRN( "Cannot query the authentication manager interface or authenticationManager is nullptr" );
      onServiceResponse( { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject } );

      return;
   }

   m_authenticationManager_p->deauthenticate( static_cast<uint16_t>( testerAddr ) );

   // send a positive response
   onServiceResponse( { std::move( ara::core::Vector<uint8_t> { DIA_C_AUTHENTICATION_RETURN_PARAM_DEAUTHENTICATION_SUCCESSFUL } ) } );
}

void AuthenticationService::vProcessRequest( const std::vector<tArgsType>& )
{
   DIA_TR_SCOPE();

   constexpr uint32_t                                       DIA_C_AUTHENTICATION_EVALUATION_ID_MSB_POSITION { 2U };
   constexpr uint32_t                                       DIA_C_AUTHENTICATION_EVALUATION_ID_LSB_POSITION { 3U };
   uint8_t const*                                           pRequestData { oDiagMsgBuffer().u8GetBuffer() };
   const uint32_t                                           length { oDiagMsgBuffer().u32GetDataLength() };
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication, ara::core::Span<const std::uint8_t>( pRequestData, length ), oDiagMsgBuffer().getMessage() );
   const uint16_t                                           evaluationId = static_cast<uint16_t>( ( pRequestData[DIA_C_AUTHENTICATION_EVALUATION_ID_MSB_POSITION] << 8 ) | pRequestData[DIA_C_AUTHENTICATION_EVALUATION_ID_LSB_POSITION] );

   const AuthenticationSubfunctions authenticationSubfunction = static_cast<AuthenticationSubfunctions>( pRequestData[DIA_C_AUTHENTICATION_SUBFUNCTION_POS] );

   switch( authenticationSubfunction )
   {
      case AuthenticationSubfunctions::enDeAuthentication:

         processDeAuthentication();
         break;

      case AuthenticationSubfunctions::enTransmitCertificate:

         if( DIA_SUCCESS == isEvaluationIdSupported( evaluationId ) )
         {
            m_processProxy->process( this, m_araDiagInstanceSpecifier, udsServiceRequest );
         }
         break;

      case AuthenticationSubfunctions::enVerifyCertificateUnidirectional:
      case AuthenticationSubfunctions::enVerifyCertificateBidirectional:
      case AuthenticationSubfunctions::enProofOfOwnership:
         // Forward request to application
         m_processProxy->process( this, m_araDiagInstanceSpecifier, udsServiceRequest );
         break;

      case AuthenticationSubfunctions::enAuthenticationConfiguration:
         // Send directly the positive response. No processing required.
         onServiceResponse( { std::move( ara::core::Vector<uint8_t> { DIA_C_AUTHENTICATION_RETURN_PARAM_AUTHENTICATION_CONFIGURATION_APCE } ) } );
         break;

      default:
         // Should not be reached.
         // Send NRC 0x12 so that the service request is processed.
         DIA_TR_ERR( "Invalid subfunction received %u", authenticationSubfunction );
         onServiceResponse( { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kSubfunctionNotSupported } );
         break;
   }
}

tDiaResult AuthenticationService::isEvaluationIdSupported( const uint16_t& f_evaluationId )
{
   DIA_TR_SCOPE();

   if( f_evaluationId != m_certificateEvaluationId )
   {
      DIA_TR_ERR( "Invalid certificationEvaluation ID received %u", f_evaluationId );
      onServiceResponse( { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kRequestOutOfRange } );

      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

void AuthenticationService::vOnCancel()
{
   DIA_TR_SCOPE();
   m_processProxy->cancel( m_araDiagInstanceSpecifier );
   vCancellationConfirmed();
}

void AuthenticationService::onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse f_serviceResponse )
{
   DIA_TR_SCOPE();

   bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode responseCode = f_serviceResponse.getResponseCode();

   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse == responseCode )
   {
      DIA_TR_INF( "AuthenticationService::onServiceResponse: Positive response received" );

      ara::core::Vector<uint8_t>& responseData = f_serviceResponse.getResponseData();
      oDiagMsgBuffer().vSetPosResp();
      oDiagMsgBuffer().vSetDataLength( DIA_C_RESPONSE_DATA_START_POSITION + static_cast<uint32_t>( responseData.size() ) );
      (void) oDiagMsgBuffer().setDataArray( DIA_C_RESPONSE_DATA_START_POSITION, responseData.size(), responseData.begin() );

      vResReadyAndQuit();
   }
   else
   {
      DIA_TR_INF( "AuthenticationService::onServiceResponse: Negative response received" );
      vSendNegativeResponse( static_cast<uint8_t>( responseCode ) );
   }
}

tDiaResult AuthenticationService::activate()
{
   engine::EngineServer* pEngineCustomer { nullptr };

   if( DIA_SUCCESS != engine::getInstanceOfEngineManager()->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &pEngineCustomer ) )
   {
      DIA_TR_ERR( "AuthenticationService::activate - getInstanceOfEngineManager()->queryEngineServer failed!" );

      return DIA_FAILED;
   }

   if( DIA_SUCCESS != pEngineCustomer->bAddServiceHandler( this ) )
   {
      DIA_TR_ERR( "AuthenticationService::activate - pEngineCustomer->bAddServiceHandler failed!" );

      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

tDiaResult AuthenticationService::deactivate()
{
   // @TODO
   // There is no engine_server->bRemoveServiceHandler(this).
   // => Will leak or may be accessed after deletion.

   // Needs to be clarified how this can be avoided.
   return dia::DIA_SUCCESS;
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
