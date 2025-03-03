/*!
 * \file
 *
 * \brief      Unit tests for the flash engine state machine logic
 *
 * \details    Unit tests for the flash engine state machine logic
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2017 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>

#if 0

#include <dia_core.h>

#include "common/framework/fsm/generated/dia_EngineFlashFSM.cpp"
#include "gtest/gtest.h"

#define DIA_FSM_ACTION_ASSEMBLE_DATA                        0x01
#define DIA_FSM_ACTION_CALC_CRC                             0x02
#define DIA_FSM_ACTION_CHECK_FOR_PDX_CONTAINER              0x03
#define DIA_FSM_ACTION_DIAGNOSIS_ACTIVE                     0x04
#define DIA_FSM_ACTION_DIAGNOSIS_INACTIVE                   0x05
#define DIA_FSM_ACTION_EVALUATE_JOB                         0x06
#define DIA_FSM_ACTION_EVALUATE_RESPONSE_DOWNLOAD_REQUEST   0x07
#define DIA_FSM_ACTION_EVALUATE_RESPONSE_EXPECTED_IDENT     0x08
#define DIA_FSM_ACTION_EVALUATE_RESPONSE_TRANSFER_DATA      0x09
#define DIA_FSM_ACTION_EVALUATE_RESPONSE_TRANSFER_EXIT      0x0A
#define DIA_FSM_ACTION_EVALUATE_RESPONSE_WDBI               0x0B
#define DIA_FSM_ACTION_FINALIZE                             0x0C
#define DIA_FSM_ACTION_FINALIZE_FLASHING                    0x0D
#define DIA_FSM_ACTION_FLASHING_COMPLETE                    0x0E
#define DIA_FSM_ACTION_GET_NEXT_BLOCK                       0x0F
#define DIA_FSM_ACTION_GET_NEXT_JOB                         0x10
#define DIA_FSM_ACTION_HANDLE_CATALOG_ERROR                 0x11
#define DIA_FSM_ACTION_HANDLE_DATA_ERROR                    0x12
#define DIA_FSM_ACTION_HANDLE_DATA_TRANSFER_ERROR           0x13
#define DIA_FSM_ACTION_HANDLE_DISABLE_FLUSHING_ERROR        0x14
#define DIA_FSM_ACTION_HANDLE_ENABLE_FLUSHING_ERROR         0x15
#define DIA_FSM_ACTION_HANDLE_ERROR                         0x16
#define DIA_FSM_ACTION_HANDLE_EXPECTED_IDENT_ERROR          0x17
#define DIA_FSM_ACTION_HANDLE_FLASH_CONTAINER_ERROR         0x19
#define DIA_FSM_ACTION_HANDLE_REQUEST_DOWNLOAD_ERROR        0x1A
#define DIA_FSM_ACTION_HANDLE_TRANSFER_EXIT_ERROR           0x1B
#define DIA_FSM_ACTION_HANDLE_SESSION_CHANGE_ERROR          0x1C
#define DIA_FSM_ACTION_HANDLE_TIMEOUT                       0x1D
#define DIA_FSM_ACTION_HANDLE_UNKNOWN_JOB                   0x1E
#define DIA_FSM_ACTION_HANDLE_UNPACKING_ERROR               0x1F
#define DIA_FSM_ACTION_HANDLE_WBDI_ERROR                    0x20
#define DIA_FSM_ACTION_INITIALIZE                           0x21
#define DIA_FSM_ACTION_INITIALIZE_FLASHING                  0x22
#define DIA_FSM_ACTION_LOAD_JOBS                            0x23
#define DIA_FSM_ACTION_LOG_ERROR                            0x24
#define DIA_FSM_ACTION_READ_DATA                            0x25
#define DIA_FSM_ACTION_READ_ODX_FLASH_CONTAINER             0x26
#define DIA_FSM_ACTION_READ_PDX_CATALOG                     0x27
#define DIA_FSM_ACTION_REMOVE_PDX_CONTAINER                 0x28
#define DIA_FSM_ACTION_RESTORE_ACTIVE_SESSION               0x29
#define DIA_FSM_ACTION_SEND_REQUEST_DISABLE_FLUSHING        0x2A
#define DIA_FSM_ACTION_SEND_REQUEST_DOWNLOAD_REQUEST        0x2B
#define DIA_FSM_ACTION_SEND_REQUEST_ENABLE_FLUSHING         0x2C
#define DIA_FSM_ACTION_SEND_REQUEST_READ_IDENT              0x2D
#define DIA_FSM_ACTION_SEND_REQUEST_SESSION_CHANGE          0x2E
#define DIA_FSM_ACTION_SEND_REQUEST_TRANSFER_DATA           0x2F
#define DIA_FSM_ACTION_SEND_REQUEST_TRANSFER_EXIT           0x30
#define DIA_FSM_ACTION_SEND_REQUEST_WDBI                    0x31
#define DIA_FSM_ACTION_SPLIT_DATA                           0x32
#define DIA_FSM_ACTION_START_TIMER_DOWNLOAD                 0x33
#define DIA_FSM_ACTION_START_TIMER_EXPECTED_IDENT           0x34
#define DIA_FSM_ACTION_START_TIMER_FLUSHING                 0x35
#define DIA_FSM_ACTION_START_TIMER_SESSION                  0x36
#define DIA_FSM_ACTION_START_TIMER_WDBI                     0x37
#define DIA_FSM_ACTION_STOP_TIMER                           0x38
#define DIA_FSM_ACTION_STORE_ACTIVE_SESSION                 0x39
#define DIA_FSM_ACTION_UNPACK_PDX_CONTAINER                 0x3A
#define DIA_FSM_ACTION_FINALIZE_FLASH_PROCESS               0x3B

#define DIA_FSM_GUARD_HAS_CATALOG_FLASH_CONTAINER           0xA0
#define DIA_FSM_GUARD_IS_DATA_TRANSFER_COMPLETE             0xA1
#define DIA_FSM_GUARD_IS_PDX_CONTAINER_AVAILABLE            0xA2
#define DIA_FSM_GUARD_NEED_TO_DISABLE_FLUSHING              0xA3
#define DIA_FSM_GUARD_WAS_SENT_SUCCESSFULLY                 0xA4
#define DIA_FSM_GUARD_WAS_TIMER_STARTED                     0xA5

//-----------------------------------------------------------------------------

class dia_UTEngineFlashFSM
   : public ::testing::Test,
     public dia_EngineFlashFSM::FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions
   virtual void vFsmAssembleData( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_ASSEMBLE_DATA;
   }

   virtual void vFsmCalcCRC( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CALC_CRC;
   }

   virtual void vFsmCheckForPDXContainer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CHECK_FOR_PDX_CONTAINER;
   }

   virtual void vFsmDiagnosisActive( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_DIAGNOSIS_ACTIVE;
   }

   virtual void vFsmDiagnosisInactive( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_DIAGNOSIS_INACTIVE;
   }

   virtual void vFsmEvaluateJob( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_EVALUATE_JOB;
   }

   virtual void vFsmEvaluateResponseDownloadRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_EVALUATE_RESPONSE_DOWNLOAD_REQUEST;
   }

   virtual void vFsmEvalueteResponseExpectedIdent( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_EVALUATE_RESPONSE_EXPECTED_IDENT;
   }

   virtual void vFsmEvaluateResponseTransferData( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_EVALUATE_RESPONSE_TRANSFER_DATA;
   }

   virtual void vFsmEvaluateResponseTransferExit( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_EVALUATE_RESPONSE_TRANSFER_EXIT;
   }

   virtual void vFsmEvaluateResponseWDBI( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_EVALUATE_RESPONSE_WDBI;
   }

   virtual void vFsmFinalize( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_FINALIZE;
   }

   virtual void vFsmFinalizeFlashing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_FINALIZE_FLASHING;
   }

   virtual void vFsmFinalizeFlashProcess( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_FINALIZE_FLASH_PROCESS;
   }

   virtual void vFsmFlashingComplete( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_FLASHING_COMPLETE;
   }

   virtual void vFsmGetNextBlock( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_GET_NEXT_BLOCK;
   }

   virtual void vFsmGetNextJob( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_GET_NEXT_JOB;
   }

   virtual void vFsmHandleCatalogError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_CATALOG_ERROR;
   }

   virtual void vFsmHandleDataError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_DATA_ERROR;
   }

   virtual void vFsmHandleDataTransferError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_DATA_TRANSFER_ERROR;
   }

   virtual void vFsmHandleDisableFlushingError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_DISABLE_FLUSHING_ERROR;
   }

   virtual void vFsmHandleEnableFlushingError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_ENABLE_FLUSHING_ERROR;
   }

   virtual void vFsmHandleError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_ERROR;
   }

   virtual void vFsmHandleExpectedIdentError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_EXPECTED_IDENT_ERROR;
   }

   virtual void vFsmHandleFlashContainerError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_FLASH_CONTAINER_ERROR;
   }

   virtual void vFsmHandleRequestDownloadError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_REQUEST_DOWNLOAD_ERROR;
   }

   virtual void vFsmHandlerTransferExitError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_TRANSFER_EXIT_ERROR;
   }

   virtual void vFsmHandleSessionChangeError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_SESSION_CHANGE_ERROR;
   }

   virtual void vFsmHandleTimeout( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_TIMEOUT;
   }

   virtual void vFsmHandleUnknownJob( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_UNKNOWN_JOB;
   }

   virtual void vFsmHandleUnpackingError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_UNPACKING_ERROR;
   }

   virtual void vFsmHandleWDBIError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_WBDI_ERROR;
   }

   virtual void vFsmInitialize( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INITIALIZE;
   }

   virtual void vFsmInitializeFlashing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INITIALIZE_FLASHING;
   }

   virtual void vFsmLoadJobs( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_LOAD_JOBS;
   }

   virtual void vFsmLogError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_LOG_ERROR;
   }

   virtual void vFsmReadData( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_READ_DATA;
   }

   virtual void vFsmReadODXFlashContainer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_READ_ODX_FLASH_CONTAINER;
   }

   virtual void vFsmReadPDXCatalog( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_READ_PDX_CATALOG;
   }

   virtual void vFsmRemovePDXContainer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_REMOVE_PDX_CONTAINER;
   }

   virtual void vFsmRestoreActiveSession( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_RESTORE_ACTIVE_SESSION;
   }

   virtual void vFsmSendRequestDisableFlushing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_DISABLE_FLUSHING;
   }

   virtual void vFsmSendRequestDownloadRequest( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_DOWNLOAD_REQUEST;
   }

   virtual void vFsmSendRequestEnableFlushing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_ENABLE_FLUSHING;
   }

   virtual void vFsmSendRequestReadIdent( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_READ_IDENT;
   }

   virtual void vFsmSendRequestSessionChange( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_SESSION_CHANGE;
   }

   virtual void vFsmSendRequestTransferData( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_TRANSFER_DATA;
   }

   virtual void vFsmSendRequestTransferExit( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_TRANSFER_EXIT;
   }

   virtual void vFsmSendRequestWDBI( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_REQUEST_WDBI;
   }

   virtual void vFsmSplitData( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SPLIT_DATA;
   }

   virtual void vFsmStartTimerDownload( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_TIMER_DOWNLOAD;
   }

   virtual void vFsmStartTimerExpectedIdent( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_TIMER_EXPECTED_IDENT;
   }

   virtual void vFsmStartTimerFlushing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_TIMER_FLUSHING;
   }

   virtual void vFsmStartTimerSession( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_TIMER_SESSION;
   }

   virtual void vFsmStartTimerWDBI( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_TIMER_WDBI;
   }

   virtual void vFsmStopTimer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_STOP_TIMER;
   }

   virtual void vFsmStoreActiveSession( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_STORE_ACTIVE_SESSION;
   }

   virtual void vFsmUnpackPDXContainer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_UNPACK_PDX_CONTAINER;
   }

   // FSM guards
   virtual bool bFsmHasCatalogFlashContainer( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_HAS_CATALOG_FLASH_CONTAINER;return mHasCatalogFlashContainer;
   }

   virtual bool bFsmIsDataTransferComplete( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_DATA_TRANSFER_COMPLETE;return mIsDataTransferComplete;
   }

   virtual bool bFsmIsPDXContainerAvailable( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_PDX_CONTAINER_AVAILABLE;return mIsPDXContainerAvailable;
   }

   virtual bool bFsmNeedToDisableFlushing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_NEED_TO_DISABLE_FLUSHING;return mNeedToDisableFlushing;
   }

   virtual bool bFsmWasTimerStarted( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_WAS_TIMER_STARTED;return mWasTimerStarted;
   }

   void setState_Idle( void );
   void setState_Unpacking( void );
   void setState_ReadingCatalog( void );
   void setState_ReadingFlashContainer( void );
   void setState_ChangeDiagnosticSession( void );
   void setState_ErrorHandling( void );
   void setState_DisableFlushing( void );
   void setState_GetJob( void );
   void setState_EnableFlushing( void );
   void setState_CheckingExpectedIdent( void );
   void setState_ProcessWDBI( void );
   void setState_RequestDownload( void );
   void setState_GetDataBlock( void );
   void setState_TransferringData( void );
   void setState_TransferExit( void );
   void setState_Final( void );

protected:
   dia_EngineFlashFSM::Fsm* mpFSM;

   bool mHasCatalogFlashContainer;
   bool mIsDataTransferComplete;
   bool mIsPDXContainerAvailable;
   bool mNeedToDisableFlushing;
   bool mWasTimerStarted;

   int mTop;
   int mCallbackSequence[100];
};

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::SetUp( void )
{
   // create the state machine object
   mTop                      = 0;
   mHasCatalogFlashContainer = false;
   mIsDataTransferComplete   = false;
   mIsPDXContainerAvailable  = false;
   mNeedToDisableFlushing    = false;

   dia_EngineFlashFSM::Fsm::createFSM( &mpFSM, this );
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::TearDown( void )
{
   // create the state machine object
   delete mpFSM;
   mpFSM = nullptr;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_Idle( void )
{
   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_Unpacking( void )
{
   setState_Idle();

   mIsPDXContainerAvailable = true;
   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
   mTop                     = 0;
   mIsPDXContainerAvailable = false;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_ReadingCatalog( void )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_ReadingFlashContainer( void )
{
   setState_ReadingCatalog();

   mHasCatalogFlashContainer = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
   mTop                      = 0;
   mHasCatalogFlashContainer = false;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_ChangeDiagnosticSession( void )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_ErrorHandling( void )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_DisableFlushing( void )
{
   setState_ChangeDiagnosticSession();

   mNeedToDisableFlushing = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
   mTop                   = 0;
   mNeedToDisableFlushing = false;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_GetJob( void )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_EnableFlushing( void )
{
   setState_GetJob();

   mNeedToDisableFlushing = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
   mTop                   = 0;
   mNeedToDisableFlushing = false;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_CheckingExpectedIdent( void )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_ProcessWDBI( void )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_RequestDownload( void )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_DOWNLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_DOWNLOAD_REQUEST, mCallbackSequence[1] );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_GetDataBlock( void )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_TransferringData( void )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_TransferExit( void )
{
   setState_TransferringData();

   mIsDataTransferComplete = true;
   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
   mTop                    = 0;
   mIsDataTransferComplete = false;
}

//-----------------------------------------------------------------------------

void dia_UTEngineFlashFSM::setState_Final( void )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
   mTop = 0;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTEngineFlashFSM, InitialState )
{
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
//   EXPECT_EQ(1, mTop);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[0]);
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE IDLE
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_Idle_pdxAvailable )
{
   setState_Idle();

   mIsPDXContainerAvailable = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_FOR_PDX_CONTAINER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_PDX_CONTAINER_AVAILABLE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_UNPACK_PDX_CONTAINER, mCallbackSequence[2] );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_Idle_pdxNotAvailable )
{
   setState_Idle();

   mIsPDXContainerAvailable = false;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CHECK_FOR_PDX_CONTAINER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_PDX_CONTAINER_AVAILABLE, mCallbackSequence[1] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_Idle_pdxAvailable )
{
   setState_Idle();

   mIsPDXContainerAvailable = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_PDX_CONTAINER_AVAILABLE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_UNPACK_PDX_CONTAINER, mCallbackSequence[1] );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_Idle_pdxNotAvailable )
{
   setState_Idle();

   mIsPDXContainerAvailable = false;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_PDX_CONTAINER_AVAILABLE, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[0] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_Idle )
{
   setState_Idle();

   mWasTimerStarted = false;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_TIMER_STARTED, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[1] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE Unpacking
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[0] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_Unpacking )
{
   setState_Unpacking();

   mWasTimerStarted = false;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_TIMER_STARTED, mCallbackSequence[0] );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_READ_PDX_CATALOG, mCallbackSequence[0] );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_UNPACKING_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[2] );
//   EXPECT_EQ(DIA_FSM_ACTION_REMOVE_PDX_CONTAINER, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[2]);
//   EXPECT_STREQ("Idle",mpFSM->getStateName());
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Unpacking", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_Unpacking )
{
   setState_Unpacking();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[1] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE ReadingCatalog
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_ReadingCatalog_FlashContainerAvailable )
{
   setState_ReadingCatalog();

   mHasCatalogFlashContainer = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_HAS_CATALOG_FLASH_CONTAINER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_READ_ODX_FLASH_CONTAINER, mCallbackSequence[1] );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_ReadingCatalog_NoFlashContainerAvailable )
{
   setState_ReadingCatalog();

   mHasCatalogFlashContainer = false;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_HAS_CATALOG_FLASH_CONTAINER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_REMOVE_PDX_CONTAINER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[2] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_CATALOG_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[2] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
//   EXPECT_EQ(DIA_FSM_ACTION_REMOVE_PDX_CONTAINER, mCallbackSequence[1]);
//   EXPECT_EQ(DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[2]);
//   EXPECT_STREQ("Idle",mpFSM->getStateName());
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[0] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_ReadingCatalog )
{
   setState_ReadingCatalog();

   mWasTimerStarted = false;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_TIMER_STARTED, mCallbackSequence[0] );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingCatalog", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_ReadingCatalog )
{
   setState_ReadingCatalog();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[1] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE ReadingFlashContainer
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_FLASH_CONTAINER_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[2] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[1] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_SESSION, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STORE_ACTIVE_SESSION, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_SESSION_CHANGE, mCallbackSequence[2] );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[0] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mWasTimerStarted = false;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_TIMER_STARTED, mCallbackSequence[0] );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_ReadingFlashContainer )
{
   setState_ReadingFlashContainer();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ReadingFlashContainer", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE ChangeDiagnosticSession
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_ChangeDiagnosticSession_NeedToDisableFlushing )
{
   setState_ChangeDiagnosticSession();

   mNeedToDisableFlushing = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_NEED_TO_DISABLE_FLUSHING, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_FLUSHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_DISABLE_FLUSHING, mCallbackSequence[3] );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_ChangeDiagnosticSession_NoNeedToDisableFlushing )
{
   setState_ChangeDiagnosticSession();

   mNeedToDisableFlushing = false;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 7, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_NEED_TO_DISABLE_FLUSHING, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_JOBS, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_ACTIVE, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_NEXT_JOB, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_JOB, mCallbackSequence[6] );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_SESSION_CHANGE_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[3] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[2] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mWasTimerStarted = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_TIMER_STARTED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[4] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_ChangeDiagnosticSession )
{
   setState_ChangeDiagnosticSession();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ChangeDiagnosticSession", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE ErrorHandling
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_REMOVE_PDX_CONTAINER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[0] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[0] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_ErrorHandling )
{
   setState_ErrorHandling();

   mWasTimerStarted = false;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_TIMER_STARTED, mCallbackSequence[0] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_ErrorHandling )
{
   setState_ErrorHandling();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE DisableFlushing
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 6, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_FLASHING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_JOBS, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_ACTIVE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_NEXT_JOB, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_JOB, mCallbackSequence[5] );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_DISABLE_FLUSHING_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[3] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[2] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_DisableFlushing )
{
   setState_DisableFlushing();

   mWasTimerStarted = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_TIMER_STARTED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[4] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_DisableFlushing )
{
   setState_DisableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "DisableFlushing", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE GetJob
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_DOWNLOAD, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_DOWNLOAD_REQUEST, mCallbackSequence[1] );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_GetJob_NeedToDisableFlushing )
{
   setState_GetJob();

   mNeedToDisableFlushing = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_NEED_TO_DISABLE_FLUSHING, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_FLUSHING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_ENABLE_FLUSHING, mCallbackSequence[4] );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_GetJob_NoNeedToDisableFlushing )
{
   setState_GetJob();

   mNeedToDisableFlushing = false;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 7, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_NEED_TO_DISABLE_FLUSHING, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FLASHING_COMPLETE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_SESSION, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_RESTORE_ACTIVE_SESSION, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_SESSION_CHANGE, mCallbackSequence[6] );
   EXPECT_STREQ( "RestoreDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_EXPECTED_IDENT, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_READ_IDENT, mCallbackSequence[1] );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[2] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_GET_NEXT_JOB, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_JOB, mCallbackSequence[1] );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[2] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_GetJob )
{
   setState_GetJob();

   mWasTimerStarted = false;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_TIMER_STARTED, mCallbackSequence[0] );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_UNKNOWN_JOB, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_NEXT_JOB, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_JOB, mCallbackSequence[2] );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_WDBI, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_WDBI, mCallbackSequence[1] );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_GetJob )
{
   setState_GetJob();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 4, mTop );
//   EXPECT_EQ(DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0]);
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[3] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE EnableFlushing
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FLASHING_COMPLETE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_START_TIMER_SESSION, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_RESTORE_ACTIVE_SESSION, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_SESSION_CHANGE, mCallbackSequence[4] );
   EXPECT_STREQ( "RestoreDiagnosticSession", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ENABLE_FLUSHING_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[3] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
//   EXPECT_EQ(DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[0]);
//   EXPECT_EQ(DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[1]);
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[2] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_EnableFlushing )
{
   setState_EnableFlushing();

   mWasTimerStarted = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_TIMER_STARTED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[4] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_EnableFlushing )
{
   setState_EnableFlushing();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EnableFlushing", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE CheckingExpectedIdent
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_NEXT_JOB, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_JOB, mCallbackSequence[2] );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 6, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_EXPECTED_IDENT_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[5] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[4] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_RESPONSE_EXPECTED_IDENT, mCallbackSequence[0] );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mWasTimerStarted = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 7, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_TIMER_STARTED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[6] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_CheckingExpectedIdent )
{
   setState_CheckingExpectedIdent();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "CheckingExpectedIdent", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE ProcessWDBI
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_NEXT_JOB, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_JOB, mCallbackSequence[2] );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 6, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_WBDI_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[5] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[4] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_RESPONSE_WDBI, mCallbackSequence[0] );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_ProcessWDBI )
{
   setState_ProcessWDBI();

   mWasTimerStarted = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 7, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_TIMER_STARTED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[6] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_ProcessWDBI )
{
   setState_ProcessWDBI();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "ProcessWDBI", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE RequestDownload
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_READ_DATA, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SPLIT_DATA, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_NEXT_BLOCK, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_CALC_CRC, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_ASSEMBLE_DATA, mCallbackSequence[4] );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 6, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_REQUEST_DOWNLOAD_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[5] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[4] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_RESPONSE_DOWNLOAD_REQUEST, mCallbackSequence[0] );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_RequestDownload )
{
   setState_RequestDownload();

   mWasTimerStarted = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 7, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_TIMER_STARTED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[6] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_RequestDownload )
{
   setState_RequestDownload();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "RequestDownload", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE GetDataBlock
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 6, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_DATA_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[5] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[4] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_GetDataBlock_TransferComplete )
{
   setState_GetDataBlock();

   mIsDataTransferComplete = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_DATA_TRANSFER_COMPLETE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_TRANSFER_EXIT, mCallbackSequence[1] );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_GetDataBlock_TransferNotComplete )
{
   setState_GetDataBlock();

   mIsDataTransferComplete = false;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_DATA_TRANSFER_COMPLETE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_TRANSFER_DATA, mCallbackSequence[1] );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_GetDataBlock )
{
   setState_GetDataBlock();

   mWasTimerStarted = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 7, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_TIMER_STARTED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[6] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_GetDataBlock )
{
   setState_GetDataBlock();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE TransferringData
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 6, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_DATA_TRANSFER_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[5] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[4] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_TransferringData_DataTransferComplete )
{
   setState_TransferringData();

   mIsDataTransferComplete = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_DATA_TRANSFER_COMPLETE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_REQUEST_TRANSFER_EXIT, mCallbackSequence[1] );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_TransferringData_DataTransferNotComplete )
{
   setState_TransferringData();

   mIsDataTransferComplete = false;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_DATA_TRANSFER_COMPLETE, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_NEXT_BLOCK, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CALC_CRC, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_ASSEMBLE_DATA, mCallbackSequence[3] );
   EXPECT_STREQ( "GetDataBlock", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_RESPONSE_TRANSFER_DATA, mCallbackSequence[0] );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_TransferringData )
{
   setState_TransferringData();

   mWasTimerStarted = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 7, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_TIMER_STARTED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[6] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_TransferringData )
{
   setState_TransferringData();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferringData", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE TransferExit
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_GET_NEXT_JOB, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_JOB, mCallbackSequence[2] );
   EXPECT_STREQ( "GetJob", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 6, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TRANSFER_EXIT_ERROR, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[5] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[4] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_RESPONSE_TRANSFER_EXIT, mCallbackSequence[0] );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_TransferExit )
{
   setState_TransferExit();

   mWasTimerStarted = true;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 7, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_TIMER_STARTED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_TIMEOUT, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_TIMER, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DIAGNOSIS_INACTIVE, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_FINALIZE_FLASHING, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_LOG_ERROR, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[6] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_TransferExit )
{
   setState_TransferExit();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "TransferExit", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// STATE Final
//
///////////////////////////////////////////////////////////////////////////////

TEST_F( dia_UTEngineFlashFSM, evUnknown_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknown, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogAvailable_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evCatalogError_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evCatalogError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataDownload_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataDownload, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataError_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransfer_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransfer, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferFailed_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDataTransferred_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDataTransferred, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evDone_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evErrorHandled_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evErrorHandled, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evExpectedIdent_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evExpectedIdent, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerError_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evFlashContainerOk_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evFlashContainerOk, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evIdle_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evIdle, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessed_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evProcessingFailed_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evProcessingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evResponseReceived_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evResponseReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStart_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStart, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evStartUnpacking_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evStartUnpacking, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTerminate_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTerminate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evTimeout_Final )
{
   setState_Final();

   mWasTimerStarted = false;

   mpFSM->acceptEvent( dia_EngineFlashFSM::evTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnknownJob_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnknownJob, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpacked_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpacked, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evUnpackingFailed_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evUnpackingFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evWriteDataByID_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evWriteDataByID, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

TEST_F( dia_UTEngineFlashFSM, evError_Final )
{
   setState_Final();

   mpFSM->acceptEvent( dia_EngineFlashFSM::evError, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

#endif
