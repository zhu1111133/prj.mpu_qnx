//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ReadDataByIdentifier.h"
#include <dia_defsUds.h>
#include <dia_EngineManager.h>
#include <dia_EngineServer.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

constexpr uint32_t DIA_C_U8_DID_START  = 1U;
constexpr uint32_t DIA_C_U8_DATA_START = 3U;


ReadDataByIdentifier::ReadDataByIdentifier(
   std::uint16_t                                                                     did,
   std::shared_ptr<dia::vrte::rbdiag::diagnosticservices::IUdsServiceHandlerWrapper> process_proxy,
   ara::core::String                                                                 ara_diag_instance_specifier,
   std::uint32_t                                                                     minRespLength,
   std::uint32_t                                                                     maxRespLength )
   : engine::ServiceHandlerUDS( "ReadDataByIdentifier",
                                engine::defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER,
                                did ),
     processProxy( process_proxy ),
     araDiagInstanceSpecifier( ara_diag_instance_specifier ),
     minRespLength( minRespLength ),
     maxRespLength( maxRespLength )
{
}

ReadDataByIdentifier::~ReadDataByIdentifier()
{
}

dia::tDiaResult ReadDataByIdentifier::activate()
{
   auto                  result          = dia::DIA_FAILED;
   engine::EngineServer* pEngineCustomer = nullptr;

   if( engine::getInstanceOfEngineManager()->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &pEngineCustomer ) != DIA_SUCCESS )
   {
      DIA_TR_ERR( "ReadDataByIdentifier::activate - getInstanceOfEngineManager()->queryEngineServer failed!" );
   }
   else
   {
      result = pEngineCustomer->bAddServiceHandler( this );

      if( dia::DIA_SUCCESS != result )
      {
         DIA_TR_ERR( "ReadDataByIdentifier::activate - pEngineCustomer->bAddServiceHandler failed!" );
      }
   }

   return result;
}

dia::tDiaResult ReadDataByIdentifier::deactivate()
{
   // TODO
   // There is noengine_server->bRemoveServiceHandler(this).
   // => Will leak or maybeaccesses after deletion.
   // Needs tobe clarified how this can beavoided.
   return dia::DIA_SUCCESS;
}

void ReadDataByIdentifier::vProcessRequest( const std::vector<tArgsType>& )
{
   DIA_TR_SCOPE();
   uint8_t const* pRequestData = oDiagMsgBuffer().u8GetBuffer();
   const uint32_t length       = oDiagMsgBuffer().u32GetDataLength();

   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataByIdentifier, ara::core::Span<const std::uint8_t>( pRequestData, length ), oDiagMsgBuffer().getMessage() );

   processProxy->process( this, araDiagInstanceSpecifier, udsServiceRequest );
}

void ReadDataByIdentifier::onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse )
{
   DIA_TR_SCOPE();

   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse == serviceResponse.getResponseCode() )
   {
      if( maxRespLength != 0 )
      {
         DIA_TR_INF( " ReadDataByIdentifier::onServiceResponse :  minRespLength: %d , maxRespLength: %d ", minRespLength, maxRespLength );
         std::uint32_t payloadLength = static_cast<uint32_t>( serviceResponse.getResponseData().size() );

         //Condition to check if DID contains Variable size data elements and Pyload Length is either less than or greater than configured value.
         if( ( minRespLength != maxRespLength ) && ( ( payloadLength < minRespLength ) || ( payloadLength > maxRespLength ) ) )
         {
            if( payloadLength < minRespLength )
            {
               DIA_TR_INF( "ReadDataByIdentifier::onServiceResponse: Response length is less than MinResponse Length Configured" );
               vSendNegativeResponse( static_cast<uint8_t>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
            }
            else
            {
               DIA_TR_INF( "ReadDataByIdentifier::onServiceResponse: Response length is greater than MaxResponse Length Configured" );
               vSendNegativeResponse( static_cast<uint8_t>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong ) );
            }
         }
         //Condition to check if DID has only FIXED size data elements and Pyload Length is not equal to configured value.
         else if( ( minRespLength == maxRespLength ) && ( payloadLength != maxRespLength ) )
         {
            DIA_TR_INF( "ReadDataByIdentifier::onServiceResponse: Response length is less than MinResponse Length Configured" );
            vSendNegativeResponse( static_cast<uint8_t>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
         }
         else
         {
            DIA_TR_INF( "ReadDataByIdentifier::onServiceResponse: Positive response received" );
            oDiagMsgBuffer().vSetPosResp();
            oDiagMsgBuffer().vSetDataLength( DIA_C_U8_DATA_START + payloadLength );
            (void) oDiagMsgBuffer().setDataArray( DIA_C_U8_DATA_START, serviceResponse.getResponseData().size(), serviceResponse.getResponseData().begin() );
            vResReadyAndQuit();
         }
      }
      else
      {
         DIA_TR_INF( "ReadDataByIdentifier::onServiceResponse: bytesRespLengthMap is Empty resulting in no entry of Min and Max Reponse size." );
         vSendNegativeResponse( static_cast<uint8_t>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
      }
   }
   else
   {
      DIA_TR_INF( "ReadDataByIdentifier::onServiceResponse: Negative response received" );
      vSendNegativeResponse( static_cast<uint8_t>( serviceResponse.getResponseCode() ) );
   }
}

void ReadDataByIdentifier::vOnCancel()
{
   DIA_TR_SCOPE();
   processProxy->cancel( araDiagInstanceSpecifier );
   vCancellationConfirmed();
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
