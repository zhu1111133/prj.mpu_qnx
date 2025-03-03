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

// TTFis: DIA_REQ UDS 0B 2E 00 47 31 32 33 34 35 36 37 00

#include <dia_ServiceHandlerGenericIdentWrite.h>
#include "dia_defsUds.h"
#include "dia_PropertyManager.h"
#include "dia_MessageBuffer.h"
#include <dia_MicroCore.h>
#include <dia_Factory.h>
#include <cstring>

namespace dia {

using namespace engine::defsUds;
namespace engine {

constexpr uint16_t DATA_START = 3U;

ServiceHandlerGenericIdentWrite::ServiceHandlerGenericIdentWrite( const char* name, uint8_t sid, uint8_t did )
   : ukernel::Object(),
     ServiceHandlerUDS( name, sid, (uint8_t) did )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

ServiceHandlerGenericIdentWrite::ServiceHandlerGenericIdentWrite( const char* name, uint8_t sid, uint16_t did )
   : ukernel::Object(),
     ServiceHandlerUDS( name, sid, did )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

ServiceHandlerGenericIdentWrite::~ServiceHandlerGenericIdentWrite( void )
{
}

//-----------------------------------------------------------------------------


void ServiceHandlerGenericIdentWrite::vProcessRequest( const std::vector<tArgsType>& vecArgs )
{
   DIA_TR_SCOPE();

   /* SrvHandler Defines according to CDD-File */
   constexpr uint8_t MSG_DATA_OFFSET = 3U;                        // bytes following sid and did

   /*------------------------------------------*/

   if( vecArgs.empty() )
   {
      // Sending back the Negative answer
      DIA_TR_ERR( "FAILED (Property Not Available) !!" );
      vSendNegativeResponse( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );

      return;
   }

   // extract the data from the received message
   uint8_t const* pU8                                    = oDiagMsgBuffer().u8GetBuffer() + MSG_DATA_OFFSET;
   uint32_t       dataLen                                = oDiagMsgBuffer().u32GetDataLength() - MSG_DATA_OFFSET;
   uint8_t        u8propData[props::DIA_PROP_LENGTH_MAX] = { 0 };

   // initialize the data memory
   (void) ::memset( u8propData, 0, props::DIA_PROP_LENGTH_MAX );

   // copy until end of msg. (max ms length == 240B) or '\0' (0x0)
   uint32_t u32EleCount = 0;

   if( dataLen > props::DIA_PROP_LENGTH_MAX )
   {
      DIA_TR_ERR( "dataLen (%lu) of Msg is larger than MaxLen (%lu)", dataLen, props::DIA_PROP_LENGTH_MAX );
      dataLen = props::DIA_PROP_LENGTH_MAX;
   }

   for( ; u32EleCount < dataLen; ++u32EleCount )
   {
      u8propData[u32EleCount] = pU8[u32EleCount];
      //DIA_TR_INF("u8propData[%d] 0x%02x", u16EleCount, u8propData[u16EleCount]);
   }

   tDiaResult retCode = validateData( u8propData, u32EleCount );

   if( retCode != DIA_SUCCESS )
   {
      // Sending back the Negative answer
      DIA_TR_ERR( "FAILED (DATA VALIDATION) !!" );
      vSendErrorCodeAsNRC( retCode );

      return;
   }

   bool       writeFailed   = false;
   tDiaResult setPropResult = DIA_FAILED;

   for( std::size_t i = 0; i < vecArgs.size(); ++i )
   {
      uint32_t propID = VoidCast<uint32_t>( vecArgs[i] );

      tDiaResult tmpResult = props::setProperty( propID, u8propData, static_cast<uint32_t>( u32EleCount ) );

      if( DIA_SUCCESS != tmpResult )
      {
         DIA_TR_ERR( "set ERROR CODE 0x%08X.", tmpResult );
         writeFailed   = true;
         setPropResult = tmpResult;
      }
   }

   if( writeFailed )
   {
      // Sending back the Negative answer
      DIA_TR_ERR( "FAILED (WRITE DATA TO PERSISTENT MEMORY) !!" );
      vSendNegativeResponse( ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT == setPropResult ) ? DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT : DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );

      return;
   }

   // Sending back the positive answer
   DIA_TR_INF( "SUCCEEDED" );
   oDiagMsgBuffer().vSetPosResp();
   oDiagMsgBuffer().vSetDataLength( DATA_START );
   vResReadyAndQuit();
}

//-----------------------------------------------------------------------------

tDiaResult ServiceHandlerGenericIdentWrite::checkLength( uint32_t length, uint32_t minValue, uint32_t maxValue )
{
   DIA_TR_SCOPE();

   return ( ( length >= minValue ) && ( length <= maxValue ) ) ? DIA_SUCCESS : DIA_FAILED;
}

//-----------------------------------------------------------------------------

tDiaResult ServiceHandlerGenericIdentWrite::checkASCII( const uint8_t data[], uint16_t length, uint16_t offset, uint16_t numBytes )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_SUCCESS;

   if( ( offset >= length ) || ( ( offset + numBytes ) > length ) )
   {
      return DIA_FAILED;
   }

   for( uint16_t i = offset; i < ( offset + numBytes ); i++ )
   {
      if( data[i] > 127 )
      {
         retCode = DIA_FAILED;
         break;
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------

//tDiaResult
//ServiceHandlerGenericIdentWrite::checkBCD ( const uint8_t data[], uint16_t length, uint16_t offset, uint16_t count )
//{
//   DIA_TR_SCOPE();
//
//   tDiaResult retCode = DIA_SUCCESS;
//
//   if ( (offset >= length) || ((offset + count) > length) ) return DIA_FAILED;
//
//   for ( uint16_t i=offset; i<(offset+count); i++ )
//   {
//      if ( data[i] > 127 )
//      {
//         retCode = DIA_FAILED;
//         break;
//      }
//   }
//
//   return retCode;
//}
//
//-----------------------------------------------------------------------------

tDiaResult ServiceHandlerGenericIdentWrite::checkZeroTerminated( const uint8_t data[], uint32_t length )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   for( uint32_t i = 0; i < length; i++ )
   {
      if( data[i] == '\0' )
      {
         retCode = DIA_SUCCESS;
         break;
      }
   }

   return retCode;
}

} // namespace engine

} // namespace dia
