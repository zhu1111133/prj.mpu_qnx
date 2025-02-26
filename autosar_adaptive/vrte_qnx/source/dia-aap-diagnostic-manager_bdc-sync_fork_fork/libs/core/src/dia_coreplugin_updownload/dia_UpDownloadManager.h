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
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_COREPLUGIN_UPDOWNLOAD_DIA_UPDOWNLOAD_MANAGER_H_INCLUDED
#define DIA_COREPLUGIN_UPDOWNLOAD_DIA_UPDOWNLOAD_MANAGER_H_INCLUDED

#include <dia_core.h>
#include <dia_Manager.h>
#include <dia_UpDownloadStrategy.h>
#include <dia_DataDownloadFSM.h>

namespace dia {

namespace updownload {

enum class UpDownloadManagerOperationMode
{
   UNKNOWN = 0,
   IDLE,
   DOWNLOAD,
   FILE_TRANSFER,
   UPLOAD,
   UPLOAD_FILE_TRANSFER,
   COUNT
};

//-----------------------------------------------------------------------------

class UpDownloadManager
   : public ukernel::Manager<UpDownloadStrategy, uint32_t>
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( UpDownloadManager );

public:
//   //! add a new data set
//   virtual tDiaResult addDataset ( dia_Dataset* dataset );
//   //! remove a data set item from the data set repository
//   virtual tDiaResult removeDataset ( uint32_t startAddr );
//   //! query for a data set via its start address
//   virtual tDiaResult queryDataset ( uint32_t startAddress, dia_Dataset** ppDataset );
//   //! return the number of managed datasets
//   virtual uint16_t numberOfDataSets ( void ) const;
//
//   //! load a set of properties
//   virtual tDiaResult loadDatasets ( const dia_DatasetConfig data[], uint16_t numOfItems );

   virtual tDiaResult requestDownload( std::vector<uint8_t>& requestData );
   virtual tDiaResult requestFileTransfer( std::vector<uint8_t>& requestData );
   virtual tDiaResult requestUpload( std::vector<uint8_t>& requestData );
   virtual tDiaResult transferData( std::vector<uint8_t>& requestData, std::vector<uint8_t>& responseData );
   virtual tDiaResult transferExit( std::vector<uint8_t>& requestData );

//   virtual uint16_t getDataBlockByteNum  ( void ) const;
   virtual uint16_t getDataBlockMaxBytes( void ) const;

//   virtual void setPlugin ( const dia_DataDownloadManagerPlugin& plugin );
//   virtual const dia_DataDownloadManagerPlugin* getPlugin ( void ) const { return mpPlugin; }

   virtual const std::vector<uint8_t>* getResponseData( void ) const;

//   //! activate/deactivate CRC checks for dataset downloads
//   virtual void setCrcMode ( bool crcMode );
//   //! return current CRC mode
//   virtual bool getCrcMode ( void ) const { return mCRCActivationMode; }

   virtual UpDownloadManagerOperationMode getOperationMode( void ) const
   {
      return mOperationMode;
   }

   virtual void setOperationMode( UpDownloadManagerOperationMode mode )
   {
      mOperationMode = mode;
   }

   virtual bool getPowerMonitoringMode( void ) const
   {
      return mPowerMonitoringMode;
   }

   virtual void setPowerMonitoringMode( bool monitoringMode )
   {
      mPowerMonitoringMode = monitoringMode;
   }

   //! add a new download strategy
   virtual tDiaResult addUpDownloadStrategy( std::shared_ptr<UpDownloadStrategy> strategy );

   //! remove the associated download strategy from the download strategy repository
   virtual tDiaResult removeUpDownloadStrategy( UID uid );  //uint8_t fmtID, uint8_t addrFmtID );

   //! return the number of managed download strategy
   virtual size_t numberOfUpDownloadStrategies( void ) const;

   //!
   virtual tDiaResult queryUpDownloadStrategy( UID f_uid, std::shared_ptr<UpDownloadStrategy>& f_rpStrategy );

   virtual tDiaResult queryUpDownloadStrategyByLookupKey( uint32_t lookupKey, std::shared_ptr<UpDownloadStrategy>& ppStrategy );

protected:
   //! protected class constructor
   UpDownloadManager( void );

   //! protected class destructor
   ~UpDownloadManager() override;

   //! setup method for the application
   virtual tDiaResult setup( void );

   //! shutdown method for the application
   virtual tDiaResult tearDown( void ) const;

   //! clear the content of all repositories
   virtual void destroy( void );

protected:
   //! repository of available datasets
//   std::map<uint32_t,dia_Dataset*> mDatasetRep;
   //! repository of available download strategies
//   std::map<uint32_t,dia::UpDownloadStrategy*> mStrategyRep;

   std::map<uint32_t, std::shared_ptr<UpDownloadStrategy>> mLookupRep;
//   //! coniguration object
//   const dia_DataDownloadManagerPlugin* mpPlugin;
   //! currently activated strategy
   std::shared_ptr<UpDownloadStrategy> mpActiveStrategy;
   //! mode for CRC checks
//   bool mCRCActivationMode;
   //! if power monitoring mode is enabled, dataset download will be rejected in low or high voltage operation mode
   bool mPowerMonitoringMode;

   UpDownloadManagerOperationMode mOperationMode;
private:
   uint32_t determineLookupKey( std::vector<uint8_t>& requestData ) const;
};

UpDownloadManager* getInstanceOfUpDownloadManager( void );
void releaseInstanceOfUpDownloadManager( void );

using t_UpDownloadManagerFP = UpDownloadManager * ( * ) ();
using t_voidFP              = void ( * ) ();
extern t_UpDownloadManagerFP g_getInstanceOfUpDownloadManagerFP;
extern t_voidFP              g_releaseInstanceOfUpDownloadManagerFP;
extern void setUpDownloadManagerFunctionPointers
(
   t_UpDownloadManagerFP getInstanceOfUpDownloadManager,
   t_voidFP              releaseInstanceOfUpDownloadManager
);

} // namespace updownload

} // namespace dia

#endif // DIA_COREPLUGIN_UPDOWNLOAD_DIA_UPDOWNLOAD_MANAGER_H_INCLUDED
