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
#include <dia_core.h>
#include <dia_FileTransferFSM.h>
#include "gtest/gtest.h"

namespace dia {

namespace updownload {

namespace dia_FileTransferFSM {

enum enFileTransferFSMAction
{
   DIA_FSM_ACTION_CALC_CRC_RAM = 0x01,
   DIA_FSM_ACTION_CHECK_FOR_COMPLETION,
   DIA_FSM_ACTION_DELETE_FILE,
   DIA_FSM_ACTION_DOWNLOAD_DATA,
   DIA_FSM_ACTION_POSTPROCESS_DOWNLOAD,
   DIA_FSM_ACTION_POSTPROCESS_UPLOAD,
   DIA_FSM_ACTION_PREPARE_DIR_READ,
   DIA_FSM_ACTION_PREPARE_FILE_ADD,
   DIA_FSM_ACTION_PREPARE_FILE_DELETE,
   DIA_FSM_ACTION_PREPARE_FILE_READ,
   DIA_FSM_ACTION_PREPARE_FILE_REPLACE,
   DIA_FSM_ACTION_RESET,
   DIA_FSM_ACTION_SAVE_FILE,
   DIA_FSM_ACTION_SEND_DOWNLOAD_TRANSFER_DATA_RESPONSE,
   DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED,
   DIA_FSM_ACTION_SEND_ERR_INVALID_DATA,
   DIA_FSM_ACTION_SEND_ERR_INVALID_DATA_TRANSFER_EXIT,
   DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT,
   DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH,
   DIA_FSM_ACTION_SEND_ERR_INVALID_REQUEST,
   DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE,
   DIA_FSM_ACTION_SEND_ERR_NO_PERMISSION,
   DIA_FSM_ACTION_SEND_ERR_REQUEST_REJECTED_DIR_READ,
   DIA_FSM_ACTION_SEND_ERR_REQUEST_REJECTED_FILE_ADD,
   DIA_FSM_ACTION_SEND_ERR_REQUEST_REJECTED_FILE_DELETE,
   DIA_FSM_ACTION_SEND_ERR_REQUEST_REJECTED_FILE_READ,
   DIA_FSM_ACTION_SEND_ERR_REQUEST_REJECTED_FILE_REPLACE,
   DIA_FSM_ACTION_SEND_REQUEST_DIR_READ_RESPONSE,
   DIA_FSM_ACTION_SEND_REQUEST_FILE_ADD_RESPONSE,
   DIA_FSM_ACTION_SEND_REQUEST_FILE_DELETE_RESPONSE,
   DIA_FSM_ACTION_SEND_REQUEST_FILE_READ_RESPONSE,
   DIA_FSM_ACTION_SEND_REQUEST_FILE_REPLACE_RESPONSE,
   DIA_FSM_ACTION_SEND_TRANSFER_EXIT_RESPONSE,
   DIA_FSM_ACTION_SEND_UPLOAD_TRANSFER_DATA_RESPONSE,
   DIA_FSM_ACTION_SET_DOWNLOAD_ACTIVE,
   DIA_FSM_ACTION_SET_UPLOAD_ACTIVE,
   DIA_FSM_ACTION_UPLOAD_DATA,
   DIA_FSM_ACTION_VALIDATE_FILE_TRANSFER_REQUEST,
   DIA_FSM_ACTION_VALIDATE_TRANSFERRED_DATA,
   DIA_FSM_GUARD_ARE_DIR_READ_CONDITIONS_OK,
   DIA_FSM_GUARD_ARE_FILE_ADD_CONDITIONS_OK,
   DIA_FSM_GUARD_ARE_FILE_DELETE_CONDITIONS_OK,
   DIA_FSM_GUARD_ARE_FILE_READ_CONDITIONS_OK,
   DIA_FSM_GUARD_ARE_FILE_REPLACE_CONDITIONS_OK,
   DIA_FSM_GUARD_IS_CRC_OK,
   DIA_FSM_GUARD_IS_DATA_VALID
};

class UTFileTransferFSM
   : public ::testing::Test,
     protected FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions
   virtual void vFsmCalcCrcRam( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CALC_CRC_RAM;
   }

   virtual void vFsmCheckForCompletion( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CHECK_FOR_COMPLETION;
   }

   virtual void vFsmDeleteFile( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_DELETE_FILE;
   }

