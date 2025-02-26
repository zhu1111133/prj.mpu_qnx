//! @copyright 2018-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "GenericService.h"
#include <dia_defsUds.h>
#include <dia_EngineManager.h>
#include <dia_EngineServer.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

constexpr uint32_t DIA_C_U8_DATA_START = 1U;

/**
 * \brief
 * \param process_proxy
 * \param ara_diag_instance_specifier
 */
GenericService::GenericService( std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> process_proxy, ara::core::String ara_diag_instance_specifier, uint8_t sid )
   : engine::ServiceHandlerUDSWithSPR( "GenericService", sid ),
     processProxy( process_proxy ),
     araDiagInstanceSpecifier( ara_diag_instance_specifier )
{
}

GenericService::GenericService( std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> process_proxy, ara::core::String ara_diag_instance_specifier, uint8_t sid, uint8_t subfunction_id )
   : engine::ServiceHandlerUDSWithSPR( "GenericService", sid, subfunction_id ),
     processProxy( process_proxy ),
     araDiagInstanceSpecifier( ara_diag_instance_specifier )
{
}

GenericService::~GenericService()
{
}

/**
 * \brief called by the core and then ara::core process method of generated proxy servicehandler_proxy.h is called
 */
void GenericService::vProcessRequest( const std::vector<tArgsType>& )
{
   DIA_TR_SCOPE();

   uint8_t const* pRequestData = oDiagMsgBuffer().u8GetBuffer();
   const uint32_t length       = oDiagMsgBuffer().u32GetDataLength();

   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::GenericService, ara::core::Span<const std::uint8_t>( pRequestData, length ), oDiagMsgBuffer().getMessage() );

   processProxy->process( this, araDiagInstanceSpecifier, udsServiceRequest );
}

void GenericService::vOnCancel()
{
   DIA_TR_SCOPE();
   processProxy->cancel( araDiagInstanceSpecifier );
   vCancellationConfirmed();
}

/**
 * \brief called when the diaglib wants to send some data to the core
 * \param serviceResponse
 */
void GenericService::onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse )
{
   DIA_TR_SCOPE();
   bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode responseCode = serviceResponse.getResponseCode();

   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse == responseCode )
   {
      DIA_TR_INF( "GenericService::onServiceResponse: Positive response received" );
      ara::core::Vector<uint8_t>& responseData = serviceResponse.getResponseData();
      oDiagMsgBuffer().vSetPosResp();
      oDiagMsgBuffer().vSetDataLength( DIA_C_U8_DATA_START + static_cast<uint32_t>( responseData.size() ) );
      (void) oDiagMsgBuffer().setDataArray( DIA_C_U8_DATA_START, responseData.size(), responseData.begin() );
      vResReadyAndQuit();
   }
   else
   {
      DIA_TR_INF( "GenericService::onServiceResponse: Negative response received" );
      vSendNegativeResponse( static_cast<uint8_t>( responseCode ) );
   }
}

/**
 * \brief called by the core
 * \return
 */
dia::tDiaResult GenericService::activate()
{
   tDiaResult            result          = DIA_FAILED;
   engine::EngineServer* pEngineCustomer = nullptr;

   if( engine::getInstanceOfEngineManager()->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &pEngineCustomer ) != DIA_SUCCESS )
   {
      DIA_TR_ERR( "GenericService::activate - getInstanceOfEngineManager()->queryEngineServer failed!" );
   }
   else
   {
      result = pEngineCustomer->bAddServiceHandler( this );

      if( result != DIA_SUCCESS )
      {
         DIA_TR_ERR( "GenericService::activate - pEngineCustomer->bAddServiceHandler failed!" );
      }
   }

   return result;
}

dia::tDiaResult GenericService::deactivate()
{
   // TODO
   // There is noengine_server->bRemoveServiceHandler(this).
   // => Will leak or maybeaccesses after deletion.
   // Needs tobe clarified how this can beavoided.
   return dia::DIA_SUCCESS;
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
