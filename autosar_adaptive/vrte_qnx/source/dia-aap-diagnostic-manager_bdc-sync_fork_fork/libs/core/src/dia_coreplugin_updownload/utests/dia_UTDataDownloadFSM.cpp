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
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_core.h>
#include <dia_DataDownloadFSM.h>
#include "gtest/gtest.h"

namespace dia {

namespace updownload {

namespace dia_DataDownloadFSM {

enum DIA_FSM_ACTION
{
   DIA_FSM_ACTION_DOWNLOAD_DATA = 0x01,
   DIA_FSM_ACTION_VALIDATE_TRANSFERRED_DATA,
   DIA_FSM_ACTION_RETRANSMIT_TRANSFER_DATA_RESPONSE,
   DIA_FSM_ACTION_VALIDATE_DOWNLOAD_REQUEST,
   DIA_FSM_ACTION_CHECK_FOR_COMPLETION,
   DIA_FSM_ACTION_SEND_REQUEST_DOWNLOAD_RESPONSE,
   DIA_FSM_ACTION_SEND_DOWNLOAD_TRANSFER_DATA_RESPONSE,
   DIA_FSM_ACTION_SEND_TRANSFER_EXIT_RESPONSE,
   DIA_FSM_ACTION_SEND_ERR_INVALID_ADDRESS,
   DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH,
   DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT,
   DIA_FSM_ACTION_SEND_ERR_INVALID_DATA,
   DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE,
   DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED,
   DIA_FSM_ACTION_SEND_ERR_TRANSFER_EXIT_INVALID_DATA,
   DIA_FSM_ACTION_PREPARE_DOWNLOAD,
   DIA_FSM_ACTION_POSTPROCESS_DOWNLOAD,
   DIA_FSM_ACTION_SAVE_DATA_SET,
   DIA_FSM_ACTION_CALC_CRC_RAM,
   DIA_FSM_GUARD_IS_DATA_VALID,
   DIA_FSM_GUARD_IS_CRC_OK,
   DIA_FSM_GUARD_IS_RETRANSMISSION,
   DIA_FSM_GUARD_ARE_DOWNLOAD_CONDITIONS_OK,
   DIA_FSM_GUARD_ARE_UPLOAD_CONDITIONS_OK,
   DIA_FSM_ACTION_VALIDATE_UPLOAD_REQUEST,
   DIA_FSM_ACTION_PREPARE_UPLOAD,
   DIA_FSM_ACTION_POSTPROCESS_UPLOAD,
   DIA_FSM_ACTION_SEND_REQUEST_UPLOAD_RESPONSE,
   DIA_FSM_ACTION_SEND_UPLOAD_TRANSFER_DATA_RESPONSE,
   DIA_FSM_ACTION_SET_DOWNLOAD_ACTIVATED,
   DIA_FSM_ACTION_SET_UPLOAD_ACTIVATED,
   DIA_FSM_ACTION_RESET,
   DIA_FSM_ACTION_UPLOAD_DATA
};

class UTDataDownloadFSM
   : public ::testing::Test,
     protected FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions
   virtual void sendErr_InvalidAddress( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_INVALID_ADDRESS;
   }

   virtual void sendErr_InvalidLength( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH;
   }

   virtual void sendErr_InvalidFormat( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT;
   }

   virtual void sendErr_AlreadyRequested( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED;
   }

   virtual void sendErr_InvalidSequence( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE;
   }

   virtual void sendErr_InvalidData( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_INVALID_DATA;
   }

   virtual void sendErr_TransExitInvalidData( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_ERR_TRANSFER_EXIT_INVALID_DATA;
   }

   virtual void validateDownloadRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_VALIDATE_DOWNLOAD_REQUEST;
   }

   virtual void validateUploadRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_VALIDATE_UPLOAD_REQUEST;
   }

