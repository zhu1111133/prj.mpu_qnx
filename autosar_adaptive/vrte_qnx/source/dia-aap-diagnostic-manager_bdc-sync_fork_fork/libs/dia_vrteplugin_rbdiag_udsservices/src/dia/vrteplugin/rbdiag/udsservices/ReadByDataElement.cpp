//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ReadByDataElement.h"
#include <dia_defsUds.h>
#include <dia_EngineManager.h>
#include <dia_EngineServer.h>
#include <dia_MicroCore.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

constexpr uint32_t DIA_C_U8_DID_START  = 1U;
constexpr uint32_t DIA_C_U8_DATA_START = 3U;

constexpr uint32_t DIA_C_U8_DATAELEMENT_VARIABLESIZE = 0U;

ReadByDataElement::ReadByDataElement( std::uint16_t did, std::vector<ProcessProxyHandler> processProxyHandlerLst, std::uint32_t maxResponseLength )
   : engine::ServiceHandlerUDS( "ReadByDataElement", engine::defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER, did ),
     processProxyHandlerList( processProxyHandlerLst ),
     maxResponseLength( maxResponseLength )
{
   processProxyHandlerIterator = processProxyHandlerList.begin();
}

ReadByDataElement::~ReadByDataElement()
{
}

dia::tDiaResult ReadByDataElement::activate()
{
   auto                  result          = dia::DIA_FAILED;
   engine::EngineServer* pEngineCustomer = nullptr;

   if( engine::getInstanceOfEngineManager()->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &pEngineCustomer ) != DIA_SUCCESS )
   {
      DIA_TR_ERR( "ReadByDataElement::activate - getInstanceOfEngineManager()->queryEngineServer failed!" );
   }
   else
   {
      result = pEngineCustomer->bAddServiceHandler( this );

      if( dia::DIA_SUCCESS != result )
      {
         DIA_TR_ERR( "ReadByDataElement::activate - pEngineCustomer->bAddServiceHandler failed!" );
      }
   }

   return result;
}

dia::tDiaResult ReadByDataElement::deactivate()
{
   // TODO
   // There is noengine_server->bRemoveServiceHandler(this).
   // => Will leak or maybeaccesses after deletion.
   // Needs tobe clarified how this can beavoided.
   return dia::DIA_SUCCESS;
}

void ReadByDataElement::vProcessRequest( const std::vector<tArgsType>& )
{
   DIA_TR_SCOPE();
   uint8_t const* pRequestData = oDiagMsgBuffer().u8GetBuffer();
   const uint32_t length       = oDiagMsgBuffer().u32GetDataLength();

   dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, ara::core::Span<const std::uint8_t>( pRequestData, length ), oDiagMsgBuffer().getMessage() );

   processProxyHandlerIterator = processProxyHandlerList.begin();
   auto processProxy = processProxyHandlerIterator->processProxy;

   processProxy->process( this, processProxyHandlerIterator->araDiagInstanceSpecifier, udsServiceRequest );
}

