/*!
 * \file
 *
 * \brief      unit-tests for DoIP_ServerUtils
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "mock/mock_types.h"
#include "gtest/gtest.h"
#include "ut_basicSetup.h"

using ::testing::Return;
using ::testing::_;

namespace dia {

namespace doip {

class TestDoipServerUtils
   : public ::testing::Test,
     public BasicSetup
{
protected:
   void SetUp() override
   {
      BasicSetup::init();
   }

   void TearDown() override
   {
      BasicSetup::deinit();
   }
};

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of set and copy methods
///
/// Expected result:
///    copy data from src to dest
TEST_F( TestDoipServerUtils, SetAndCopyMethods_Success )
{
   uint8_t  testDst[4] = { 0U, 0U, 0U, 0U };
   uint8_t  testSrcU8  = 0xFFU;
   uint32_t testSrcU32 = 0x01020304U;

   DoIP_ServerUtils::setU8( testDst, testSrcU8 );
   EXPECT_EQ( testDst[0], testSrcU8 );

   DoIP_ServerUtils::copyU32( testDst, &testSrcU32 );
   EXPECT_EQ( testDst[0], 0x01U );
   EXPECT_EQ( testDst[1], 0x02U );
   EXPECT_EQ( testDst[2], 0x03U );
   EXPECT_EQ( testDst[3], 0x04U );

   DoIP_ServerUtils::copyU8( testDst, &testSrcU8 );
   EXPECT_EQ( testDst[0], testSrcU8 );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vMemCopyWithEndianessConversion when length is invalid
///
/// Expected result:
///    Shall not copy any data to src
TEST_F( TestDoipServerUtils, vMemCopyWithEndianessConversion_InvalidLength )
{
   uint8_t  testDst[4] = { 0U, 0U, 0U, 0U };
   uint32_t testSrcU32 = 0x01020304U;

   DoIP_ServerUtils::vMemCopyWithEndianessConversion( testDst, &testSrcU32, 0U );
   EXPECT_EQ( testDst[0], 0U );
   EXPECT_EQ( testDst[1], 0U );
   EXPECT_EQ( testDst[2], 0U );
   EXPECT_EQ( testDst[3], 0U );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( TestDoipServerUtils, test_getU8 )
{
   uint32_t testSrcU32 = 0x00000055U;

   EXPECT_EQ( 0x55U, DoIP_ServerUtils::getU8( &testSrcU32 ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( TestDoipServerUtils, test_copyU16 )
{
   uint8_t  testDst[4] { 0U, 0U, 0U, 0U };
   uint16_t testSrcU16 { 0xAA55U };

   DoIP_ServerUtils::copyU16( &testDst, &testSrcU16 );

   EXPECT_EQ( 0xAAU, testDst[0U] );
   EXPECT_EQ( 0x55U, testDst[1U] );
   EXPECT_EQ( 0x00U, testDst[2U] );
   EXPECT_EQ( 0x00U, testDst[3U] );
}

} // namespace doip

} // namespace dia