   virtual void vFsmDownloadData( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_DOWNLOAD_DATA;
   }

   virtual void vFsmPostprocessDownload( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_POSTPROCESS_DOWNLOAD;
   }

   virtual void vFsmPostprocessUpload( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_POSTPROCESS_UPLOAD;
   }

   virtual void vFsmPrepareDirRead( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_PREPARE_DIR_READ;
   }

   virtual void vFsmPrepareFileAdd( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_PREPARE_FILE_ADD;
   }

   virtual void vFsmPrepareFileDelete( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_PREPARE_FILE_DELETE;
   }

   virtual void vFsmPrepareFileRead( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_PREPARE_FILE_READ;
   }

   virtual void vFsmPrepareFileReplace( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_PREPARE_FILE_REPLACE;
   }

   virtual void vFsmReset( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_RESET;
   }

   virtual void vFsmSaveFile( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SAVE_FILE;
   }

   virtual void vFsmSendDownloadTransferDataResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_DOWNLOAD_TRANSFER_DATA_RESPONSE;
   }

   virtual void vFsmSendErrorAlreadyRequested( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED;
   }

   virtual void vFsmSendErrorInvalidData( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_INVALID_DATA;
   }

   virtual void vFsmSendErrorInvalidDataTransExit( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_INVALID_DATA_TRANSFER_EXIT;
   }

   virtual void vFsmSendErrorInvalidFormat( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT;
   }

   virtual void vFsmSendErrorInvalidLength( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH;
   }

   virtual void vFsmSendErrorInvalidRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_INVALID_REQUEST;
   }

   virtual void vFsmSendErrorInvalidSequence( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE;
   }

   virtual void vFsmSendErrorNoPermission( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_NO_PERMISSION;
   }

   virtual void vFsmSendErrorRequestRejectedDirRead( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_REQUEST_REJECTED_DIR_READ;
   }

   virtual void vFsmSendErrorRequestRejectedFileAdd( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_REQUEST_REJECTED_FILE_ADD;
   }

   virtual void vFsmSendErrorRequestRejectedFileDelete( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_REQUEST_REJECTED_FILE_DELETE;
   }

   virtual void vFsmSendErrorRequestRejectedFileRead( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_REQUEST_REJECTED_FILE_READ;
   }

   virtual void vFsmSendErrorRequestRejectedFileReplace( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_REQUEST_REJECTED_FILE_REPLACE;
   }

   virtual void vFsmSendRequestDirReadResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_DIR_READ_RESPONSE;
   }

   virtual void vFsmSendRequestFileAddResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_FILE_ADD_RESPONSE;
   }

   virtual void vFsmSendRequestFileDeleteResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_FILE_DELETE_RESPONSE;
   }

   virtual void vFsmSendRequestFileReadResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_FILE_READ_RESPONSE;
   }

   virtual void vFsmSendRequestFileReplaceResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_FILE_REPLACE_RESPONSE;
   }

   virtual void vFsmSendTransExitResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_TRANSFER_EXIT_RESPONSE;
   }

   virtual void vFsmSendUploadTransferDataResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_UPLOAD_TRANSFER_DATA_RESPONSE;
   }

   virtual void vFsmSetDownloadActive( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_DOWNLOAD_ACTIVE;
   }

   virtual void vFsmSetUploadActive( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_UPLOAD_ACTIVE;
   }

   virtual void vFsmUploadData( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_UPLOAD_DATA;
   }

   virtual void vFsmValidateFileTransferRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_VALIDATE_FILE_TRANSFER_REQUEST;
   }

   virtual void vFsmValidateTransferredData( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_VALIDATE_TRANSFERRED_DATA;
   }

   // FSM guards
   virtual bool areDirReadConditionsOK( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_ARE_DIR_READ_CONDITIONS_OK;

      return mAreDirReadConditionsOk;
   }

   virtual bool areFileAddConditionsOK( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_ARE_FILE_ADD_CONDITIONS_OK;

      return mAreFileAddConditionsOk;
   }

   virtual bool areFileDeleteConditionsOK( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_ARE_FILE_DELETE_CONDITIONS_OK;

      return mAreFileDeleteConditionsOk;
   }

   virtual bool areFileReadConditionsOK( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_ARE_FILE_READ_CONDITIONS_OK;

      return mAreFileReadConditionsOk;
   }

   virtual bool areFileReplaceConditionsOK( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_ARE_FILE_REPLACE_CONDITIONS_OK;

      return mAreFileReplaceConditionsOk;
   }

   virtual bool bFsmIsCrcOk( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_CRC_OK;

      return mIsCrcOk;
   }

   virtual bool bFsmIsDataValid( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_DATA_VALID;

      return mIsDataValid;
   }

   void resetToInitialState( void );
   void setState_DeleteFile( void );
   void setState_DownloadDataTransfer( void );
   void setState_DownloadingData( void );
   void setState_DownloadDone( void );
   void setState_UploadDataTransfer( void );
   void setState_UploadDone( void );

