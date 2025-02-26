/*!
 * \file
 *
 * \brief      Abstract upload and download strategy used for service $34 (RequestDownload) and $35 (RequestUpload)
 *
 * \details    Abstract upload and download strategy used for service $34 (RequestDownload) and $35 (RequestUpload)
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload
 *
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef __INCLUDED_DIA_UPLOAD_DOWNLOAD_STRATEGY_DATASETS__
#define __INCLUDED_DIA_UPLOAD_DOWNLOAD_STRATEGY_DATASETS__

#include <dia_core.h>
#include <dia_UpDownloadStrategy.h>
#include <dia_DataDownloadFSM.h>
#include <map>

namespace dia {

namespace updownload {

class Dataset;
struct DatasetConfig;

class UpDownloadStrategyDatasets
   : public UpDownloadStrategy,
     protected dia_DataDownloadFSM::FsmBehaviour
{
public:
   //! class constructor
   UpDownloadStrategyDatasets( const std::string& f_Name, uint8_t f_FmtID, uint8_t f_AddrFmt, uint16_t f_BlockByteNum = 0U, uint16_t f_MaxBytes = 0U );

   //! class destructor
   ~UpDownloadStrategyDatasets() override;

   virtual uint32_t getID();

   tDiaResult requestFileTransfer( std::vector<uint8_t>& /* f_RequestData */ ) override
   {
      return DIA_E_NOT_SUPPORTED;
   }

   //! add a new data set
   virtual tDiaResult addDataset( std::shared_ptr<Dataset> f_spDataset );

   //! remove a data set item from the data set repository
   virtual tDiaResult removeDataset( uint32_t f_StartAddress );

   //! query for a data set via its start address
   virtual tDiaResult queryDataset( uint32_t f_StartAddress, std::shared_ptr<Dataset>& f_spDataset );

   //! return the number of managed datasets
   virtual uint16_t numberOfDataSets() const;

   //! load a set of properties
   virtual tDiaResult loadDatasets( const DatasetConfig f_Data[], uint16_t f_NumOfItems );

protected:
   //! deprecated default class constructor
   UpDownloadStrategyDatasets() = delete;

   tDiaResult triggerDownload();
   tDiaResult triggerUpload();
   void triggerReset();

   // FSM actions
   void sendErr_InvalidAddress( void* pArg ) override;
   void sendErr_InvalidLength( void* pArg ) override;
   void sendErr_InvalidFormat( void* pArg ) override;
   void sendErr_AlreadyRequested( void* pArg ) override;
   void sendErr_InvalidData( void* pArg ) override;
   void sendErr_InvalidSequence( void* pArg ) override;
   void sendErr_TransExitInvalidData( void* /*pArg*/ ) override;
   void validateDownloadRequest( void* pArg ) override;
   void validateUploadRequest( void* pArg ) override;
   void prepareDownload( void* pArg ) override;
   void prepareUpload( void* pArg ) override;
   void postprocessDownload( void* pArg ) override;
   void postprocessUpload( void* pArg ) override;
   void sendReqDownloadResponse( void* pArg ) override;
   void sendReqUploadResponse( void* pArg ) override;
   void setDownloadActivated( void* pArg ) override;
   void setUploadActivated( void* pArg ) override;
   void saveDataset( void* pArg ) override;
   void sendTransExitResponse( void* pArg ) override;
   void checkForCompletion( void* pArg ) override;
   void validateTransferredData( void* pArg ) override;
   void calcCrcRam( void* pArg ) override;
   void downloadData( void* pArg ) override;
   void sendDownloadTransferDataResponse( void* pArg ) override;
   void sendUploadTransferDataResponse( void* pArg ) override;
   void reset( void* pArg ) override;
   void retransmitTransferDataResponse( void* pArg ) override;
   void uploadData( void* pArg ) override;

   // FSM guards
   bool isCrcOk( void* pArg ) override;
   bool isDataValid( void* pArg ) override;
   bool isRetransmission( void* pArg ) override;
   bool areDownloadConditionsOk( void* pArg ) override;
   bool areUploadConditionsOk( void* pArg ) override;

protected:
   //! format identifier (encryption, compression, ...)
   uint8_t mFormatIdentifier;
   //! address format identifier
   uint8_t mAddressFormatIdentifier;

   //! pointer to the FSM object
   dia_DataDownloadFSM::Fsm* mpFSM { nullptr };
   //! error code
   tDiaResult mErrorCode { DIA_E_NO_ERROR };
   //! flag to indicate if the CRC check was ok
   bool mIsCrcOk { false };
   //! flag to indicate if the received data is valid
   bool mIsDataValid { false };
   //! start address of the requested dataset
   uint32_t mRequestedStartAddress { 0U };
   //! memory size of the requested data set
   uint32_t mRequestedMemSize { 0U };
   //! pointer to the dataset object used for the current download request
   std::shared_ptr<Dataset> mRequestedDataset { nullptr };
   //! flag to indicate if current transfer is a download
   bool mIsDownloadActive { false };
   //! repository of available datasets
   std::map<uint32_t, std::shared_ptr<Dataset>> mDatasetRep;
};

} // namespace updownload

} // namespace dia
#endif /* __INCLUDED_DIA_UPLOAD_DOWNLOAD_STRATEGY_DATASETS__ */
