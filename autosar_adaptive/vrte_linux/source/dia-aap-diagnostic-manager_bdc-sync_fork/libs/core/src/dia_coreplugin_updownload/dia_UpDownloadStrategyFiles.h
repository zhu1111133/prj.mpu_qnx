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

#ifndef __INCLUDED_DIA_UPLOAD_DOWNLOAD_STRATEGY_FILES__
#define __INCLUDED_DIA_UPLOAD_DOWNLOAD_STRATEGY_FILES__

#include <dia_core.h>
#include <dia_UpDownloadStrategy.h>
#include <dia_FileTransferFSM.h>
#include <dia_ISessionListener.h>

namespace dia {

namespace updownload {

class UpDownloadStrategyFiles
   : public UpDownloadStrategy,
     public engine::ISessionListenerImpl,
     protected dia_FileTransferFSM::FsmBehaviour
{
protected:
   //! mode of operation as defined in the UDS specification
   enum enModeOfOperation
   {
      DIA_EN_MODE_OF_OPERATION_UNKNOWN = 0,
      DIA_EN_MODE_OF_OPERATION_ADD_FILE,
      DIA_EN_MODE_OF_OPERATION_DELETE_FILE,
      DIA_EN_MODE_OF_OPERATION_REPLACE_FILE,
      DIA_EN_MODE_OF_OPERATION_READ_FILE,
      DIA_EN_MODE_OF_OPERATION_READ_DIR,
      DIA_EN_MODE_OF_OPERATION_COUNT
   };

public:
   //! class constructor
   UpDownloadStrategyFiles( const std::string& name, uint16_t blockByteNum = 0, uint16_t maxBytes = 0 );

   //! class constructor
//   UpDownloadStrategyFiles ( const char* name );
   //! class destructor
   ~UpDownloadStrategyFiles() override;

   //! we use a two level construction process
   tDiaResult setup( void ) override;
   tDiaResult tearDown( void );

   virtual uint32_t getID( void );
   uint32_t getKey() const override;

   tDiaResult requestFileTransfer( std::vector<uint8_t>& requestData ) override;
   tDiaResult transferData( std::vector<uint8_t>& requestData, std::vector<uint8_t>& responseData ) override;
   tDiaResult transferExit( std::vector<uint8_t> const& requestData ) override;

   //! called by the session control object to notify about a session change
   void vOnSessionChanged( uint8_t f_newSessionId, uint8_t f_oldSessionId ) override;

protected:
   //! deprecated default class constructor
   UpDownloadStrategyFiles( void ) = delete;

   //! method used for posting events to the state machine
   tDiaResult acceptEvent( dia_FileTransferFSM::FsmEvent event, void* pArg );

   //! validate the data of an incoming RequestDownload request
   virtual tDiaResult validateDataRequestFileTransfer( const std::vector<uint8_t>& data );

   //! validate the data of an incoming transfer data request
   virtual tDiaResult validateDataTransferData( const std::vector<uint8_t>& data );

   //! validate the data of an incoming transfer data request
   virtual tDiaResult validateDataTransferExit( const std::vector<uint8_t>& data ) const;

   //! check if format identifier is ok
   virtual tDiaResult validateDataFormatIdentifier( const std::vector<uint8_t>& data );

   //! ckeck length of file size parameter
   virtual tDiaResult validatefileSizeParameterLength( const std::vector<uint8_t>& data );

   //! extract the file path and file name from data
   virtual void readFilePathAndName( const std::vector<uint8_t>& data );

   tDiaResult triggerFileTransfer( void );
   void triggerReset( void );

   // FSM actions
   void vFsmCalcCrcRam( void* pArg ) override;
   void vFsmCheckForCompletion( void* pArg ) override;
   void vFsmDeleteFile( void* pArg ) override;
   void vFsmDownloadData( void* pArg ) override;
   void vFsmPostprocessDownload( void* pArg ) override;
   void vFsmPostprocessUpload( void* pArg ) override;
   void vFsmPrepareDirRead( void* pArg ) override;
   void vFsmPrepareFileAdd( void* pArg ) override;
   void vFsmPrepareFileDelete( void* pArg ) override;
   void vFsmPrepareFileRead( void* pArg ) override;
   void vFsmPrepareFileReplace( void* pArg ) override;
   void vFsmReset( void* pArg ) override;
   void vFsmSaveFile( void* pArg ) override;
   void vFsmSendDownloadTransferDataResponse( void* pArg ) override;
   void vFsmSendErrorAlreadyRequested( void* pArg ) override;
   void vFsmSendErrorInvalidData( void* pArg ) override;
   void vFsmSendErrorInvalidDataTransExit( void* pArg ) override;
   void vFsmSendErrorInvalidFormat( void* pArg ) override;
   void vFsmSendErrorInvalidLength( void* pArg ) override;
   void vFsmSendErrorInvalidRequest( void* pArg ) override;
   void vFsmSendErrorInvalidSequence( void* pArg ) override;
   void vFsmSendErrorNoPermission( void* pArg ) override;
   void vFsmSendErrorRequestRejectedDirRead( void* pArg ) override;
   void vFsmSendErrorRequestRejectedFileAdd( void* pArg ) override;
   void vFsmSendErrorRequestRejectedFileDelete( void* pArg ) override;
   void vFsmSendErrorRequestRejectedFileRead( void* pArg ) override;
   void vFsmSendErrorRequestRejectedFileReplace( void* pArg ) override;
   void vFsmSendRequestDirReadResponse( void* pArg ) override;
   void vFsmSendRequestFileAddResponse( void* pArg ) override;
   void vFsmSendRequestFileDeleteResponse( void* pArg ) override;
   void vFsmSendRequestFileReadResponse( void* pArg ) override;
   void vFsmSendRequestFileReplaceResponse( void* pArg ) override;
   void vFsmSendTransExitResponse( void* pArg ) override;
   void vFsmSendUploadTransferDataResponse( void* pArg ) override;
   void vFsmSetDownloadActive( void* pArg ) override;
   void vFsmSetUploadActive( void* pArg ) override;
   void vFsmUploadData( void* pArg ) override;
   void vFsmValidateFileTransferRequest( void* pArg ) override;
   void vFsmValidateTransferredData( void* pArg ) override;

   // FSM guards
   bool areDirReadConditionsOK( void* pArg ) override;
   bool areFileAddConditionsOK( void* pArg ) override;
   bool areFileDeleteConditionsOK( void* pArg ) override;
   bool areFileReadConditionsOK( void* pArg ) override;
   bool areFileReplaceConditionsOK( void* pArg ) override;
   bool bFsmIsCrcOk( void* pArg ) override;
   bool bFsmIsDataValid( void* pArg ) override;

   tDiaResult checkTransferredDownloadData( const uint8_t bsn, const uint8_t /*data*/[], const uint32_t /*length*/ ) const;
   bool isDataTransferComplete( void ) const;
   tDiaResult downloadData( const uint8_t bsn, const uint8_t data[], const uint32_t length );

   virtual const uint8_t* getDataTransferred( void ) const
   {
      return mpByteBufferDownload;
   }

protected:
   //! pointer to the FSM object
   dia_FileTransferFSM::Fsm* mpFSM = nullptr;
   //! error code
   tDiaResult mErrorCode;
   //! mode of operation, could be addFile, deleteFile, replaceFile, readFile, readDir
   enModeOfOperation mModeOfOperation;
   //! length of the file path and name in bytes (format is ASCII)
   size_t mFilePathAndNameLength;
   //! path and name of the file
   std::string mFilePathAndName;
   //!
   uint8_t mFileSizeParameterLength;
   //!
   uint8_t mDataFormatIdentifier;

   uint32_t mSizeInBytes;

   //! block sequence number
   uint8_t mBSN;

   //! flag to indicate that a data transfer is in progress
   bool mIsDataTransferActive;

   //! flag to indicate that active data transfer is a download
   bool mIsDownloadActive;

   //! flag to indicate that a data transfer is in progress
   bool mIsDataTransferComplete;

   //
   // download related attributes
   //

   //! pointer to the byte buffer that keeps the downloaded data
   uint8_t* mpByteBufferDownload = nullptr;
   //! pointer to the byte buffer that keeps the downloaded data
   uint32_t mWritePosition;
   //! pointer to the byte buffer that keeps the downloaded data
   uint32_t mNumOfBytesReceived;

   //
   // upload related attributes
   //

   //! pointer to the byte buffer that keeps the downloaded data
   uint32_t mReadPosition;
   //! pointer to the byte buffer that keeps the downloaded data
   uint32_t mNumOfBytesTransmitted;
};

} // namespace updownload

} // namespace dia
#endif /* __INCLUDED_DIA_UPLOAD_DOWNLOAD_STRATEGY_FILES__ */