protected:
   Fsm* mpFSM;

   int                     mTop;
   enFileTransferFSMAction mCallbackSequence[100];

   bool mAreDirReadConditionsOk;
   bool mAreFileAddConditionsOk;
   bool mAreFileDeleteConditionsOk;
   bool mAreFileReadConditionsOk;
   bool mAreFileReplaceConditionsOk;

   bool mIsDataValid;
   bool mIsCrcOk;
//   bool mAreDownloadConditionsOk;
//   bool mAreUploadConditionsOk;
};

//-----------------------------------------------------------------------------

void UTFileTransferFSM::SetUp( void )
{
   // create the state machine object
   mTop = 0;

   Fsm::createFSM( &mpFSM, this );

   mIsDataValid                = false;
   mIsCrcOk                    = false;
   mAreDirReadConditionsOk     = false;
   mAreFileAddConditionsOk     = false;
   mAreFileDeleteConditionsOk  = false;
   mAreFileReadConditionsOk    = false;
   mAreFileReplaceConditionsOk = false;
//   mAreDownloadConditionsOk = true;
//   mAreUploadConditionsOk   = true;
}

//-----------------------------------------------------------------------------

void UTFileTransferFSM::TearDown( void )
{
   // create the state machine object
   delete mpFSM;
   mpFSM = nullptr;
}

//-----------------------------------------------------------------------------

