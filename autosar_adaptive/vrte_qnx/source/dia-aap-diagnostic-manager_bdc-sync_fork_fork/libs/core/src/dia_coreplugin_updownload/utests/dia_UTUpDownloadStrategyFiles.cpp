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
 * \copyright  (c) 2017-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <limits.h>
#include <stdlib.h>
#include "gtest/gtest.h"

#include <dia_MockUpDownloadManager.h>
#include <dia_MockPropertyManager.h>
#include <dia_UpDownloadStrategyFiles.h>
#include <dia_utilities.h>
#include <dia_File.h>
#include <dia_MockUpDownloadStrategyFiles.h>

using namespace ::testing;

constexpr uint32_t DIA_C_U32_REQ_FILE_TRANSFER_LOOKUP_KEY = 0x00010000U;  // 0x000abbcc --> a=1: File Transfer, bb: Format ID, cc: addrFormat ID

namespace dia {

namespace updownload {

class UTUpDownloadStrategyFiles
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

public:
   tDiaResult fakeReadBlockSizeInBytes( uint32_t /*propID*/, uint32_t& value )
   {
      DIA_TR_INF( "dia::UTUpDownloadStrategyFiles::fakeReadBlockSizeInBytes" );
      value = mBlockSizeInBytes;

      return DIA_SUCCESS;
   }

protected:
   UpDownloadManager*          mpDataDownloadManager;
   props::MockPropertyManager* mpConfigManager;
   uint16_t                    mBlockSizeInBytes;

