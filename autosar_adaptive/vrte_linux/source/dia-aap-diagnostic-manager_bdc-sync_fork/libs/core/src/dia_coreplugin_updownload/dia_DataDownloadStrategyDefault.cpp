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
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_DataDownloadStrategyDefault.h"

#include "dia_Dataset.h"
#include "dia_DataDownloadManagerPlugin.h"

#include <dia_EngineServer.h>
#include <dia_EngineManager.h>
#include <dia_Session.h>
#include <dia_SessionController.h>

namespace dia {

namespace updownload {

//constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_SRV_ID = 0;
constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_FMT_ID     = 1U;
constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_ADDRFMT_ID = 2U;
constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_STARTADDR  = 3U;
//constexpr uint8_t DIA_C_U8_TRANSDATA_BYTEPOS_BSN     = 1U;

DataDownloadStrategyDefault::DataDownloadStrategyDefault( const std::string& name )
   : UpDownloadStrategyDatasets( name,
                                 DIA_C_U8_DATADOWNLOAD_DEFAULT_FORMAT_IDENTIFIER,
                                 DIA_C_U8_DATADOWNLOAD_DEFAULT_ADDRESS_AND_FORMAT_IDENTIFIER,
                                 DIA_C_U8_DATADOWNLOAD_DEFAULT_FMT_NUM_MEMORY_SIZE_BYTES,
                                 DIA_C_U8_DATADOWNLOAD_DEFAULT_FMT_NUM_MEMORY_ADDRESS_BYTES ),
     mLengthOfMemoryAddress( 4 ),
     mLengthOfUncrompressedMemorySize( 4 )
{
}

//-----------------------------------------------------------------------------

DataDownloadStrategyDefault::~DataDownloadStrategyDefault( void )
{
}

tDiaResult DataDownloadStrategyDefault::setup( void )
{
   DIA_TR_SCOPE();

   return registerSessionChange();
}

//-----------------------------------------------------------------------------

tDiaResult DataDownloadStrategyDefault::shutdown( void )
{
   DIA_TR_SCOPE();

   return unregisterSessionChange();
}

//-----------------------------------------------------------------------------


tDiaResult DataDownloadStrategyDefault::acceptEvent( dia_DataDownloadFSM::FsmEvent event, void* pArg )
{
   DIA_TR_SCOPE();

   if( !mpFSM )
   {
      return DIA_E_FSM_NOT_AVAILABLE;
   }

   mErrorCode = DIA_E_NO_ERROR;

   DIA_TR_INF( "State (before): %s, event = '%d'", mpFSM->getStateName(), event );
   mpFSM->acceptEvent( event, pArg );
   DIA_TR_INF( "State (after): %s", mpFSM->getStateName() );

   return mErrorCode;
}

//-----------------------------------------------------------------------------

tDiaResult DataDownloadStrategyDefault::requestDownload( const std::vector<uint8_t>& requestData )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = validateDataRequestUpDownload( requestData );

   if( retCode != DIA_SUCCESS )
   {
      DIA_TR_ERR( "FAILED (DATA VALIDATION) !!" );

      return retCode;
   }

   // extract the start address from the message buffer
   uint32_t startAddress = 0;
   uint32_t shiftValue   = ( mLengthOfMemoryAddress - 1 ) * 8;

   for( uint16_t i = 0; i < mLengthOfMemoryAddress; i++ )
   {
      startAddress |= ( (uint32_t) requestData[DIA_C_U8_REQDNL_BYTEPOS_STARTADDR + i] ) << shiftValue;
      shiftValue   -= 8;
   }

   // extract the dataset size from the message buffer
   uint32_t memSize = 0;

   shiftValue = ( mLengthOfUncrompressedMemorySize - 1 ) * 8;

   for( uint16_t i = 0; i < mLengthOfUncrompressedMemorySize; i++ )
   {
      memSize    |= ( (uint32_t) requestData[DIA_C_U8_REQDNL_BYTEPOS_STARTADDR + mLengthOfMemoryAddress + i] ) << shiftValue;
      shiftValue -= 8;
   }

   mRequestedStartAddress = startAddress;
   mRequestedMemSize      = memSize;
   DIA_TR_INF( "StartAddress: 0x%08x, DataLength: 0x%08x", startAddress, memSize );

   // reset the state machine (required in case that a download is already in progress)
   mpFSM->acceptEvent( dia_DataDownloadFSM::evIdle, 0 );