   virtual void sendReqDownloadResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_DOWNLOAD_RESPONSE;
   }

   virtual void sendReqUploadResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_UPLOAD_RESPONSE;
   }

   virtual void sendTransExitResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_TRANSFER_EXIT_RESPONSE;
   }

   virtual void checkForCompletion( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CHECK_FOR_COMPLETION;
   }

   virtual void validateTransferredData( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_VALIDATE_TRANSFERRED_DATA;
   }

   virtual void retransmitTransferDataResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_RETRANSMIT_TRANSFER_DATA_RESPONSE;
   }

   virtual void downloadData( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_DOWNLOAD_DATA;
   }

   virtual void sendDownloadTransferDataResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_DOWNLOAD_TRANSFER_DATA_RESPONSE;
   }

   virtual void sendUploadTransferDataResponse( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_UPLOAD_TRANSFER_DATA_RESPONSE;
   }

   virtual void prepareDownload( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_PREPARE_DOWNLOAD;
   }

   virtual void postprocessDownload( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_POSTPROCESS_DOWNLOAD;
   }

   virtual void saveDataset( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SAVE_DATA_SET;
   }

   virtual void calcCrcRam( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CALC_CRC_RAM;
   }

   virtual void prepareUpload( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_PREPARE_UPLOAD;
   }

   virtual void postprocessUpload( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_POSTPROCESS_UPLOAD;
   }

   virtual void setDownloadActivated( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_DOWNLOAD_ACTIVATED;
   }

   virtual void setUploadActivated( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_UPLOAD_ACTIVATED;
   }

   virtual void reset( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_RESET;
   }

   virtual void uploadData( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_UPLOAD_DATA;
   }

   // FSM guardsl
   virtual bool isDataValid( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_DATA_VALID;

      return mIsDataValid;
   }

   virtual bool isCrcOk( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_CRC_OK;

      return mIsCrcOk;
   }

   virtual bool isRetransmission( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_RETRANSMISSION;

      return mIsRetransmission;
   }

   virtual bool areDownloadConditionsOk( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_ARE_DOWNLOAD_CONDITIONS_OK;

      return mAreDownloadConditionsOk;
   }

   virtual bool areUploadConditionsOk( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_ARE_UPLOAD_CONDITIONS_OK;

      return mAreUploadConditionsOk;
   }

   void resetToInitialState( void );
   void setState_DownloadDataTransfer( void );
   void setState_DownloadingData( void );
   void setState_DownloadDone( void );
   void setState_UploadDataTransfer( void );
   void setState_UploadDone( void );

protected:
   Fsm* mpFSM;

   int            mTop;
   DIA_FSM_ACTION mCallbackSequence[100];

   bool mIsDataValid;
   bool mIsCrcOk;
   bool mIsRetransmission;
   bool mAreDownloadConditionsOk;
   bool mAreUploadConditionsOk;
};

//-----------------------------------------------------------------------------

void UTDataDownloadFSM::SetUp( void )
{
   // create the state machine object
   mTop = 0;

//   mpFSM = new Fsm(this);
//   mpFSM->init();
   Fsm::createFSM( &mpFSM, this );

   mIsDataValid             = false;
   mIsCrcOk                 = false;
   mAreDownloadConditionsOk = true;
   mAreUploadConditionsOk   = true;
}

//-----------------------------------------------------------------------------

void UTDataDownloadFSM::TearDown( void )
{
   // create the state machine object
   delete mpFSM;
   mpFSM = nullptr;
}

//-----------------------------------------------------------------------------

