/*!
 * \file
 *
 * \brief
 *
 * \details     This file contains UnitTests (UT) for the ServiceHandlerDownload.
 *
 * \component   Diagnostics
 *
 * \ingroup     dia_coreplugin_updownload_UT
 *
 * \copyright   (c) 2014 Robert Bosch GmbH. All rights reserved.
 */


#include <generics/dia_UTSetupEngine.h>
#include "dia_MockUpDownloadManager.h"
#include "dia_ServiceHandlerGenericRequestDownload.h"


namespace dia {

using namespace engine::defsUds;
namespace updownload {

constexpr uint16_t DIA_C_U16_DATA_DOWNLOAD_BLOCK_MAX_BYTES = 0x0400U;
constexpr uint16_t DIA_C_U16_DATA_DOWNLOAD_BLOCK_BYTE_NUM  = 2U;

class dia_UTServiceHandlerGenericRequestDownload
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<ServiceHandlerGenericRequestDownload> mpTestObj;
   MockUpDownloadManager*                                mpDataDownloadManager;
};

//-----------------------------------------------------------------------------

void dia_UTServiceHandlerGenericRequestDownload::SetUp()
{
   MockUpDownloadManager::preventSingletonCreation = false;

   setUpDownloadManagerFunctionPointers( UTgetInstanceOfUpDownloadManager, UTreleaseInstanceOfUpDownloadManager );
   mpDataDownloadManager = (MockUpDownloadManager*) getInstanceOfUpDownloadManager();
   EXPECT_NE( (MockUpDownloadManager*) 0, mpDataDownloadManager );
   mpTestObj = std::make_shared<ServiceHandlerGenericRequestDownload>();

   mpFactory = (ukernel::MockFactory*) ukernel::getInstanceOfFactory();
   SetupEngine( mpTestObj );
}

//-----------------------------------------------------------------------------

void dia_UTServiceHandlerGenericRequestDownload::TearDown()
{
   releaseInstanceOfUpDownloadManager();
   TearDownEngine();
   MockUpDownloadManager::preventSingletonCreation = false;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericRequestDownload, vProcessRequest )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD, 0x00, 0x33, 0x00, 0x02, 0x40, 0x00, 0x00, 0x1E } );

   std::vector<uint8_t> responseData;

   responseData.push_back( 0x20 );
   responseData.push_back( (uint8_t) ( ( DIA_C_U16_DATA_DOWNLOAD_BLOCK_MAX_BYTES ) >> 8 ) );
   responseData.push_back( (uint8_t) ( ( DIA_C_U16_DATA_DOWNLOAD_BLOCK_MAX_BYTES ) & 0x0F ) );

   EXPECT_CALL( *mpDataDownloadManager, requestDownload( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mpDataDownloadManager, getResponseData() ).WillRepeatedly( Return( &responseData ) );

   mpTestObj->vProcessRequest( mVecArgs );

   uint8_t lengthFormatIdentifier = (uint8_t) ( ( DIA_C_U16_DATA_DOWNLOAD_BLOCK_BYTE_NUM ) << 4 );
   uint8_t blockSizeMaxHByte      = (uint8_t) ( ( DIA_C_U16_DATA_DOWNLOAD_BLOCK_MAX_BYTES ) >> 8 );
   uint8_t blockSizeMaxLByte      = (uint8_t) ( ( DIA_C_U16_DATA_DOWNLOAD_BLOCK_MAX_BYTES ) & 0x0F );

   checkUdsResult( std::vector<uint8_t>{ 0x74, lengthFormatIdentifier, blockSizeMaxHByte, blockSizeMaxLByte } );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericRequestDownload, vProcessRequest_ValidationFailed )
{
   // simulate incoming request using a compression (not supported)
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD, 0x10, 0x33, 0x00, 0x02, 0x40, 0x00, 0x00, 0x1E } );

   EXPECT_CALL( *mpDataDownloadManager, requestDownload( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_E_OUT_OF_RANGE ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD, DIA_E_U8_UDS_OUT_OF_RANGE );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericRequestDownload, vProcessRequest_NoPointerToDownloadManager )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD, 0x00, 0x33, 0x00, 0x02, 0x40, 0x00, 0x00, 0x1E } );

   // destroy singleton and prevent recreation
   MockUpDownloadManager::preventSingletonCreation = true;

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD, DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericRequestDownload, vProcessRequest_requestDownloadFailed )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD, 0x00, 0x33, 0x00, 0x02, 0x40, 0x00, 0x00, 0x1E } );

   EXPECT_CALL( *mpDataDownloadManager, requestDownload( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_E_CONDITIONS_NOT_CORRECT ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_REQUEST_DATA_DOWNLOAD, DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
}

} // namespace updownload

} // namespace dia
