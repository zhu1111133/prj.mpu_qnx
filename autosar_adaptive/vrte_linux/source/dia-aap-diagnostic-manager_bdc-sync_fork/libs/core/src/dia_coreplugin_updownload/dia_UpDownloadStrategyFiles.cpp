/*!
 * \file
 *
 * \brief      Upload and download strategy used for service $38 (RequestFileTransfer)
 *
 * \details    Abstract upload and download strategy used for service $34 (RequestDownload) and $35 (RequestUpload)
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload
 *
 * \copyright  (c) 2012-2017 Robert Bosch GmbH. All rights reserved.
 */

#include "dia_UpDownloadStrategyFiles.h"
#include "dia_UpDownloadManager.h"
#include <dia_EngineServer.h>
#include <dia_EngineManager.h>
#include <dia_Session.h>
#include <dia_SessionController.h>

#include "dia_utilities.h"
#include "dia_File.h"

#include <string.h>

namespace dia {

namespace updownload {

constexpr uint32_t DIA_C_U32_REQ_FILE_TRANSFER_LOOKUP_KEY = 0x00010000U;                // 0x000abbcc --> a=1: File Transfer, bb: Format ID, cc: addrFormat ID

constexpr uint8_t DIA_C_U8_REQDNL_MIN_LENGTH = 4U;

//constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_SRV_ID                         = 0U;
constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_MODE_OF_OPERATION         = 1U;
constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_FILE_PATH_AND_NAME_LENGTH = 2U;

constexpr uint8_t DIA_C_U8_TRANSDATA_BYTEPOS_BSN = 1U;

//-----------------------------------------------------------------------------

UpDownloadStrategyFiles::UpDownloadStrategyFiles( const std::string& name, uint16_t blockByteNum, uint16_t maxBytes )
   : UpDownloadStrategy( name, blockByteNum, maxBytes ),
     mpFSM( nullptr ),
     mErrorCode( DIA_E_NO_ERROR ),
     mModeOfOperation( DIA_EN_MODE_OF_OPERATION_UNKNOWN ),
     mFilePathAndNameLength( 0 ),
     mFileSizeParameterLength( 0 ),
     mDataFormatIdentifier( 0 ),
     mSizeInBytes( 0 ),
     mBSN( DIA_C_U16_INVALID_BLOCK_SEQUENCE_NUMBER ),
     mIsDataTransferActive( false ),
     mIsDownloadActive( false ),
     mIsDataTransferComplete( false ),
     mpByteBufferDownload( nullptr ),
     mWritePosition( 0 ),
     mNumOfBytesReceived( 0 ),
     mReadPosition( 0 ),
     mNumOfBytesTransmitted( 0 )
{
   DIA_TR_SCOPE();

   // create the state machine object
   if( !( dia_FileTransferFSM::Fsm::createFSM( &mpFSM, this ) ) )
   {
      DIA_TR_INF( "### STATE MACHINE INITIALIZATION FAILED ###" );
   }
}

//-----------------------------------------------------------------------------

//UpDownloadStrategyFiles::UpDownloadStrategyFiles ( const char* name )
//   : UpDownloadStrategy(name),
//     mpFSM(0),
//     mErrorCode(DIA_E_NO_ERROR),
//     mModeOfOperation(DIA_EN_MODE_OF_OPERATION_UNKNOWN),
//     mFilePathAndNameLength(0),
//     mFileSizeParameterLength(0),
//     mDataFormatIdentifier(0),
//     mSizeInBytes(0),
//     mBSN(DIA_C_U16_INVALID_BLOCK_SEQUENCE_NUMBER),
//     mIsDataTransferActive(false),
//     mIsDataTransferComplete(false),
//     mpByteBufferDownload(0),
//     mWritePosition(0),
//     mNumOfBytesReceived(0),
//     mReadPosition(0),
//     mNumOfBytesTransmitted(0)
//
//{
//   DIA_TR_SCOPE();
//
//   // create the state machine object
//   if ( !(dia_FileTransferFSM::Fsm::createFSM(&mpFSM,this)) )
//   {
//      DIA_TR_INF( "### STATE MACHINE INITIALIZATION FAILED ###");
//   }
//}

//-----------------------------------------------------------------------------

UpDownloadStrategyFiles::~UpDownloadStrategyFiles( void )
{
//   _BP_TRY_BEGIN
//   {
   delete mpFSM;
   mpFSM = nullptr;

   if( mpByteBufferDownload )
   {
      delete []mpByteBufferDownload;
      mpByteBufferDownload = nullptr;
   }

//   }
//   _BP_CATCH_ALL
//   {
//      DIA_TR_ERR("EXCEPTION CAUGHT !!!");
//      DIA_ASSERT_ALWAYS();
//   }
//   _BP_CATCH_END
}

//-----------------------------------------------------------------------------

tDiaResult UpDownloadStrategyFiles::setup( void )
{
   DIA_TR_SCOPE();

   tDiaResult retVal = DIA_FAILED;

   engine::EngineServer* pEngine = 0;

   if( ( engine::getInstanceOfEngineManager()->queryEngineServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &pEngine ) == DIA_SUCCESS ) && pEngine )
   {
      if( pEngine->getSessionController()->addListener( this ) )
      {
         retVal = DIA_SUCCESS;
      }
   }

