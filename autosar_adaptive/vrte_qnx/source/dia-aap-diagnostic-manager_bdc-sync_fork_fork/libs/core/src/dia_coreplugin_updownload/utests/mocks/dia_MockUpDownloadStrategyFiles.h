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
#ifndef DIA_MOCKUPLOADDOWNLOADSTRATEGYFILES_H_
#define DIA_MOCKUPLOADDOWNLOADSTRATEGYFILES_H_

#include <dia_core.h>
#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_UpDownloadStrategyFiles.h>

namespace dia {

namespace updownload {

class MockUploadDownloadStrategyFiles
   : public UpDownloadStrategyFiles
{
public:
   //! class constructor
   MockUploadDownloadStrategyFiles( const std::string& name )
      : UpDownloadStrategyFiles( name )
   {
   }

   //! class destructor
   virtual ~MockUploadDownloadStrategyFiles()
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
#endif /* DIA_MOCKUPLOADDOWNLOADSTRATEGYFILES_H_ */