   uint32_t mHashCodeFromString;
};

//-----------------------------------------------------------------------------

void UTUpDownloadStrategyFiles::SetUp()
{
   MockUpDownloadManager::preventSingletonCreation = false;

   setUpDownloadManagerFunctionPointers( UpDownloadManager::getInstance, UpDownloadManager::deleteInstance );

   mpDataDownloadManager = getInstanceOfUpDownloadManager();
   EXPECT_NE( (UpDownloadManager*) 0, mpDataDownloadManager );

   mHashCodeFromString = ukernel::getHashCodeFromString( "MyFileStrategy" );

   mpConfigManager = (props::MockPropertyManager*) props::getInstanceOfPropertyManager();

   int32_t systemReturn = system( "rm -f /tmp/myTestFile.dat" );

   EXPECT_EQ( 0, systemReturn );
   systemReturn = system( "echo \"Hallo\" > /tmp/myTestFileToDelete.dat" );
   EXPECT_EQ( 0, systemReturn );
   systemReturn = system( "echo \"Hallo\" > /tmp/myTestFileToReplace.dat" );
   EXPECT_EQ( 0, systemReturn );
   systemReturn = system( "echo \"Hallo\" > /tmp/myTestFileToRead.dat" );
   EXPECT_EQ( 0, systemReturn );
}

//-----------------------------------------------------------------------------

void UTUpDownloadStrategyFiles::TearDown()
{
   releaseInstanceOfUpDownloadManager();
   props::releaseInstanceOfPropertyManager();

   int32_t systemReturn { system( "rm -f /tmp/myTestFile.dat" ) };
   EXPECT_EQ( 0, systemReturn );
   systemReturn = system( "rm -f /tmp/myTestFileToDelete.dat" );
   EXPECT_EQ( 0, systemReturn );
   systemReturn = system( "rm -f /tmp/myTestFileToReplace.dat" );
   EXPECT_EQ( 0, systemReturn );
   systemReturn = system( "rm -f /tmp/myTestFileToRead.dat" );
   EXPECT_EQ( 0, systemReturn );
}

//-----------------------------------------------------------------------------

TEST_F( UTUpDownloadStrategyFiles, test_getKey_10000 )
{
   std::shared_ptr<UpDownloadStrategy> pUpDownloadStrategyFiles = std::make_shared<UpDownloadStrategyFiles>( "MyFileStrategy" );

   ASSERT_NE( nullptr, pUpDownloadStrategyFiles );

   pUpDownloadStrategyFiles->setCompressionMode( 0 );
   pUpDownloadStrategyFiles->setEncryptionMode( 0 );
   pUpDownloadStrategyFiles->setDataBlockMaxBytes( 0 );
   pUpDownloadStrategyFiles->setDataBlockByteNum( 0 );

   EXPECT_EQ( 0x10000U, pUpDownloadStrategyFiles->getKey() );
}

TEST_F( UTUpDownloadStrategyFiles, test_getKey_11200 )
{
   std::shared_ptr<UpDownloadStrategy> pUpDownloadStrategyFiles = std::make_shared<UpDownloadStrategyFiles>( "MyFileStrategy" );

   ASSERT_NE( nullptr, pUpDownloadStrategyFiles );

   pUpDownloadStrategyFiles->setCompressionMode( 1 );
   pUpDownloadStrategyFiles->setEncryptionMode( 2 );
   pUpDownloadStrategyFiles->setDataBlockMaxBytes( 3 );
   pUpDownloadStrategyFiles->setDataBlockByteNum( 4 );

   EXPECT_EQ( 0x11200U, pUpDownloadStrategyFiles->getKey() );
}

TEST_F( UTUpDownloadStrategyFiles, test_getKey_14300 )
{
   std::shared_ptr<UpDownloadStrategy> pUpDownloadStrategyFiles = std::make_shared<UpDownloadStrategyFiles>( "MyFileStrategy" );

   ASSERT_NE( nullptr, pUpDownloadStrategyFiles );

   pUpDownloadStrategyFiles->setCompressionMode( 4 );
   pUpDownloadStrategyFiles->setEncryptionMode( 3 );
   pUpDownloadStrategyFiles->setDataBlockMaxBytes( 2 );
   pUpDownloadStrategyFiles->setDataBlockByteNum( 1 );

   EXPECT_EQ( 0x14300U, pUpDownloadStrategyFiles->getKey() );
}

TEST_F( UTUpDownloadStrategyFiles, test_getKey_1FF00 )
{
   std::shared_ptr<UpDownloadStrategy> pUpDownloadStrategyFiles = std::make_shared<UpDownloadStrategyFiles>( "MyFileStrategy" );

   ASSERT_NE( nullptr, pUpDownloadStrategyFiles );

   pUpDownloadStrategyFiles->setCompressionMode( 0xF );
   pUpDownloadStrategyFiles->setEncryptionMode( 0xF );
   pUpDownloadStrategyFiles->setDataBlockMaxBytes( 0xF );
   pUpDownloadStrategyFiles->setDataBlockByteNum( 0xF );

   EXPECT_EQ( 0x1FF00U, pUpDownloadStrategyFiles->getKey() );
}

TEST_F( UTUpDownloadStrategyFiles, test_getKey_11200_Constructor )
{
   std::shared_ptr<UpDownloadStrategy> pUpDownloadStrategyFiles = std::make_shared<UpDownloadStrategyFiles>( "MyFileStrategy", 4, 3 );

   ASSERT_NE( nullptr, pUpDownloadStrategyFiles );

   pUpDownloadStrategyFiles->setCompressionMode( 1 );
   pUpDownloadStrategyFiles->setEncryptionMode( 2 );

   EXPECT_EQ( 0x11200U, pUpDownloadStrategyFiles->getKey() );
}

//-----------------------------------------------------------------------------

TEST_F( UTUpDownloadStrategyFiles, requestFileTransfer_AddFile_ok )
{
   static const uint8_t arrFileData[] = { '2', '5', '/', '0', '5', '/', '1', '9', '6', '6' };
   std::vector<uint8_t> vecFileData( arrFileData, arrFileData + sizeof( arrFileData ) / sizeof( arrFileData[0] ) );

   std::vector<uint8_t> udsReqFileTransferMessage;

   udsReqFileTransferMessage.push_back( 0x38 ); // RequestFileTransfer SID
   udsReqFileTransferMessage.push_back( 0x01 ); // add file
   udsReqFileTransferMessage.push_back( 0x00 ); // length MSB
   udsReqFileTransferMessage.push_back( 0x13 ); // length LSB, file path and name string is 19 bytes long
   std::string filePathAndName = "/tmp/myTestFile.dat";

   std::copy( filePathAndName.begin(), filePathAndName.end(), std::back_inserter( udsReqFileTransferMessage ) );

   udsReqFileTransferMessage.push_back( 0x00 ); // dataFormatIdentifier - no compression , no encryption
   udsReqFileTransferMessage.push_back( 0x01 ); // fileSizeParameterLength - 1 byte for file size parameter
   udsReqFileTransferMessage.push_back( 0x0A ); // fileSizeUnComressed
   udsReqFileTransferMessage.push_back( 0x0A ); // fileSizeCompressed

   ukernel::File file( filePathAndName );

   EXPECT_FALSE( file.doesExist() );

   const uint32_t blockByteNumber = 2;

   mBlockSizeInBytes = 64;

   // Add Strategy
   std::shared_ptr<UpDownloadStrategy> pUpDownloadStrategyFiles = std::make_shared<UpDownloadStrategyFiles>( "MyFileStrategy", blockByteNumber, mBlockSizeInBytes );

   mpDataDownloadManager->addUpDownloadStrategy( pUpDownloadStrategyFiles );

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->requestFileTransfer( udsReqFileTransferMessage ) );