   if( DIA_SUCCESS != retVal )
   {
      DIA_TR_ERR( "!!! Unable to register for Session changes" );
   }

   return retVal;
}

//-----------------------------------------------------------------------------

tDiaResult UpDownloadStrategyFiles::tearDown( void )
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
      DIA_TR_ERR( "!!! Unable to deregister for Session changes" );
   }

   return retVal;
}

//-----------------------------------------------------------------------------

void UpDownloadStrategyFiles::vOnSessionChanged( uint8_t f_newSessionId, uint8_t f_oldSessionId )
{
   DIA_TR_SCOPE();

   //terminate FileTransfer if session changed to default session
   if( engine::defsUds::DIA_C_U8_UDS_SESSION_DEFAULT == f_newSessionId )
   {
      if( mpFSM )
      {
         DIA_TR_INF( "session change from %d to %d in state '%s'", f_oldSessionId, f_newSessionId, mpFSM->getStateName() );

         mpFSM->acceptEvent( dia_FileTransferFSM::evSessionChange, 0 );
      }
      else
      {
         DIA_TR_ERR( "FSM IS NULL!!!" );
      }
   }
}

//-----------------------------------------------------------------------------


uint32_t UpDownloadStrategyFiles::getID( void )
{
   return DIA_C_U32_REQ_FILE_TRANSFER_LOOKUP_KEY;
}

//-----------------------------------------------------------------------------

tDiaResult UpDownloadStrategyFiles::acceptEvent( dia_FileTransferFSM::FsmEvent event, void* pArg )
{
   DIA_TR_SCOPE();

   if( !mpFSM )
   {
      return DIA_E_FSM_NOT_AVAILABLE;
   }

   mErrorCode = DIA_E_NO_ERROR;

   DIA_TR_INF( "State (before): %s, event = '%s'", mpFSM->getStateName(), dia_FileTransferFSM::getEventName( event ) );
   mpFSM->acceptEvent( event, pArg );
   DIA_TR_INF( "State (after): %s", mpFSM->getStateName() );

   return mErrorCode;
}

//-----------------------------------------------------------------------------

tDiaResult UpDownloadStrategyFiles::requestFileTransfer( std::vector<uint8_t>& requestData )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "RECEIVED FILE TRANSFER REQUEST: %s", ukernel::utils::bin2str( requestData, ' ', ukernel::utils::defaultMaxNumberOfBytesToBeTraced ).c_str() );

   tDiaResult retCode = validateDataRequestFileTransfer( requestData );

   if( retCode != DIA_SUCCESS )
   {
      DIA_TR_ERR( "FAILED (DATA VALIDATION) !!" );

      return retCode;
   }

   // at this point we know that the request is valid and can be processed
   return triggerFileTransfer();
}

//-----------------------------------------------------------------------------

tDiaResult UpDownloadStrategyFiles::transferData( std::vector<uint8_t>& requestData, std::vector<uint8_t>& responseData )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "RECEIVED DATA TRANSFER REQUEST: %s", ukernel::utils::bin2str( requestData, ' ', ukernel::utils::defaultMaxNumberOfBytesToBeTraced ).c_str() );

   responseData.clear();

   mErrorCode = validateDataTransferData( requestData );

   if( mErrorCode != DIA_SUCCESS )
   {
      DIA_TR_ERR( "### transferData FAILED (DATA VALIDATION) mErrorCode=0x%08X", mErrorCode );

      return mErrorCode;
   }

   acceptEvent( dia_FileTransferFSM::evDataTransferRx, (void*) &requestData );

   if( mErrorCode == DIA_E_NO_ERROR )  //lint !e774: Boolean always evaluates to true; gib2hi: Not true, because mErrorCode might have been changed in acceptEvent() call
   {
      std::copy( mResponseData.begin(), mResponseData.end(), std::back_inserter( responseData ) );
   }

   return mErrorCode;
}