   return triggerDownload();
}

//-----------------------------------------------------------------------------

tDiaResult DataDownloadStrategyDefault::requestUpload( std::vector<uint8_t>& requestData )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = validateDataRequestUpDownload( requestData );

   if( retCode != DIA_SUCCESS )
   {
      DIA_TR_ERR( "FAILED (DATA VALIDATION) !!" );

      return retCode;
   }

   // extract the start address from the message buffer
   uint32_t startAddress = 0;
   uint32_t shiftValue   = ( mLengthOfMemoryAddress - 1 ) * 8;

   for( uint16_t i = 0; i < mLengthOfMemoryAddress; i++ )
   {
      startAddress |= ( (uint32_t) requestData[DIA_C_U8_REQDNL_BYTEPOS_STARTADDR + i] ) << shiftValue;
      shiftValue   -= 8;
   }

   // extract the dataset size from the message buffer
   uint32_t memSize = 0;

   shiftValue = ( mLengthOfUncrompressedMemorySize - 1 ) * 8;

   for( uint16_t i = 0; i < mLengthOfUncrompressedMemorySize; i++ )
   {
      memSize    |= ( (uint32_t) requestData[DIA_C_U8_REQDNL_BYTEPOS_STARTADDR + mLengthOfMemoryAddress + i] ) << shiftValue;
      shiftValue -= 8;
   }

   mRequestedStartAddress = startAddress;
   mRequestedMemSize      = memSize;
   DIA_TR_INF( "StartAddress: 0x%08x, DataLength: 0x%08x", startAddress, memSize );

   return triggerUpload();
}

//-----------------------------------------------------------------------------

tDiaResult DataDownloadStrategyDefault::transferData( std::vector<uint8_t>& requestData, std::vector<uint8_t>& responseData )
{
   DIA_TR_SCOPE();

   responseData.clear();

   mErrorCode = validateDataTransferData( requestData );

   if( mErrorCode != DIA_SUCCESS )
   {
      DIA_TR_ERR( "### transferData FAILED (DATA VALIDATION) mErrorCode=0x%08X", mErrorCode );

      return mErrorCode;
   }

   acceptEvent( dia_DataDownloadFSM::evDataTransferRx, (void*) &requestData );

   if( mErrorCode == DIA_E_NO_ERROR )  //lint !e774: Boolean always evaluates to true; gib2hi: Not true, because mErrorCode might have been changed in acceptEvent() call
   {
      for( std::size_t i = 0; i < mResponseData.size(); i++ )
      {
         responseData.push_back( mResponseData[i] );
      }
   }

   return mErrorCode;
}

//-----------------------------------------------------------------------------

tDiaResult DataDownloadStrategyDefault::transferExit( const std::vector<uint8_t>& requestData )
{
   DIA_TR_SCOPE();

   mErrorCode = validateDataTransferExit( requestData );

   if( mErrorCode != DIA_SUCCESS )
   {
      DIA_TR_ERR( "DataDownloadStrategyDefault: FAILED (DATA VALIDATION) !!" );

      return mErrorCode;
   }

   if( mpFSM )
   {
      mpFSM->acceptEvent( dia_DataDownloadFSM::evDataTransferExit, 0 );
   }

   return mErrorCode;
}

//----------------------------------------------------------------------

tDiaResult DataDownloadStrategyDefault::validateDataRequestUpDownload( const std::vector<uint8_t>& data )
{
   DIA_TR_SCOPE();

   uint8_t compressionMethod = ( data[DIA_C_U8_REQDNL_BYTEPOS_FMT_ID] & 0xF0 ) >> 4;
   uint8_t encryptionMethod  = data[DIA_C_U8_REQDNL_BYTEPOS_FMT_ID] & 0x0F;

   if( mCompressionMode != compressionMethod )
   {
      return DIA_E_OUT_OF_RANGE;
   }

   if( mEncryptionMode != encryptionMethod )
   {
      return DIA_E_OUT_OF_RANGE;
   }

   uint8_t lengthOfUncrompressedMemorySize = ( data[DIA_C_U8_REQDNL_BYTEPOS_ADDRFMT_ID] & 0xF0 ) >> 4;
   uint8_t lengthOfMemoryAddress           = data[DIA_C_U8_REQDNL_BYTEPOS_ADDRFMT_ID] & 0x0F;

   if( mLengthOfUncrompressedMemorySize != lengthOfUncrompressedMemorySize )
   {
      return DIA_E_OUT_OF_RANGE;
   }

   if( mLengthOfMemoryAddress != lengthOfMemoryAddress )
   {
      return DIA_E_OUT_OF_RANGE;
   }

   size_t length = 3 /* sid + format identifiers */ + lengthOfMemoryAddress + lengthOfUncrompressedMemorySize;

   return checkLength( data.size(), length, length );
}

