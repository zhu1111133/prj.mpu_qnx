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
#ifndef DIA_MOCKDATADOWNLOADMANAGER_H_
#define DIA_MOCKDATADOWNLOADMANAGER_H_

#if 0

#include "gmock/gmock.h"  // Brings in Google Mock.
//#include <dia_DataDownloadManager.h>
#include <dia_DataDownloadManagerPlugin.h>
#include <dia_Dataset.h>

namespace dia {

namespace updownload {

class dia_MockDataDownloadManager
   : public dia_DataDownloadManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( dia_MockDataDownloadManager );

public:
   MOCK_METHOD1( addDataset, tDiaResult( dia_Dataset * dataset ) );
   MOCK_METHOD1( removeDataset, tDiaResult( uint32_t startAddr ) );
   MOCK_METHOD2( queryDataset, tDiaResult( uint32_t startAddress, dia_Dataset * *ppDataset ) );
   MOCK_CONST_METHOD0( numberOfDataSets, uint16_t() );

   MOCK_METHOD2( loadDatasets, tDiaResult( const dia_DatasetConfig data[], uint16_t numOfItems ) );

   MOCK_METHOD1( requestDownload, tDiaResult( std::vector<uint8_t>& requestData /*uint32_t startAddress, uint32_t memSize*/ ) );
   MOCK_METHOD1( requestUpload, tDiaResult( std::vector<uint8_t>& requestData /*uint32_t startAddress, uint32_t memSize*/ ) );
   MOCK_METHOD1( requestFileTransfer, tDiaResult( std::vector<uint8_t>& requestData ) );

   MOCK_METHOD2( transferData, tDiaResult( std::vector<uint8_t>& requestData, std::vector<uint8_t>& responseData ) );

   MOCK_METHOD1( transferExit, tDiaResult( std::vector<uint8_t>& requestData ) );

   MOCK_CONST_METHOD0( getDataBlockByteNum, uint16_t() );
   MOCK_CONST_METHOD0( getDataBlockMaxBytes, uint16_t() );

   MOCK_METHOD1( setPlugin, void ( const dia_DataDownloadManagerPlugin& plugin ) );
   MOCK_CONST_METHOD0( getPlugin, const dia_DataDownloadManagerPlugin * ( ) );

   MOCK_CONST_METHOD0( getResponseData, const std::vector<uint8_t>* ( ) );
   MOCK_CONST_METHOD0( getRequestedDataset, const dia_Dataset * ( ) );

   MOCK_METHOD1( setCrcMode, void ( bool crcMode ) );
   MOCK_CONST_METHOD0( getCrcMode, bool() );

   MOCK_CONST_METHOD0( getOperationMode, dia_enDownloadManagerOperationMode() );

   static bool preventSingletonCreation;
   static bool useMockSingleton;

protected:
   dia_MockDataDownloadManager( void )
   {
   }

   virtual ~dia_MockDataDownloadManager()
   {
   }
};

} // namespace updownload

} // namespace dia
#endif

#endif /* DIA_MOCKDATADOWNLOADMANAGER_H_ */
