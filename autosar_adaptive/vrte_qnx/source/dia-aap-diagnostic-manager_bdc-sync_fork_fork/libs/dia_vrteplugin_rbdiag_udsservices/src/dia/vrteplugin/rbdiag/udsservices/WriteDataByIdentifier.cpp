//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "WriteDataByIdentifier.h"
#include <dia_defsUds.h>
#include <dia_EngineManager.h>
#include <dia_EngineServer.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

constexpr uint32_t DIA_C_U8_DID_START  = 1U;
constexpr uint32_t DIA_C_U8_DATA_START = 3U;


WriteDataByIdentifier::WriteDataByIdentifier(
   std::uint16_t                                                                     did,
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> process_proxy,
   ara::core::String                                                                 ara_diag_instance_specifier )
   : engine::ServiceHandlerUDS( "WriteDataByIdentifier",
                                engine::defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER,
                                did ),
     processProxy( process_proxy ),
     araDiagInstanceSpecifier( ara_diag_instance_specifier )
{
}

WriteDataByIdentifier::~WriteDataByIdentifier()
{
}

dia::tDiaResult WriteDataByIdentifier::activate()
{
   auto                  result          = dia::DIA_FAILED;
   engine::EngineServer* pEngineCustomer = nullptr;

   if( engine::getInstanceOfEngineManager()->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &pEngineCustomer ) != DIA_SUCCESS )
   {
      DIA_TR_ERR( "WriteDataByIdentifier::activate - getInstanceOfEngineManager()->queryEngineServer failed!" );
   }
   else
   {
      result = pEngineCustomer->bAddServiceHandler( this );

      if( dia::DIA_SUCCESS != result )
      {
         DIA_TR_ERR( "WriteDataByIdentifier::activate - pEngineCustomer->bAddServiceHandler failed!" );
      }
   }

   return result;
}

dia::tDiaResult WriteDataByIdentifier::deactivate()
{
   // TODO
   // There is noengine_server->bRemoveServiceHandler(this).
   // => Will leak or maybeaccesses after deletion.
   // Needs tobe clarified how this can beavoided.
   return dia::DIA_SUCCESS;
}

void WriteDataByIdentifier::vProcessRequest( const std::vector<tArgsType>& )
{
   DIA_TR_SCOPE();
   uint8_t const*                                           pRequestData = oDiagMsgBuffer().u8GetBuffer();
   const uint32_t                                           length       = oDiagMsgBuffer().u32GetDataLength();
   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::WriteDataByIdentifier, ara::core::Span<const std::uint8_t>( pRequestData, length ), oDiagMsgBuffer().getMessage() );

   processProxy->process( this, araDiagInstanceSpecifier, udsServiceRequest );
}

void WriteDataByIdentifier::onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse )
{
   DIA_TR_SCOPE();

   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse == serviceResponse.getResponseCode() )
   {
      DIA_TR_INF( "WriteDataByIdentifier::onServiceResponse: Positive response received" );
      oDiagMsgBuffer().vSetPosResp();
      oDiagMsgBuffer().vSetDataLength( DIA_C_U8_DATA_START + static_cast<uint32_t>( serviceResponse.getResponseData().size() ) );
      (void) oDiagMsgBuffer().setDataArray( DIA_C_U8_DATA_START, serviceResponse.getResponseData().size(), serviceResponse.getResponseData().begin() );
      vResReadyAndQuit();
   }
   else
   {
      DIA_TR_INF( "WriteDataByIdentifier::onServiceResponse: Negative response received" );
      vSendNegativeResponse( static_cast<uint8_t>( serviceResponse.getResponseCode() ) );
   }
}

void WriteDataByIdentifier::vOnCancel()
{
   DIA_TR_SCOPE();
   processProxy->cancel( araDiagInstanceSpecifier );
   vCancellationConfirmed();
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