   const std::vector<uint8_t>* pResponseData = pUpDownloadStrategyFiles->getResponseData();

   DIA_TR_INF( "RESPONSE: \"%s\"", ukernel::utils::bin2str( *pResponseData, ' ' ).c_str() );
   EXPECT_EQ( 5U, pResponseData->size() );
   EXPECT_EQ( 0x01, pResponseData->at( 0 ) );            // modeOfOperation
   EXPECT_EQ( blockByteNumber, pResponseData->at( 1 ) ); // lengthFormatIdentifier
   EXPECT_EQ( 0x00, pResponseData->at( 2 ) );            // LSB maxNumberOfBlockLength
   EXPECT_EQ( 0x40, pResponseData->at( 3 ) );            // MSB maxNumberOfBlockLength
   EXPECT_EQ( 0x00, pResponseData->at( 4 ) );            // dataFormatIdentifier

   std::vector<uint8_t> udsReqTransferDataMessage;

   udsReqTransferDataMessage.push_back( 0x36 );
   udsReqTransferDataMessage.push_back( 0x01 ); // bsn
   std::copy( vecFileData.begin(), vecFileData.end(), std::back_inserter( udsReqTransferDataMessage ) );

   std::vector<uint8_t> udsReqTransferDataResponseMessage;

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->transferData( udsReqTransferDataMessage, udsReqTransferDataResponseMessage ) );

   std::vector<uint8_t> udsReqTransferExitMessage;

   udsReqTransferExitMessage.push_back( 0x37 );

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->transferExit( udsReqTransferExitMessage ) );

   // check that the file was created and that the content was written properly
   EXPECT_TRUE( file.doesExist() );
   EXPECT_EQ( DIA_SUCCESS, file.open( "rb+" ) );
   std::vector<uint8_t> fileData;
   size_t               numOfBytes = 100;

   fileData.reserve( numOfBytes );
   fileData.resize( numOfBytes );
   EXPECT_EQ( DIA_SUCCESS, file.rawRead( &fileData[0], &numOfBytes ) );
   EXPECT_EQ( 10U, numOfBytes );
   fileData.resize( numOfBytes );
   EXPECT_EQ( 10U, fileData.size() );
   EXPECT_TRUE( std::equal( vecFileData.begin(), vecFileData.begin() + numOfBytes, fileData.begin() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTUpDownloadStrategyFiles, requestFileTransfer_AddFile_MultipleBlocks_ok )
{
   static const uint8_t arrFileData[] = { '2', '5', '/', '0', '5', '/', '1', '9', '6', '6' };
   std::vector<uint8_t> vecFileData( arrFileData, arrFileData + sizeof( arrFileData ) / sizeof( arrFileData[0] ) );

   std::vector<uint8_t> udsReqFileTransferMessage;

   udsReqFileTransferMessage.push_back( 0x38 );
   udsReqFileTransferMessage.push_back( 0x01 ); // add file
   udsReqFileTransferMessage.push_back( 0x00 );
   udsReqFileTransferMessage.push_back( 0x13 ); // file path and name string is 19 bytes long
   std::string filePathAndName = "/tmp/myTestFile.dat";

   std::copy( filePathAndName.begin(), filePathAndName.end(), std::back_inserter( udsReqFileTransferMessage ) );
   udsReqFileTransferMessage.push_back( 0x00 ); // no compression, no encryption
   udsReqFileTransferMessage.push_back( 0x01 ); // 1 byte for file size parameter
   udsReqFileTransferMessage.push_back( 0x0A ); // 10 bytes data size
   udsReqFileTransferMessage.push_back( 0x0A ); // 10 bytes data size

   ukernel::File file( filePathAndName );

   EXPECT_FALSE( file.doesExist() );

   const uint32_t blockByteNumber = 2;

   mBlockSizeInBytes = 8;


   // Add Strategy
   std::shared_ptr<UpDownloadStrategy> pUpDownloadStrategyFiles = std::make_shared<UpDownloadStrategyFiles>( "MyFileStrategy", blockByteNumber, mBlockSizeInBytes );

   mpDataDownloadManager->addUpDownloadStrategy( pUpDownloadStrategyFiles );

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->requestFileTransfer( udsReqFileTransferMessage ) );

   const std::vector<uint8_t>* pResponseData = pUpDownloadStrategyFiles->getResponseData();

   DIA_TR_INF( "RESPONSE: \"%s\"", ukernel::utils::bin2str( *pResponseData, ' ' ).c_str() );
   EXPECT_EQ( 5U, pResponseData->size() );
   EXPECT_EQ( 0x01U, pResponseData->at( 0 ) );
   EXPECT_EQ( 2U, pResponseData->at( 1 ) );
   EXPECT_EQ( 0x00U, pResponseData->at( 2 ) );
   EXPECT_EQ( 0x08U, pResponseData->at( 3 ) );
   EXPECT_EQ( 0x00U, pResponseData->at( 4 ) );

   std::vector<uint8_t> udsReqTransferDataMessage1;

   udsReqTransferDataMessage1.push_back( 0x36 );
   udsReqTransferDataMessage1.push_back( 0x01 ); // bsn
   std::copy( vecFileData.begin(), vecFileData.begin() + vecFileData.size() - 2, std::back_inserter( udsReqTransferDataMessage1 ) );

   std::vector<uint8_t> udsReqTransferDataResponseMessage1;

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->transferData( udsReqTransferDataMessage1, udsReqTransferDataResponseMessage1 ) );

   std::vector<uint8_t> udsReqTransferDataMessage2;

   udsReqTransferDataMessage2.push_back( 0x36 );
   udsReqTransferDataMessage2.push_back( 0x02 ); // bsn
   std::copy( vecFileData.begin() + vecFileData.size() - 2, vecFileData.end(), std::back_inserter( udsReqTransferDataMessage2 ) );

   std::vector<uint8_t> udsReqTransferDataResponseMessage2;

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->transferData( udsReqTransferDataMessage2, udsReqTransferDataResponseMessage2 ) );

   std::vector<uint8_t> udsReqTransferExitMessage;

   udsReqTransferExitMessage.push_back( 0x37 );

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->transferExit( udsReqTransferExitMessage ) );

   // check that the file was created and that the content was written properly
   EXPECT_TRUE( file.doesExist() );
   EXPECT_EQ( DIA_SUCCESS, file.open( "rb+" ) );
   std::vector<uint8_t> fileData;
   size_t               numOfBytes = 100;

   fileData.reserve( numOfBytes );
   fileData.resize( numOfBytes );
   EXPECT_EQ( DIA_SUCCESS, file.rawRead( &fileData[0], &numOfBytes ) );
   EXPECT_EQ( 10U, numOfBytes );
   fileData.resize( numOfBytes );
   EXPECT_EQ( 10U, fileData.size() );
   EXPECT_TRUE( std::equal( vecFileData.begin(), vecFileData.begin() + numOfBytes, fileData.begin() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTUpDownloadStrategyFiles, requestFileTransfer_AddFile_nok_FileAlreadyExists )
{
   std::vector<uint8_t> udsReqFileTransferMessage;

   udsReqFileTransferMessage.push_back( 0x38 );
   udsReqFileTransferMessage.push_back( 0x01 ); // add file
   udsReqFileTransferMessage.push_back( 0x00 );
   udsReqFileTransferMessage.push_back( 0x13 ); // file path and name string is 19 bytes long
   std::string filePathAndName = "/tmp/myTestFile.dat";

   std::copy( filePathAndName.begin(), filePathAndName.end(), std::back_inserter( udsReqFileTransferMessage ) );
   udsReqFileTransferMessage.push_back( 0x00 ); // no compression, no encryption
   udsReqFileTransferMessage.push_back( 0x01 ); // 1 byte for file size parameter
   udsReqFileTransferMessage.push_back( 0x0A ); // 5 bytes data size
   udsReqFileTransferMessage.push_back( 0x0A ); // 5 bytes data size

   ukernel::File file( filePathAndName );

   (void) file.open( "wb+" );
   uint8_t testByte   = 'x';
   size_t  numOfBytes = sizeof( testByte );

   (void) file.rawWrite( &testByte, &numOfBytes );
   (void) file.close();
   EXPECT_TRUE( file.doesExist() );

   const uint32_t blockByteNumber = 2;

   mBlockSizeInBytes = 64;

   // Add Strategy
   std::shared_ptr<UpDownloadStrategy> pUpDownloadStrategyFiles = std::make_shared<UpDownloadStrategyFiles>( "MyFileStrategy", blockByteNumber, mBlockSizeInBytes );

   mpDataDownloadManager->addUpDownloadStrategy( pUpDownloadStrategyFiles );


   EXPECT_EQ( DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_ADD, mpDataDownloadManager->requestFileTransfer( udsReqFileTransferMessage ) );
}

//-----------------------------------------------------------------------------

// The following test is commented out because this feature is currently not supported
#if 0
TEST_F( UTUpDownloadStrategyFiles, requestFileTransfer_DeleteFile_ok )
{
   std::vector<uint8_t> udsReqFileTransferMessage;

   udsReqFileTransferMessage.push_back( 0x38 );
   udsReqFileTransferMessage.push_back( 0x02 ); // add file
   udsReqFileTransferMessage.push_back( 0x00 );
   udsReqFileTransferMessage.push_back( 0x1B ); // file path and name string is 27 bytes long
   std::string filePathAndName = "/tmp/myTestFileToDelete.dat";

   std::copy( filePathAndName.begin(), filePathAndName.end(), std::back_inserter( udsReqFileTransferMessage ) );

   File file( filePathAndName );

   EXPECT_TRUE( file.doesExist() );

   const uint32_t blockByteNumber = 2;

   mBlockSizeInBytes = 64;

   // Add Strategy
   std::shared_ptr<UpDownloadStrategy> pUpDownloadStrategyFiles = std::make_shared<UpDownloadStrategyFiles>( "MyFileStrategy", blockByteNumber, mBlockSizeInBytes );

   mpDataDownloadManager->addUpDownloadStrategy( pUpDownloadStrategyFiles );

   ASSERT_EQ( DIA_SUCCESS, mpDataDownloadManager->requestFileTransfer( udsReqFileTransferMessage ) );

   std::shared_ptr<UpDownloadStrategy> pStrategy = nullptr;

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->queryUpDownloadStrategy( DIA_C_U32_REQ_FILE_TRANSFER_LOOKUP_KEY, pStrategy ) );
   ASSERT_NE( nullptr, pStrategy );

   const std::vector<uint8_t>* pResponseData = pStrategy->getResponseData();

   DIA_TR_INF( "RESPONSE: \"%s\"", ukernel::utils::bin2str( *pResponseData, ' ' ).c_str() );
   EXPECT_EQ( 1U, pResponseData->size() );
   EXPECT_EQ( 0x02U, pResponseData->at( 0 ) );

   // check that the file was deleted
   EXPECT_FALSE( file.doesExist() );
}
#endif