void UTFileTransferFSM::resetToInitialState( void )
{
   mIsDataValid = false;
   mIsCrcOk     = false;
//   mAreDownloadConditionsOk = true;
//   mAreUploadConditionsOk   = true;
   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

void UTFileTransferFSM::setState_DownloadDataTransfer( void )
{
   resetToInitialState();
   mAreFileAddConditionsOk = true;
   mpFSM->acceptEvent( evRequestFileAdd, 0 );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
   mAreFileAddConditionsOk = false;
   mTop                    = 0;
}

//evRequestFileAdd               DownloadData            areFileAddConditionsOK     {}          {vFsmPrepareFileAdd vFsmSendRequestFileAddResponse}
//evRequestFileAdd               *                       {}                         {}          vFsmSendErrorRequestRejectedFileAdd

//-----------------------------------------------------------------------------

void UTFileTransferFSM::setState_UploadDataTransfer( void )
{
   resetToInitialState();
   mAreFileReadConditionsOk = true;
   mpFSM->acceptEvent( evRequestFileRead, 0 );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
   mAreFileReadConditionsOk = false;
   mTop                     = 0;
}

//-----------------------------------------------------------------------------

void UTFileTransferFSM::setState_DeleteFile( void )
{
   resetToInitialState();
   mAreFileDeleteConditionsOk = true;
   mpFSM->acceptEvent( evRequestFileDelete, 0 );
   EXPECT_STREQ( "DeleteFile", mpFSM->getStateName() );
   mAreFileDeleteConditionsOk = false;
   mTop                       = 0;
}

//-----------------------------------------------------------------------------

void UTFileTransferFSM::setState_DownloadingData( void )
{
   setState_DownloadDataTransfer();

   mIsDataValid = true;

   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

void UTFileTransferFSM::setState_DownloadDone( void )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

void UTFileTransferFSM::setState_UploadDone( void )
{
   setState_UploadDataTransfer();
   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, InitialState )
{
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// State NotActive
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( UTFileTransferFSM, evDataTransferComplete_InState_NotActive )
{
   resetToInitialState();

   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferDone_InState_NotActive )
{
   resetToInitialState();

   mpFSM->acceptEvent( evDataTransferDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferExit_InState_NotActive )
{
   resetToInitialState();

   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferRx_InState_NotActive )
{
   resetToInitialState();

   mpFSM->acceptEvent( evDataTransferRx, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferValidated_InState_NotActive )
{
   resetToInitialState();

   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evFileDeleted_InState_NotActive )
{
   resetToInitialState();

   mpFSM->acceptEvent( evFileDeleted, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evIdle_InState_NotActive )
{
   resetToInitialState();

   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidFormat_InState_NotActive )
{
   resetToInitialState();

   mpFSM->acceptEvent( evInvalidFormat, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidLength_InState_NotActive )
{
   resetToInitialState();

   mpFSM->acceptEvent( evInvalidLength, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidRequest_InState_NotActive )
{
   resetToInitialState();

   mpFSM->acceptEvent( evInvalidRequest, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evNoPermission_InState_NotActive )
{
   resetToInitialState();

   mpFSM->acceptEvent( evNoPermission, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_NO_PERMISSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestDirRead_InState_NotActive_Conditions_OK )
{
   resetToInitialState();

   mAreDirReadConditionsOk = true;

   mpFSM->acceptEvent( evRequestDirRead, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_DIR_READ_CONDITIONS_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_DIR_READ, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_DIR_READ_RESPONSE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_UPLOAD_ACTIVE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_FOR_COMPLETION, mCallbackSequence[4] );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestDirRead_InState_NotActive_Conditions_NOK )
{
   resetToInitialState();

   mAreDirReadConditionsOk = false;

   mpFSM->acceptEvent( evRequestDirRead, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_DIR_READ_CONDITIONS_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_REQUEST_REJECTED_DIR_READ, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileAdd_InState_NotActive_Conditions_OK )
{
   resetToInitialState();

   mAreFileAddConditionsOk = true;

   mpFSM->acceptEvent( evRequestFileAdd, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_FILE_ADD_CONDITIONS_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_FILE_ADD, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_FILE_ADD_RESPONSE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_DOWNLOAD_ACTIVE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_FOR_COMPLETION, mCallbackSequence[4] );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileAdd_InState_NotActive_Conditions_NOK )
{
   resetToInitialState();

   mAreFileAddConditionsOk = false;

   mpFSM->acceptEvent( evRequestFileAdd, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_FILE_ADD_CONDITIONS_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_REQUEST_REJECTED_FILE_ADD, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileDelete_InState_NotActive_Conditions_OK )
{
   resetToInitialState();

   mAreFileDeleteConditionsOk = true;

   mpFSM->acceptEvent( evRequestFileDelete, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_FILE_DELETE_CONDITIONS_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_FILE_DELETE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DELETE_FILE, mCallbackSequence[2] );
   EXPECT_STREQ( "DeleteFile", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileDelete_InState_NotActive_Conditions_NOK )
{
   resetToInitialState();

   mAreFileDeleteConditionsOk = false;

   mpFSM->acceptEvent( evRequestFileDelete, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_FILE_DELETE_CONDITIONS_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_REQUEST_REJECTED_FILE_DELETE, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileRead_InState_NotActive_Conditions_OK )
{
   resetToInitialState();

   mAreFileReadConditionsOk = true;

   mpFSM->acceptEvent( evRequestFileRead, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_FILE_READ_CONDITIONS_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_FILE_READ, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_FILE_READ_RESPONSE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_UPLOAD_ACTIVE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_FOR_COMPLETION, mCallbackSequence[4] );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileRead_InState_NotActive_Conditions_NOK )
{
   resetToInitialState();

   mAreFileReadConditionsOk = false;

   mpFSM->acceptEvent( evRequestFileRead, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_FILE_READ_CONDITIONS_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_REQUEST_REJECTED_FILE_READ, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileReplace_InState_NotActive_Conditions_OK )
{
   resetToInitialState();

   mAreFileReplaceConditionsOk = true;

   mpFSM->acceptEvent( evRequestFileReplace, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_FILE_REPLACE_CONDITIONS_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_FILE_REPLACE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_FILE_REPLACE_RESPONSE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_DOWNLOAD_ACTIVE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_FOR_COMPLETION, mCallbackSequence[4] );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileReplace_InState_NotActive_Conditions_NOK )
{
   resetToInitialState();

   mAreFileReplaceConditionsOk = false;

   mpFSM->acceptEvent( evRequestFileReplace, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_FILE_REPLACE_CONDITIONS_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_REQUEST_REJECTED_FILE_REPLACE, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileTransfer_InState_NotActive )
{
   resetToInitialState();

   mpFSM->acceptEvent( evRequestFileTransfer, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATE_FILE_TRANSFER_REQUEST, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evTimeout_InState_NotActive )
{
   resetToInitialState();

   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evSessionChange_InState_NotActive )
{
   resetToInitialState();

   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evSessionChange, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// State DownloadDataTransfer
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( UTFileTransferFSM, evDataTransferComplete_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CALC_CRC_RAM, mCallbackSequence[0] );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferDone_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evDataTransferDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferExit_InState_DownloadDataTransfer_isCrcOK )
{
   setState_DownloadDataTransfer();

   mIsCrcOk = true;

   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CRC_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SAVE_FILE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_DOWNLOAD, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_TRANSFER_EXIT_RESPONSE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[4] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferExit_InState_DownloadDataTransfer_isCrcNOK )
{
   setState_DownloadDataTransfer();

   mIsCrcOk = false;

   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CRC_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_DATA_TRANSFER_EXIT, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[2] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferRx_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evDataTransferRx, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATE_TRANSFERRED_DATA, mCallbackSequence[0] );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferValidated_InState_DownloadDataTransfer_isDataValidTrue )
{
   setState_DownloadDataTransfer();

   mIsDataValid = true;

   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_DATA_VALID, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DOWNLOAD_DATA, mCallbackSequence[1] );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferValidated_InState_DownloadDataTransfer_isDataValidFalse )
{
   setState_DownloadDataTransfer();

   mIsDataValid = false;

   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_DATA_VALID, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_DATA, mCallbackSequence[1] );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evFileDeleted_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evFileDeleted, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evIdle_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidFormat_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evInvalidFormat, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidLength_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evInvalidLength, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidRequest_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evInvalidRequest, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evNoPermission_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evNoPermission, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_NO_PERMISSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestDirRead_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evRequestDirRead, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileAdd_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evRequestFileAdd, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileDelete_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evRequestFileDelete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileRead_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evRequestFileRead, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileReplace_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evRequestFileReplace, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}


//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileTransfer_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evRequestFileTransfer, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED, mCallbackSequence[0] );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evTimeout_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evSessionChange_InState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mpFSM->acceptEvent( evSessionChange, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_DOWNLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// State DownloadingData
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( UTFileTransferFSM, evDataTransferComplete_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferDone_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evDataTransferDone, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_DOWNLOAD_TRANSFER_DATA_RESPONSE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_FOR_COMPLETION, mCallbackSequence[1] );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferExit_InState_DownloadingData_isCrcOK )
{
   setState_DownloadingData();

   mIsCrcOk = true;

   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CRC_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SAVE_FILE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_DOWNLOAD, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_TRANSFER_EXIT_RESPONSE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[4] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferExit_InState_DownloadingData_isCrcNOK )
{
   setState_DownloadingData();

   mIsCrcOk = false;

   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CRC_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_DATA_TRANSFER_EXIT, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[2] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferRx_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evDataTransferRx, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferValidated_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evFileDeleted_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evFileDeleted, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evIdle_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidFormat_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evInvalidFormat, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidLength_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evInvalidLength, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidRequest_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evInvalidRequest, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evNoPermission_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evNoPermission, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_NO_PERMISSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestDirRead_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evRequestDirRead, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileAdd_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evRequestFileAdd, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileDelete_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evRequestFileDelete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileRead_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evRequestFileRead, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileReplace_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evRequestFileReplace, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileTransfer_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evRequestFileTransfer, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED, mCallbackSequence[0] );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evTimeout_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evSessionChange_InState_DownloadingData )
{
   setState_DownloadingData();

   mpFSM->acceptEvent( evSessionChange, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_DOWNLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// State DownloadDone
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( UTFileTransferFSM, evDataTransferComplete_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferDone_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evDataTransferDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferExit_InState_DownloadDone_isCrcOK )
{
   setState_DownloadDone();

   mIsCrcOk = true;

   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CRC_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SAVE_FILE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_DOWNLOAD, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_TRANSFER_EXIT_RESPONSE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[4] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferExit_InState_DownloadDone_isCrcNOK )
{
   setState_DownloadDone();

   mIsCrcOk = false;

   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CRC_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_DATA_TRANSFER_EXIT, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[2] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferRx_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evDataTransferRx, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferValidated_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evFileDeleted_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evFileDeleted, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evIdle_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidFormat_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evInvalidFormat, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidLength_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evInvalidLength, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidRequest_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evInvalidRequest, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evNoPermission_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evNoPermission, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_NO_PERMISSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestDirRead_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evRequestDirRead, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileAdd_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evRequestFileAdd, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileDelete_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evRequestFileDelete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileRead_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evRequestFileRead, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileReplace_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evRequestFileReplace, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileTransfer_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evRequestFileTransfer, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED, mCallbackSequence[0] );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evTimeout_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evSessionChange_InState_DownloadDone )
{
   setState_DownloadDone();

   mpFSM->acceptEvent( evSessionChange, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_DOWNLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// State UploadDataTransfer
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( UTFileTransferFSM, evDataTransferComplete_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferDone_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evDataTransferDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferExit_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_UPLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_TRANSFER_EXIT_RESPONSE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[2] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferRx_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evDataTransferRx, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_UPLOAD_DATA, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_UPLOAD_TRANSFER_DATA_RESPONSE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_FOR_COMPLETION, mCallbackSequence[2] );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferValidated_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evFileDeleted_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evFileDeleted, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evIdle_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidFormat_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evInvalidFormat, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidLength_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evInvalidLength, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidRequest_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evInvalidRequest, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evNoPermission_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evNoPermission, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_NO_PERMISSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestDirRead_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evRequestDirRead, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileAdd_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evRequestFileAdd, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileDelete_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evRequestFileDelete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileRead_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evRequestFileRead, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileReplace_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evRequestFileReplace, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}


//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileTransfer_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evRequestFileTransfer, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED, mCallbackSequence[0] );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evTimeout_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evSessionChange_InState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mpFSM->acceptEvent( evSessionChange, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_UPLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// State UploadDone
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( UTFileTransferFSM, evDataTransferComplete_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferDone_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evDataTransferDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferExit_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_UPLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_TRANSFER_EXIT_RESPONSE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[2] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferRx_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evDataTransferRx, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferValidated_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evFileDeleted_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evFileDeleted, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evIdle_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidFormat_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evInvalidFormat, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidLength_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evInvalidLength, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidRequest_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evInvalidRequest, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evNoPermission_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evNoPermission, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_NO_PERMISSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestDirRead_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evRequestDirRead, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileAdd_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evRequestFileAdd, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileDelete_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evRequestFileDelete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileRead_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evRequestFileRead, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileReplace_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evRequestFileReplace, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileTransfer_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evRequestFileTransfer, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED, mCallbackSequence[0] );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evTimeout_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evSessionChange_InState_UploadDone )
{
   setState_UploadDone();

   mpFSM->acceptEvent( evSessionChange, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_UPLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// State DeleteFile
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( UTFileTransferFSM, evDataTransferComplete_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DeleteFile", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferDone_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evDataTransferDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DeleteFile", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferExit_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DeleteFile", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferRx_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evDataTransferRx, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "DeleteFile", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evDataTransferValidated_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DeleteFile", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evFileDeleted_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evFileDeleted, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_FILE_DELETE_RESPONSE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evIdle_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidFormat_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evInvalidFormat, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidLength_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evInvalidLength, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evInvalidRequest_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evInvalidRequest, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_REQUEST, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evNoPermission_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evNoPermission, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_NO_PERMISSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestDirRead_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evRequestDirRead, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DeleteFile", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileAdd_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evRequestFileAdd, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DeleteFile", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileDelete_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evRequestFileDelete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DeleteFile", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileRead_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evRequestFileRead, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DeleteFile", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileReplace_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evRequestFileReplace, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DeleteFile", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evRequestFileTransfer_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evRequestFileTransfer, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED, mCallbackSequence[0] );
   EXPECT_STREQ( "DeleteFile", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTFileTransferFSM, evTimeout_InState_DeleteFile )
{
   setState_DeleteFile();

   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}


//enum FsmEvent
//{
//   evUnknown = 0,
//   evDataTransferComplete,
//   evDataTransferDone,
//   evDataTransferExit,
//   evDataTransferRx,
//   evDataTransferValidated,
//   evFileDeleted,
//   evIdle,
//   evInvalidFormat,
//   evInvalidLength,
//   evInvalidRequest,
//   evNoPermission,
//   evRequestDirRead,
//   evRequestFileAdd,
//   evRequestFileDelete,
//   evRequestFileRead,
//   evRequestFileReplace,
//   evRequestFileTransfer,
//   evTimeout,
//   evCount
//};
//
//enum enFileTransferFSMAction
//{
//   DIA_FSM_ACTION_CALC_CRC_RAM = 0x01,
//   DIA_FSM_ACTION_CHECK_FOR_COMPLETION,
//   DIA_FSM_ACTION_DELETE_FILE,
//   DIA_FSM_ACTION_DOWNLOAD_DATA,
//   DIA_FSM_ACTION_POSTPROCESS_DOWNLOAD,
//   DIA_FSM_ACTION_POSTPROCESS_UPLOAD,
//   DIA_FSM_ACTION_PREPARE_DIR_READ,
//   DIA_FSM_ACTION_PREPARE_FILE_ADD,
//   DIA_FSM_ACTION_PREPARE_FILE_DELETE,
//   DIA_FSM_ACTION_PREPARE_FILE_READ,
//   DIA_FSM_ACTION_PREPARE_FILE_REPLACE,
//   DIA_FSM_ACTION_RESET,
//   DIA_FSM_ACTION_SAVE_FILE,
//   DIA_FSM_ACTION_SEND_DOWNLOAD_TRANSFER_DATA_RESPONSE,
//   DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED,
//   DIA_FSM_ACTION_SEND_ERR_INVALID_DATA,
//   DIA_FSM_ACTION_SEND_ERR_INVALID_DATA_TRANSFER_EXIT,
//   DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT,
//   DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH,
//   DIA_FSM_ACTION_SEND_ERR_INVALID_REQUEST,
//   DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE,
//   DIA_FSM_ACTION_SEND_ERR_NO_PERMISSION,
//   DIA_FSM_ACTION_SEND_REQUEST_DIR_READ_RESPONSE,
//   DIA_FSM_ACTION_SEND_REQUEST_FILE_ADD_RESPONSE,
//   DIA_FSM_ACTION_SEND_REQUEST_FILE_DELETE_RESPONSE,
//   DIA_FSM_ACTION_SEND_REQUEST_FILE_READ_RESPONSE,
//   DIA_FSM_ACTION_SEND_REQUEST_FILE_REPLACE_RESPONSE,
//   DIA_FSM_ACTION_SEND_TRANSFER_EXIT_RESPONSE,
//   DIA_FSM_ACTION_SEND_UPLOAD_TRANSFER_DATA_RESPONSE,
//   DIA_FSM_ACTION_SET_DOWNLOAD_ACTIVE,
//   DIA_FSM_ACTION_SET_UPLOAD_ACTIVE,
//   DIA_FSM_ACTION_UPLOAD_DATA,
//   DIA_FSM_ACTION_VALIDATE_FILE_TRANSFER_REQUEST,
//   DIA_FSM_ACTION_VALIDATE_TRANSFERRED_DATA,
//   DIA_FSM_GUARD_IS_CRC_OK,
//   DIA_FSM_GUARD_IS_DATA_VALID
//};

//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTDataDownloadFSM, EventTimeoutInState_UploadDone)
//{
//   setState_UploadDone();
//
//   mTop = 0;
//   mpFSM->acceptEvent(dia_DataDownloadFSM::evTimeout,0);
//   EXPECT_EQ(1, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_RESET, mCallbackSequence[0]);
//   EXPECT_STREQ("NotActive",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTDataDownloadFSM, EventIdleInState_UploadDone)
//{
//   setState_UploadDone();
//
//   mTop = 0;
//   mpFSM->acceptEvent(dia_DataDownloadFSM::evIdle,0);
//   EXPECT_EQ(1, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_RESET, mCallbackSequence[0]);
//   EXPECT_STREQ("NotActive",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTDataDownloadFSM, EventInvalidAddrInState_UploadDone)
//{
//   setState_UploadDone();
//
//   mTop = 0;
//   mpFSM->acceptEvent(dia_DataDownloadFSM::evInvalidAddr,0);
//   EXPECT_EQ(2, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_SEND_ERR_INVALID_ADDRESS, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_RESET, mCallbackSequence[1]);
//   EXPECT_STREQ("NotActive",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTDataDownloadFSM, EventInvalidLengthInState_UploadDone)
//{
//   setState_UploadDone();
//
//   mTop = 0;
//   mpFSM->acceptEvent(dia_DataDownloadFSM::evInvalidLength,0);
//   EXPECT_EQ(2, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_RESET, mCallbackSequence[1]);
//   EXPECT_STREQ("NotActive",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTDataDownloadFSM, EventInvalidFormatInState_UploadDone)
//{
//   setState_UploadDone();
//
//   mTop = 0;
//   mpFSM->acceptEvent(dia_DataDownloadFSM::evInvalidFormat,0);
//   EXPECT_EQ(2, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_RESET, mCallbackSequence[1]);
//   EXPECT_STREQ("NotActive",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTDataDownloadFSM, EventRequestDownloadValidInState_UploadDone)
//{
//   setState_UploadDone();
//
//   mTop = 0;
//   mpFSM->acceptEvent(dia_DataDownloadFSM::evRequestDownloadValid,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("UploadDone",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTDataDownloadFSM, EventRequestUploadValidInState_UploadDone)
//{
//   setState_UploadDone();
//
//   mTop = 0;
//   mpFSM->acceptEvent(dia_DataDownloadFSM::evRequestUploadValid,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("UploadDone",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTDataDownloadFSM, EventRequestDownloadInState_UploadDone)
//{
//   setState_UploadDone();
//
//   mTop = 0;
//   mpFSM->acceptEvent(dia_DataDownloadFSM::evRequestDownload,0);
//   EXPECT_EQ(1, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[0]);
//   EXPECT_STREQ("UploadDone",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTDataDownloadFSM, EventRequestUploadInState_UploadDone)
//{
//   setState_UploadDone();
//
//   mTop = 0;
//   mpFSM->acceptEvent(dia_DataDownloadFSM::evRequestUpload,0);
//   EXPECT_EQ(1, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED, mCallbackSequence[0]);
//   EXPECT_STREQ("UploadDone",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTDataDownloadFSM, EventDataTransferExitInState_UploadDone)
//{
//   setState_UploadDone();
//
//   mTop = 0;
//   mpFSM->acceptEvent(dia_DataDownloadFSM::evDataTransferExit,0);
//   EXPECT_EQ(3, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_POSTPROCESS_UPLOAD, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_SEND_TRANSFER_EXIT_RESPONSE, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_RESET, mCallbackSequence[2]);
//   EXPECT_STREQ("NotActive",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTDataDownloadFSM, EventDataTransferRxInState_UploadDone)
//{
//   setState_UploadDone();
//
//   mTop = 0;
//   mpFSM->acceptEvent(dia_DataDownloadFSM::evDataTransferRx,0);
//   EXPECT_EQ(1, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[0]);
//   EXPECT_STREQ("UploadDone",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTDataDownloadFSM, EventDataTransferValidatedInState_UploadDone)
//{
//   setState_UploadDone();
//
//   mTop = 0;
//   mpFSM->acceptEvent(dia_DataDownloadFSM::evDataTransferValidated,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("UploadDone",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTDataDownloadFSM, EventDataTransferCompleteInState_UploadDone)
//{
//   setState_UploadDone();
//
//   mTop = 0;
//   mpFSM->acceptEvent(dia_DataDownloadFSM::evDataTransferComplete,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("UploadDone",mpFSM->getStateName());
//}
//
////-----------------------------------------------------------------------------
//
//TEST_F(dia_UTDataDownloadFSM, EventDataTransferDoneInState_UploadDone)
//{
//   setState_UploadDone();
//
//   mTop = 0;
//   mpFSM->acceptEvent(dia_DataDownloadFSM::evDataTransferDone,0);
//   EXPECT_EQ(0, mTop);
//   EXPECT_STREQ("UploadDone",mpFSM->getStateName());
//}
//

} // namespace dia_FileTransferFSM

} // namespace updownload

} // namespace dia
