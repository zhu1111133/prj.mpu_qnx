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

#include <dia_ServiceHandlerGenericRequestDownload.h>
#include <dia_Factory.h>
#include <dia_defsUds.h>
#include <dia_UpDownloadManager.h>


namespace dia {

using namespace engine::defsUds;
namespace updownload {

//constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_SRV_ID     = 0U;
//constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_FMT_ID     = 1U;
constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_ADDRFMT_ID = 2U;
//constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_STARTADDR  = 3U;

ServiceHandlerGenericRequestDownload::ServiceHandlerGenericRequestDownload( /*uint8_t addrSizeInBytes, uint8_t uncomprMemSizeInBytes*/ )
   : ServiceHandlerUDS( "dia_ServiceHandlerGenericRequestDownload", DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

ServiceHandlerGenericRequestDownload::~ServiceHandlerGenericRequestDownload( void )
{
}

//----------------------------------------------------------------------

void ServiceHandlerGenericRequestDownload::vProcessRequest( const std::vector<tArgsType>& /*vecArgs*/ )
{
   DIA_TR_SCOPE();

   // extract the data from the received message
   uint8_t const* pU8 = oDiagMsgBuffer().u8GetBuffer();

   std::vector<uint8_t> requestData;

   for( uint32_t len = 0; len < oDiagMsgBuffer().u32GetDataLength(); ++len )
   {
      requestData.push_back( pU8[len] );
   }

   // Validate length of the UDS message as per the address and LengthFormatIdentifier
   bool       stopProcessing = false;
   tDiaResult retCode        = validateDataLen( requestData );

   if( retCode != DIA_SUCCESS )
   {
      // Sending back the Negative answer
      DIA_TR_ERR( "FAILED (DATA LENGTH VALIDATION) !!" );
      vSendErrorCodeAsNRC( retCode );
      stopProcessing = true;
   }

   if( !stopProcessing )
   {
      UpDownloadManager* pDnlManager = getInstanceOfUpDownloadManager();

      if( !pDnlManager )
      {
         // Sending back the Negative answer
         DIA_TR_ERR( "FAILED (NO ACCESS TO DOWNLOAD MANAGER) !!" );
         vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
         stopProcessing = true;
      }

      if( !stopProcessing )
      {
         retCode = pDnlManager->requestDownload( requestData );

         if( retCode != DIA_SUCCESS )
         {
            // Sending back the Negative answer
            DIA_TR_ERR( "FAILED (DATA DOWNLOAD REQUEST) !!" );
            vSendErrorCodeAsNRC( retCode );
            stopProcessing = true;
         }
      }

      if( !stopProcessing )
      {
         // Sending back the positive answer
         DIA_TR_INF( "SUCCEEDED" );
         const std::vector<uint8_t>* pResponseData = pDnlManager->getResponseData();

         if( nullptr == pResponseData )
         {
            // Sending back the Negative answer
            DIA_TR_ERR( "NO RESPONSE DATA AVAILABLE !!" );
            vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
         }
         else
         {
            DIA_TR_INF( "pResponseData-size()=%u", (uint32_t) pResponseData->size() );

            oDiagMsgBuffer().vSetPosResp();
            oDiagMsgBuffer().vSetDataLength( (uint32_t) ( pResponseData->size() + 1 ) );

            for( std::size_t j = 0; j < ( (uint32_t) pResponseData->size() ); j++ )
            {
               (void) oDiagMsgBuffer().vSetDataU8( uint32_t( j + 1 ), pResponseData->at( j ) );
            }

            vResReadyAndQuit();
         }
      }
   }
}

//----------------------------------------------------------------------

tDiaResult ServiceHandlerGenericRequestDownload::validateDataLen( const std::vector<uint8_t>& data )
{
   uint8_t  lengthOfUncrompressedMemorySize = ( data[DIA_C_U8_REQDNL_BYTEPOS_ADDRFMT_ID] & 0xF0 ) >> 4;
   uint8_t  lengthOfMemoryAddress           = data[DIA_C_U8_REQDNL_BYTEPOS_ADDRFMT_ID] & 0x0F;
   uint16_t length                          = 3U /* sid + format identifiers */ + lengthOfMemoryAddress + lengthOfUncrompressedMemorySize;

   return checkLength( (uint32_t) data.size(), length, length );
}

////-----------------------------------------------------------------------------

tDiaResult ServiceHandlerGenericRequestDownload::checkLength( uint32_t length, uint32_t minValue, uint32_t maxValue )
{
   return ( ( length >= minValue ) && ( length <= maxValue ) ) ? DIA_SUCCESS : DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
}

} // namespace updownload

} // namespace dia