//-----------------------------------------------------------------------------

tDiaResult UpDownloadStrategyFiles::transferExit( std::vector<uint8_t> const& requestData )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "RECEIVED TRANSFER EXIT REQUEST: %s", ukernel::utils::bin2str( requestData, ' ', ukernel::utils::defaultMaxNumberOfBytesToBeTraced ).c_str() );

   mErrorCode = validateDataTransferExit( requestData );

   if( mErrorCode != DIA_SUCCESS )
   {
      DIA_TR_ERR( "UpDownloadStrategyFiles: FAILED (DATA VALIDATION) !!" );

      return mErrorCode;
   }

   if( mpFSM )
   {
      mpFSM->acceptEvent( dia_FileTransferFSM::evDataTransferExit, 0 );
   }

   return mErrorCode;
}

//----------------------------------------------------------------------

tDiaResult UpDownloadStrategyFiles::validateDataRequestFileTransfer( const std::vector<uint8_t>& data )
{
   DIA_TR_SCOPE();

   if( DIA_C_U8_REQDNL_MIN_LENGTH > data.size() )
   {
      return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
   }

   if( DIA_EN_MODE_OF_OPERATION_UNKNOWN == data[DIA_C_U8_REQDNL_BYTEPOS_MODE_OF_OPERATION] )
   {
      return DIA_E_OUT_OF_RANGE;
   }

   if( DIA_EN_MODE_OF_OPERATION_COUNT <= data[DIA_C_U8_REQDNL_BYTEPOS_MODE_OF_OPERATION] )
   {
      return DIA_E_OUT_OF_RANGE;
   }

   mModeOfOperation = (enModeOfOperation) data[DIA_C_U8_REQDNL_BYTEPOS_MODE_OF_OPERATION];
   DIA_TR_INF( "RequestFileTransfer: ModeOfOperation       = 0x%02x", mModeOfOperation );

   mFilePathAndNameLength = size_t ( data[DIA_C_U8_REQDNL_BYTEPOS_FILE_PATH_AND_NAME_LENGTH] << 8 );
   mFilePathAndNameLength = size_t ( mFilePathAndNameLength + size_t ( data[DIA_C_U8_REQDNL_BYTEPOS_FILE_PATH_AND_NAME_LENGTH + DIA_C_U8_REQDNL_BYTEPOS_MODE_OF_OPERATION] ) );

   DIA_TR_INF( "RequestFileTransfer: FilePathAndNameLength = 0x%04x (%d)", mFilePathAndNameLength, mFilePathAndNameLength );

   if( data.size() < ( DIA_C_U8_REQDNL_MIN_LENGTH + mFilePathAndNameLength ) )
   {
      return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
   }

   readFilePathAndName( data );

   tDiaResult retCode = DIA_SUCCESS;

   switch( mModeOfOperation )
   {
      case DIA_EN_MODE_OF_OPERATION_ADD_FILE:
      case DIA_EN_MODE_OF_OPERATION_REPLACE_FILE:
         retCode = validateDataFormatIdentifier( data );

         if( retCode == DIA_SUCCESS )
         {
            retCode = validatefileSizeParameterLength( data );
         }
         break;

      case DIA_EN_MODE_OF_OPERATION_DELETE_FILE:
      case DIA_EN_MODE_OF_OPERATION_READ_DIR:

         if( data.size() > ( DIA_C_U8_REQDNL_MIN_LENGTH + mFilePathAndNameLength ) )
         {
            retCode = DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
         }
         break;

      case DIA_EN_MODE_OF_OPERATION_READ_FILE:
         retCode = validateDataFormatIdentifier( data );

         if( retCode == DIA_SUCCESS )
         {
            if( data.size() > ( DIA_C_U8_REQDNL_MIN_LENGTH + mFilePathAndNameLength + 1 ) )
            {
               retCode = DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
            }
         }
         break;

      default:
         DIA_TR_INF( "INVALID MODE OF OPERATION !!!" );
         retCode = DIA_FAILED;
         break;
   }

   DIA_TR_INF( "retCode = 0x%08x", retCode );

   return retCode;
}

//----------------------------------------------------------------------

