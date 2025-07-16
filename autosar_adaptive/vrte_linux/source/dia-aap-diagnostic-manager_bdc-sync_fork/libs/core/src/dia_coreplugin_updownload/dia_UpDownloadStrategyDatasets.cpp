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
#include "dia_UpDownloadStrategyDatasets.h"
#include "dia_UpDownloadManager.h"
#include "dia_Dataset.h"

namespace dia {

namespace updownload {

UpDownloadStrategyDatasets::UpDownloadStrategyDatasets( const std::string& name, uint8_t fmtID, uint8_t addrFmtID, uint16_t blockByteNum, uint16_t maxBytes )
   : UpDownloadStrategy( name, blockByteNum, maxBytes ),
     mFormatIdentifier( fmtID ),
     mAddressFormatIdentifier( addrFmtID )
{
   DIA_TR_SCOPE();

   // create the state machine object
   if( !( dia_DataDownloadFSM::Fsm::createFSM( &mpFSM, this ) ) )
   {
      DIA_TR_INF( "### STATE MACHINE INITIALIZATION FAILED ###" );
   }
}

//-----------------------------------------------------------------------------

//UpDownloadStrategyDatasets::UpDownloadStrategyDatasets ( const char* name, uint8_t fmtID, uint8_t addrFmtID )
//   : UpDownloadStrategy(name),
//     mFormatIdentifier(fmtID),
//     mAddressFormatIdentifier(addrFmtID),
//     mpFSM(0),
//     mErrorCode(DIA_E_NO_ERROR),
//     mIsCrcOk(false),
//     mIsDataValid(false),
//     mRequestedStartAddress(0),
//     mRequestedMemSize(0),
//     mRequestedDataset(0)
//{
//   DIA_TR_SCOPE();
//
//   // create the state machine object
//   if ( !(dia_DataDownloadFSM::Fsm::createFSM(&mpFSM,this)) )
//   {
//      DIA_TR_INF( "### STATE MACHINE INITIALIZATION FAILED ###");
//   }
//}

//-----------------------------------------------------------------------------

UpDownloadStrategyDatasets::~UpDownloadStrategyDatasets()
{
//   _BP_TRY_BEGIN
//   {
   delete mpFSM;
   mpFSM             = nullptr;
   mRequestedDataset = nullptr;
//   }
//   _BP_CATCH_ALL
//   {
//      DIA_TR_ERR("EXCEPTION CAUGHT: dia::UploadDownloadStrategyDatasets::~UploadDownloadStrategyDatasets !!!");
//      DIA_ASSERT_ALWAYS();
//   }
//   _BP_CATCH_END
}

//-----------------------------------------------------------------------------

uint32_t UpDownloadStrategyDatasets::getID() //const
{
   return( ( (uint32_t) mAddressFormatIdentifier ) | ( ( (uint32_t) mFormatIdentifier ) << 8 ) );
}

//------------------------------------------------------------------------------

tDiaResult UpDownloadStrategyDatasets::triggerDownload()
{
   DIA_TR_SCOPE();
   mErrorCode = DIA_SUCCESS;

   if( nullptr != mpFSM )
   {
      mpFSM->acceptEvent( dia_DataDownloadFSM::evRequestDownload, 0 );
   }

   return mErrorCode;
}

//------------------------------------------------------------------------------

tDiaResult UpDownloadStrategyDatasets::triggerUpload()
{
   DIA_TR_SCOPE();
   mErrorCode = DIA_SUCCESS;

   if( nullptr != mpFSM )
   {
      mpFSM->acceptEvent( dia_DataDownloadFSM::evRequestUpload, 0 );
   }

   return mErrorCode;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::triggerReset()
{
   DIA_TR_SCOPE();

   if( nullptr != mpFSM )
   {
      mpFSM->acceptEvent( dia_DataDownloadFSM::evIdle, 0 );
   }

   mErrorCode = DIA_E_NO_ERROR;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::sendErr_InvalidAddress( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = /*( mpPlugin ) ? mpPlugin->getErrCodeReqDnlInvalidAddress() :*/ DIA_E_OUT_OF_RANGE;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::sendErr_InvalidLength( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = /*( mpPlugin ) ? mpPlugin->getErrCodeReqDnlInvalidLength() :*/ DIA_E_OUT_OF_RANGE;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::sendErr_InvalidFormat( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = /*( mpPlugin ) ? mpPlugin->getErrCodeReqDnlInvalidFormat() :*/ DIA_E_OUT_OF_RANGE;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::sendErr_AlreadyRequested( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = /*( mpPlugin ) ? mpPlugin->getErrCodeReqDnlAlreadyRequested() :*/ DIA_E_CONDITIONS_NOT_CORRECT;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::sendErr_InvalidData( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = /*( mpPlugin ) ? mpPlugin->getErrCodeTransDataInvalidData() :*/ DIA_E_GENERAL_PROGRAMMING_FAILURE;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::sendErr_TransExitInvalidData( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = /*( mpPlugin ) ? mpPlugin->getErrCodeTransExitInvalidData() :*/ DIA_E_GENERAL_PROGRAMMING_FAILURE;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::sendErr_InvalidSequence( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = /*( mpPlugin ) ? mpPlugin->getErrCodeTransDataInvalidSequence() :*/ DIA_E_SEQUENCE_ERROR;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::validateDownloadRequest( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( !mpFSM )
   {
      return;
   }

   mRequestedDataset = nullptr;
   tDiaResult res = /*getInstanceOfUpDownloadManager()->*/ queryDataset( mRequestedStartAddress, /*&*/ mRequestedDataset );

   if( ( DIA_SUCCESS != res ) || ( !mRequestedDataset ) )
   {
      DIA_TR_ERR( "res=0x%08X %s", res, ( mRequestedDataset ? "" : "mRequestedDataset is NULL" ) );
      mpFSM->acceptEvent( dia_DataDownloadFSM::evInvalidAddr, 0 );

      return;
   }

   mRequestedDataset->initializeDataDownload();

   if( mRequestedDataset->hasVariableLength() )
   {
      if( mRequestedMemSize > mRequestedDataset->getSize() )
      {
         DIA_TR_ERR( "### size=%d mRequestedMemSize=%d (max exceeded)", mRequestedDataset->getSize(), mRequestedMemSize );
         mpFSM->acceptEvent( dia_DataDownloadFSM::evInvalidLength, 0 );

         return;
      }
   }
   else
   {
      if( mRequestedMemSize != mRequestedDataset->getSize() )
      {
         DIA_TR_ERR( "### size=%d mRequestedMemSize=%d", mRequestedDataset->getSize(), mRequestedMemSize );
         mpFSM->acceptEvent( dia_DataDownloadFSM::evInvalidLength, 0 );

         return;
      }
   }

   mRequestedDataset->setRequestedSize( (uint32_t) mRequestedMemSize );

   mpFSM->acceptEvent( dia_DataDownloadFSM::evRequestDownloadValid, 0 );
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::validateUploadRequest( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( !mpFSM )
   {
      return;
   }

   mRequestedDataset = nullptr;

   if( ( queryDataset( mRequestedStartAddress, mRequestedDataset ) != DIA_SUCCESS ) || ( nullptr == mRequestedDataset ) )
   {
      mpFSM->acceptEvent( dia_DataDownloadFSM::evInvalidAddr, 0 );

      return;
   }
   mRequestedDataset->initializeDataUpload();

   if( mRequestedDataset->hasVariableLength() )
   {
      if( mRequestedMemSize > mRequestedDataset->getSize() )
      {
         DIA_TR_ERR( "### size=%d mRequestedMemSize=%d (max exceeded)", mRequestedDataset->getSize(), mRequestedMemSize );
         mpFSM->acceptEvent( dia_DataDownloadFSM::evInvalidLength, 0 );

         return;
      }
   }
   else
   {
      if( mRequestedMemSize != mRequestedDataset->getSize() )
      {
         DIA_TR_ERR( "### size=%d mRequestedMemSize=%d", mRequestedDataset->getSize(), mRequestedMemSize );
         mpFSM->acceptEvent( dia_DataDownloadFSM::evInvalidLength, 0 );

         return;
      }
   }

   mpFSM->acceptEvent( dia_DataDownloadFSM::evRequestUploadValid, 0 );
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::prepareDownload( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( /*!mpPlugin ||*/ !mRequestedDataset )
   {
//      DIA_TR_ERR("### prepareDownload DIA_E_GENERAL_PROGRAMMING_FAILURE mpPlugin=%s mRequestedDataset=%s", (!mpPlugin? "NULL":"OK"), (!mRequestedDataset? "NULL":"OK"));
      DIA_TR_ERR( "### prepareDownload DIA_E_GENERAL_PROGRAMMING_FAILURE mRequestedDataset=%s", ( !mRequestedDataset ? "NULL" : "OK" ) );

      mErrorCode = DIA_E_GENERAL_PROGRAMMING_FAILURE;

      return;
   }

//   mErrorCode = mpPlugin->prepareDownload(*mRequestedDataset);
//
//   if (DIA_SUCCESS!=mErrorCode)
//   {
//      DIA_TR_ERR("### prepareDownload mErrorCode is set to 0x%08X", mErrorCode);
//   }

   mIsCrcOk          = false;
   mIsDownloadActive = true;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::prepareUpload( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( /*!mpPlugin ||*/ !mRequestedDataset )
   {
//      DIA_TR_ERR("### prepareUpload DIA_E_GENERAL_PROGRAMMING_FAILURE mpPlugin=%s mRequestedDataset=%s", (!mpPlugin? "NULL":"OK"), (!mRequestedDataset? "NULL":"OK"));
      DIA_TR_ERR( "### prepareUpload DIA_E_GENERAL_PROGRAMMING_FAILURE mRequestedDataset=%s", ( !mRequestedDataset ? "NULL" : "OK" ) );

      mErrorCode = DIA_E_GENERAL_PROGRAMMING_FAILURE;

      return;
   }

//   mErrorCode = mpPlugin->prepareUpload(*mRequestedDataset);
//
//   if (DIA_SUCCESS!=mErrorCode)
//   {
//      DIA_TR_ERR("### prepareUpload mErrorCode is set to 0x%08X", mErrorCode);
//   }
   mIsDownloadActive = false;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::postprocessDownload( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( /*!mpPlugin ||*/ !mRequestedDataset )
   {
//      DIA_TR_ERR("### postprocessDownload DIA_E_GENERAL_PROGRAMMING_FAILURE mpPlugin=%s mRequestedDataset=%s", (!mpPlugin? "NULL":"OK"), (!mRequestedDataset? "NULL":"OK"));
      DIA_TR_ERR( "### postprocessDownload DIA_E_GENERAL_PROGRAMMING_FAILURE mRequestedDataset=%s", ( !mRequestedDataset ? "NULL" : "OK" ) );

      mErrorCode = DIA_E_GENERAL_PROGRAMMING_FAILURE;

      return;
   }

//   if (DIA_SUCCESS==mErrorCode)
//   {
//      mErrorCode = mpPlugin->postprocessDownload(*mRequestedDataset);
//
//      if (DIA_SUCCESS!=mErrorCode)
//      {
//         DIA_TR_ERR("### postprocessDownload mErrorCode is set to 0x%08X", mErrorCode);
//      }
//   }
//   else
//   {
//      DIA_TR_ERR("### postprocessDownload ERROR Previous error was set in mErrorCode=0x%08X.", mErrorCode);
//   }
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::postprocessUpload( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( /*!mpPlugin ||*/ !mRequestedDataset )
   {
      //      DIA_TR_ERR("### postprocessUpload DIA_E_GENERAL_PROGRAMMING_FAILURE mpPlugin=%s mRequestedDataset=%s", (!mpPlugin? "NULL":"OK"), (!mRequestedDataset? "NULL":"OK"));
      DIA_TR_ERR( "### postprocessUpload DIA_E_GENERAL_PROGRAMMING_FAILURE mRequestedDataset=%s", ( !mRequestedDataset ? "NULL" : "OK" ) );

      mErrorCode = DIA_E_GENERAL_PROGRAMMING_FAILURE;

      return;
   }

//   if (DIA_SUCCESS==mErrorCode)
//   {
//      mErrorCode = mpPlugin->postprocessUpload(*mRequestedDataset);
//
//      if (DIA_SUCCESS!=mErrorCode)
//      {
//         DIA_TR_ERR("### postprocessUpload mErrorCode is set to 0x%08X", mErrorCode);
//      }
//   }
//   else
//   {
//      DIA_TR_ERR("### postprocessUpload ERROR Previous error was set in mErrorCode=0x%08X.", mErrorCode);
//   }
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::sendReqDownloadResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mResponseData.clear();
   mResponseData.push_back( (uint8_t) ( getDataBlockByteNum() << 4 ) );
   mResponseData.push_back( (uint8_t) ( getDataBlockMaxBytes() >> 8 ) );
   mResponseData.push_back( (uint8_t) ( getDataBlockMaxBytes() & 0x00FF ) );
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::sendReqUploadResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mResponseData.clear();
   mResponseData.push_back( (uint8_t) ( getDataBlockByteNum() << 4 ) );
   mResponseData.push_back( (uint8_t) ( getDataBlockMaxBytes() >> 8 ) );
   mResponseData.push_back( (uint8_t) ( getDataBlockMaxBytes() & 0x00FF ) );
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::saveDataset( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( !mRequestedDataset )
   {
      DIA_TR_ERR( "ERROR mRequestedDataset is NULL" );
      mErrorCode = DIA_E_GENERAL_PROGRAMMING_FAILURE;

      return;
   }

   mErrorCode = mRequestedDataset->sync();

   if( DIA_SUCCESS != mErrorCode )
   {
      DIA_TR_ERR( "### saveDataset mErrorCode is set to 0x%08X", mErrorCode );
   }
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::sendTransExitResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   // nothing to be done here
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::checkForCompletion( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( !mRequestedDataset )
   {
      DIA_TR_ERR( "mRequestedDataset is NULL" );
      mErrorCode = DIA_E_GENERAL_PROGRAMMING_FAILURE;

      return;
   }

   if( mRequestedDataset->isDataTransferComplete() )
   {
      if( !mpFSM )
      {
         DIA_TR_ERR( "mpFSM is NULL" );
         mErrorCode = DIA_E_GENERAL_PROGRAMMING_FAILURE;

         return;
      }

      mpFSM->acceptEvent( dia_DataDownloadFSM::evDataTransferComplete, 0 );
   }
   else
   {
      DIA_TR_INF( "checkForCompletion nothing to be done." );
   }
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::validateTransferredData( void* pArg )
{
   DIA_TR_SCOPE();

   if( !mpFSM || !pArg || !mRequestedDataset )
   {
      DIA_TR_ERR( "### validateTransferredData DIA_E_GENERAL_PROGRAMMING_FAILURE mpFSM=%s pArg=%s", ( !mpFSM ? "NULL" : "OK" ), ( !pArg ? "NULL" : "OK" ) );
      mErrorCode = DIA_E_GENERAL_PROGRAMMING_FAILURE;

      return;
   }

   std::vector<uint8_t> dataVec = *( ( std::vector<uint8_t>* ) pArg );

   if( dataVec.size() < 3 )
   {
      DIA_TR_INF( "No Data Available !!" );
      mErrorCode = DIA_E_GENERAL_PROGRAMMING_FAILURE;

      return;
   }

   // at this point we know that byte buffer has at least 3 bytes
   uint16_t bsn           = dataVec[1];
   uint8_t* pData         = &dataVec[0];
   uint8_t* pDataStripped = &pData[2]; //lint !e416 Warning: Likely creation of out-of-bounds pointer (2 beyond end of data) by operator '['

   // validate the received data and store validation result for further processing
   mIsDataValid = ( mRequestedDataset->checkTransferredDownloadData( bsn, pDataStripped, (uint16_t) ( dataVec.size() - 2 ) ) == DIA_SUCCESS ) ? true : false;

   // data is validated so we can continue processing
   mpFSM->acceptEvent( dia_DataDownloadFSM::evDataTransferValidated, pArg );
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::calcCrcRam( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( !mRequestedDataset )
   {
      DIA_TR_ERR( "mRequestedDataset is NULL" );
      mErrorCode = DIA_E_GENERAL_PROGRAMMING_FAILURE;

      return;
   }

   mIsCrcOk = mRequestedDataset->isCrcOK();
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::downloadData( void* pArg )
{
   DIA_TR_SCOPE();

   if( !mpFSM || !pArg || !mRequestedDataset )
   {
      DIA_TR_ERR( "### downloadData DIA_E_GENERAL_PROGRAMMING_FAILURE mpFSM=%s pArg=%s", ( !mpFSM ? "NULL" : "OK" ), ( !pArg ? "NULL" : "OK" ) );
      mErrorCode = DIA_E_GENERAL_PROGRAMMING_FAILURE;

      return;
   }

   std::vector<uint8_t> dataVec = *( ( std::vector<uint8_t>* ) pArg );

   if( dataVec.size() >= 3 )
   {
      // at this point we know that byte buffer has at least 3 bytes
      uint16_t bsn           = dataVec[1];
      uint8_t* pData         = &dataVec[0];
      uint8_t* pDataStripped = &pData[2]; //lint !e416 Warning: Likely creation of out-of-bounds pointer (2 beyond end of data) by operator '['

      // data was already validated so we start can safely perform the download at this point
      mErrorCode = mRequestedDataset->downloadData( bsn, pDataStripped, (uint16_t) ( dataVec.size() - 2 ) );

      if( DIA_SUCCESS != mErrorCode )
      {
         DIA_TR_ERR( "### downloadData mErrorCode is set to 0x%08X", mErrorCode );
      }

      // data is validated so we can continue processing
      mpFSM->acceptEvent( dia_DataDownloadFSM::evDataTransferDone, pArg );
   }
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::sendDownloadTransferDataResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = DIA_SUCCESS;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::retransmitTransferDataResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mErrorCode = DIA_SUCCESS;
   /* nothing else to be done here, last resonse to transfer-data is still stored in mResponseData */
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::uploadData( void* pArg )
{
   DIA_TR_SCOPE();

   if( !mpFSM || !pArg || !mRequestedDataset )
   {
      DIA_TR_ERR( "### uploadData DIA_E_GENERAL_PROGRAMMING_FAILURE mpFSM=%s pArg=%s", ( !mpFSM ? "NULL" : "OK" ), ( !pArg ? "NULL" : "OK" ) );
      mErrorCode = DIA_E_GENERAL_PROGRAMMING_FAILURE;

      return;
   }

   std::vector<uint8_t> dataVec = *( ( std::vector<uint8_t>* ) pArg );

   uint16_t bsn = dataVec[1];

   // data was already validated so we start can safely perform the download at this point
   mErrorCode = mRequestedDataset->uploadData( bsn, mResponseData );

   if( DIA_SUCCESS != mErrorCode )
   {
      DIA_TR_ERR( "### uploadData mErrorCode is set to 0x%08X", mErrorCode );
   }
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::sendUploadTransferDataResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = DIA_SUCCESS;
}

//------------------------------------------------------------------------------

bool UpDownloadStrategyDatasets::isCrcOk( void* /*pArg*/ )
{
   return mIsCrcOk;
}

bool UpDownloadStrategyDatasets::isRetransmission( void* pArg )
{
   DIA_TR_SCOPE();

   if( !mpFSM || !pArg || !mRequestedDataset )
   {
      DIA_TR_ERR( "### isRetransmission DIA_E_GENERAL_PROGRAMMING_FAILURE mpFSM=%s pArg=%s", ( !mpFSM ? "NULL" : "OK" ), ( !pArg ? "NULL" : "OK" ) );

      return false;
   }

   std::vector<uint8_t> dataVec = *( ( std::vector<uint8_t>* ) pArg );

   if( dataVec.size() < 2 )
   {
      DIA_TR_INF( "No Data Available !!" );

      return false;
   }

   // at this point we know that byte buffer has at least 3 bytes
   uint16_t bsn = dataVec[1];

   bool res = mRequestedDataset->isRetransmission( bsn );

   DIA_TR_INF( "bsn=%u res=%u", bsn, res );

   return res;
}

//------------------------------------------------------------------------------

bool UpDownloadStrategyDatasets::isDataValid( void* /*pArg*/ )
{
   return mIsDataValid;
}

//------------------------------------------------------------------------------

bool UpDownloadStrategyDatasets::areDownloadConditionsOk( void* /*pArg*/ )
{
   return true;
}

//------------------------------------------------------------------------------

bool UpDownloadStrategyDatasets::areUploadConditionsOk( void* /*pArg*/ )
{
   return true;
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::setDownloadActivated( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   getInstanceOfUpDownloadManager()->setOperationMode( UpDownloadManagerOperationMode::DOWNLOAD );
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::setUploadActivated( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   getInstanceOfUpDownloadManager()->setOperationMode( UpDownloadManagerOperationMode::UPLOAD );
}

//------------------------------------------------------------------------------

void UpDownloadStrategyDatasets::reset( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( mRequestedDataset )
   {
      mRequestedDataset->initializeDataDownload();
   }
   else
   {
      DIA_TR_ERR( "### reset mRequestedDataset is NULL" );
   }

   getInstanceOfUpDownloadManager()->setOperationMode( UpDownloadManagerOperationMode::IDLE );
}

//-----------------------------------------------------------------------------

tDiaResult UpDownloadStrategyDatasets::addDataset( std::shared_ptr<Dataset> f_pDataset )
{
   DIA_TR_SCOPE();

   if( !f_pDataset )
   {
      return DIA_E_INVALID_POINTER;
   }

   tDiaResult retCode = DIA_FAILED;

   auto /*std::map<uint32_t,dia_Dataset*>::iterator*/ iter = mDatasetRep.find( f_pDataset->getLogicalAddressStart() );

   if( iter == mDatasetRep.end() )
   {
      DIA_TR_INF( "#######################################################" );
      DIA_TR_INF( "#" );
      DIA_TR_INF( "# ADDING DATASET \"%s\"", f_pDataset->getName().c_str() );
      DIA_TR_INF( "#" );
      DIA_TR_INF( "#######################################################" );
      mDatasetRep[f_pDataset->getLogicalAddressStart()] = f_pDataset;
      retCode                                           = DIA_SUCCESS;
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult UpDownloadStrategyDatasets::removeDataset( uint32_t startAddr )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_E_NOT_FOUND;

   auto /*std::map<uint32_t,dia_Dataset*>::iterator*/ iter = mDatasetRep.find( startAddr );

   if( iter != mDatasetRep.end() )
   {
      mDatasetRep.erase( startAddr );
      retCode = DIA_SUCCESS;
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult UpDownloadStrategyDatasets::queryDataset( uint32_t startAddr, std::shared_ptr<Dataset>& ppDataset )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_E_NOT_FOUND;

   DIA_TR_INF( "startAddr=0x%08X", startAddr );

//   if ( !ppDataset ) return DIA_E_INVALID_POINTER;

   auto /*std::map<uint32_t,dia_Dataset*>::iterator*/ iter = mDatasetRep.find( startAddr );

   if( iter != mDatasetRep.end() )
   {
//      (*ppDataset) = iter->second;
      ppDataset = iter->second;
      retCode   = DIA_SUCCESS;
   }
   else
   {
//      (*ppDataset) = 0;
      ppDataset = nullptr;
   }

   return retCode;
}

//------------------------------------------------------------------------------

uint16_t UpDownloadStrategyDatasets::numberOfDataSets( void ) const
{
   return (uint16_t) mDatasetRep.size();
}

//------------------------------------------------------------------------------

tDiaResult UpDownloadStrategyDatasets::loadDatasets( const DatasetConfig data[], uint16_t numOfItems )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_SUCCESS;

   if( data )
   {
      for( uint16_t i = 0; i < numOfItems; ++i )
      {
         std::shared_ptr<Dataset> pDataset = std::make_shared<Dataset>( Dataset( data[i] ) );

         if( !pDataset )
         {
            retCode = DIA_FAILED;
            break;
         }
         mDatasetRep[pDataset->getLogicalAddressStart()] = pDataset;
      }
   }

   return retCode;
}

} // namespace updownload

} // namespace dia
