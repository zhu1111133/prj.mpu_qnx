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

#include "dia_Dataset.h"
#include "dia_UpDownloadManager.h"
#include <dia_PropertyManager.h>
#include <dia_CRCCalculator.h>
#include <string.h>

namespace dia {

namespace updownload {

constexpr uint32_t DIA_RECEIVE_BUFF_LEN = 4096U;

static uint8_t startBitMask[8] = {
   0x01U, 0x03U, 0x07U, 0x0FU, 0x1FU, 0x3FU, 0x7FU, 0xFFU
};

static uint8_t stopBitMask[8] = {
   0xFFU, 0x7FU, 0x3FU, 0x1FU, 0x0FU, 0x07U, 0x03U, 0x01U
};

Dataset::Dataset( const std::string& name, uint32_t startAddr, uint32_t length, uint32_t propID )
   : mName( name ),
     mStartAddr( startAddr ),
     mSizeInBytes( length ),
     mSizeInBytesRequested( length ),
     mSettingsBitmask( DIA_C_U16_DATASET_CFG_UPDOWNLOADABLE ),
     mPropID( propID ),
     mCRC( 0 ),
     mIsDirty( false ),
     mIsLoaded( false ),
     mProgAttempts( 0 ),
     mpByteBuffer( nullptr ),
     mITC( 0 ),
     mBSN( DIA_C_U16_INVALID_BLOCK_SEQUENCE_NUMBER ),
     mIsDataTransferActive( false ),
     mIsDataTransferComplete( false ),
     mpByteBufferDownload( nullptr ),
     mWritePosition( 0 ),
     mNumOfBytesReceived( 0 ),
     mReadPosition( 0 ),
     mNumOfBytesTransmitted( 0 )
{
}

// ----------------------------------------------------------------------------------------------------------------- //

Dataset::Dataset( const DatasetConfig& cfgObj )
   : mName( cfgObj.mName ),
     mStartAddr( cfgObj.mAddrStart ),
     mSizeInBytes( cfgObj.mSizeInBytes ),
     mSizeInBytesRequested( cfgObj.mSizeInBytes ),
     mSettingsBitmask( cfgObj.mSettings ),
     mPropID( cfgObj.mPropID ),
     mCRC( 0 ),
     mIsDirty( false ),
     mIsLoaded( false ),
     mProgAttempts( 0 ),
     mpByteBuffer( nullptr ),
     mITC( cfgObj.mITC ),
     mBSN( DIA_C_U16_INVALID_BLOCK_SEQUENCE_NUMBER ),
     mIsDataTransferActive( false ),
     mIsDataTransferComplete( false ),
     mpByteBufferDownload( nullptr ),
     mWritePosition( 0 ),
     mNumOfBytesReceived( 0 ),
     mReadPosition( 0 ),
     mNumOfBytesTransmitted( 0 )
{
}

// ----------------------------------------------------------------------------------------------------------------- //

Dataset::~Dataset( void )
{
//   mName  = 0;
   if( nullptr != mpByteBuffer )
   {
      delete []mpByteBuffer;
      mpByteBuffer = nullptr;
   }

   if( nullptr != mpByteBufferDownload )
   {
      delete []mpByteBufferDownload;
      mpByteBufferDownload = nullptr;
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

const std::string& Dataset::getName() const
{
   return mName;
}

// ----------------------------------------------------------------------------------------------------------------- //

uint32_t Dataset::getLogicalAddressStart() const
{
   return mStartAddr;
}

// ----------------------------------------------------------------------------------------------------------------- //

uint32_t Dataset::getLogicalAddressEnd() const
{
   return( mStartAddr + mSizeInBytes - 1 );
}

// ----------------------------------------------------------------------------------------------------------------- //

uint32_t Dataset::getSize() const
{
   // if the dataset is configured to have variable length this value denotes the maximum size
   return mSizeInBytes;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::adjustSettings( uint16_t newSettings )
{
   mSettingsBitmask = newSettings;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

uint16_t Dataset::getSettings( void ) const
{
   return mSettingsBitmask;
}

// ----------------------------------------------------------------------------------------------------------------- //

void Dataset::incrProgrammingAttemptCounter( void )
{
   if( mProgAttempts < 0xFFFF )
   {
      mProgAttempts++;
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void Dataset::clearProgrammingAttemptCounter( void )
{
   mProgAttempts = 0;
}

// ----------------------------------------------------------------------------------------------------------------- //

void Dataset::setProgrammingAttemptCounter( uint16_t value )
{
   mProgAttempts = value;
}

// ----------------------------------------------------------------------------------------------------------------- //

uint16_t Dataset::getProgrammingAttemptCounter( void ) const
{
   return mProgAttempts;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::getData( uint8_t data[], uint32_t length )
{
   DIA_TR_SCOPE();

   if( hasVariableLength() )
   {
      // length must be in the defined range
      if( length > mSizeInBytes )
      {
         DIA_TR_INF( "DIA_E_DATASET_INVALID_LENGTH length=%d mSizeInBytes=%d (max)", length, mSizeInBytes );

         return DIA_E_DATASET_INVALID_LENGTH;
      }
   }
   else
   {
      // length must exactly match the number of data set bytes
      if( length != mSizeInBytes )
      {
         DIA_TR_INF( "DIA_E_DATASET_INVALID_LENGTH length=%d mSizeInBytes=%d", length, mSizeInBytes );

         return DIA_E_DATASET_INVALID_LENGTH;
      }
   }

   // load the data set bytes into RAM if they were not already loaded
   if( ( !isLoaded() ) && ( load() != DIA_SUCCESS ) )
   {
      DIA_TR_INF( "returned DIA_E_DATASET_LOAD_ERROR" );

      return DIA_E_DATASET_LOAD_ERROR;
   }

   // if loaded the data buffer pointer should not be equal to NULL
   if( nullptr == mpByteBuffer )
   {
      DIA_TR_INF( "returned DIA_E_DATASET_INVALID_DATA_POINTER" );

      return DIA_E_DATASET_INVALID_DATA_POINTER;
   }

   // copy all data set bytes in one step
   ::memcpy( data, mpByteBuffer, length );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::getData( uint8_t data[], uint32_t length, uint32_t startByte, uint32_t stopByte )
{
   DIA_TR_SCOPE();

   uint32_t   rangeInBytes = 0;
   tDiaResult retCode      = validateRange( length, startByte, stopByte, &rangeInBytes );

   if( retCode != DIA_SUCCESS )
   {
      DIA_TR_INF( "validateRange failed with code=0x%08X", retCode );

      return retCode;
   }

   if( ( !isLoaded() ) && ( load() != DIA_SUCCESS ) )
   {
      DIA_TR_INF( "returned DIA_E_DATASET_LOAD_ERROR" );

      return DIA_E_DATASET_LOAD_ERROR;
   }

   if( nullptr == mpByteBuffer )
   {
      DIA_TR_INF( "returned DIA_E_DATASET_INVALID_DATA_POINTER" );

      return DIA_E_DATASET_INVALID_DATA_POINTER;
   }

   ::memcpy( data, &mpByteBuffer[startByte], rangeInBytes );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::getData( uint32_t* pValue, uint32_t startByte, uint8_t startBit, uint32_t stopByte, uint8_t stopBit )
{
   DIA_TR_SCOPE();

   uint32_t rangeInBytes = 0;

   if( !pValue )
   {
      return DIA_E_INVALID_POINTER;
   }

   if( ( startBit > 7 ) || ( stopBit > 7 ) )
   {
      return DIA_E_DATASET_INVALID_DATA_RANGE;
   }
   tDiaResult retCode = validateRange( sizeof( uint32_t ), startByte, stopByte, &rangeInBytes );

   if( retCode != DIA_SUCCESS )
   {
      return retCode;
   }

   if( ( !isLoaded() ) && ( load() != DIA_SUCCESS ) )
   {
      return DIA_E_DATASET_LOAD_ERROR;
   }

   if( nullptr == mpByteBuffer )
   {
      return DIA_E_DATASET_INVALID_DATA_POINTER;
   }

   uint32_t value = (uint32_t) ( mpByteBuffer[stopByte] & stopBitMask[stopBit] );

   if( startByte == stopByte )
   {
      value &= (uint32_t) ( startBitMask[startBit] );
   }
   else
   {
      int bitPos = stopBitMask[stopBit] + 1;

      for( uint64_t i = stopByte - 1; i > startByte; --i )
      {
         value  |= ( (uint32_t) ( mpByteBuffer[i] ) ) << bitPos;
         bitPos += 8;
      }
      value |= ( (uint32_t) ( mpByteBuffer[startByte] & startBitMask[startBit] ) ) << bitPos;
   }

   *pValue = value;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::getData( uint8_t* pValue, uint32_t startByte, uint8_t startBit, uint32_t stopByte, uint8_t stopBit )
{
   DIA_TR_SCOPE();

   uint32_t rangeInBytes = 0;

   if( !pValue )
   {
      return DIA_E_INVALID_POINTER;
   }

   if( ( startBit > 7 ) || ( stopBit > 7 ) )
   {
      return DIA_E_DATASET_INVALID_DATA_RANGE;
   }
   tDiaResult retCode = validateRange( sizeof( uint8_t ), startByte, stopByte, &rangeInBytes );

   if( retCode != DIA_SUCCESS )
   {
      return retCode;
   }

   if( ( !isLoaded() ) && ( load() != DIA_SUCCESS ) )
   {
      return DIA_E_DATASET_LOAD_ERROR;
   }

   if( nullptr == mpByteBuffer )
   {
      return DIA_E_DATASET_INVALID_DATA_POINTER;
   }

   uint8_t value = mpByteBuffer[stopByte] & stopBitMask[stopBit];

   if( startByte == stopByte )
   {
      value &= startBitMask[startBit];
   }
   else
   {
      int bitPos = stopBitMask[stopBit] + 1;
      value = uint8_t( value | ( ( mpByteBuffer[startByte] & startBitMask[startBit] ) << bitPos ) );
   }

   *pValue = value;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::setData( const uint8_t data[], uint32_t length, bool autoSync )
{
   DIA_TR_SCOPE();

   if( hasVariableLength() )
   {
      // length must be in the defined range
      if( length > mSizeInBytes )
      {
         DIA_TR_INF( "DIA_E_DATASET_INVALID_LENGTH length=%d mSizeInBytes=%d (max)", length, mSizeInBytes );

         return DIA_E_DATASET_INVALID_LENGTH;
      }
   }
   else
   {
      // length must exactly match the number of data set bytes
      if( length != mSizeInBytes )
      {
         DIA_TR_INF( "DIA_E_DATASET_INVALID_LENGTH length=%d mSizeInBytes=%d", length, mSizeInBytes );

         return DIA_E_DATASET_INVALID_LENGTH;
      }
   }

   //if ( (!isLoaded()) && (load() != DIA_SUCCESS) ) return DIA_E_DATASET_LOAD_ERROR;
   if( nullptr == mpByteBuffer )
   {
      mpByteBuffer = new uint8_t[length];

      if( !mpByteBuffer )
      {
         return DIA_E_DATASET_INVALID_DATA_POINTER;
      }
      DIA_TR_INF( "mpByteBuffer=0x%x created for %d bytes", mpByteBuffer, length );
   }
   else
   {
      DIA_TR_ERR( "mpByteBuffer=0x%x used for %d bytes", mpByteBuffer, length );
   }

   ::memcpy( mpByteBuffer, data, length );

   if( nullptr != mpByteBufferDownload )
   {
      delete []mpByteBufferDownload;
      mpByteBufferDownload = nullptr;
   }

   mIsDirty = true;

   if( autoSync )
   {
      return store( length );
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::load()
{
   DIA_TR_SCOPE();

   if( nullptr == mpByteBuffer )
   {
      mpByteBuffer = new uint8_t[mSizeInBytes];

      if( nullptr == mpByteBuffer )
      {
         return DIA_E_DATASET_INVALID_DATA_POINTER;
      }
   }

   props::tPropSize sizeInBytes = static_cast<props::tPropSize>( mSizeInBytes );
   tDiaResult       retCode     = props::getProperty( mPropID, mpByteBuffer, &sizeInBytes );

   if( DIA_SUCCESS != retCode )
   {
      return retCode;
   }

   if( !hasVariableLength() && ( sizeInBytes != static_cast<props::tPropSize>( mSizeInBytes ) ) )
   {
      return DIA_FAILED;
   }

   mIsDirty  = false; // data is in sync
   mIsLoaded = true;  // data is loaded

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::store()
{
   DIA_TR_SCOPE();

   return store( mSizeInBytes );
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::store( uint32_t length )
{
   DIA_TR_SCOPE();

   if( nullptr == mpByteBuffer )
   {
      return DIA_E_DATASET_INVALID_DATA_POINTER;
   }

   if( mIsDirty )
   {
      mVec.resize( length );
      memcpy( &mVec[0], mpByteBuffer, length );

      //Release the myByteBuffer memory as we have already copied the data to vector
      delete []mpByteBuffer;
      mpByteBuffer = nullptr;

      tDiaResult retCode = props::setProperty( mPropID, mVec );

      if( retCode != DIA_SUCCESS )
      {
         return DIA_E_DATASET_STORE_ERROR;
      }
      mIsDirty = false;    // data is in sync now
      mVec.clear();
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

bool Dataset::isCrcOK( void )
{
   return ( calcCRC() == DIA_SUCCESS ) ? true : false;
}

// ----------------------------------------------------------------------------------------------------------------- //

bool Dataset::isRetransmission( uint16_t bsn )
{
   return( mBSN != DIA_C_U16_INVALID_BLOCK_SEQUENCE_NUMBER && bsn == (uint8_t) ( mBSN ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::calcCRC( void )
{
   DIA_TR_SCOPE();

   bool calcResult = false;

   mCRC = 0;

   if( mSettingsBitmask & DIA_C_U16_DATASET_CFG_NO_CRC_CHECK )
   {
      DIA_TR_INF( "CRC NOT CHECKED DUE TO DATASET CONFIG!!" );
      calcResult = true;
   }
   else
   {
      if( ( nullptr != mpByteBufferDownload ) && ( mNumOfBytesReceived == mSizeInBytes ) )
      {
         // data was completely transferred

         // extract CRC value from transferred data
         uint16_t dataCRC = 0;

         if( mNumOfBytesReceived >= 2 )
         {
            /* if number of received data is 0 or 1, then there are no checksum in this data (checksum=0) */
            dataCRC = uint16_t( ( mpByteBufferDownload[mNumOfBytesReceived - 2] ) << 8 );
            dataCRC = uint16_t( dataCRC | ( mpByteBufferDownload[mNumOfBytesReceived - 1] ) );
         }

         // calculate checksum
         ukernel::CRCFormat fmt = ukernel::CRCFormat::ENDIAN_BIG;

         if( mSettingsBitmask & DIA_C_U16_DATASET_CFG_CRC_FMT_LITTLE_ENDIAN )
         {
            fmt = ukernel::CRCFormat::ENDIAN_LITTLE;
         }

         ukernel::CRCCalculator* pCrcCalc = ukernel::getInstanceOfCRCCalculator();

         if( NULL != pCrcCalc )
         {
            calcResult = pCrcCalc->calcAndCompareCrcCCITT( mpByteBufferDownload, uint16_t( mNumOfBytesReceived - 2 ), dataCRC, fmt );
         }
         else
         {
            DIA_TR_INF( "pCrcCalc NULL PTR!" );
         }

         if( calcResult )
         {
            mCRC = dataCRC;
            DIA_TR_INF( "CRC MATCHED !!" );
         }
         else
         {
            DIA_TR_INF( "CRC NOT MATCHED OR NOT CALCULATED!!" );
         }
      }
   }

   return ( calcResult ) ? DIA_SUCCESS : DIA_FAILED;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::validateRange( uint32_t length, uint32_t startByte, uint32_t stopByte, uint32_t* pRangeInBytes )
{
   DIA_TR_SCOPE();

   if( startByte >= mSizeInBytes )
   {
      DIA_TR_INF( "startByte=%d mSizeInBytes=%d DIA_E_DATASET_INVALID_DATA_RANGE_START_BYTE", startByte, mSizeInBytes );

      return DIA_E_DATASET_INVALID_DATA_RANGE_START_BYTE;
   }

   if( startByte > stopByte )
   {
      DIA_TR_INF( "startByte=%d stopByte=%d DIA_E_DATASET_INVALID_DATA_RANGE_START_BYTE", startByte, stopByte );

      return DIA_E_DATASET_INVALID_DATA_RANGE_START_BYTE;
   }

   if( stopByte > mSizeInBytes )
   {
      DIA_TR_INF( "stopByte=%d mSizeInBytes=%d DIA_E_DATASET_INVALID_DATA_RANGE_STOP_BYTE", stopByte, mSizeInBytes );

      return DIA_E_DATASET_INVALID_DATA_RANGE_STOP_BYTE;
   }
   uint32_t rangeInBytes = uint32_t( ( stopByte - startByte ) );

   if( length < rangeInBytes )
   {
      DIA_TR_INF( "length=%d rangeInBytes=%d DIA_E_DATASET_INVALID_LENGTH", length, rangeInBytes );

      return DIA_E_DATASET_INVALID_LENGTH;
   }

   if( pRangeInBytes )
   {
      *pRangeInBytes = rangeInBytes;
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

bool Dataset::isDownloadable( void ) const
{
   return ( mSettingsBitmask & DIA_C_U16_DATASET_CFG_DOWNLOADABLE ) ? true : false;
}

// ----------------------------------------------------------------------------------------------------------------- //

bool Dataset::isUploadable( void ) const
{
   return ( mSettingsBitmask & DIA_C_U16_DATASET_CFG_UPLOADABLE ) ? true : false;
}

// ----------------------------------------------------------------------------------------------------------------- //

bool Dataset::hasVariableLength( void ) const
{
   return ( mSettingsBitmask & DIA_C_U16_DATASET_CFG_VARIABLE_LENGTH ) ? true : false;
}

// ----------------------------------------------------------------------------------------------------------------- //

bool Dataset::isDataTransferActive( void ) const
{
   return mIsDataTransferActive;
}

// ----------------------------------------------------------------------------------------------------------------- //

bool Dataset::isDataTransferComplete( void ) const
{
   return ( mIsDataTransferActive ) ? mIsDataTransferComplete : false;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::initializeDataDownload( void )
{
   DIA_TR_SCOPE();

   if( nullptr != mpByteBufferDownload )
   {
      DIA_DBG_TR_INF( "dia::Dataset::initializeDataDownload mpByteBufferDownload=0x%08X", mpByteBufferDownload );
      delete []mpByteBufferDownload;
      mpByteBufferDownload = nullptr;
   }

   mpByteBufferDownload = new uint8_t[mSizeInBytes];

   if( nullptr == mpByteBufferDownload )
   {
      DIA_DBG_TR_ERR( "dia::Dataset::initializeDataDownload returned DIA_FAILED" );

      return DIA_FAILED;
   }

   mWritePosition          = 0;
   mNumOfBytesReceived     = 0;
   mBSN                    = DIA_C_U16_INVALID_BLOCK_SEQUENCE_NUMBER;
   mIsDataTransferActive   = true;
   mIsDataTransferComplete = false;

   DIA_DBG_TR_INF( "dia::Dataset::initializeDataDownload returned DIA_SUCCESS" );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::initializeDataUpload( void )
{
   DIA_TR_SCOPE();

   if( ( !isLoaded() ) && ( load() != DIA_SUCCESS ) )
   {
      DIA_DBG_TR_ERR( "dia::Dataset::initializeDataUpload returned DIA_E_DATASET_LOAD_ERROR" );

      return DIA_E_DATASET_LOAD_ERROR;
   }

   mReadPosition           = 0;
   mNumOfBytesTransmitted  = 0;
   mBSN                    = DIA_C_U16_INVALID_BLOCK_SEQUENCE_NUMBER;
   mIsDataTransferActive   = true;
   mIsDataTransferComplete = false;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::finalizeDataDownload( void )
{
   DIA_TR_SCOPE();

   mBSN                  = DIA_C_U16_INVALID_BLOCK_SEQUENCE_NUMBER;
   mIsDataTransferActive = false;

   if( nullptr != mpByteBufferDownload )
   {
      delete []mpByteBufferDownload;
      mpByteBufferDownload = nullptr;
   }

   if( nullptr != mpByteBuffer )
   {
      delete []mpByteBuffer;
      mpByteBuffer = nullptr;
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::finalizeDataUpload( void )
{
   DIA_TR_SCOPE();

   mBSN                  = DIA_C_U16_INVALID_BLOCK_SEQUENCE_NUMBER;
   mIsDataTransferActive = false;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::downloadData( uint16_t bsn, uint8_t data[], uint32_t length )
{
   DIA_TR_SCOPE();

   UpDownloadManagerOperationMode operatingMode = getInstanceOfUpDownloadManager()->getOperationMode();

   if( operatingMode != UpDownloadManagerOperationMode::DOWNLOAD )
   {
      return DIA_E_DATASET_INVALID_OPERATION_MODE;
   }

   // download mode is activated
   uint32_t numBytesToWrite = ( ( mWritePosition + length ) >= mSizeInBytes ) ? uint32_t( mSizeInBytes - mNumOfBytesReceived ) : length;

   DIA_TR_INF( "##### numBytesToWrite = %d mWritePosition=%u mpByteBufferDownload=%p #####", numBytesToWrite, mWritePosition, mpByteBufferDownload );

   tDiaResult retCode = checkTransferredDownloadData( bsn, data, numBytesToWrite );

   if( retCode != DIA_SUCCESS )
   {
      return retCode;
   }

   ::memcpy( &mpByteBufferDownload[mWritePosition], data, numBytesToWrite );

   mWritePosition      = uint32_t( mWritePosition + numBytesToWrite );
   mNumOfBytesReceived = uint32_t( mNumOfBytesReceived + numBytesToWrite );
   mBSN                = bsn;

   DIA_TR_INF( "##### mWritePosition = %d #####", mWritePosition );
   DIA_TR_INF( "##### mNumOfBytesReceived = %d #####", mNumOfBytesReceived );
   DIA_TR_INF( "##### mSizeInBytes = %d #####", mSizeInBytes );

   if( mNumOfBytesReceived == mSizeInBytesRequested )
   {
      DIA_TR_INF( "##### DATASET DOWNLOAD COMPLETED #####" );
      mIsDataTransferComplete = true;
   }

   DIA_TR_INF( "##### mIsDataTransferComplete = %s #####", ( mIsDataTransferComplete ) ? "true" : "false" );

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::uploadData( uint16_t bsn, std::vector<uint8_t>& data )
{
   DIA_TR_SCOPE();

   UpDownloadManagerOperationMode operatingMode = getInstanceOfUpDownloadManager()->getOperationMode();

   if( operatingMode != UpDownloadManagerOperationMode::UPLOAD )
   {
      DIA_TR_INF( "returned DIA_E_DATASET_INVALID_OPERATION_MODE" );

      return DIA_E_DATASET_INVALID_OPERATION_MODE;
   }

   // upload mode is activated

   tDiaResult retCode = checkTransferredUploadData( bsn );

   if( retCode != DIA_SUCCESS )
   {
      DIA_TR_INF( "checkTransferredUploadData FAILED code=%d", retCode );

      return retCode;
   }

   uint32_t remainingBytes = uint32_t( mSizeInBytes - mNumOfBytesTransmitted );
   uint32_t numBytesToRead = (uint32_t) getInstanceOfUpDownloadManager()->getDataBlockMaxBytes();

   if( remainingBytes < numBytesToRead )
   {
      numBytesToRead = remainingBytes;
   }

   uint8_t dataBlock[DIA_RECEIVE_BUFF_LEN] = { 0 };

   retCode = getData( dataBlock, DIA_RECEIVE_BUFF_LEN, mReadPosition, uint32_t( mReadPosition + numBytesToRead ) );

   if( retCode != DIA_SUCCESS )
   {
      DIA_TR_INF( "returned DIA_E_DATASET_DATA_UPLOAD_FAILED" );

      return DIA_E_DATASET_DATA_UPLOAD_FAILED;
   }

   data.clear();

   for( uint16_t i = 0; i < numBytesToRead; i++ )
   {
      data.push_back( dataBlock[i] );
   }

   mReadPosition          = uint32_t( mReadPosition + numBytesToRead );
   mNumOfBytesTransmitted = uint32_t( mNumOfBytesTransmitted + numBytesToRead );
   mBSN                   = bsn;

   if( mNumOfBytesTransmitted == mSizeInBytes )
   {
      mIsDataTransferComplete = true;
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::checkTransferredDownloadData( uint16_t bsn, uint8_t /*data*/[], uint32_t /*length*/ )
{
   DIA_TR_SCOPE();

   if( isDataTransferComplete() )
   {
      DIA_TR_INF( "DIA_E_DATASET_ALREADY_COMPLETED" );

      return DIA_E_DATASET_ALREADY_COMPLETED;
   }

   // expected block sequence counter: increment old one with wrap-around
   uint8_t nbsn = uint8_t( mBSN + 1 );

   if( bsn != nbsn )
   {
      DIA_TR_INF( "DIA_E_DATASET_INVALID_BLOCK_SEQUENCE_NUMBER (received %u, expected %u)", bsn, ( mBSN + 1 ) );

      return DIA_E_DATASET_INVALID_BLOCK_SEQUENCE_NUMBER;
   }

   if( mWritePosition >= mSizeInBytes )
   {
      DIA_TR_INF( "DIA_E_DATASET_INVALID_DATA_RANGE (mWritePosition = %d)", mWritePosition );

      return DIA_E_DATASET_INVALID_DATA_RANGE;
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::checkTransferredUploadData( uint16_t bsn )
{
   DIA_TR_SCOPE();

   if( isDataTransferComplete() )
   {
      DIA_TR_INF( "DIA_E_DATASET_ALREADY_COMPLETED" );

      return DIA_E_DATASET_ALREADY_COMPLETED;
   }

   // expected block sequence counter: increment old one with wrap-around
   uint8_t nbsn = uint8_t( mBSN + 1 );

   if( bsn != nbsn )
   {
      DIA_TR_INF( "DIA_E_DATASET_INVALID_BLOCK_SEQUENCE_NUMBER (BSN=%d mBSN=%d)", bsn, mBSN );

      return DIA_E_DATASET_INVALID_BLOCK_SEQUENCE_NUMBER;
   }

   if( mReadPosition >= mSizeInBytes )
   {
      DIA_TR_INF( "DIA_E_DATASET_INVALID_DATA_RANGE (mReadPosition = %d)", mReadPosition );

      return DIA_E_DATASET_INVALID_DATA_RANGE;
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult Dataset::sync( void )
{
   DIA_TR_SCOPE();

   if( mNumOfBytesReceived != mSizeInBytesRequested )
   {
      return DIA_E_DATASET_INVALID_LENGTH;
   }

   return setData( mpByteBufferDownload, mNumOfBytesReceived, true );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace updownload

} // namespace dia
