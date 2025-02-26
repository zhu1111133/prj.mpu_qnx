/*!
 * \file
 *
 * \brief
 *
 * \details     This file contains UnitTests (UT) for the ServiceHandlerRequestFileTransfer.
 *
 * \component   Diagnostics
 *
 * \ingroup     dia_coreplugin_updownload_UT
 *
 * \copyright   (c) 2017-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright   (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <limits.h>
#include "gtest/gtest.h"
#include <generics/dia_UTSetupEngine.h>
#include "dia_MockUpDownloadManager.h"
#include "dia_ServiceHandlerGenericRequestFileTransfer.h"

namespace dia {

using namespace engine::defsUds;
namespace updownload {

class UTServiceHandlerGenericRequestFileTransfer
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
protected:
   void SetUp() override;
   void TearDown() override;


protected:
   std::shared_ptr<ServiceHandlerGenericRequestFileTransfer> mpTestObj;
   MockUpDownloadManager*                                    mpDataDownloadManager;
};

//-----------------------------------------------------------------------------

void UTServiceHandlerGenericRequestFileTransfer::SetUp()
{
   MockUpDownloadManager::preventSingletonCreation = false;

   setUpDownloadManagerFunctionPointers( UTgetInstanceOfUpDownloadManager, UTreleaseInstanceOfUpDownloadManager );
   mpDataDownloadManager = (MockUpDownloadManager*) getInstanceOfUpDownloadManager();
   EXPECT_NE( (MockUpDownloadManager*) nullptr, mpDataDownloadManager );

   mpTestObj = std::make_shared<ServiceHandlerGenericRequestFileTransfer>();

   mpFactory = (ukernel::MockFactory*) ukernel::getInstanceOfFactory();
   SetupEngine( mpTestObj );
}

//-----------------------------------------------------------------------------

void UTServiceHandlerGenericRequestFileTransfer::TearDown()
{
   updownload::releaseInstanceOfUpDownloadManager();
   TearDownEngine();
   MockUpDownloadManager::preventSingletonCreation = false;
   int32_t systemReturn { system( "rm -f /tmp/myTestFile.dat" ) };
   EXPECT_EQ( 0, systemReturn );
}

//-----------------------------------------------------------------------------

TEST_F( UTServiceHandlerGenericRequestFileTransfer, vProcessRequest_AddFile )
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

   setMsg( udsReqFileTransferMessage );

   std::vector<uint8_t> responseData;

   responseData.push_back( 0x01 );
   responseData.push_back( 0x02 );
   responseData.push_back( 0x00 );
   responseData.push_back( 0x40 );
   responseData.push_back( 0x00 );


   EXPECT_CALL( *mpDataDownloadManager, requestFileTransfer( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mpDataDownloadManager, getResponseData() ).WillRepeatedly( Return( &responseData ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ 0x78, 0x01, 2, 0, 0x40, 0 } );
}

//-----------------------------------------------------------------------------

TEST_F( UTServiceHandlerGenericRequestFileTransfer, vProcessRequest_NoPointerToDownloadManager )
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
   setMsg( udsReqFileTransferMessage );

   // destroy singleton and prevent recreation
   releaseInstanceOfUpDownloadManager();
   MockUpDownloadManager::preventSingletonCreation = true;

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( 0x38, DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
}

//-----------------------------------------------------------------------------

TEST_F( UTServiceHandlerGenericRequestFileTransfer, vProcessRequest_requestFileTransferFailed )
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
   setMsg( udsReqFileTransferMessage );

   EXPECT_CALL( *mpDataDownloadManager, requestFileTransfer( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_E_CONDITIONS_NOT_CORRECT ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( 0x38, DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
}

//-----------------------------------------------------------------------------

TEST_F( UTServiceHandlerGenericRequestFileTransfer, vProcessRequest_noResponseData )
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
   setMsg( udsReqFileTransferMessage );

   EXPECT_CALL( *mpDataDownloadManager, requestFileTransfer( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mpDataDownloadManager, getResponseData() ).WillRepeatedly( Return( ( const std::vector<uint8_t>* ) 0 ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( 0x38, DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
}

} // namespace updownload

} // namespace dia
