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
#ifndef DIA_MOCKDATADOWNLOADMANAGERPLUGIN_H_
#define DIA_MOCKDATADOWNLOADMANAGERPLUGIN_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
//#include <dia_DataDownloadManager.h>
#include <dia_DataDownloadManagerPlugin.h>
#include <dia_Dataset.h>

namespace dia {

namespace updownload {

#if 0
class dia_MockDataDownloadManagerPlugin
   : public dia_DataDownloadManagerPlugin
{
public:
   dia_MockDataDownloadManagerPlugin( void )
   {
   }

   virtual ~dia_MockDataDownloadManagerPlugin()
   {
   }

   MOCK_CONST_METHOD1( prepareDownload, tDiaResult( dia_Dataset & dataset ) );
   MOCK_CONST_METHOD1( postprocessDownload, tDiaResult( dia_Dataset & dataset ) );
   MOCK_CONST_METHOD0( getErrCodeReqDnlInvalidAddress, tDiaResult() );
   MOCK_CONST_METHOD0( getErrCodeReqDnlInvalidLength, tDiaResult() );
   MOCK_CONST_METHOD0( getErrCodeReqDnlInvalidFormat, tDiaResult() );
   MOCK_CONST_METHOD0( getErrCodeReqDnlAlreadyRequested, tDiaResult() );
   MOCK_CONST_METHOD0( getErrCodeTransDataInvalidData, tDiaResult() );
   MOCK_CONST_METHOD0( getErrCodeTransDataInvalidSequence, tDiaResult() );

   MOCK_CONST_METHOD0( getDataBlockByteNum, uint16_t() );
   MOCK_CONST_METHOD0( getDataBlockMaxBytes, uint16_t() );
};
#endif

} // namespace updownload

} // namespace dia
#endif /*DIA_MOCKDATADOWNLOADMANAGERPLUGIN_H_*/
