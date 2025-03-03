/*!
 * \file
 *
 * \brief      Manager class that controls dataset and file upload and download (services $34, $35, $36, $37, $38)
 *
 * \details    Manager class that controls dataset and file upload and download (services $34, $35, $36, $37, $38)
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_updownload
 *
 * \copyright  (c) 2012-2017 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_UpDownloadManager.h>
#include <dia_PropertyManager.h>

constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_SRV_ID     = 0U;
constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_FMT_ID     = 1U;
constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_ADDRFMT_ID = 2U;
// constexpr uint8_t DIA_C_U8_REQDNL_BYTEPOS_STARTADDR       = 3U;
constexpr uint8_t DIA_C_U8_FILE_TRANSFER_MODE_DELETE_FILE = 2U;
constexpr uint8_t DIA_C_U8_FILE_TRANSFER_MODE_READ_DIR    = 5U;

constexpr uint32_t DIA_C_U32_REQ_FILE_TRANSFER_LOOKUP_KEY = 0x00010000; // 0x000abbcc --> a=1: File Transfer, bb: Format ID, cc: addrFormat ID

namespace dia {

namespace updownload {

DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( UpDownloadManager )

t_UpDownloadManagerFP g_getInstanceOfUpDownloadManagerFP = UpDownloadManager::getInstance;
t_voidFP g_releaseInstanceOfUpDownloadManagerFP = UpDownloadManager::deleteInstance;

void setUpDownloadManagerFunctionPointers
(
   t_UpDownloadManagerFP getInstanceOfUpDownloadManager,
   t_voidFP              releaseInstanceOfUpDownloadManager
)
{
   g_getInstanceOfUpDownloadManagerFP     = getInstanceOfUpDownloadManager;
   g_releaseInstanceOfUpDownloadManagerFP = releaseInstanceOfUpDownloadManager;
}

UpDownloadManager* getInstanceOfUpDownloadManager()
{
   return g_getInstanceOfUpDownloadManagerFP();
}

void releaseInstanceOfUpDownloadManager()
{
   g_releaseInstanceOfUpDownloadManagerFP();
}

//-----------------------------------------------------------------------------

UpDownloadManager::UpDownloadManager()
   : Manager<UpDownloadStrategy, uint32_t>( "dia::UpDownloadManager" ),
     //mpPlugin(0),
     mpActiveStrategy{ nullptr },
     //mCRCActivationMode(true),
     mPowerMonitoringMode{ false },
     mOperationMode{ UpDownloadManagerOperationMode::IDLE }
{
}

//-----------------------------------------------------------------------------

UpDownloadManager::~UpDownloadManager()
{
//   _BP_TRY_BEGIN
//   {
//      delete mpPlugin;
//      mpPlugin = 0;
//
//      mDatasetRep.clear();

//      std::map<uint32_t,dia::UploadDownloadStrategy*>::iterator iter = mStrategyRep.begin();
//      for ( ; iter != mStrategyRep.end(); ++iter )
//      {
//         if ( iter->second ) delete iter->second;
//      }
//      mStrategyRep.clear();

   mpActiveStrategy = nullptr;
//   }
//   _BP_CATCH_ALL
//   {
//      DIA_TR_ERR("EXCEPTION CAUGHT: dia_DataDownloadManager::~dia_DataDownloadManager !!!");
//      DIA_ASSERT_ALWAYS();
//   }
//   _BP_CATCH_END
}

//-----------------------------------------------------------------------------

tDiaResult UpDownloadManager::setup()
{
   DIA_TR_SCOPE();

   // we should assign the strategies from extern

//   if ( !mpPlugin )
//   {
//      mpPlugin = new dia_DataDownloadManagerPlugin;
//   }
//
//   if ( !mpPlugin ) return DIA_FAILED;
//
//   std::string strategy1 = "DataDownloadStrategyDefault";
//   tDiaResult retCode1 = addDataDownloadStrategy(new DataDownloadStrategyDefault(strategy1));
//   std::string strategy2 = "dia::UploadDownloadStrategyFiles";
//   tDiaResult retCode2 = addDataDownloadStrategy(new UploadDownloadStrategyFiles(strategy2));
//
//   return ( (retCode1 == DIA_SUCCESS) && (retCode2 == DIA_SUCCESS) ) ? DIA_SUCCESS : DIA_FAILED;

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult UpDownloadManager::tearDown() const
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

//void
//dia_DataDownloadManager::setPlugin ( const dia_DataDownloadManagerPlugin& plugin )
//{
//   DIA_TR_SCOPE();
//
//   // delete the existing plugin
//   if ( mpPlugin )
//   {
//      DIA_TR_INF("DataDownload Plugin to be removed: %p",mpPlugin);
//      delete mpPlugin;
//   }
//
//   mpPlugin = &plugin;
//   DIA_TR_INF("DataDownload Plugin installed:     %p",mpPlugin);
//
//   // now inject the new plugin into every upload/download strategy
//   std::map<uint32_t,dia::UploadDownloadStrategy*>::iterator iter = mStrategyRep.begin();
//   for ( ; iter != mStrategyRep.end(); ++iter )
//   {
//      if ( iter->second ) iter->second->setPlugin(*mpPlugin);
//   }
//}

//-----------------------------------------------------------------------------

void UpDownloadManager::destroy()
{
//   mDatasetRep.clear();
}

//-----------------------------------------------------------------------------

//tDiaResult
//dia_DataDownloadManager::addDataset ( dia_Dataset* pDataset )
//{
//   DIA_TR_SCOPE();
//
//   if ( !pDataset ) return DIA_E_INVALID_POINTER;
//
//   tDiaResult retCode = DIA_FAILED;
//
//   std::map<uint32_t,dia_Dataset*>::iterator iter = mDatasetRep.find(pDataset->getLogicalAddressStart());
//   if ( iter == mDatasetRep.end() )
//   {
//      DIA_TR_INF("#######################################################");
//      DIA_TR_INF("#");
//      DIA_TR_INF("# ADDING DATASET \"%s\"", pDataset->getName());
//      DIA_TR_INF("#");
//      DIA_TR_INF("#######################################################");
//      mDatasetRep[pDataset->getLogicalAddressStart()] = pDataset;
//      retCode = DIA_SUCCESS;
//   }
//
//   return retCode;
//}

//------------------------------------------------------------------------------

//tDiaResult
//dia_DataDownloadManager::removeDataset ( uint32_t startAddr )
//{
//   DIA_TR_SCOPE();
//
//   tDiaResult retCode = DIA_E_NOT_FOUND;
//
//   std::map<uint32_t,dia_Dataset*>::iterator iter = mDatasetRep.find(startAddr);
//   if ( iter != mDatasetRep.end() )
//   {
//      mDatasetRep.erase(startAddr);
//      retCode = DIA_SUCCESS;
//   }
//
//   return retCode;
//}

//------------------------------------------------------------------------------

//tDiaResult
//dia_DataDownloadManager::queryDataset ( uint32_t startAddr, dia_Dataset** ppDataset )
//{
//   DIA_TR_SCOPE();
//
//   tDiaResult retCode = DIA_E_NOT_FOUND;
//
//   DIA_TR_INF("dia_DataDownloadManager::queryDataset startAddr=0x%08X", startAddr);
//
//   if ( !ppDataset ) return DIA_E_INVALID_POINTER;
//
//   std::map<uint32_t,dia_Dataset*>::iterator iter = mDatasetRep.find(startAddr);
//   if ( iter != mDatasetRep.end() )
//   {
//      (*ppDataset) = iter->second;
//      retCode = DIA_SUCCESS;
//   }
//   else
//   {
//      (*ppDataset) = 0;
//   }
//
//   return retCode;
//}

//------------------------------------------------------------------------------

//uint16_t
//dia_DataDownloadManager::numberOfDataSets() const
//{
//   return (uint16_t) mDatasetRep.size();
//}

//------------------------------------------------------------------------------

//tDiaResult
//dia_DataDownloadManager::loadDatasets ( const dia_DatasetConfig data[], uint16_t numOfItems )
//{
//   DIA_TR_SCOPE();
//
//   tDiaResult retCode = DIA_SUCCESS;
//
//   if ( data )
//   {
//      for ( uint16_t i=0; i<numOfItems; ++i )
//      {
//         dia_Dataset* pDataset = OSAL_NEW dia_Dataset(data[i]);
//         if ( !pDataset )
//         {
//            retCode = DIA_FAILED;
//            break;
//         }
//         mDatasetRep[pDataset->getLogicalAddressStart()] = pDataset;
//      }
//   }
//
//   return retCode;
//}

//-----------------------------------------------------------------------------

tDiaResult UpDownloadManager::addUpDownloadStrategy( std::shared_ptr<UpDownloadStrategy> pStrategy )
{
   DIA_TR_SCOPE();

   const uint32_t key = pStrategy->getKey();

   if( pStrategy )
   {
      auto iter = this->mLookupRep.find( key );

      if( iter == mLookupRep.end() )
      {
         DIA_TR_INF( "### ADDING STRATEGY (%s) TO LOOKUP-REPOSITORY (ID=%u, ADDR=0x%08p) ###", pStrategy->getName().c_str(), key, pStrategy.get() );
         this->mLookupRep[key] = pStrategy;
      }
   }

   return this->addPlugin( pStrategy );

//   if ( !pStrategy ) return DIA_E_INVALID_POINTER;
//
//   tDiaResult retCode = DIA_FAILED;
//   DIA_TR_INF("UpDownloadManager::addDataDownloadStrategy, pStrategy->getID() == 0x%08x ", pStrategy->getUID() );
//
//   auto /*std::map<uint32_t,dia::UploadDownloadStrategy*>::iterator*/ iter = mStrategyRep.find(pStrategy->getUID());
//   if ( iter == mStrategyRep.end() )
//   {
//      DIA_TR_INF("#######################################################");
//      DIA_TR_INF("#");
//      DIA_TR_INF("# ADDING DOWNLOAD STRATEGY \"%s\"", pStrategy->getName().c_str());
//      DIA_TR_INF("#");
//      DIA_TR_INF("#######################################################");
//      mStrategyRep[pStrategy->getUID()] = pStrategy;
////      if ( mpPlugin ) pStrategy->setPlugin(*mpPlugin);
//      retCode = DIA_SUCCESS;
//   }
//
//   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult UpDownloadManager::removeUpDownloadStrategy( UID uid )
{
   DIA_TR_SCOPE();

//   tDiaResult retCode = DIA_E_NOT_FOUND;

   return this->removePlugin( uid );
//   auto /*std::map<uint32_t,dia::UploadDownloadStrategy*>::iterator*/ iter = mStrategyRep.find(uid);
//   if ( iter != mStrategyRep.end() )
//   {
////      delete iter->second;
//      mStrategyRep.erase(uid);
//
//      retCode = DIA_SUCCESS;
//   }
//
//   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult UpDownloadManager::queryUpDownloadStrategy( UID f_uid, std::shared_ptr<UpDownloadStrategy>& f_rpStrategy )
{
   DIA_TR_SCOPE();

   return this->queryPluginByKey( f_uid, f_rpStrategy );
//
//   tDiaResult retCode = DIA_E_NOT_FOUND;
//
//   if ( !rpStrategy ) return DIA_E_INVALID_POINTER;
//
//   (*rpStrategy) = 0;
//   std::map<UID,dia::UploadDownloadStrategy*>::iterator iter = mStrategyRep.find(id);
//   if ( iter != mStrategyRep.end() )
//   {
//      (*rpStrategy) = iter->second;
//      retCode = DIA_SUCCESS;
//   }
//
//   return retCode;
}

tDiaResult UpDownloadManager::queryUpDownloadStrategyByLookupKey( uint32_t lookupKey, std::shared_ptr<UpDownloadStrategy>& ppStrategy )
{
   ppStrategy = nullptr;

   DIA_TR_SCOPE();
   auto iter = this->mLookupRep.find( lookupKey );

   if( iter != mLookupRep.end() )
   {
      ppStrategy = iter->second;

      return DIA_SUCCESS;
   }

   return DIA_E_NOT_FOUND;
}

//------------------------------------------------------------------------------

size_t UpDownloadManager::numberOfUpDownloadStrategies() const
{
   return this->getNumberOfPlugins(); //(uint16_t) mStrategyRep.size();
}

//------------------------------------------------------------------------------

//uint16_t
//dia_DataDownloadManager::getDataBlockByteNum() const
//{
//   return ( mpPlugin ) ? mpPlugin->getDataBlockByteNum() : 0;
//}

//------------------------------------------------------------------------------

uint16_t UpDownloadManager::getDataBlockMaxBytes() const
{
   uint32_t blockSize = 0;

   (void) props::getProperty( props::DIA_PROP_SUPPLIER_DATASET_BLOCK_SIZE, blockSize );

   return (uint16_t) blockSize;

//   return /*( mpPlugin ) ? mpPlugin->getDataBlockMaxBytes() :*/ 0;
}

//------------------------------------------------------------------------------

const std::vector<uint8_t>* UpDownloadManager::getResponseData() const
{
   return( ( mpActiveStrategy ) ? mpActiveStrategy->getResponseData() : nullptr );
}

//------------------------------------------------------------------------------

uint32_t UpDownloadManager::determineLookupKey( std::vector<uint8_t>& requestData ) const
{
   DIA_TR_SCOPE();
   uint32_t returnValue = UINT32_MAX;

   if
   (
      ( DIA_C_U8_REQDNL_BYTEPOS_SRV_ID < requestData.size() ) &&
      ( DIA_C_U8_REQDNL_BYTEPOS_FMT_ID < requestData.size() ) &&
      ( DIA_C_U8_REQDNL_BYTEPOS_ADDRFMT_ID < requestData.size() )
   )
   {
      switch( requestData[DIA_C_U8_REQDNL_BYTEPOS_SRV_ID] )
      {
         case 0x34:
         case 0x35:
         {
            const uint8_t dataFormatIdentifier             = requestData[DIA_C_U8_REQDNL_BYTEPOS_FMT_ID];         // DFI_
            const uint8_t addressAndLengthFormatIdentifier = requestData[DIA_C_U8_REQDNL_BYTEPOS_ADDRFMT_ID];     // ALFID
            returnValue = ( ( (uint32_t) addressAndLengthFormatIdentifier ) | ( ( (uint32_t) dataFormatIdentifier ) << 8 ) );
            DIA_TR_INF( "dataFormatIdentifier = 0x%02x, addrFmtID = 0x%02x, key = 0x%04x", int (dataFormatIdentifier), int (addressAndLengthFormatIdentifier), int (returnValue) );
         }
         break;

         case 0x38:
         {
            const uint8_t  filePathAndNameLength_MSB = requestData[2];
            const uint8_t  filePathAndNameLength_LSB = requestData[3];
            const uint16_t filePathAndNameLength     = ( ( (uint16_t) filePathAndNameLength_MSB ) << 8 ) | filePathAndNameLength_LSB;
            uint8_t        dataFormatIdentifier      = 0;
            const uint8_t  modeOfOperation           = requestData[1];

            if( modeOfOperation != DIA_C_U8_FILE_TRANSFER_MODE_DELETE_FILE &&
                modeOfOperation != DIA_C_U8_FILE_TRANSFER_MODE_READ_DIR )
            {
               dataFormatIdentifier = requestData[4 + filePathAndNameLength];
            }

            const uint32_t key = DIA_C_U32_REQ_FILE_TRANSFER_LOOKUP_KEY;

            returnValue = key | ( ( ( (uint32_t) dataFormatIdentifier ) << 8 ) );

            DIA_TR_INF( "dataFormatIdentifier = 0x%02x, key = 0x%04x", int (dataFormatIdentifier), int (returnValue) );
         }
         break;

         default:
            DIA_TR_ERR( "Not supported" );
            break;
      }
   }

   return returnValue;
}

tDiaResult UpDownloadManager::requestDownload( std::vector<uint8_t>& requestData )
{
   DIA_TR_SCOPE();

//   if ( getPowerMonitoringMode() && (!getInstanceOfAppController()->isPowerModeNormal()) )
//   {
//      return DIA_E_UPLOAD_DOWNLOAD_REJECTED_DUE_TO_POWER_LEVEL;
//   }

   const uint32_t lookupKey = determineLookupKey( requestData );
   auto           iter      = mLookupRep.find( lookupKey );

   if( iter == mLookupRep.end() )
   {
      DIA_TR_ERR( "requestDownload, strategy not found" );

      return DIA_E_OUT_OF_RANGE;
   }

   mpActiveStrategy = iter->second;

   if( !mpActiveStrategy )
   {
      DIA_TR_ERR( "requestDownload, mpActiveStrategy = NULL" );

      return DIA_E_UPLOAD_DOWNLOAD_REQUEST_NO_STRATEGY;
   }

   return mpActiveStrategy->requestDownload( requestData );
}

//------------------------------------------------------------------------------

tDiaResult UpDownloadManager::requestFileTransfer( std::vector<uint8_t>& requestData )
{
   DIA_TR_SCOPE();

//   if ( getPowerMonitoringMode() && (!getInstanceOfAppController()->isPowerModeNormal()) )
//   {
//      return DIA_E_FILE_TRANSFER_REJECTED_DUE_TO_POWER_LEVEL;
//   }

   const uint32_t lookupKey = determineLookupKey( requestData );

   DIA_TR_INF( "requestFileTransfer, key = 0x%04x", int (lookupKey) );

   auto iter = mLookupRep.find( lookupKey );

   if( iter == mLookupRep.end() )
   {
      DIA_TR_ERR( "requestFileTransfer, strategy not found" );

      return DIA_E_OUT_OF_RANGE;
   }

   mpActiveStrategy = iter->second;

   if( !mpActiveStrategy )
   {
      DIA_TR_ERR( "requestFileTransfer, mpActiveStrategy = NULL" );

      return DIA_E_FILE_TRANSFER_NO_STRATEGY;
   }

   return mpActiveStrategy->requestFileTransfer( requestData );
}

//------------------------------------------------------------------------------

tDiaResult UpDownloadManager::requestUpload( std::vector<uint8_t>& requestData )
{
   DIA_TR_SCOPE();

//   if ( getPowerMonitoringMode() && (!getInstanceOfAppController()->isPowerModeNormal()) )
//   {
//      return DIA_E_UPLOAD_DOWNLOAD_REJECTED_DUE_TO_POWER_LEVEL;
//   }

   const uint32_t lookupKey = determineLookupKey( requestData );
   auto           iter      = mLookupRep.find( lookupKey );

   if( iter == mLookupRep.end() )
   {
      DIA_TR_ERR( "requestUpload, strategy not found" );

      return DIA_E_OUT_OF_RANGE;
   }

   mpActiveStrategy = iter->second;

   if( !mpActiveStrategy )
   {
      DIA_TR_ERR( "requestUpload, mpActiveStrategy = NULL" );

      return DIA_E_UPLOAD_DOWNLOAD_REQUEST_NO_STRATEGY;
   }

   return mpActiveStrategy->requestUpload( requestData );
}

//------------------------------------------------------------------------------

tDiaResult UpDownloadManager::transferData( std::vector<uint8_t>& requestData, std::vector<uint8_t>& responseData )
{
   DIA_TR_SCOPE();

//   if ( getPowerMonitoringMode() && (!getInstanceOfAppController()->isPowerModeNormal()) )
//   {
//      return DIA_E_UPLOAD_DOWNLOAD_REJECTED_DUE_TO_POWER_LEVEL;
//   }

   if( nullptr == mpActiveStrategy )
   {
      DIA_TR_WRN( "No active strategy for transferData" );

      return DIA_E_UPLOAD_DOWNLOAD_TRANSFER_NO_STRATEGY;
   }

   return mpActiveStrategy->transferData( requestData, responseData );
}

//------------------------------------------------------------------------------

tDiaResult UpDownloadManager::transferExit( std::vector<uint8_t>& requestData )
{
   DIA_TR_SCOPE();

//   if ( getPowerMonitoringMode() && (!getInstanceOfAppController()->isPowerModeNormal()) )
//   {
//      return DIA_E_UPLOAD_DOWNLOAD_REJECTED_DUE_TO_POWER_LEVEL;
//   }

   if( !mpActiveStrategy )
   {
      return DIA_E_UPLOAD_DOWNLOAD_EXIT_NO_STRATEGY;
   }

   return mpActiveStrategy->transferExit( requestData );
}

//------------------------------------------------------------------------------

//void
//dia_DataDownloadManager::setCrcMode ( bool crcMode )
//{
//   mCRCActivationMode = crcMode;
//   DIA_TR_INF("DATADOWNLOAD CRC CHECK %s!", (mCRCActivationMode) ? "ENABLED" : "DISABLED");
//}

} // namespace updownload

} // namespace dia
