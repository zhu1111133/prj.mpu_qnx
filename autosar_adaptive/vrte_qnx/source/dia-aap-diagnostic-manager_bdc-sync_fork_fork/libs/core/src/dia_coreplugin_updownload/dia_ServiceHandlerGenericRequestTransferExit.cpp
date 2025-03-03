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
#include "dia_ServiceHandlerGenericRequestTransferExit.h"
#include <dia_Factory.h>
#include <dia_defsUds.h>
#include <dia_UpDownloadManager.h>

namespace dia {

using namespace engine::defsUds;
namespace updownload {

ServiceHandlerGenericRequestTransferExit::ServiceHandlerGenericRequestTransferExit()
   : ServiceHandlerUDS( "dia_ServiceHandlerGenericRequestTransferExit", DIA_C_U8_UDS_SID_TRANSFER_EXIT )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

ServiceHandlerGenericRequestTransferExit::~ServiceHandlerGenericRequestTransferExit()
{
}

//----------------------------------------------------------------------

void ServiceHandlerGenericRequestTransferExit::vProcessRequest( const std::vector<tArgsType>& /*vecArgs*/ )
{
   DIA_TR_SCOPE();

   // extract the data from the received message
   uint8_t const* const pU8 = oDiagMsgBuffer().u8GetBuffer();

   std::vector<uint8_t> requestData;

   for( uint32_t pos = 0U; pos < oDiagMsgBuffer().u32GetDataLength(); ++pos )
   {
      requestData.push_back( pU8[pos] );
   }

   UpDownloadManager* pDnlManager = getInstanceOfUpDownloadManager();

   if( nullptr == pDnlManager )
   {
      // Sending back the negative answer
      DIA_TR_ERR( "FAILED (NO ACCESS TO DOWNLOAD MANAGER) !!" );
      vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
   }
   else
   {
      tDiaResult retCode = pDnlManager->transferExit( requestData );

      if( retCode != DIA_SUCCESS )
      {
         // Sending back the negative answer
         DIA_TR_ERR( "FAILED (TRANSFER EXIT REQUEST) !!" );
         vSendErrorCodeAsNRC( retCode );
      }
      else
      {
         // Sending back the positive answer
         DIA_TR_INF( "SUCCEEDED" );
         oDiagMsgBuffer().vSetPosResp();
         oDiagMsgBuffer().vSetDataLength( 1 );
         vResReadyAndQuit();
      }
   }
}

////----------------------------------------------------------------------
//
//tDiaResult
//ServiceHandlerGenericRequestTransferExit::validateData ( std::vector<uint8_t>& data )
//{
//   return ( data.size() != 1 ) ? DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT : DIA_SUCCESS;
//}
//

} // namespace updownload

} // namespace dia
