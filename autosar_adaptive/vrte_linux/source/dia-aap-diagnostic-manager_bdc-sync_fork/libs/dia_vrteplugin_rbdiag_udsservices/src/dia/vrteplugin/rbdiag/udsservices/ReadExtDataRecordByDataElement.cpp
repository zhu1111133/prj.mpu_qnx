//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#include "ReadExtDataRecordByDataElement.h"
#include <dia_defsUds.h>
#include <dia_EngineManager.h>
#include <dia_EngineServer.h>
#include <dia_MicroCore.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

constexpr uint32_t DIA_C_U8_DATA_START { 2U };

ReadExtDataRecordByDataElement::ReadExtDataRecordByDataElement( std::uint8_t f_extDataRecordNumber, std::vector<Process_Proxy_Handler> f_processProxyHandlerLst, std::uint32_t f_maxResponseLength )
   : engine::ServiceHandlerUDS( "ReadExtDataRecordByDataElement", engine::defsUds::DIA_C_U8_UDS_SID_READEXTDATARECBYELEM, f_extDataRecordNumber ),
     m_processProxyHandlerList( f_processProxyHandlerLst ),
     m_maxResponseLength( f_maxResponseLength )
{
   m_processProxyHandlerIterator = m_processProxyHandlerList.begin();
}

ReadExtDataRecordByDataElement::~ReadExtDataRecordByDataElement()
{
}

dia::tDiaResult ReadExtDataRecordByDataElement::activate()
{
   auto                  result { dia::DIA_FAILED };
   engine::EngineServer* pEngineCustomer { nullptr };

   if( ( DIA_SUCCESS != engine::getInstanceOfEngineManager()->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &pEngineCustomer ) ) || ( nullptr == pEngineCustomer ) )
   {
      DIA_TR_ERR( "ReadExtDataRecordByDataElement::activate - getInstanceOfEngineManager()->queryEngineServer failed!" );
   }
   else
   {
      result = pEngineCustomer->bAddServiceHandler( this );

      if( dia::DIA_SUCCESS != result )
      {
         DIA_TR_ERR( "ReadExtDataRecordByDataElement::activate - pEngineCustomer->bAddServiceHandler failed!" );
      }
   }

   return result;
}

dia::tDiaResult ReadExtDataRecordByDataElement::deactivate()
{
   //! \TODO
   // There is no engine_server->bRemoveServiceHandler(this).
   // Needs to be clarified how leak or maybe accesses after deletion can be avoided.
   return dia::DIA_SUCCESS;
}

void ReadExtDataRecordByDataElement::vProcessRequest( const std::vector<tArgsType>& )
{
   DIA_TR_SCOPE();
   uint8_t const* pRequestData { oDiagMsgBuffer().u8GetBuffer() };
   const uint32_t length { oDiagMsgBuffer().u32GetDataLength() };

   UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, ara::core::Span<const std::uint8_t>( pRequestData, length ), oDiagMsgBuffer().getMessage() );

   m_processProxyHandlerIterator = m_processProxyHandlerList.begin();
   auto processProxy = m_processProxyHandlerIterator->processProxy;

   processProxy->process( this, m_processProxyHandlerIterator->araDiagInstanceSpecifier, udsServiceRequest );
}

void ReadExtDataRecordByDataElement::fillPaddingValue( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse& serviceResponse, uint32_t dataElementSize )
{
   if( 0 == serviceResponse.getResponseData().capacity() )
   {
      // resize and fill within a single call (old data IS NOT inside of the vector)
      serviceResponse.getResponseData().resize( dataElementSize, 0xFFU );
   }
   else
   {
      // resize
      serviceResponse.getResponseData().resize( dataElementSize );
      // fill within a single call (old data IS inside of the vector)
      std::fill( serviceResponse.getResponseData().begin(), serviceResponse.getResponseData().end(), 0xFFU );
   }
}

void ReadExtDataRecordByDataElement::sendPositiveResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse )
{
   m_finalResponse.insert( m_finalResponse.end(), serviceResponse.getResponseData().begin(), serviceResponse.getResponseData().end() );
   oDiagMsgBuffer().vSetPosResp();
   oDiagMsgBuffer().vSetDataLength( DIA_C_U8_DATA_START + static_cast<uint32_t>( m_finalResponse.size() ) );
   (void) oDiagMsgBuffer().setDataArray( DIA_C_U8_DATA_START, m_finalResponse.size(), m_finalResponse.begin() );
   vResReadyAndQuit();
   m_finalResponse.clear(); //clear buffer after forwarding the response to core
}

