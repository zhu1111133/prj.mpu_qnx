/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload
 *
 * \copyright  (c) 2014 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_ServiceHandlerGenericTransferData.h"
#include <dia_defsUds.h>
#include <dia_UpDownloadManager.h>
#include <dia_trace.h>

#include <dia_Factory.h>
#include <dia_MicroCore.h>

namespace dia {

using namespace engine::defsUds;
namespace updownload {

ServiceHandlerGenericTransferData::ServiceHandlerGenericTransferData()
   : ServiceHandlerUDS( "dia_ServiceHandlerGenericTransferData", DIA_C_U8_UDS_SID_TRANSFER_DATA )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

ServiceHandlerGenericTransferData::~ServiceHandlerGenericTransferData()
{
}

//----------------------------------------------------------------------

void ServiceHandlerGenericTransferData::vProcessRequest( const std::vector<tArgsType>& /*vecArgs*/ )
{
   DIA_TR_SCOPE();

   // extract the data from the received message
   uint8_t const* pU8Buffer = oDiagMsgBuffer().u8GetBuffer();

   std::vector<uint8_t> requestData;

   for( uint32_t currentIndex { 0U }; currentIndex < oDiagMsgBuffer().u32GetDataLength(); ++currentIndex )
   {
      requestData.push_back( pU8Buffer[currentIndex] );
   }

   UpDownloadManager* pDnlManager = getInstanceOfUpDownloadManager();

   if( !pDnlManager )
   {
      // Sending back the Negative answer
      DIA_TR_ERR( "FAILED (NO ACCESS TO DOWNLOAD MANAGER) !!" );
      vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
   }
   else
   {
      std::vector<uint8_t> responseData;
      tDiaResult           retCode = pDnlManager->transferData( requestData, responseData );

      if( retCode != DIA_SUCCESS )
      {
         // Sending back the Negative answer
         DIA_TR_ERR( "FAILED (DATA TRANSFER) !!" );
         vSendErrorCodeAsNRC( retCode );
      }
      else
      {
         // Assembling and sending back the positive answer
         DIA_TR_INF( "SUCCEEDED" );
         oDiagMsgBuffer().vSetPosResp();
         oDiagMsgBuffer().vSetDataLength( static_cast<uint32_t>( 2U + responseData.size() ) );
         (void) oDiagMsgBuffer().vSetDataU8( 1U, requestData[1U] );

         for( size_t i = 0U; i < responseData.size(); ++i )
         {
            (void) oDiagMsgBuffer().vSetDataU8( static_cast<uint32_t>( i + 2U ), responseData[i] );
         }

         vResReadyAndQuit();
      }
   }
}

////----------------------------------------------------------------------
//
//tDiaResult
//ServiceHandlerGenericTransferData::validateData ( std::vector<uint8_t>& data )
//{
//   // check if request contains no data
//   if ( data.size() <= 2 ) return DIA_E_OUT_OF_RANGE;
//
//   // check range of block sequence number
//   uint8_t bsn = data[DIA_C_U8_TRANSDATA_BYTEPOS_BSN];
//   if ( bsn == 0 ) return DIA_E_WRONG_BLOCK_SEQUENCE_NUMBER;
//
//   dia_DataDownloadManager* pDnlManager = getInstanceOfDataDownloadManager();
//   if ( !pDnlManager ) return DIA_E_CONDITIONS_NOT_CORRECT;
//
//   // check if a up- or download was requested before
//   const dia_Dataset* pDataset = pDnlManager->getRequestedDataset();
//   if ( !pDataset ) return DIA_E_SEQUENCE_ERROR;
//
//   // check if transmitted data does not match the requested length
//   //if ( (data.size() - 2) != pDataset->getSize() ) return DIA_E_TRANSFER_DATA_SUSPENDED;
//
//   return DIA_SUCCESS; //checkLength((uint32_t) data.size(),length,length);
//}
//
////-----------------------------------------------------------------------------
//
//tDiaResult
//ServiceHandlerGenericTransferData::checkLength ( uint32_t length, uint32_t minValue, uint32_t maxValue )
//{
//   return ((length >= minValue) && (length <= maxValue)) ? DIA_SUCCESS : DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
//}
//

} // namespace updownload

} // namespace dia