void UpDownloadStrategyFiles::readFilePathAndName( const std::vector<uint8_t>& data )
{
   DIA_TR_SCOPE();

   std::vector<uint8_t> vecFilePathAndName;

   uint8_t j = DIA_C_U8_REQDNL_MIN_LENGTH;

   for( size_t i = 0; i < mFilePathAndNameLength; i++ )
   {
      vecFilePathAndName.push_back( data[j] );
      ++j;
   }

   vecFilePathAndName.push_back( '\0' );
   mFilePathAndName = ukernel::utils::vector2string( vecFilePathAndName );

   size_t      found = mFilePathAndName.find_last_of( "/\\" );
   std::string fileName( mFilePathAndName.substr( found + 1 ) );
   std::string filePath( mFilePathAndName.substr( 0, found ) );

   DIA_TR_INF( "RequestFileTransfer: mFilePathAndName      = \"%s\", path = \"%s\", fileName = \"%s\"", mFilePathAndName.c_str(), filePath.c_str(), fileName.c_str() );
}

//----------------------------------------------------------------------

tDiaResult UpDownloadStrategyFiles::validateDataFormatIdentifier( const std::vector<uint8_t>& data )
{
   DIA_TR_SCOPE();

   if( data.size() < ( DIA_C_U8_REQDNL_MIN_LENGTH + mFilePathAndNameLength + 1 ) )
   {
      return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
   }

   size_t dataPos = DIA_C_U8_REQDNL_MIN_LENGTH + mFilePathAndNameLength;

   mDataFormatIdentifier = data[dataPos];
   uint8_t compressionMethod = ( mDataFormatIdentifier & 0xF0 ) >> 4;
   uint8_t encryptionMethod  = mDataFormatIdentifier & 0x0F;

   DIA_TR_INF( "RequestFileTransfer: compressionMethod     = 0x%02x, mCompressionMode = 0x%02x", compressionMethod, mCompressionMode );
   DIA_TR_INF( "RequestFileTransfer: encryptionMethod      = 0x%02x, mEncryptionMode  = 0x%02x", encryptionMethod, mEncryptionMode );

   if( mCompressionMode != compressionMethod )
   {
      return DIA_E_OUT_OF_RANGE;
   }

   if( mEncryptionMode != encryptionMethod )
   {
      return DIA_E_OUT_OF_RANGE;
   }

   return DIA_SUCCESS;
}

//----------------------------------------------------------------------

tDiaResult UpDownloadStrategyFiles::validatefileSizeParameterLength( const std::vector<uint8_t>& data )
{
   DIA_TR_SCOPE();

   if( data.size() < ( DIA_C_U8_REQDNL_MIN_LENGTH + mFilePathAndNameLength + 2 ) )
   {
      return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
   }

   uint8_t lengthFormatIdentifier = data[2];

   DIA_TR_INF( "RequestFileTransfer: lengthFormatIdentifier = 0x%02x", lengthFormatIdentifier );

   size_t dataPos = DIA_C_U8_REQDNL_MIN_LENGTH + mFilePathAndNameLength + 1;

   mFileSizeParameterLength = data[dataPos];

   DIA_TR_INF( "RequestFileTransfer: mFileSizeParameterLength = 0x%02x",
               mFileSizeParameterLength );
   DIA_TR_INF( "data.size()=%u", (uint32_t) data.size() );
   DIA_TR_INF( "DIA_C_U8_REQDNL_MIN_LENGTH=%u", (uint32_t) DIA_C_U8_REQDNL_MIN_LENGTH );
   DIA_TR_INF( "mFilePathAndNameLength=%u", (uint32_t) mFilePathAndNameLength );

   if( data.size() != (
          DIA_C_U8_REQDNL_MIN_LENGTH // sid, modeOfOperation, filePathAndNameLength[2]
          + mFilePathAndNameLength
          + 1                        // dataFormatIdentifier
          + 1                        // fileSizeParameterLength
          + mFileSizeParameterLength // fileSizeUnCompressed
          + mFileSizeParameterLength // fileSizeCompressed
          ) )
   {
      DIA_TR_INF( "validatefileSizeParameterLength:data.size ERROR" );

      return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
   }

   mSizeInBytes = (uint32_t) ukernel::utils::getUxx( &data[dataPos + 1], mFileSizeParameterLength );
   DIA_TR_INF( "##### SIZE IN BYTES = %d", mSizeInBytes );

   return DIA_SUCCESS;
}

//----------------------------------------------------------------------

