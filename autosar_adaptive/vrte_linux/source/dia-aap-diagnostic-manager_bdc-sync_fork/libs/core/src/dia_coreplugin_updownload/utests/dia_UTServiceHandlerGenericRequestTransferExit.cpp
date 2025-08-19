/*!
 * \file
 *
 * \brief
 *
 * \details     This file contains UnitTests (UT) for the ServiceHandlerRequestTransferExit.
 *
 * \component   Diagnostics
 *
 * \ingroup     dia_coreplugin_updownload_UT
 *
 * \copyright   (c) 2014 Robert Bosch GmbH. All rights reserved.
 */

#include <generics/dia_UTSetupEngine.h>
#include "dia_MockUpDownloadManager.h"
#include "dia_ServiceHandlerGenericRequestTransferExit.h"

namespace dia {

using namespace engine::defsUds;
namespace updownload {

class dia_UTServiceHandlerGenericRequestTransferExit
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
protected:
   void SetUp() override;
   void TearDown() override;


protected:
   std::shared_ptr<ServiceHandlerGenericRequestTransferExit> mpTestObj;
   MockUpDownloadManager*                                    mpDataDownloadManager;
};

//-----------------------------------------------------------------------------

void dia_UTServiceHandlerGenericRequestTransferExit::SetUp()
{
   MockUpDownloadManager::preventSingletonCreation = false;

   setUpDownloadManagerFunctionPointers( updownload::UTgetInstanceOfUpDownloadManager, updownload::UTreleaseInstanceOfUpDownloadManager );
   mpDataDownloadManager = (MockUpDownloadManager*) updownload::getInstanceOfUpDownloadManager();
   EXPECT_NE( (MockUpDownloadManager*) nullptr, mpDataDownloadManager );
   mpTestObj = std::make_shared<ServiceHandlerGenericRequestTransferExit>();

   SetupEngine( mpTestObj );
}

//-----------------------------------------------------------------------------

void dia_UTServiceHandlerGenericRequestTransferExit::TearDown()
{
   updownload::releaseInstanceOfUpDownloadManager();
   TearDownEngine();
   MockUpDownloadManager::preventSingletonCreation = false;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericRequestTransferExit, vProcessRequest )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_TRANSFER_EXIT } );
   EXPECT_CALL( *mpDataDownloadManager, transferExit( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   mpTestObj->vProcessRequest( mVecArgs );
   checkUdsResult( std::vector<uint8_t>{ 0x77 } );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericRequestTransferExit, vProcessRequest_ValidationFailed )
{
   // simulate incoming request with one additional byte (not supported)
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_TRANSFER_EXIT, 0x10 } );
   EXPECT_CALL( *mpDataDownloadManager, transferExit( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_TRANSFER_EXIT, DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericRequestTransferExit, vProcessRequest_NoPointerToDownloadManager )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_TRANSFER_EXIT } );

   // destroy singleton and prevent recreation
   releaseInstanceOfUpDownloadManager();
   MockUpDownloadManager::preventSingletonCreation = true;

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_TRANSFER_EXIT, DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTServiceHandlerGenericRequestTransferExit, vProcessRequest_requestTransferExitFailed )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_TRANSFER_EXIT } );
   EXPECT_CALL( *mpDataDownloadManager, transferExit( An<std::vector<uint8_t>&>() ) ).WillRepeatedly( Return( DIA_E_CONDITIONS_NOT_CORRECT ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_TRANSFER_EXIT, DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
}

} // namespace updownload

} // namespace dia
