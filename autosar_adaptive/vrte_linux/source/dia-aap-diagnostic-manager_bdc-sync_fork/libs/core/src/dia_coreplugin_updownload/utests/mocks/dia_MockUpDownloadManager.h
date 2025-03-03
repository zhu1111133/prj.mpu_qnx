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
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_MOCKUPDOWNLOADMANAGER_H_
#define DIA_MOCKUPDOWNLOADMANAGER_H_

#include <limits.h>
#include <dia_UpDownloadManager.h>
#include <gmock/gmock.h>  // Brings in Google Mock.

namespace dia {

namespace updownload {

class MockUpDownloadManager
   : public UpDownloadManager
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockUpDownloadManager );

public:
   MOCK_METHOD1( requestDownload, tDiaResult( std::vector<uint8_t>& ) );
   MOCK_METHOD1( requestFileTransfer, tDiaResult( std::vector<uint8_t>& ) );
   MOCK_METHOD1( requestUpload, tDiaResult( std::vector<uint8_t>& ) );
   MOCK_METHOD2( transferData, tDiaResult( std::vector<uint8_t>&, std::vector<uint8_t>& ) );
   MOCK_METHOD1( transferExit, tDiaResult( std::vector<uint8_t>& ) );
   MOCK_CONST_METHOD0( getResponseData, const std::vector<uint8_t>* ( void ) );

public:

   static bool preventSingletonCreation;
   static bool useMockSingleton;

protected:
   MockUpDownloadManager( void )
   {
   }

   virtual ~MockUpDownloadManager()
   {
   }
};

extern UpDownloadManager* UTgetInstanceOfUpDownloadManager();
extern void UTreleaseInstanceOfUpDownloadManager();

} // namespace updownload

} // namespace dia
#endif // DIA_MOCKUPDOWNLOADMANAGER_H_