//-----------------------------------------------------------------------------
// The following test is commented out because this feature is currently not supported
#if 0
TEST_F( UTUpDownloadStrategyFiles, requestFileTransfer_DeleteFile_nok_FileDoesNotExist )
{
   std::vector<uint8_t> udsReqFileTransferMessage;

   udsReqFileTransferMessage.push_back( 0x38 );
   udsReqFileTransferMessage.push_back( 0x02 ); // add file
   udsReqFileTransferMessage.push_back( 0x00 );
   udsReqFileTransferMessage.push_back( 0x1B ); // file path and name string is 27 bytes long
   std::string filePathAndName = "/tmp/myTestFileToDelete.dat";

   std::copy( filePathAndName.begin(), filePathAndName.end(), std::back_inserter( udsReqFileTransferMessage ) );

   File file( filePathAndName );

   EXPECT_EQ( DIA_SUCCESS, file.remove() );

   EXPECT_EQ( DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_DELETE, mpDataDownloadManager->requestFileTransfer( udsReqFileTransferMessage ) );
}
#endif

//-----------------------------------------------------------------------------

TEST_F( UTUpDownloadStrategyFiles, requestFileTransfer_ReplaceFile_ok )
{
   static const uint8_t arrFileData[] = { '2', '5', '/', '0', '5', '/', '1', '9', '6', '6' };
   std::vector<uint8_t> vecFileData( arrFileData, arrFileData + sizeof( arrFileData ) / sizeof( arrFileData[0] ) );

   std::vector<uint8_t> udsReqFileTransferMessage;

   udsReqFileTransferMessage.push_back( 0x38 );
   udsReqFileTransferMessage.push_back( 0x03 ); // add file
   udsReqFileTransferMessage.push_back( 0x00 );
   udsReqFileTransferMessage.push_back( 0x1C ); // file path and name string is 19 bytes long
   std::string filePathAndName = "/tmp/myTestFileToReplace.dat";

   std::copy( filePathAndName.begin(), filePathAndName.end(), std::back_inserter( udsReqFileTransferMessage ) );
   udsReqFileTransferMessage.push_back( 0x00 ); // no compression, no encryption
   udsReqFileTransferMessage.push_back( 0x01 ); // 1 byte for file size parameter
   udsReqFileTransferMessage.push_back( 0x0A ); // 5 bytes data size
   udsReqFileTransferMessage.push_back( 0x0A ); // 5 bytes data size

   ukernel::File file( filePathAndName );

   EXPECT_TRUE( file.doesExist() );

   const uint32_t blockByteNumber = 2;

   mBlockSizeInBytes = 64;

   //EXPECT_CALL(*mpConfigManager, getProperty(DIA_PROP_SUPPLIER_DATASET_BLOCK_SIZE,An<uint32_t&>())).WillRepeatedly(Invoke(this, &UTUpDownloadStrategyFiles::fakeReadBlockSizeInBytes));

   // Add Strategy
   std::shared_ptr<UpDownloadStrategy> pUpDownloadStrategyFiles = std::make_shared<UpDownloadStrategyFiles>( "MyFileStrategy", blockByteNumber, mBlockSizeInBytes );

   mpDataDownloadManager->addUpDownloadStrategy( pUpDownloadStrategyFiles );

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->requestFileTransfer( udsReqFileTransferMessage ) );

   const std::vector<uint8_t>* pResponseData = pUpDownloadStrategyFiles->getResponseData();

   DIA_TR_INF( "RESPONSE: \"%s\"", ukernel::utils::bin2str( *pResponseData, ' ' ).c_str() );
   EXPECT_EQ( 5U, pResponseData->size() );
   EXPECT_EQ( 0x03U, pResponseData->at( 0 ) );
   EXPECT_EQ( 2U, pResponseData->at( 1 ) );
   EXPECT_EQ( 0x00U, pResponseData->at( 2 ) );
   EXPECT_EQ( 0x40U, pResponseData->at( 3 ) );
   EXPECT_EQ( 0x00U, pResponseData->at( 4 ) );

   std::vector<uint8_t> udsReqTransferDataMessage;

   udsReqTransferDataMessage.push_back( 0x36 );
   udsReqTransferDataMessage.push_back( 0x01 ); // bsn
   std::copy( vecFileData.begin(), vecFileData.end(), std::back_inserter( udsReqTransferDataMessage ) );

   std::vector<uint8_t> udsReqTransferDataResponseMessage;

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->transferData( udsReqTransferDataMessage, udsReqTransferDataResponseMessage ) );

   std::vector<uint8_t> udsReqTransferExitMessage;

   udsReqTransferExitMessage.push_back( 0x37 );

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->transferExit( udsReqTransferExitMessage ) );

   // check that the file was created and that the content was written properly
   EXPECT_TRUE( file.doesExist() );
   EXPECT_EQ( DIA_SUCCESS, file.open( "rb+" ) );
   std::vector<uint8_t> fileData;
   size_t               numOfBytes = 100;

   fileData.reserve( numOfBytes );
   fileData.resize( numOfBytes );
   EXPECT_EQ( DIA_SUCCESS, file.rawRead( &fileData[0], &numOfBytes ) );
   EXPECT_EQ( 10U, numOfBytes );
   fileData.resize( numOfBytes );
   EXPECT_EQ( 10U, fileData.size() );
   EXPECT_TRUE( std::equal( vecFileData.begin(), vecFileData.begin() + numOfBytes, fileData.begin() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTUpDownloadStrategyFiles, requestFileTransfer_ReplaceFile_MultipleBlocks_ok )
{
   static const uint8_t arrFileData[] = { '2', '5', '/', '0', '5', '/', '1', '9', '6', '6' };
   std::vector<uint8_t> vecFileData( arrFileData, arrFileData + sizeof( arrFileData ) / sizeof( arrFileData[0] ) );

   std::vector<uint8_t> udsReqFileTransferMessage;

   udsReqFileTransferMessage.push_back( 0x38 );
   udsReqFileTransferMessage.push_back( 0x03 ); // add file
   udsReqFileTransferMessage.push_back( 0x00 );
   udsReqFileTransferMessage.push_back( 0x1C ); // file path and name string is 19 bytes long
   std::string filePathAndName = "/tmp/myTestFileToReplace.dat";

   std::copy( filePathAndName.begin(), filePathAndName.end(), std::back_inserter( udsReqFileTransferMessage ) );
   udsReqFileTransferMessage.push_back( 0x00 ); // no compression, no encryption
   udsReqFileTransferMessage.push_back( 0x01 ); // 1 byte for file size parameter
   udsReqFileTransferMessage.push_back( 0x0A ); // 10 bytes data size
   udsReqFileTransferMessage.push_back( 0x0A ); // 10 bytes data size

   ukernel::File file( filePathAndName );

   EXPECT_TRUE( file.doesExist() );

   const uint32_t blockByteNumber = 2;

   mBlockSizeInBytes = 8;

   // Add Strategy
   std::shared_ptr<UpDownloadStrategy> pUpDownloadStrategyFiles = std::make_shared<UpDownloadStrategyFiles>( "MyFileStrategy", blockByteNumber, mBlockSizeInBytes );

   mpDataDownloadManager->addUpDownloadStrategy( pUpDownloadStrategyFiles );

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->requestFileTransfer( udsReqFileTransferMessage ) );

   const std::vector<uint8_t>* pResponseData = pUpDownloadStrategyFiles->getResponseData();

   DIA_TR_INF( "RESPONSE: \"%s\"", ukernel::utils::bin2str( *pResponseData, ' ' ).c_str() );
   EXPECT_EQ( 5U, pResponseData->size() );
   EXPECT_EQ( 0x03U, pResponseData->at( 0 ) );
   EXPECT_EQ( 2U, pResponseData->at( 1 ) );
   EXPECT_EQ( 0x00U, pResponseData->at( 2 ) );
   EXPECT_EQ( 0x08U, pResponseData->at( 3 ) );
   EXPECT_EQ( 0x00U, pResponseData->at( 4 ) );

   std::vector<uint8_t> udsReqTransferDataMessage1;

   udsReqTransferDataMessage1.push_back( 0x36 );
   udsReqTransferDataMessage1.push_back( 0x01 ); // bsn
   std::copy( vecFileData.begin(), vecFileData.begin() + vecFileData.size() - 2, std::back_inserter( udsReqTransferDataMessage1 ) );

   std::vector<uint8_t> udsReqTransferDataResponseMessage1;

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->transferData( udsReqTransferDataMessage1, udsReqTransferDataResponseMessage1 ) );

   std::vector<uint8_t> udsReqTransferDataMessage2;

   udsReqTransferDataMessage2.push_back( 0x36 );
   udsReqTransferDataMessage2.push_back( 0x02 ); // bsn
   std::copy( vecFileData.begin() + vecFileData.size() - 2, vecFileData.end(), std::back_inserter( udsReqTransferDataMessage2 ) );

   std::vector<uint8_t> udsReqTransferDataResponseMessage2;

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->transferData( udsReqTransferDataMessage2, udsReqTransferDataResponseMessage2 ) );

   std::vector<uint8_t> udsReqTransferExitMessage;

   udsReqTransferExitMessage.push_back( 0x37 );

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->transferExit( udsReqTransferExitMessage ) );

   // check that the file was created and that the content was written properly
   EXPECT_TRUE( file.doesExist() );
   EXPECT_EQ( DIA_SUCCESS, file.open( "rb+" ) );
   std::vector<uint8_t> fileData;
   size_t               numOfBytes = 100;

   fileData.reserve( numOfBytes );
   fileData.resize( numOfBytes );
   EXPECT_EQ( DIA_SUCCESS, file.rawRead( &fileData[0], &numOfBytes ) );
   EXPECT_EQ( 10U, numOfBytes );
   fileData.resize( numOfBytes );
   EXPECT_EQ( 10U, fileData.size() );
   EXPECT_TRUE( std::equal( vecFileData.begin(), vecFileData.begin() + numOfBytes, fileData.begin() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTUpDownloadStrategyFiles, requestFileTransfer_ReplaceFile_ok_FileDoesNotExist )
{
   static const uint8_t arrFileData[] = { '2', '5', '/', '0', '5', '/', '1', '9', '6', '6' };
   std::vector<uint8_t> vecFileData( arrFileData, arrFileData + sizeof( arrFileData ) / sizeof( arrFileData[0] ) );

   std::vector<uint8_t> udsReqFileTransferMessage;

   udsReqFileTransferMessage.push_back( 0x38 );
   udsReqFileTransferMessage.push_back( 0x03 ); // add file
   udsReqFileTransferMessage.push_back( 0x00 );
   udsReqFileTransferMessage.push_back( 0x1C ); // file path and name string is 19 bytes long
   std::string filePathAndName = "/tmp/myTestFileToReplace.dat";

   std::copy( filePathAndName.begin(), filePathAndName.end(), std::back_inserter( udsReqFileTransferMessage ) );
   udsReqFileTransferMessage.push_back( 0x00 ); // no compression, no encryption
   udsReqFileTransferMessage.push_back( 0x01 ); // 1 byte for file size parameter
   udsReqFileTransferMessage.push_back( 0x0A ); // 5 bytes data size
   udsReqFileTransferMessage.push_back( 0x0A ); // 5 bytes data size

   ukernel::File file( filePathAndName );

   EXPECT_EQ( DIA_SUCCESS, file.remove() );

   const uint32_t blockByteNumber = 2;

   mBlockSizeInBytes = 64;

   // Add Strategy
   std::shared_ptr<UpDownloadStrategy> pUpDownloadStrategyFiles = std::make_shared<UpDownloadStrategyFiles>( "MyFileStrategy", blockByteNumber, mBlockSizeInBytes );

   mpDataDownloadManager->addUpDownloadStrategy( pUpDownloadStrategyFiles );

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->requestFileTransfer( udsReqFileTransferMessage ) );

   const std::vector<uint8_t>* pResponseData = pUpDownloadStrategyFiles->getResponseData();

   DIA_TR_INF( "RESPONSE: \"%s\"", ukernel::utils::bin2str( *pResponseData, ' ' ).c_str() );
   EXPECT_EQ( 5U, pResponseData->size() );
   EXPECT_EQ( 0x03U, pResponseData->at( 0 ) );
   EXPECT_EQ( 2U, pResponseData->at( 1 ) );
   EXPECT_EQ( 0x00U, pResponseData->at( 2 ) );
   EXPECT_EQ( 0x40U, pResponseData->at( 3 ) );
   EXPECT_EQ( 0x00U, pResponseData->at( 4 ) );

   std::vector<uint8_t> udsReqTransferDataMessage;

   udsReqTransferDataMessage.push_back( 0x36 );
   udsReqTransferDataMessage.push_back( 0x01 ); // bsn
   std::copy( vecFileData.begin(), vecFileData.end(), std::back_inserter( udsReqTransferDataMessage ) );

   std::vector<uint8_t> udsReqTransferDataResponseMessage;

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->transferData( udsReqTransferDataMessage, udsReqTransferDataResponseMessage ) );

   std::vector<uint8_t> udsReqTransferExitMessage;

   udsReqTransferExitMessage.push_back( 0x37 );

   EXPECT_EQ( DIA_SUCCESS, mpDataDownloadManager->transferExit( udsReqTransferExitMessage ) );

   // check that the file was created and that the content was written properly
   EXPECT_TRUE( file.doesExist() );
   EXPECT_EQ( DIA_SUCCESS, file.open( "rb+" ) );
   std::vector<uint8_t> fileData;
   size_t               numOfBytes = 100;

   fileData.reserve( numOfBytes );
   fileData.resize( numOfBytes );
   EXPECT_EQ( DIA_SUCCESS, file.rawRead( &fileData[0], &numOfBytes ) );
   EXPECT_EQ( 10U, numOfBytes );
   fileData.resize( numOfBytes );
   EXPECT_EQ( 10U, fileData.size() );
   EXPECT_TRUE( std::equal( vecFileData.begin(), vecFileData.begin() + numOfBytes, fileData.begin() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTUpDownloadStrategyFiles, requestFileTransfer_ReadFile_nok_FileDoesNotExist )
{
   std::vector<uint8_t> udsReqFileTransferMessage;

   udsReqFileTransferMessage.push_back( 0x38 );
   udsReqFileTransferMessage.push_back( 0x04 ); // read file
   udsReqFileTransferMessage.push_back( 0x00 );
   udsReqFileTransferMessage.push_back( 0x19 ); // file path and name string is 19 bytes long
   std::string filePathAndName = "/tmp/myTestFileToRead.dat";

   std::copy( filePathAndName.begin(), filePathAndName.end(), std::back_inserter( udsReqFileTransferMessage ) );
   udsReqFileTransferMessage.push_back( 0x00 ); // no compression, no encryption
//   udsReqFileTransferMessage.push_back(0x01); // 1 byte for file size parameter
//   udsReqFileTransferMessage.push_back(0x0A); // 5 bytes data size
//   udsReqFileTransferMessage.push_back(0x0A); // 5 bytes data size

   ukernel::File file( filePathAndName );

   EXPECT_EQ( DIA_SUCCESS, file.remove() );

   const uint32_t blockByteNumber = 2;

   mBlockSizeInBytes = 64;
   // Add Strategy
   std::shared_ptr<UpDownloadStrategy> pUpDownloadStrategyFiles = std::make_shared<UpDownloadStrategyFiles>( "MyFileStrategy", blockByteNumber, mBlockSizeInBytes );

   mpDataDownloadManager->addUpDownloadStrategy( pUpDownloadStrategyFiles );

   EXPECT_EQ( DIA_E_UPLOAD_DOWNLOAD_NOT_ACCEPTED_FILE_READ, mpDataDownloadManager->requestFileTransfer( udsReqFileTransferMessage ) );
}

} // namespace updownload

} // namespace dia