void ReadExtDataRecordByDataElement::onServiceResponse( bosch::vrte::dia::rb_diag_udsservices::ServiceResponse serviceResponse )
{
   DIA_TR_SCOPE();
   auto minDataElementLength = m_processProxyHandlerIterator->minDataElementLength;

   ++m_processProxyHandlerIterator;

   if( m_processProxyHandlerIterator == m_processProxyHandlerList.end() )
   {
      auto respLengthForDid = m_finalResponse.size() + serviceResponse.getResponseData().size();

      //DID consist of only one data element which has fixed size and response length is not equal to configured value or Data element is variable size and response length is greater than configured value or NRC received
      if( ( ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse != serviceResponse.getResponseCode() ) ) || \
          ( ( minDataElementLength > 0 ) && ( respLengthForDid != m_maxResponseLength ) ) ||                                                       \
          ( ( minDataElementLength == 0 ) && ( respLengthForDid > m_maxResponseLength ) ) )
      {
         //For vector dataElement, padding shall happen with maximum configured length for that vector.
         if( minDataElementLength == 0 )
         {
            if( m_maxResponseLength > m_finalResponse.size() )
            {
               //Calculate maximum length of vector data element for padding in case of error
               minDataElementLength = m_maxResponseLength - static_cast<uint32_t>( m_finalResponse.size() );
            }
            else
            {
               //Clearing response as size of the vector can not be calculated due to invalid value of maxResponseLength.
               //Appending 0 bytes (i.e. Minimum size of variable size data Element)
               serviceResponse.getResponseData().clear();
               DIA_TR_WRN( "Invalid maxResponseLength value. maxResponseLength : %d size of all dataElement except Vector  : %d ", m_maxResponseLength, m_finalResponse.size() );
            }
         }
         DIA_TR_WRN( "Fill the missing data with the padding value 0xFF (#elements == %u)", minDataElementLength );
         fillPaddingValue( serviceResponse, minDataElementLength );
      }
      sendPositiveResponse( serviceResponse );
   }
   else
   {
      //Only last data element can be of variable length.
      //Condition to check if Payload Length is not equal to configured value or NRC received.
      if( ( bosch::vrte::dia::rb_diag_udsservices::UdsServiceNegativeResponseCode::kPositiveResponse != serviceResponse.getResponseCode() ) || \
          ( serviceResponse.getResponseData().size() != minDataElementLength ) )
      {
         DIA_TR_WRN( "Fill the missing data with the padding value 0xFF (#elements == %u)", minDataElementLength );
         fillPaddingValue( serviceResponse, minDataElementLength );
      }
      m_finalResponse.insert( m_finalResponse.end(), serviceResponse.getResponseData().begin(), serviceResponse.getResponseData().end() );
      dia::ukernel::MicroCore* pCore = dia::ukernel::getInstanceOfMicroCore();

      if( nullptr != pCore )
      {
         auto processEvent = [this]()
                             {
                                uint8_t const*    pRequestData { oDiagMsgBuffer().u8GetBuffer() };
                                const uint32_t    length { oDiagMsgBuffer().u32GetDataLength() };
                                auto              processProxy { m_processProxyHandlerIterator->processProxy };
                                auto              araDiagInstanceSpecifier { m_processProxyHandlerIterator->araDiagInstanceSpecifier };
                                UdsServiceRequest udsServiceRequest( bosch::vrte::dia::rb_diag_udsservices::UdsServiceRequestType::ReadDataElement, ara::core::Span<const std::uint8_t>( pRequestData, length ), oDiagMsgBuffer().getMessage() );

                                if( nullptr != processProxy )
                                {
                                   processProxy->process( this, araDiagInstanceSpecifier, udsServiceRequest );
                                }
                                else
                                {
                                   DIA_TR_WRN( "processProxy is a nullptr." );
                                }
                             };
         auto event = std::make_shared<dia::ukernel::Event>( std::string( "ReadExtDataRecordByDataElement_ProcessDataElement" ), processEvent );
         (void) pCore->postEvent( event );
      }
      else
      {
         DIA_TR_WRN( "pKernel is a nullptr." );
      }
   }
}

void ReadExtDataRecordByDataElement::vOnCancel()
{
   DIA_TR_SCOPE();

   for( auto processProxyHandlerItr : m_processProxyHandlerList )
   {
      auto processProxy { processProxyHandlerItr.processProxy };
      auto araDiagInstanceSpecifier { processProxyHandlerItr.araDiagInstanceSpecifier };

      if( nullptr != processProxy )
      {
         processProxy->cancel( araDiagInstanceSpecifier );
      }
   }
   vCancellationConfirmed();
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
