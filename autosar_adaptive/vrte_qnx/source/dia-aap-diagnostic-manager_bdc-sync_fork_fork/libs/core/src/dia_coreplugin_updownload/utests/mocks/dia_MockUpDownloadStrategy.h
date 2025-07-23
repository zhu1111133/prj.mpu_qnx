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
#ifndef DIA_MOCKUPLOADDOWNLOADSTRATEGY_H_
#define DIA_MOCKUPLOADDOWNLOADSTRATEGY_H_

#include <dia_core.h>

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_UpDownloadStrategy.h>

namespace dia {

namespace updownload {

class MockUploadDownloadStrategy
   : public UpDownloadStrategy
{
public:
   //! class constructor
   MockUploadDownloadStrategy( const std::string& name, uint32_t id )
      : UpDownloadStrategy( name ),
        mID( id )
   {
   }

   //! class destructor
   virtual ~MockUploadDownloadStrategy()
   {
   }

   virtual uint32_t getID( void )
   {
      return mID;
   }

   MOCK_METHOD1( requestDownload, tDiaResult( std::vector<uint8_t>& requestData ) );
   MOCK_METHOD1( requestFileTransfer, tDiaResult( std::vector<uint8_t>& requestData ) );
   MOCK_METHOD1( requestUpload, tDiaResult( std::vector<uint8_t>& requestData ) );
   MOCK_METHOD2( transferData, tDiaResult( std::vector<uint8_t>& requestData, std::vector<uint8_t>& responseData ) );
   MOCK_METHOD1( transferExit, tDiaResult( std::vector<uint8_t>& requestData ) );
   MOCK_CONST_METHOD0( getResponseData, const std::vector<uint8_t>* ( ) );

protected:
   uint32_t mID;
};

} // namespace updownload

} // namespace dia
#endif /* DIA_MOCKUPLOADDOWNLOADSTRATEGY_H_ */
