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
#include <limits.h>
#include <stdlib.h>
#include "gtest/gtest.h"
#include <dia_UpDownloadStrategy.h>

using namespace ::testing;

namespace dia {

namespace updownload {

class DerivedUpDownloadStrategy
   : public UpDownloadStrategy
{
public:
   DerivedUpDownloadStrategy
   (
      const std::string& name,
      uint16_t           blockByteNum = 0,
      uint16_t           maxBytes     = 0
   )
      : UpDownloadStrategy( name, blockByteNum, maxBytes )
   {
   };

   virtual tDiaResult transferData( std::vector<uint8_t>& /*requestData*/, std::vector<uint8_t>& /*responseData*/ )
   {
      return DIA_SUCCESS;
   }

   virtual tDiaResult transferExit( const std::vector<uint8_t>& /*requestData*/ )
   {
      return DIA_SUCCESS;
   }
};

class UTUploadDownloadStrategy
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

//-----------------------------------------------------------------------------

void UTUploadDownloadStrategy::SetUp()
{
}

void UTUploadDownloadStrategy::TearDown()
{
}

TEST_F( UTUploadDownloadStrategy, testDefaultImplementation_requestDownload )
{
   DerivedUpDownloadStrategy derivedUpDownloadStrategy( "MyUpdDownloadStrategy" );
   std::vector<uint8_t>      requestData;

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, derivedUpDownloadStrategy.requestDownload( requestData ) );
}

TEST_F( UTUploadDownloadStrategy, testDefaultImplementation_requestFileTransfer )
{
   DerivedUpDownloadStrategy derivedUpDownloadStrategy( "MyUpdDownloadStrategy" );
   std::vector<uint8_t>      requestData;

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, derivedUpDownloadStrategy.requestFileTransfer( requestData ) );
}

TEST_F( UTUploadDownloadStrategy, testDefaultImplementation_requestUpload )
{
   DerivedUpDownloadStrategy derivedUpDownloadStrategy( "MyUpdDownloadStrategy" );
   std::vector<uint8_t>      requestData;

   EXPECT_EQ( DIA_E_NOT_IMPLEMENTED, derivedUpDownloadStrategy.requestUpload( requestData ) );
}

} // namespace updownload

} // namespace dia
