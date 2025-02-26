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

#include "dia_ServiceHandlerGenericRequestUpload.h"
#include <dia_Factory.h>
#include <dia_defsUds.h>
#include <dia_UpDownloadManager.h>
#include <dia_MicroCore.h>

namespace dia {

using namespace engine::defsUds;
namespace updownload {

//constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_SRV_ID     = 0U;
//constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_FMT_ID     = 1U;
constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_ADDRFMT_ID = 2U;
//constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_STARTADDR  = 3U;

ServiceHandlerGenericRequestUpload::ServiceHandlerGenericRequestUpload( /*uint8_t addrSizeInBytes, uint8_t uncomprMemSizeInBytes*/ )
   : ServiceHandlerUDS( "dia_ServiceHandlerGenericRequestUpload", DIA_C_U8_UDS_SID_REQUEST_DATA_UPLOAD ) //,
//     mCompressionMode(DIA_EN_DATA_COMPRESSION_NONE),
//     mEncryptionMode(DIA_EN_DATA_ENCRYPTION_NONE),
//     mLengthOfMemoryAddress(addrSizeInBytes),
//     mLengthOfUncrompressedMemorySize(uncomprMemSizeInBytes)
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

ServiceHandlerGenericRequestUpload::~ServiceHandlerGenericRequestUpload()
{
}

//----------------------------------------------------------------------

void ServiceHandlerGenericRequestUpload::vProcessRequest( const std::vector<tArgsType>& /*vecArgs*/ )
{
   DIA_TR_SCOPE();

   // extract the data from the received message
   uint8_t const* const pU8 = oDiagMsgBuffer().u8GetBuffer();

   std::vector<uint8_t> requestData;

   for( uint32_t pos = 0; pos < oDiagMsgBuffer().u32GetDataLength(); ++pos )
   {
      requestData.push_back( pU8[pos] );
   }

//   uint32_t startAddress = 0;
//   uint32_t shiftValue   = (mLengthOfMemoryAddress - 1) * 8;
//   for ( uint16_t i=0; i<mLengthOfMemoryAddress; i++ )
//   {
//      startAddress |= ((uint32_t) requestData[DIA_C_U8_REQDNL_BYTEPOS_STARTADDR+i]) << shiftValue;
//      shiftValue   -= 8;
//   }
//
//   uint32_t memSize = 0;
//   shiftValue   = (mLengthOfUncrompressedMemorySize - 1) * 8;
//   for ( uint16_t i=0; i<mLengthOfUncrompressedMemorySize; i++ )
//   {
//      memSize |= ((uint32_t) requestData[DIA_C_U8_REQDNL_BYTEPOS_STARTADDR + mLengthOfMemoryAddress+i]) << shiftValue;
//      shiftValue   -= 8;
//   }
//
//   DIA_TR_INF("StartAddress: 0x%08x",startAddress);
//   DIA_TR_INF("DataLength  : 0x%08x",memSize);

   // Validate length of the UDS message as per the address and LengthFormatIdentifier
   tDiaResult retCode        = validateDataLen( requestData );
   bool       stopProcessing = false;

   if( retCode != DIA_SUCCESS )
   {
      // Sending back the Negative answer
      DIA_TR_ERR( "FAILED (DATA LENGTH VALIDATION) !!" );

      if( ( nullptr != ukernel::getInstanceOfMicroCore() ) && ( nullptr != ukernel::getInstanceOfMicroCore()->getFactory() ) )
      {
         vSendErrorCodeAsNRC( retCode );
      }
      stopProcessing = true;
   }

   if( !stopProcessing )
   {
      UpDownloadManager* pUplManager = getInstanceOfUpDownloadManager();

      if( !pUplManager )
      {
         // Sending back the Negative answer
         DIA_TR_ERR( "FAILED (NO ACCESS TO DOWNLOAD MANAGER) !!" );

         if( ( nullptr != ukernel::getInstanceOfMicroCore() ) && ( nullptr != ukernel::getInstanceOfMicroCore()->getFactory() ) )
         {
            vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
         }
         stopProcessing = true;
      }

      if( !stopProcessing )
      {
         //   retCode = pDnlManager->requestUpload(startAddress,memSize);
         retCode = pUplManager->requestUpload( requestData );

         if( retCode != DIA_SUCCESS )
         {
            // Sending back the Negative answer
            DIA_TR_ERR( "FAILED (DATA UPLOAD REQUEST) !!" );

            if( ( nullptr != ukernel::getInstanceOfMicroCore() ) && ( nullptr != ukernel::getInstanceOfMicroCore()->getFactory() ) )
            {
               vSendErrorCodeAsNRC( retCode );
            }
            stopProcessing = true;
         }
      }

      if( !stopProcessing )
      {
         // Sending back the positive answer
         DIA_TR_INF( "SUCCEEDED" );
         const std::vector<uint8_t>* pResponseData = pUplManager->getResponseData();

         if( nullptr == pResponseData )
         {
            // Sending back the Negative answer
            DIA_TR_ERR( "NO RESPONSE DATA AVAILABLE !!" );

            if( ( nullptr != ukernel::getInstanceOfMicroCore() ) && ( nullptr != ukernel::getInstanceOfMicroCore()->getFactory() ) )
            {
               vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
            }
         }
         else
         {
            oDiagMsgBuffer().vSetPosResp();
            oDiagMsgBuffer().vSetDataLength( static_cast<uint32_t>( pResponseData->size() + 1U ) );

            // TODO: Prove
            for( std::size_t j = 0; j < pResponseData->size(); ++j )
            {
               (void) oDiagMsgBuffer().vSetDataU8( uint32_t( j + 1 ), pResponseData->at( j ) );
            }

            vResReadyAndQuit();
         }
      }
   }
}

//----------------------------------------------------------------------

tDiaResult ServiceHandlerGenericRequestUpload::validateDataLen( const std::vector<uint8_t>& data )
{
   uint8_t lengthOfUncrompressedMemorySize = ( data[DIA_C_U8_REQDNL_BYTEPOS_ADDRFMT_ID] & 0xF0 ) >> 4;
   uint8_t lengthOfMemoryAddress           = data[DIA_C_U8_REQDNL_BYTEPOS_ADDRFMT_ID] & 0x0F;

   uint16_t length = 3U /* sid + format identifiers */ + lengthOfMemoryAddress + lengthOfUncrompressedMemorySize;

   return checkLength( (uint32_t) data.size(), length, length );
}

////----------------------------------------------------------------------
//
//tDiaResult
//ServiceHandlerGenericRequestUpload::validateData ( std::vector<uint8_t>& data )
//{
//   uint8_t compressionMethod = (data[DIA_C_U8_REQDNL_BYTEPOS_FMT_ID] & 0xF0) >> 4;
//   uint8_t encryptionMethod  =  data[DIA_C_U8_REQDNL_BYTEPOS_FMT_ID] & 0x0F;
//
//   if ( mCompressionMode != compressionMethod ) return DIA_E_OUT_OF_RANGE;
//   if ( mEncryptionMode  != encryptionMethod  ) return DIA_E_OUT_OF_RANGE;
//
//   uint8_t lengthOfUncrompressedMemorySize = (data[DIA_C_U8_REQDNL_BYTEPOS_ADDRFMT_ID] & 0xF0) >> 4;
//   uint8_t lengthOfMemoryAddress           =  data[DIA_C_U8_REQDNL_BYTEPOS_ADDRFMT_ID] & 0x0F;
//
//   if ( mLengthOfUncrompressedMemorySize != lengthOfUncrompressedMemorySize ) return DIA_E_OUT_OF_RANGE;
//   if ( mLengthOfMemoryAddress  != lengthOfMemoryAddress  ) return DIA_E_OUT_OF_RANGE;
//
//   uint16_t length = 3 /* sid + format identifiers */ + lengthOfMemoryAddress + lengthOfUncrompressedMemorySize;
//
//   return checkLength((uint32_t) data.size(),length,length);
//}
//
////-----------------------------------------------------------------------------

tDiaResult ServiceHandlerGenericRequestUpload::checkLength( uint32_t length, uint32_t minValue, uint32_t maxValue )
{
   return ( ( length >= minValue ) && ( length <= maxValue ) ) ? DIA_SUCCESS : DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
}

} // namespace updownload

} // namespace dia