//----------------------------------------------------------------------

tDiaResult DataDownloadStrategyDefault::validateDataTransferData( const std::vector<uint8_t>& data ) const
{
   DIA_TR_SCOPE();

   // check if request contains no data
   if( mIsDownloadActive )
   {
      if( data.size() <= 2 )
      {
         DIA_TR_ERR( "### validateDataTransferData(download): DIA_E_OUT_OF_RANGE size=%d", data.size() );

         return DIA_E_OUT_OF_RANGE;
      }
   }
   else
   {
      if( data.size() < 2 )
      {
         DIA_TR_ERR( "### validateDataTransferData(upload): DIA_E_OUT_OF_RANGE size=%d", data.size() );

         return DIA_E_OUT_OF_RANGE;
      }
   }

   // check if a up- or download was requested before
   if( !mRequestedDataset )
   {
      DIA_TR_ERR( "### validateDataTransferData: DIA_E_SEQUENCE_ERROR" );

      return DIA_E_SEQUENCE_ERROR;
   }

   return DIA_SUCCESS;
}

//----------------------------------------------------------------------

tDiaResult DataDownloadStrategyDefault::validateDataTransferExit( const std::vector<uint8_t>& data ) const
{
   DIA_TR_SCOPE();

   tDiaResult retVal;

   retVal = ( data.size() != 1 ) ? DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT : DIA_SUCCESS;

   if( DIA_SUCCESS != retVal )
   {
      DIA_TR_ERR( "### validateDataTransferExit: DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT" );
   }

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult DataDownloadStrategyDefault::checkLength( const size_t length, const size_t minValue, const size_t maxValue ) const
{
   DIA_TR_SCOPE();

   tDiaResult retVal;

   retVal = ( ( length >= minValue ) && ( length <= maxValue ) ) ? DIA_SUCCESS : DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;

   if( DIA_SUCCESS != retVal )
   {
      DIA_TR_ERR( "### checkLength: DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT" );
   }

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult DataDownloadStrategyDefault::registerSessionChange( void )
{
   DIA_TR_SCOPE();

   tDiaResult retVal = DIA_FAILED;

   engine::EngineServer* pEngine = nullptr;

   if( ( engine::getInstanceOfEngineManager()->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &pEngine ) == DIA_SUCCESS ) && pEngine )
   {
      if( pEngine->getSessionController()->addListener( this ) )
      {
         retVal = DIA_SUCCESS;
      }
   }

   if( DIA_SUCCESS != retVal )
   {
      DIA_TR_ERR( "!!! DataDownloadStrategyDefault::registerSessionChange => ERROR: Unable to register for Session changes" );
   }

   return retVal;
}

//-----------------------------------------------------------------------------

void DataDownloadStrategyDefault::vOnSessionChanged( uint8_t f_newSessionId, uint8_t f_oldSessionId )
{
   DIA_TR_SCOPE();

   //terminate DataDownload if session changed to default session
   if( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT == f_newSessionId )
   {
      if( mpFSM )
      {
         DIA_TR_INF( "DataDownloadStrategyDefault session change from %d to %d in state '%s'", f_oldSessionId, f_newSessionId, mpFSM->getStateName() );

         mpFSM->acceptEvent( dia_DataDownloadFSM::evSessionChange, 0 );
      }
      else
      {
         DIA_TR_ERR( "DataDownloadStrategyDefault::vOnSessionChanged => ERROR: FSM IS NULL!!!" );
      }
   }
}

//-----------------------------------------------------------------------------

tDiaResult DataDownloadStrategyDefault::unregisterSessionChange( void )
{
   DIA_TR_SCOPE();

   tDiaResult retVal = DIA_FAILED;

   engine::EngineServer* pEngine = 0;

   if( ( engine::getInstanceOfEngineManager()->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &pEngine ) == DIA_SUCCESS ) && pEngine )
   {
      if( pEngine->getSessionController()->removeListener( this ) )
      {
         retVal = DIA_SUCCESS;
      }
   }

   if( DIA_SUCCESS != retVal )
   {
      DIA_TR_ERR( "!!! DataDownloadStrategyDefault::unregisterSessionChange => ERROR: Unable to deregister for Session changes" );
   }

   return retVal;
}

} // namespace updownload

} // namespace dia
