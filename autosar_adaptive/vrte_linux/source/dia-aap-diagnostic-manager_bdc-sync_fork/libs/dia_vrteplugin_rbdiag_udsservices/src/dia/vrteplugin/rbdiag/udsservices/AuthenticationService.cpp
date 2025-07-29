//! @copyright 2023 ETAS GmbH. All rights reserved.

#include "AuthenticationService.h"

#include <dia_defsUds.h>
#include <dia_EngineManager.h>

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

AuthenticationService::AuthenticationService( uint8_t f_subfunction, std::shared_ptr<IUdsServiceHandlerWrapper> f_processProxy, ara::core::String f_araDiagInstanceSpecifier )
   : engine::ServiceHandlerUDSWithSPR( "AuthenticationService", engine::defsUds::DIA_C_U8_UDS_SID_AUTHENTICATION, f_subfunction ),
     IUdsServiceListener(),
     IActivatable(),
     m_processProxy{ f_processProxy },
     m_araDiagInstanceSpecifier{ f_araDiagInstanceSpecifier }
{
}

AuthenticationService::~AuthenticationService() = default;

void AuthenticationService::vProcessRequest( const std::vector<tArgsType>& )
{
   DIA_TR_SCOPE();

   uint8_t const*    pRequestData { oDiagMsgBuffer().u8GetBuffer() };
   const uint32_t    length { oDiagMsgBuffer().u32GetDataLength() };
   uint64_t          testerAddr {};
   UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication, ara::core::Span<const std::uint8_t>( pRequestData, length ), oDiagMsgBuffer().getMessage() );

   const AuthenticationSubfunctions authenticationSubfunction = static_cast<AuthenticationSubfunctions>( pRequestData[DIA_C_AUTHENTICATION_SUBFUNCTION_POS] );

   switch( authenticationSubfunction )
   {
      case AuthenticationSubfunctions::enDeAuthentication:

         // Fetch tester address
         if( DIA_SUCCESS != oDiagMsgBuffer().getMessage()->getPropertyUInt64( "TesterAddress", testerAddr ) )
         {
            DIA_TR_WRN( "Cannot get the tester address from message" );
         }

         // @TODO: It will be handled by the Authentication manager. Currently send a positive response
         onServiceResponse( { std::move( ara::core::Vector<uint8_t> { DIA_C_AUTHENTICATION_RETURN_PARAM_DEAUTHENTICATION_SUCCESSFUL } ) } );
         break;

         // TransmitCertificate sub-function not yet supported
      #if 0
      case AuthenticationSubfunctions::enTransmitCertificate:

         if( DIA_SUCCESS == isEvaluationIdSupported( requestData ) )
         {
            m_processProxy->process( this, m_araDiagInstanceSpecifier, bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::Authentication, requestData );
         }
         else
         {
            // Do nothing. negative response is sent in isEvaluationIdSupported
         }
         break;
      #endif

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

// TransmitCertificate sub-function not yet supported
#if 0
tDiaResult AuthenticationService::isEvaluationIdSupported( std::vector<uint8_t> f_message )
{
   // @TODO: Transmit certificate configuration is not yet supported. The received certificateEvaluationId is compared against configured evaluation ids.
   // The configuration will be made available using flatbuffers.
   // This function returns currently NRC 0x31.

   static_cast<void>( f_message );
   onServiceResponse( { bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kRequestOutOfRange } );

   return DIA_FAILED;
}
#endif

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
   tDiaResult            result { DIA_FAILED };
   engine::EngineServer* pEngineCustomer { nullptr };

   if( DIA_SUCCESS == engine::getInstanceOfEngineManager()->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &pEngineCustomer ) )
   {
      result = pEngineCustomer->bAddServiceHandler( this );

      if( result != DIA_SUCCESS )
      {
         DIA_TR_ERR( "AuthenticationService::activate - pEngineCustomer->bAddServiceHandler failed!" );
      }
   }
   else
   {
      DIA_TR_ERR( "AuthenticationService::activate - getInstanceOfEngineManager()->queryEngineServer failed!" );
   }

   return result;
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
