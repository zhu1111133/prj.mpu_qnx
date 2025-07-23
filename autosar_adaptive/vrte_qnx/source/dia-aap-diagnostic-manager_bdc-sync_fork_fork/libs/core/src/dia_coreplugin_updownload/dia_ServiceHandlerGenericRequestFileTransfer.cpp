/*!
 * \file
 *
 * \brief      Service handler for service $38 (RequestFileTransfer)
 *
 * \details    Service handler for service $38 (RequestFileTransfer)
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include "dia_ServiceHandlerGenericRequestFileTransfer.h"
#include <dia_Factory.h>
#include <dia_defsUds.h>
#include <dia_UpDownloadManager.h>
#include <dia_utilities.h>

namespace dia {

using namespace engine::defsUds;
namespace updownload {

//constexpr uint8_t DIA_C_U8_REQFTRANS_BYTEPOS_SRV_ID                    = 0U;
//constexpr uint8_t DIA_C_U8_REQFTRANS_BYTEPOS_MODE_OF_OPERATION         = 1U;
//constexpr uint8_t DIA_C_U8_REQFTRANS_BYTEPOS_FILE_PATH_AND_NAME_LENGTH = 2U;
//constexpr uint8_t DIA_C_U8_REQFTRANS_BYTEPOS_FILE_PATH_AND_NAME        = 4U;

ServiceHandlerGenericRequestFileTransfer::ServiceHandlerGenericRequestFileTransfer()
   : ServiceHandlerUDS( "dia_ServiceHandlerGenericRequestFileTransfer", DIA_C_U8_UDS_SID_REQUEST_FILE_TRANSFER )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

ServiceHandlerGenericRequestFileTransfer::~ServiceHandlerGenericRequestFileTransfer()
{
}

//----------------------------------------------------------------------

void ServiceHandlerGenericRequestFileTransfer::vProcessRequest( const std::vector<tArgsType>& /*vecArgs*/ )
{
   DIA_TR_SCOPE();

   // extract the data from the received message
   uint8_t const* const pMessageBuffer = oDiagMsgBuffer().u8GetBuffer();

   std::vector<uint8_t> requestData;

   requestData.reserve( oDiagMsgBuffer().u32GetDataLength() );
   std::copy( pMessageBuffer, &pMessageBuffer[oDiagMsgBuffer().u32GetDataLength()], std::back_inserter( requestData ) );

   UpDownloadManager* pUpDnlManager = getInstanceOfUpDownloadManager();

   if( nullptr == pUpDnlManager )
   {
      // Sending back the Negative answer
      DIA_TR_ERR( "FAILED (NO ACCESS TO DOWNLOAD MANAGER) !!" );
      vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
   }
   else
   {
      DIA_TR_INF( "PROCESSING TRANSFER FILE REQUEST: \"%s\"", ukernel::utils::bin2str( requestData, ' ', ukernel::utils::defaultMaxNumberOfBytesToBeTraced ).c_str() );

      tDiaResult retCode = pUpDnlManager->requestFileTransfer( requestData );

      if( retCode != DIA_SUCCESS )
      {
         // Sending back the negative answer
         DIA_TR_ERR( "FAILED (FILE TRANSFER REQUEST) !!" );
         vSendErrorCodeAsNRC( retCode );
      }
      else
      {
         // Sending back the positive answer
         DIA_TR_INF( "SUCCEEDED" );
         const std::vector<uint8_t>* pResponseData = pUpDnlManager->getResponseData();

         if( !pResponseData )
         {
            // Sending back the negative answer
            DIA_TR_ERR( "NO RESPONSE DATA AVAILABLE !!" );
            vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
         }
         else
         {
            oDiagMsgBuffer().vSetPosResp();
            oDiagMsgBuffer().vSetDataLength( (uint32_t) ( pResponseData->size() + 1 ) );

            for( size_t j = 0U; j < pResponseData->size(); j++ )
            {
               (void) oDiagMsgBuffer().vSetDataU8( uint32_t( j + 1 ), pResponseData->at( j ) );
            }

            vResReadyAndQuit();
         }
      }
   }
}

} // namespace updownload

} // namespace dia
