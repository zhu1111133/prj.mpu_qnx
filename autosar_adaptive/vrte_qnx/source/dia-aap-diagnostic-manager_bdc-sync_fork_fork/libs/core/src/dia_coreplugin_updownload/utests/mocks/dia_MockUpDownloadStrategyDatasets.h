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
 * \copyright  (c) 2017-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_MOCKUPLOADDOWNLOADSTRATEGYDATASETS_H_
#define DIA_MOCKUPLOADDOWNLOADSTRATEGYDATASETS_H_

#include <dia_core.h>

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_UpDownloadStrategyDatasets.h>

namespace dia {

namespace updownload {

class MockUploadDownloadStrategyDatasets
   : public UpDownloadStrategyDatasets
{
public:
   //! class constructor
   MockUploadDownloadStrategyDatasets( const std::string& name, uint8_t fmtID, uint8_t addrFmt )
      : UpDownloadStrategyDatasets( name, fmtID, addrFmt )
   {
   }

   //! class destructor
   virtual ~MockUploadDownloadStrategyDatasets()
   {
   }

   MOCK_METHOD1( requestDownload, tDiaResult( std::vector<uint8_t>& requestData ) );
   MOCK_METHOD1( requestFileTransfer, tDiaResult( std::vector<uint8_t>& requestData ) );
   MOCK_METHOD1( requestUpload, tDiaResult( std::vector<uint8_t>& requestData ) );
   MOCK_METHOD2( transferData, tDiaResult( std::vector<uint8_t>& requestData, std::vector<uint8_t>& responseData ) );
   MOCK_METHOD1( transferExit, tDiaResult( std::vector<uint8_t>& requestData ) );
   MOCK_CONST_METHOD0( getResponseData, const std::vector<uint8_t>* ( ) );
};

} // namespace updownload

} // namespace dia
#endif /* DIA_MOCKUPLOADDOWNLOADSTRATEGYDATASETS_H_ */