void UTDataDownloadFSM::resetToInitialState( void )
{
   mIsDataValid             = false;
   mIsCrcOk                 = false;
   mAreDownloadConditionsOk = true;
   mAreUploadConditionsOk   = true;
   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void UTDataDownloadFSM::setState_DownloadDataTransfer( void )
{
   resetToInitialState();
   mpFSM->acceptEvent( evRequestDownloadValid, 0 );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void UTDataDownloadFSM::setState_UploadDataTransfer( void )
{
   resetToInitialState();
   mpFSM->acceptEvent( evRequestUploadValid, 0 );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void UTDataDownloadFSM::setState_DownloadingData( void )
{
   setState_DownloadDataTransfer();
   mIsDataValid = true;
   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void UTDataDownloadFSM::setState_DownloadDone( void )
{
   setState_DownloadDataTransfer();
   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

void UTDataDownloadFSM::setState_UploadDone( void )
{
   setState_UploadDataTransfer();
   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, InitialState )
{
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventTimeoutInState_NotActive )
{
   mTop = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}


//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventIdleInState_NotActive )
{
   mTop = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidAddrInState_NotActive )
{
   mTop = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evInvalidAddr, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_ADDRESS, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidLengthInState_NotActive )
{
   mTop = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evInvalidLength, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidFormatInState_NotActive )
{
   mTop = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evInvalidFormat, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestDownloadValidInState_NotActive_DownloadConditionsMatched )
{
   mTop = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evRequestDownloadValid, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_DOWNLOAD_CONDITIONS_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_DOWNLOAD, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_DOWNLOAD_RESPONSE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_DOWNLOAD_ACTIVATED, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_FOR_COMPLETION, mCallbackSequence[4] );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestDownloadValidInState_NotActive_DownloadConditionsNotMatched )
{
   mAreDownloadConditionsOk = false;
   mTop                     = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evRequestDownloadValid, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_DOWNLOAD_CONDITIONS_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestUploadValidInState_NotActive_UploadConditionsMatched )
{
   mTop = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evRequestUploadValid, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_UPLOAD_CONDITIONS_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_UPLOAD, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_UPLOAD_RESPONSE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_UPLOAD_ACTIVATED, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_FOR_COMPLETION, mCallbackSequence[4] );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestUploadValidInState_NotActive_UploadConditionsNotMatched )
{
   mAreUploadConditionsOk = false;
   mTop                   = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evRequestUploadValid, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_ARE_UPLOAD_CONDITIONS_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestDownloadInState_NotActive )
{
   mTop = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evRequestDownload, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATE_DOWNLOAD_REQUEST, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestUploadInState_NotActive )
{
   mTop = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evRequestUpload, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATE_UPLOAD_REQUEST, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferExitInState_NotActive )
{
   mTop = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferRxInState_NotActive )
{
   mTop = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evDataTransferRx, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferValidatedInState_NotActive )
{
   mTop = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferCompleteInState_NotActive )
{
   mTop = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferDoneInState_NotActive )
{
   mTop = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evDataTransferDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventSessionChangeInState_NotActive )
{
   mTop = 0;
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
   mpFSM->acceptEvent( evSessionChange, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventTimeoutInState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}


//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventIdleInState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidAddrInState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evInvalidAddr, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_ADDRESS, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidLengthInState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evInvalidLength, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidFormatInState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evInvalidFormat, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestDownloadValidInState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evRequestDownloadValid, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestUploadValidInState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evRequestUploadValid, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestDownloadInState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evRequestDownload, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED, mCallbackSequence[0] );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestUploadInState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evRequestUpload, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventSessionChangeInState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evSessionChange, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_DOWNLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferExitInState_DownloadDataTransfer_isCrcOK )
{
   setState_DownloadDataTransfer();

   mIsCrcOk = true;
   mTop     = 0;
   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CRC_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SAVE_DATA_SET, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_DOWNLOAD, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_TRANSFER_EXIT_RESPONSE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[4] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferExitInState_DownloadDataTransfer_isCrcNOK )
{
   setState_DownloadDataTransfer();

   mIsCrcOk = false;
   mTop     = 0;
   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CRC_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_TRANSFER_EXIT_INVALID_DATA, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[2] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferRxInState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mTop              = 0;
   mIsRetransmission = false;
   mpFSM->acceptEvent( dia_DataDownloadFSM::evDataTransferRx, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_RETRANSMISSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATE_TRANSFERRED_DATA, mCallbackSequence[1] );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferRxInState_DownloadDataTransfer_isRetransmissionTrue )
{
   setState_DownloadDataTransfer();

   mTop              = 0;
   mIsRetransmission = true;
   mpFSM->acceptEvent( dia_DataDownloadFSM::evDataTransferRx, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_RETRANSMISSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RETRANSMIT_TRANSFER_DATA_RESPONSE, mCallbackSequence[1] );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferValidatedInState_DownloadDataTransfer_isDataValidTrue )
{
   setState_DownloadDataTransfer();

   mIsDataValid = true;
   mTop         = 0;
   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_DATA_VALID, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DOWNLOAD_DATA, mCallbackSequence[1] );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}


//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferValidatedInState_DownloadDataTransfer_isDataValidFalse )
{
   setState_DownloadDataTransfer();

   mIsDataValid = false;
   mTop         = 0;
   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_DATA_VALID, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_DATA, mCallbackSequence[1] );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferCompleteInState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CALC_CRC_RAM, mCallbackSequence[0] );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferDoneInState_DownloadDataTransfer )
{
   setState_DownloadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventTimeoutInState_DownloadingData )
{
   setState_DownloadingData();

   mTop = 0;
   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventIdleInState_DownloadingData )
{
   setState_DownloadingData();

   mTop = 0;
   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidAddrInState_DownloadingData )
{
   setState_DownloadingData();

   mTop = 0;
   mpFSM->acceptEvent( evInvalidAddr, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_ADDRESS, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidLengthInState_DownloadingData )
{
   setState_DownloadingData();

   mTop = 0;
   mpFSM->acceptEvent( evInvalidLength, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidFormatInState_DownloadingData )
{
   setState_DownloadingData();

   mTop = 0;
   mpFSM->acceptEvent( evInvalidFormat, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestDownloadValidInState_DownloadingData )
{
   setState_DownloadingData();

   mTop = 0;
   mpFSM->acceptEvent( evRequestDownloadValid, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestUploadValidInState_DownloadingData )
{
   setState_DownloadingData();

   mTop = 0;
   mpFSM->acceptEvent( evRequestUploadValid, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestDownloadInState_DownloadingData )
{
   setState_DownloadingData();

   mTop = 0;
   mpFSM->acceptEvent( evRequestDownload, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED, mCallbackSequence[0] );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestUploadInState_DownloadingData )
{
   setState_DownloadingData();

   mTop = 0;
   mpFSM->acceptEvent( evRequestUpload, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventSessionChangeInState_DownloadingData )
{
   setState_DownloadingData();

   mTop = 0;
   mpFSM->acceptEvent( evSessionChange, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_DOWNLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferExitInState_DownloadingData )
{
   setState_DownloadingData();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CRC_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_TRANSFER_EXIT_INVALID_DATA, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[2] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferRxInState_DownloadingData )
{
   setState_DownloadingData();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferRx, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferValidatedInState_DownloadingData )
{
   setState_DownloadingData();

   mIsDataValid = true;
   mTop         = 0;
   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferCompleteInState_DownloadingData )
{
   setState_DownloadingData();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadingData", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferDoneInState_DownloadingData )
{
   setState_DownloadingData();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferDone, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_DOWNLOAD_TRANSFER_DATA_RESPONSE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_FOR_COMPLETION, mCallbackSequence[1] );
   EXPECT_STREQ( "DownloadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventTimeoutInState_DownloadDone )
{
   setState_DownloadDone();

   mTop = 0;
   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventIdleInState_DownloadDone )
{
   setState_DownloadDone();

   mTop = 0;
   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidAddrInState_DownloadDone )
{
   setState_DownloadDone();

   mTop = 0;
   mpFSM->acceptEvent( evInvalidAddr, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_ADDRESS, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidLengthInState_DownloadDone )
{
   setState_DownloadDone();

   mTop = 0;
   mpFSM->acceptEvent( evInvalidLength, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidFormatInState_DownloadDone )
{
   setState_DownloadDone();

   mTop = 0;
   mpFSM->acceptEvent( evInvalidFormat, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestDownloadValidInState_DownloadDone )
{
   setState_DownloadDone();

   mTop = 0;
   mpFSM->acceptEvent( evRequestDownloadValid, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestUploadValidInState_DownloadDone )
{
   setState_DownloadDone();

   mTop = 0;
   mpFSM->acceptEvent( evRequestUploadValid, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestDownloadInState_DownloadDone )
{
   setState_DownloadDone();

   mTop = 0;
   mpFSM->acceptEvent( evRequestDownload, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED, mCallbackSequence[0] );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestUploadInState_DownloadDone )
{
   setState_DownloadDone();

   mTop = 0;
   mpFSM->acceptEvent( evRequestUpload, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventSessionChangeInState_DownloadDone )
{
   setState_DownloadDone();

   mTop = 0;
   mpFSM->acceptEvent( evSessionChange, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_DOWNLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferExitInState_DownloadDone )
{
   setState_DownloadDone();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CRC_OK, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_TRANSFER_EXIT_INVALID_DATA, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[2] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferRxInState_DownloadDone )
{
   setState_DownloadDone();

   mTop              = 0;
   mIsRetransmission = false;
   mpFSM->acceptEvent( dia_DataDownloadFSM::evDataTransferRx, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_RETRANSMISSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[1] );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferRxInState_DownloadDone_isRetransmissionTrue )
{
   setState_DownloadDone();

   mTop              = 0;
   mIsRetransmission = true;
   mpFSM->acceptEvent( dia_DataDownloadFSM::evDataTransferRx, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_RETRANSMISSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RETRANSMIT_TRANSFER_DATA_RESPONSE, mCallbackSequence[1] );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferValidatedInState_DownloadDone )
{
   setState_DownloadDone();

   mIsDataValid = true;
   mTop         = 0;
   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferCompleteInState_DownloadDone )
{
   setState_DownloadDone();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferDoneInState_DownloadDone )
{
   setState_DownloadDone();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DownloadDone", mpFSM->getStateName() );
}


//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventTimeoutInState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventIdleInState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidAddrInState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evInvalidAddr, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_ADDRESS, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidLengthInState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evInvalidLength, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidFormatInState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evInvalidFormat, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestDownloadValidInState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evRequestDownloadValid, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestUploadValidInState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evRequestUploadValid, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestDownloadInState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evRequestDownload, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestUploadInState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evRequestUpload, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED, mCallbackSequence[0] );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventSessionChangeInState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evSessionChange, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_UPLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferExitInState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mIsCrcOk = true;
   mTop     = 0;
   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_UPLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_TRANSFER_EXIT_RESPONSE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[2] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferRxInState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mTop              = 0;
   mIsRetransmission = false;
   mpFSM->acceptEvent( dia_DataDownloadFSM::evDataTransferRx, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_RETRANSMISSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_UPLOAD_DATA, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_UPLOAD_TRANSFER_DATA_RESPONSE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_FOR_COMPLETION, mCallbackSequence[3] );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferRxInState_UploadDataTransfer_isRetransmissionTrue )
{
   setState_UploadDataTransfer();

   mTop              = 0;
   mIsRetransmission = true;
   mpFSM->acceptEvent( dia_DataDownloadFSM::evDataTransferRx, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_RETRANSMISSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RETRANSMIT_TRANSFER_DATA_RESPONSE, mCallbackSequence[1] );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}


//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferValidatedInState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferCompleteInState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferDoneInState_UploadDataTransfer )
{
   setState_UploadDataTransfer();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDataTransfer", mpFSM->getStateName() );
}


//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventTimeoutInState_UploadDone )
{
   setState_UploadDone();

   mTop = 0;
   mpFSM->acceptEvent( evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventIdleInState_UploadDone )
{
   setState_UploadDone();

   mTop = 0;
   mpFSM->acceptEvent( evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[0] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidAddrInState_UploadDone )
{
   setState_UploadDone();

   mTop = 0;
   mpFSM->acceptEvent( evInvalidAddr, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_ADDRESS, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidLengthInState_UploadDone )
{
   setState_UploadDone();

   mTop = 0;
   mpFSM->acceptEvent( evInvalidLength, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_LENGTH, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventInvalidFormatInState_UploadDone )
{
   setState_UploadDone();

   mTop = 0;
   mpFSM->acceptEvent( evInvalidFormat, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_FORMAT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestDownloadValidInState_UploadDone )
{
   setState_UploadDone();

   mTop = 0;
   mpFSM->acceptEvent( evRequestDownloadValid, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestUploadValidInState_UploadDone )
{
   setState_UploadDone();

   mTop = 0;
   mpFSM->acceptEvent( evRequestUploadValid, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestDownloadInState_UploadDone )
{
   setState_UploadDone();

   mTop = 0;
   mpFSM->acceptEvent( evRequestDownload, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventRequestUploadInState_UploadDone )
{
   setState_UploadDone();

   mTop = 0;
   mpFSM->acceptEvent( evRequestUpload, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_ALREADY_REQUESTED, mCallbackSequence[0] );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventSessionChangeInState_UploadDone )
{
   setState_UploadDone();

   mTop = 0;
   mpFSM->acceptEvent( evSessionChange, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_UPLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[1] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferExitInState_UploadDone )
{
   setState_UploadDone();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferExit, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_POSTPROCESS_UPLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_TRANSFER_EXIT_RESPONSE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET, mCallbackSequence[2] );
   EXPECT_STREQ( "NotActive", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferRxInState_UploadDone )
{
   setState_UploadDone();

   mTop              = 0;
   mIsRetransmission = false;
   mpFSM->acceptEvent( dia_DataDownloadFSM::evDataTransferRx, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_RETRANSMISSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_ERR_INVALID_SEQUENCE, mCallbackSequence[1] );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------


TEST_F( UTDataDownloadFSM, EventDataTransferRxInState_UploadDone_isRetransmissionTrue )
{
   setState_UploadDone();

   mTop              = 0;
   mIsRetransmission = true;
   mpFSM->acceptEvent( dia_DataDownloadFSM::evDataTransferRx, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_RETRANSMISSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_RETRANSMIT_TRANSFER_DATA_RESPONSE, mCallbackSequence[1] );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}


//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferValidatedInState_UploadDone )
{
   setState_UploadDone();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferValidated, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferCompleteInState_UploadDone )
{
   setState_UploadDone();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferComplete, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTDataDownloadFSM, EventDataTransferDoneInState_UploadDone )
{
   setState_UploadDone();

   mTop = 0;
   mpFSM->acceptEvent( evDataTransferDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "UploadDone", mpFSM->getStateName() );
}

} // namespace dia_DataDownloadFSM

} // namespace updownload

} // namespace dia
