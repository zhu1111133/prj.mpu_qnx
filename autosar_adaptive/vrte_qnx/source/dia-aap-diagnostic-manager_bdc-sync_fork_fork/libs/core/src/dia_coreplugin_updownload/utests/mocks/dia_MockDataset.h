/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload_UT
 *
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_MOCKDATASET_H_
#define DIA_MOCKDATASET_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include "dia_Dataset.h"
#include <dia_trace.h>

namespace dia {

namespace updownload {

class dia_MockDataset
   : public Dataset
{
public:
   //dia_MockDataset ( void ) : dia_Dataset("UNKNOWN",0,0,0),mFakeData(0),mFakeDataLen(0) {}
   dia_MockDataset( std::string& name, uint32_t startAddr, uint16_t length, uint32_t propID )
      : Dataset( name, startAddr, length, propID ),
        mFakeData( 0 ),
        mFakeDataLen( 0 )
   {
   }

   virtual ~dia_MockDataset()
   {
      //THIS IS DONE IN BASE CLASS.
      //if ( mpByteBuffer ) OSAL_DELETE mpByteBuffer;
   }

   void mock_setBSN( int16_t bsn )
   {
      mBSN = bsn;
   }

   void mock_setDataTransferMode( bool mode )
   {
      mIsDataTransferActive = mode;
   }

   void mock_setDataTransferCompletion( bool mode )
   {
      mIsDataTransferComplete = mode;
   }

   void mock_setByteBuffer( uint8_t* ptr )
   {
      mpByteBuffer = ptr;
   }

   void mock_setByteBufferDownload( uint8_t* ptr )
   {
      mpByteBufferDownload = ptr;
   }

   void mock_setWritePosition( uint16_t writePosition )
   {
      mWritePosition = writePosition;
   }

   void mock_setNumOfBytesReceived( uint16_t numOfBytesReceived )
   {
      mNumOfBytesReceived = numOfBytesReceived;
   }

   void mock_setReadPosition( uint16_t readPosition )
   {
      mReadPosition = readPosition;
   }

   void mock_setNumOfBytesTransmitted( uint16_t numOfBytesTransmitted )
   {
      mNumOfBytesTransmitted = numOfBytesTransmitted;
   }

   void mock_setLoadedStatus( bool status )
   {
      mIsLoaded = status;
   }

   uint16_t mock_getBSN( void ) const
   {
      return mBSN;
   }

   uint8_t* mock_getByteBuffer( void ) const
   {
      return mpByteBuffer;
   }

   uint8_t* mock_getByteBufferDownload( void ) const
   {
      return mpByteBufferDownload;
   }

   uint16_t mock_getWritePosition( void ) const
   {
      return mWritePosition;
   }

   uint16_t mock_getNumOfBytesReceived( void ) const
   {
      return mNumOfBytesReceived;
   }

   uint16_t mock_getReadPosition( void ) const
   {
      return mReadPosition;
   }

   uint16_t mock_getNumOfBytesTransmitted( void ) const
   {
      return mNumOfBytesTransmitted;
   }

   MOCK_CONST_METHOD0( getName, std::string& ( ) );
   MOCK_CONST_METHOD0( getLogicalAddressStart, uint32_t() );
   MOCK_CONST_METHOD0( getLogicalAddressEnd, uint32_t() );
   MOCK_CONST_METHOD0( getSize, uint32_t() );

   MOCK_METHOD0( incrProgrammingAttemptCounter, void() );
   MOCK_METHOD0( clearProgrammingAttemptCounter, void() );
   MOCK_METHOD1( setProgrammingAttemptCounter, void ( uint16_t value ) );
   MOCK_CONST_METHOD0( getProgrammingAttemptCounter, uint16_t() );
   MOCK_CONST_METHOD0( isDirty, bool() );
   MOCK_CONST_METHOD0( isLoaded, bool() );
   MOCK_CONST_METHOD0( getData, const uint8_t * ( ) );

   MOCK_METHOD2( getData, tDiaResult( uint8_t data[], uint32_t length ) );
   MOCK_METHOD4( getData, tDiaResult( uint8_t data[], uint32_t length, uint32_t startByte, uint32_t stopByte ) );
   MOCK_METHOD5( getData, tDiaResult( uint32_t * value, uint32_t startByte, uint8_t startBit, uint32_t stopByte, uint8_t stopBit ) );
   MOCK_METHOD5( getData, tDiaResult( uint8_t * value, uint32_t startByte, uint8_t startBit, uint32_t stopByte, uint8_t stopBit ) );
   MOCK_METHOD3( setData, tDiaResult( const uint8_t data[], uint32_t length, bool autoSync /*= false*/ ) );
   MOCK_METHOD0( sync, tDiaResult() );

   MOCK_METHOD0( load, tDiaResult() );
   MOCK_METHOD0( store, tDiaResult() );
   MOCK_METHOD0( calcCRC, tDiaResult() );

   MOCK_CONST_METHOD0( getITC, uint32_t() );

   MOCK_METHOD4( validateRange, tDiaResult( uint16_t length, uint16_t startByte, uint16_t stopByte, uint16_t * pRange /*= 0*/ ) );

   MOCK_METHOD0( initializeDataDownload, tDiaResult() );
   MOCK_METHOD0( finalizeDataDownload, tDiaResult() );
   MOCK_METHOD3( checkTransferredDownloadData, tDiaResult( uint16_t bsn, uint8_t data[], uint16_t length ) );
   MOCK_METHOD3( downloadData, tDiaResult( uint16_t bsn, uint8_t data[], uint16_t length ) );

   MOCK_METHOD0( initializeDataUpload, tDiaResult() );
   MOCK_METHOD0( finalizeDataUpload, tDiaResult() );
   MOCK_METHOD1( checkTransferredUploadData, tDiaResult( uint16_t bsn ) );
   MOCK_METHOD2( downloadData, tDiaResult( uint16_t bsn, std::vector<uint8_t>& data ) );

   MOCK_CONST_METHOD0( isDataTransferActive, bool() );
   MOCK_CONST_METHOD0( isDataTransferComplete, bool() );
   MOCK_METHOD0( isCrcOK, bool() );

   // fakes
   void loadFakeData( uint8_t data[], uint16_t length )
   {
      DIA_TR_SCOPE();

      if( 0 != mFakeData )
      {
         DIA_TR_INF( "mFakeData is not NULL" );
         delete []mFakeData;
      }
      mFakeData    = data;
      mFakeDataLen = length;
   }

   tDiaResult fakeDatapoolAccess( void )
   {
      DIA_TR_SCOPE();

      if( !mFakeData )
      {
         DIA_TR_INF( "mFakeData is not NULL. Return DIA_FAILED." );

         return DIA_FAILED;
      }
      mpByteBuffer = new uint8_t[mFakeDataLen];
      ::memcpy( mpByteBuffer, mFakeData, mFakeDataLen );

      DIA_TR_INF( "fakeDatapoolAccess returned DIA_SUCCESS." );

      return DIA_SUCCESS;
   }

   tDiaResult fakeStore( void )
   {
      mIsDirty = false;

      return DIA_SUCCESS;
   }

protected:
   uint8_t* mFakeData;
   uint16_t mFakeDataLen;
};

} // namespace updownload

} // namespace dia
#endif /* DIA_MOCKDATASET_H_ */