void ReadByDataElement::onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse )
{
   DIA_TR_SCOPE();
   std::lock_guard<std::mutex> lock( m_Mutex );

   if( processProxyHandlerList.end() == processProxyHandlerIterator )
   {
      DIA_TR_INF( "Process request was already canceled." );
      finalResponse.clear();

      return;
   }

   auto minDataElementLength = processProxyHandlerIterator->minDataElementLength;
   auto byteOffset           = processProxyHandlerIterator->byteOffset;

   processProxyHandlerIterator++;

   if( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse != serviceResponse.getResponseCode() )
   {
      DIA_TR_WRN( "ReadByDataElement::onServiceResponse: Negative response received" );
      finalResponse.clear();
      vSendNegativeResponse( static_cast<uint8_t>( serviceResponse.getResponseCode() ) );

      return;
   }
   const ara::core::Vector<uint8_t>& responseData = serviceResponse.getResponseData();

   DIA_TR_INF( "ReadByDataElement::onServiceResponse: Positive response received " );

   //Identify gaps in between data elements by checking offset and response size.
   if( byteOffset > finalResponse.size() )
   {
      //Padding identified gaps in between data elements with zeros.
      finalResponse.resize( byteOffset );
   }
   finalResponse.insert( finalResponse.end(), responseData.begin(), responseData.end() );

   if( processProxyHandlerIterator != processProxyHandlerList.end() )
   {
      if( responseData.size() != minDataElementLength )
      {
         DIA_TR_WRN( "ReadByDataElement::onServiceResponse: response length (%d) for data element does not match the configured size (%d)!", responseData.size(), minDataElementLength );
         vSendNegativeResponse( static_cast<uint8_t>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
         finalResponse.clear();

         return;
      }

      dia::ukernel::MicroCore* pCore = dia::ukernel::getInstanceOfMicroCore();

      if( nullptr == pCore )
      {
         DIA_TR_WRN( "pKernel is a nullptr." );

         return;
      }

      auto processEvent = [this]()
                          {
                             uint8_t const*                                           pRequestData             = oDiagMsgBuffer().u8GetBuffer();
                             const uint32_t                                           length                   = oDiagMsgBuffer().u32GetDataLength();
                             auto                                                     processProxy             = processProxyHandlerIterator->processProxy;
                             auto                                                     araDiagInstanceSpecifier = processProxyHandlerIterator->araDiagInstanceSpecifier;
                             dia::vrte::rbdiag::diagnosticservices::UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, ara::core::Span<const std::uint8_t>( pRequestData, length ), oDiagMsgBuffer().getMessage() );

                             processProxy->process( this, araDiagInstanceSpecifier, udsServiceRequest );
                          };
      auto event = std::make_shared<dia::ukernel::Event>( std::string( "ReadByDataElement_ProcessDataElement" ), processEvent );
      (void) pCore->postEvent( event );

      return;
   }

   //DID consist of only one data element which is static and response length is not equal to configured value
   if( ( minDataElementLength > 0 ) && ( responseData.size() != minDataElementLength ) )
   {
      DIA_TR_WRN( "ReadByDataElement::onServiceResponse: response length (%d) for fixed size data element is not equal to configured size (%d).", finalResponse.size(), maxResponseLength );
      vSendNegativeResponse( static_cast<uint8_t>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kGeneralReject ) );
      finalResponse.clear();

      return;
   }

   //Data element is variable size and response length is greater than configured value
   if( ( minDataElementLength == 0 ) && ( finalResponse.size() > maxResponseLength ) )
   {
      DIA_TR_WRN( "ReadByDataElement::onServiceResponse: response length (%d) for data element of type vector is greater than configured size (%d).", finalResponse.size(), maxResponseLength );
      vSendNegativeResponse( static_cast<uint8_t>( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kResponseTooLong ) );
      finalResponse.clear();

      return;
   }

   //Gap consideration only for fixed size data elements
   if( ( minDataElementLength > 0 ) && ( maxResponseLength > finalResponse.size() ) )
   {
      //Gap at the end of the DID.
      finalResponse.resize( maxResponseLength );
   }
   DIA_TR_INF( "ReadByDataElement::onServiceResponse: Positive response received" );
   oDiagMsgBuffer().vSetPosResp();
   oDiagMsgBuffer().vSetDataLength( DIA_C_U8_DATA_START + static_cast<uint32_t>( finalResponse.size() ) );
   (void) oDiagMsgBuffer().setDataArray( DIA_C_U8_DATA_START, finalResponse.size(), finalResponse.begin() );
   vResReadyAndQuit();
   finalResponse.clear();    //clear buffer after forwarding the response to core
}

void ReadByDataElement::vOnCancel()
{
   DIA_TR_SCOPE();
   std::lock_guard<std::mutex> lock( m_Mutex );

   auto processProxy { processProxyHandlerIterator->processProxy };

   processProxy->cancel( processProxyHandlerIterator->araDiagInstanceSpecifier );
   processProxyHandlerIterator = processProxyHandlerList.end();
   vCancellationConfirmed();
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
