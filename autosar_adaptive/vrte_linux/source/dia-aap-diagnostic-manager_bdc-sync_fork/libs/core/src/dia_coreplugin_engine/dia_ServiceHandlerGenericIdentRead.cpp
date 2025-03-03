/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
// TTFis: DIA_REQ UDS 03 22 00 47
// TTFis: DIA_REQ GMLAN 02 1A 42

#include "dia_ServiceHandlerGenericIdentRead.h"
#include "dia_defsUds.h"
#include "dia_PropertyManager.h"
#include "dia_MessageBuffer.h"
#include <dia_Factory.h>

#define DIA_U32_READDATA_BY_ID_REQUEST_LENGTH   ( (uint32_t) ( 1 + mDIDLen ) )

namespace dia {

namespace engine {

ServiceHandlerGenericIdentRead::ServiceHandlerGenericIdentRead( const char* name, uint8_t sid, uint8_t did )
   : ukernel::Object(),
     ServiceHandlerUDS( name, sid, (uint8_t) did )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

ServiceHandlerGenericIdentRead::ServiceHandlerGenericIdentRead( const char* name, uint8_t sid, uint16_t did )
   : ukernel::Object(),
     ServiceHandlerUDS( name, sid, did )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

ServiceHandlerGenericIdentRead::~ServiceHandlerGenericIdentRead( void )
{
}

//-----------------------------------------------------------------------------

void ServiceHandlerGenericIdentRead::vProcessRequest( const std::vector<tArgsType>& vecArgs )
{
   DIA_TR_SCOPE();

   // data length contains sid and DID --> 3 bytes
   uint32_t const dataLength = oDiagMsgBuffer().u32GetDataLength();

   if( dataLength != ( DIA_U32_READDATA_BY_ID_REQUEST_LENGTH ) )// one additional byte contains the message length
   {
      DIA_TR_ERR( "INVALID LENGTH. EXPECTED %d B BUT RECEIVED %d B !", ( DIA_U32_READDATA_BY_ID_REQUEST_LENGTH + 1 ), dataLength );
      vSendErrorCodeAsNRC( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );

      return;
   }

   if( vecArgs.size() )
   {
      uint32_t propID = VoidCast<uint32_t>( vecArgs[0] );

      // data memory
      std::vector<uint8_t> dataVec;

      tDiaResult retCode = props::getProperty( propID, dataVec );

      if( retCode == DIA_SUCCESS )
      {
         DIA_TR_INF( "- dataVec.size() %d (new data).", dataVec.size() );

         // Sending back the positive answer
         oDiagMsgBuffer().vSetPosResp();
         oDiagMsgBuffer().vSetDataLength( static_cast<uint32_t>( DIA_U32_READDATA_BY_ID_REQUEST_LENGTH + dataVec.size() ) );

         for( size_t i = 0; i < dataVec.size(); ++i )
         {
            (void) oDiagMsgBuffer().vSetDataU8( static_cast<uint32_t>( DIA_U32_READDATA_BY_ID_REQUEST_LENGTH + i ), dataVec[i] );
         }

         vResReadyAndQuit();
      }
      else
      {
         DIA_TR_ERR( "UNABLE TO READ ITEM (READ OPERATION FAILED) !!" );
         vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
      }
   }
   else
   {
      DIA_TR_ERR( "UNABLE TO READ ITEM (PROPERTY NOT PASSED AS PARAMETER !!" );
      vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
   }
}

} // namespace engine

} // namespace dia