tDiaResult UpDownloadStrategyFiles::validateDataTransferData( const std::vector<uint8_t>& data )
{
   DIA_TR_SCOPE();

   // check if request contains no data
   if( mIsDownloadActive )
   {
      if( data.size() < 3 )
      {
         DIA_TR_ERR( "### validateDataTransferData (download): DIA_E_OUT_OF_RANGE size=%d", data.size() );

         return DIA_E_OUT_OF_RANGE;
      }

      // check range of block sequence number
      uint8_t bsn = data[DIA_C_U8_TRANSDATA_BYTEPOS_BSN];

      if( ( 0U == bsn ) && ( 0U == mNumOfBytesReceived ) )
      {
         DIA_TR_ERR( "### validateDataTransferData: DIA_E_WRONG_BLOCK_SEQUENCE_NUMBER" );

         return DIA_E_WRONG_BLOCK_SEQUENCE_NUMBER;
      }
   }
   else
   {
      if( data.size() < 2 )
      {
         DIA_TR_ERR( "### validateDataTransferData (upload): DIA_E_OUT_OF_RANGE size=%d", data.size() );

         return DIA_E_OUT_OF_RANGE;
      }
   }

   return DIA_SUCCESS;
}

//----------------------------------------------------------------------

tDiaResult UpDownloadStrategyFiles::validateDataTransferExit( const std::vector<uint8_t>& data ) const
{
   DIA_TR_SCOPE();

   tDiaResult retVal = ( data.size() != 1 ) ? DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT : DIA_SUCCESS;

   if( DIA_SUCCESS != retVal )
   {
      DIA_TR_ERR( "### validateDataTransferExit: DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT" );
   }

   return retVal;
}

//------------------------------------------------------------------------------

tDiaResult UpDownloadStrategyFiles::triggerFileTransfer( void )
{
   mErrorCode = DIA_SUCCESS;
   acceptEvent( dia_FileTransferFSM::evRequestFileTransfer, 0 );

   return mErrorCode;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::triggerReset( void )
{
   acceptEvent( dia_FileTransferFSM::evIdle, 0 );
   mErrorCode = DIA_E_NO_ERROR;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmCalcCrcRam( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmCheckForCompletion( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( isDataTransferComplete() )
   {
      acceptEvent( dia_FileTransferFSM::evDataTransferComplete, 0 );
   }
   else
   {
      DIA_TR_INF( "nothing to be done." );
   }
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmDeleteFile( void* pArg )
{
   DIA_TR_SCOPE();

   ukernel::File file( mFilePathAndName );

   if( file.doesExist() )
   {
      tDiaResult retCode = file.remove();
      DIA_TR_INF( "##### DELETE FILE \"%s\", retCode = 0x%08x", file.getFileName(), retCode );

      if( retCode == DIA_SUCCESS )
      {
         acceptEvent( dia_FileTransferFSM::evFileDeleted, pArg );
      }
      else
      {
         mErrorCode = retCode;
      }
   }
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmDownloadData( void* pArg )
{
   DIA_TR_SCOPE();

   if( !mpFSM || !pArg )
   {
      DIA_TR_ERR( "### downloadData DIA_E_GENERAL_PROGRAMMING_FAILURE mpFSM=%s pArg=%s", ( !mpFSM ? "NULL" : "OK" ), ( !pArg ? "NULL" : "OK" ) );
      mErrorCode = DIA_E_GENERAL_PROGRAMMING_FAILURE;

      return;
   }

   std::vector<uint8_t> dataVec = *( ( std::vector<uint8_t>* ) pArg );

   if( dataVec.size() >= 3 )
   {
      // at this point we know that byte buffer has at least 3 bytes
      uint8_t  bsn           = dataVec[1];
      uint8_t* pData         = &dataVec[0];
      uint8_t* pDataStripped = &pData[2]; //lint !e416 Warning: Likely creation of out-of-bounds pointer (2 beyond end of data) by operator '['

      // data was already validated so we start can safely perform the download at this point
      mErrorCode = downloadData( bsn, pDataStripped, (uint16_t) ( dataVec.size() - 2 ) );

      if( DIA_SUCCESS != mErrorCode )
      {
         DIA_TR_ERR( "### downloadData mErrorCode is set to 0x%08X", mErrorCode );
      }

      // data is validated so we can continue processing
      acceptEvent( dia_FileTransferFSM::evDataTransferDone, pArg );
   }
}

//-----------------------------------------------------------------------------

tDiaResult UpDownloadStrategyFiles::downloadData( const uint8_t bsn, const uint8_t data[], const uint32_t length )
{
   DIA_TR_SCOPE();

   // download mode is activated
   const uint32_t numBytesToWrite = ( ( mWritePosition + length ) >= mSizeInBytes ) ? uint32_t( mSizeInBytes - mNumOfBytesReceived ) : length;

   DIA_TR_INF( "##### numBytesToWrite = %d #####", numBytesToWrite );

   tDiaResult retCode = checkTransferredDownloadData( bsn, data, numBytesToWrite );

   if( retCode != DIA_SUCCESS )
   {
      return retCode;
   }

   ::memcpy( &mpByteBufferDownload[mWritePosition], data, numBytesToWrite );

   mWritePosition      = uint32_t( mWritePosition + numBytesToWrite );
   mNumOfBytesReceived = uint32_t( mNumOfBytesReceived + numBytesToWrite );
   mBSN                = bsn;

   DIA_TR_INF( "##### mWritePosition = %u #####", mWritePosition );
   DIA_TR_INF( "##### mNumOfBytesReceived = %u #####", mNumOfBytesReceived );
   DIA_TR_INF( "##### mSizeInBytes = %u #####", mSizeInBytes );

   if( mNumOfBytesReceived == mSizeInBytes )
   {
      DIA_TR_INF( "##### FILE TRANSFER COMPLETED (DOWNLOAD) #####" );
      mIsDataTransferComplete = true;
   }

   DIA_TR_INF( "##### mIsDataTransferComplete = %s #####", ( mIsDataTransferComplete ) ? "true" : "false" );

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmPostprocessDownload( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmPostprocessUpload( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmPrepareDirRead( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmPrepareFileAdd( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( mpByteBufferDownload )
   {
      DIA_DBG_TR_INF( "dia::UpDownloadStrategyFiles::vFsmPrepareFileAdd mpByteBufferDownload=0x%08X", mpByteBufferDownload );
      delete []mpByteBufferDownload;
      mpByteBufferDownload = nullptr;
   }

   mpByteBufferDownload = new uint8_t[mSizeInBytes];

   if( !mpByteBufferDownload )
   {
      DIA_DBG_TR_ERR( "dia::UpDownloadStrategyFiles::vFsmPrepareFileAdd returned DIA_FAILED" );

      return /*DIA_FAILED*/;
   }

   mWritePosition          = 0;
   mNumOfBytesReceived     = 0;
   mBSN                    = DIA_C_U16_INVALID_BLOCK_SEQUENCE_NUMBER;
   mIsDataTransferActive   = true;
   mIsDownloadActive       = true;
   mIsDataTransferComplete = false;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmPrepareFileDelete( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmPrepareFileRead( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mBSN                    = DIA_C_U16_INVALID_BLOCK_SEQUENCE_NUMBER;
   mIsDataTransferActive   = true;
   mIsDownloadActive       = false;
   mIsDataTransferComplete = false;
   mReadPosition           = 0;
   mNumOfBytesTransmitted  = 0;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmPrepareFileReplace( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( mpByteBufferDownload )
   {
      DIA_DBG_TR_INF( "dia::UpDownloadStrategyFiles::vFsmPrepareFileReplace mpByteBufferDownload=0x%08X", mpByteBufferDownload );
      delete []mpByteBufferDownload;
      mpByteBufferDownload = nullptr;
   }

   mpByteBufferDownload = new uint8_t[mSizeInBytes];

   if( !mpByteBufferDownload )
   {
      DIA_DBG_TR_ERR( "dia::UpDownloadStrategyFiles::vFsmPrepareFileReplace returned DIA_FAILED" );

      return;
   }

   mWritePosition          = 0;
   mNumOfBytesReceived     = 0;
   mBSN                    = DIA_C_U16_INVALID_BLOCK_SEQUENCE_NUMBER;
   mIsDataTransferActive   = true;
   mIsDownloadActive       = true;
   mIsDataTransferComplete = false;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmReset( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mIsDataTransferActive   = false;
   mIsDownloadActive       = false;
   mIsDataTransferComplete = false;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSaveFile( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   ukernel::File file( mFilePathAndName );

   tDiaResult retCode = file.open( "wb+" );

   if( retCode == DIA_SUCCESS )
   {
      size_t numOfBytes = mSizeInBytes;
      retCode = file.rawWrite( mpByteBufferDownload, &numOfBytes );

      if( ( retCode != DIA_SUCCESS ) || ( numOfBytes != mSizeInBytes ) )
      {
         retCode = DIA_E_FILE_WRITE_FAILED;
      }

      (void) file.close();
   }

   getInstanceOfUpDownloadManager()->setOperationMode( UpDownloadManagerOperationMode::IDLE );
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendDownloadTransferDataResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mErrorCode = DIA_SUCCESS;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendErrorAlreadyRequested( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendErrorInvalidData( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendErrorInvalidDataTransExit( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendErrorInvalidFormat( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendErrorInvalidLength( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendErrorInvalidRequest( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendErrorInvalidSequence( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendErrorNoPermission( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendErrorRequestRejectedDirRead( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_DIR_READ;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendErrorRequestRejectedFileAdd( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_ADD;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendErrorRequestRejectedFileDelete( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_DELETE;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendErrorRequestRejectedFileRead( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_READ;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendErrorRequestRejectedFileReplace( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_REPLACE;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendRequestDirReadResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_DIR_READ;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendRequestFileAddResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mResponseData.clear();
   mResponseData.push_back( this->mModeOfOperation );
   mResponseData.push_back( (uint8_t) getDataBlockByteNum() );
   mResponseData.push_back( (uint8_t) ( getDataBlockMaxBytes() >> 8U ) );
   mResponseData.push_back( (uint8_t) ( getDataBlockMaxBytes() & 0x00FFU ) );
   mResponseData.push_back( this->mDataFormatIdentifier );
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendRequestFileDeleteResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mResponseData.clear();
   mResponseData.push_back( this->mModeOfOperation );
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendRequestFileReadResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendRequestFileReplaceResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mResponseData.clear();
   mResponseData.push_back( this->mModeOfOperation );
   mResponseData.push_back( (uint8_t) ( getDataBlockByteNum() ) );
   mResponseData.push_back( (uint8_t) ( getDataBlockMaxBytes() >> 8 ) );
   mResponseData.push_back( (uint8_t) ( getDataBlockMaxBytes() & 0x00FF ) );
   mResponseData.push_back( this->mDataFormatIdentifier );
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendTransExitResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mErrorCode = DIA_SUCCESS;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSendUploadTransferDataResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSetDownloadActive( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   getInstanceOfUpDownloadManager()->setOperationMode( UpDownloadManagerOperationMode::FILE_TRANSFER );
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmSetUploadActive( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   getInstanceOfUpDownloadManager()->setOperationMode( UpDownloadManagerOperationMode::UPLOAD_FILE_TRANSFER );
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmUploadData( void* pArg )
{
   DIA_TR_SCOPE();
   mErrorCode = DIA_SUCCESS;
   std::vector<uint8_t> dataVec = *( ( std::vector<uint8_t>* ) pArg );

   if( dataVec.size() != 2 )
   {
      mErrorCode = DIA_E_OUT_OF_RANGE;

      return;
   }
   uint16_t bsn = dataVec[1];

   if( mIsDataTransferComplete )
   {
      vFsmSendErrorInvalidSequence( pArg );

      return;
   }

   uint32_t remainingBytes = uint16_t( mSizeInBytes - mNumOfBytesTransmitted );
   uint16_t numBytesToRead = getInstanceOfUpDownloadManager()->getDataBlockMaxBytes();

   if( remainingBytes < numBytesToRead )
   {
      numBytesToRead = (uint16_t) remainingBytes;
   }
   DIA_TR_INF( "remainingBytes=%u numBytesToRead=%u mReadPosition=%u", remainingBytes, numBytesToRead, mReadPosition );
   mResponseData.clear();

   for( uint16_t i = 0; i < numBytesToRead; i++ )
   {
      mResponseData.push_back( mpByteBufferDownload[mReadPosition + i] );
   }
   mReadPosition          += numBytesToRead;
   mNumOfBytesTransmitted += numBytesToRead;
   mBSN                    = bsn;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmValidateFileTransferRequest( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   switch( this->mModeOfOperation )
   {
      case DIA_EN_MODE_OF_OPERATION_ADD_FILE:
         acceptEvent( dia_FileTransferFSM::evRequestFileAdd, 0 );
         break;

      case DIA_EN_MODE_OF_OPERATION_DELETE_FILE:
         acceptEvent( dia_FileTransferFSM::evRequestFileDelete, 0 );
         break;

      case DIA_EN_MODE_OF_OPERATION_REPLACE_FILE:
         acceptEvent( dia_FileTransferFSM::evRequestFileReplace, 0 );
         break;

      case DIA_EN_MODE_OF_OPERATION_READ_FILE:
         acceptEvent( dia_FileTransferFSM::evRequestFileRead, 0 );
         break;

      case DIA_EN_MODE_OF_OPERATION_READ_DIR:
         acceptEvent( dia_FileTransferFSM::evRequestDirRead, 0 );
         break;

      default:
         break;
   }
   ;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyFiles::vFsmValidateTransferredData( void* pArg )
{
   DIA_TR_SCOPE();

   if( !mpFSM || !pArg )
   {
      DIA_TR_ERR( "### DIA_E_GENERAL_PROGRAMMING_FAILURE mpFSM=%s pArg=%s", ( !mpFSM ? "NULL" : "OK" ), ( !pArg ? "NULL" : "OK" ) );
      mErrorCode = DIA_E_GENERAL_PROGRAMMING_FAILURE;

      return;
   }

   const std::vector<uint8_t> dataVec = *( ( std::vector<uint8_t>* ) pArg );

   if( dataVec.size() < 3 )
   {
      DIA_TR_INF( "No Data Available !!" );
      mErrorCode = DIA_E_GENERAL_PROGRAMMING_FAILURE;

      return;
   }

   // at this point we know that byte buffer has at least 3 bytes
   const uint8_t  bsn           = dataVec[1];
   const uint8_t* pData         = &dataVec[0];
   const uint8_t* pDataStripped = &pData[2]; //lint !e416 Warning: Likely creation of out-of-bounds pointer (2 beyond end of data) by operator '['

   checkTransferredDownloadData( bsn, pDataStripped, (uint32_t) ( dataVec.size() - 2 ) );

   // data is validated so we can continue processing
   acceptEvent( dia_FileTransferFSM::evDataTransferValidated, pArg );
}

//-----------------------------------------------------------------------------

tDiaResult UpDownloadStrategyFiles::checkTransferredDownloadData( const uint8_t bsn, const uint8_t /*data*/[], const uint32_t /*length*/ ) const
{
   DIA_TR_SCOPE();

   if( isDataTransferComplete() )
   {
      DIA_TR_INF( "DIA_E_DATASET_ALREADY_COMPLETED" );

      return DIA_E_DATASET_ALREADY_COMPLETED;
   }

   if( ( 0U == bsn ) && ( 0U == mNumOfBytesReceived ) )
   {
      DIA_TR_INF( "DIA_E_DATASET_INVALID_BLOCK_SEQUENCE_NUMBER (0)" );

      return DIA_E_DATASET_INVALID_BLOCK_SEQUENCE_NUMBER;
   }

   if( bsn != static_cast<uint8_t>( mBSN + 1 ) )
   {
      DIA_TR_INF( "DIA_E_DATASET_INVALID_BLOCK_SEQUENCE_NUMBER (received %u, expected %u)", bsn, static_cast<uint8_t>( mBSN + 1 ) );

      return DIA_E_DATASET_INVALID_BLOCK_SEQUENCE_NUMBER;
   }

   if( mWritePosition >= mSizeInBytes )
   {
      DIA_TR_INF( "DIA_E_DATASET_INVALID_DATA_RANGE (mWritePosition = %u)", mWritePosition );

      return DIA_E_DATASET_INVALID_DATA_RANGE;
   }

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

bool UpDownloadStrategyFiles::areDirReadConditionsOK( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   return true;
}

//------------------------------------------------------------------------------

bool UpDownloadStrategyFiles::areFileAddConditionsOK( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   ukernel::File file( mFilePathAndName );

   return file.doesExist() ? false : true;
}

//------------------------------------------------------------------------------

bool UpDownloadStrategyFiles::areFileDeleteConditionsOK( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   ukernel::File file( mFilePathAndName );

   return file.doesExist() ? true : false;
}

//------------------------------------------------------------------------------

bool UpDownloadStrategyFiles::areFileReadConditionsOK( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   ukernel::File file( mFilePathAndName );

   return file.doesExist() ? true : false;
}

//------------------------------------------------------------------------------

bool UpDownloadStrategyFiles::areFileReplaceConditionsOK( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   return true;
}

//-----------------------------------------------------------------------------

bool UpDownloadStrategyFiles::isDataTransferComplete( void ) const
{
   return ( mIsDataTransferActive ) ? mIsDataTransferComplete : false;
}

//------------------------------------------------------------------------------

bool UpDownloadStrategyFiles::bFsmIsCrcOk( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   return true;
}

//------------------------------------------------------------------------------

bool UpDownloadStrategyFiles::bFsmIsDataValid( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   return true;
}

uint32_t UpDownloadStrategyFiles::getKey() const
{
   // fmtID:
   // dataFormatIdentifier This data-parameter is a one byte value with each nibble encoded separately.
   // The high nibble specifies the "compressionMethod", and the low nibble specifies the "encryptingMethod".
   // The value 0x00 specifies that neither compressionMethod nor encryptingMethod is used.
   // Values other than 0x00 are vehicle manufacturer specific.
   const uint8_t  fmtID = ( (uint8_t) mCompressionMode << 4 ) | ( (uint8_t) mEncryptionMode );
   const uint32_t key   = ( ( (uint32_t) fmtID ) << 8 );

   return( DIA_C_U32_REQ_FILE_TRANSFER_LOOKUP_KEY | key );
}

} // namespace updownload

} // namespace dia
