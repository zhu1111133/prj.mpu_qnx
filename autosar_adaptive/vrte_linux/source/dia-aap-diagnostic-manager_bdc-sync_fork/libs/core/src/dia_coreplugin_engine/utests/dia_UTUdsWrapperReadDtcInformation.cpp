/*!
 * \file
 *
 * \brief      Contains unit tests for class
 *             - UdsWrapperReadDtcInformation
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <memory>

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <dia_error.h>

#include <dia_MessageBufferUDS.h>
#include <dia_UdsMessageWrapper.h>

using namespace ::testing;

namespace dia {

namespace engine {

class UTudsWrapperReadDtcInformation
   : public ::testing::Test
{
public:
   UTudsWrapperReadDtcInformation()
      : ::testing::Test()
   {
   }

protected:
   void SetUp() override
   {
   }

   void TearDown()  override
   {
   }
};

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperReadDtcInformation, test_bIsSubfunctionAvailable_GoodCase )
{
   uint8_t const    dtcStatusMask { 0xFFU };
   uint8_t const    memys { 0x55U };
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO, defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK, dtcStatusMask, memys } );

   UdsWrapperReadDtcInformation wrapper( msgBuffer );

   EXPECT_TRUE( wrapper.bIsSubfunctionAvailable() );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperReadDtcInformation, test_bIsSubfunctionAvailable_BadCase )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO } );

   UdsWrapperReadDtcInformation wrapper( msgBuffer );

   EXPECT_FALSE( wrapper.bIsSubfunctionAvailable() );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperReadDtcInformation, test_bIsCorrectServiceId_GoodCase )
{
   uint8_t const    dtcStatusMask { 0xFFU };
   uint8_t const    memys { 0x55U };
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO, defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK, dtcStatusMask, memys } );

   UdsWrapperReadDtcInformation wrapper( msgBuffer );

   EXPECT_TRUE( wrapper.bIsCorrectServiceId() );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperReadDtcInformation, test_bIsCorrectServiceId_BadCase )
{
   uint8_t const    dtcStatusMask { 0xFFU };
   uint8_t const    memys { 0x55U };
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_ECU_RESET, defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK, dtcStatusMask, memys } );

   UdsWrapperReadDtcInformation wrapper( msgBuffer );

   EXPECT_FALSE( wrapper.bIsCorrectServiceId() );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperReadDtcInformation, test_getMemSelectionValue_GoodCase )
{
   uint8_t const    dtcStatusMask { 0xFFU };
   uint8_t const    memys { 0x55U };
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO, defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK, dtcStatusMask, memys } );

   UdsWrapperReadDtcInformation wrapper( msgBuffer );

   uint8_t memSelection { 0x00U };
   bool    isNecessary { false };

   ASSERT_EQ( DIA_SUCCESS, wrapper.getMemSelectionValue( memSelection, isNecessary ) );
   EXPECT_EQ( memys, memSelection );
   EXPECT_TRUE( isNecessary );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperReadDtcInformation, test_getMemSelectionValue_WrongServiceId_BadCase )
{
   uint8_t const    dtcStatusMask { 0xFFU };
   uint8_t const    memys { 0x55U };
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_ECU_RESET, defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK, dtcStatusMask, memys } );

   UdsWrapperReadDtcInformation wrapper( msgBuffer );

   uint8_t memSelection { 0x00U };
   bool    isNecessary { false };

   EXPECT_EQ( DIA_FAILED, wrapper.getMemSelectionValue( memSelection, isNecessary ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperReadDtcInformation, test_getMemSelectionValue_SubFunctionNotSupported_BadCase )
{
   uint8_t const    dtcStatusMask { 0xFFU };
   uint8_t const    memys { 0x55U };
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO, 0x11U, dtcStatusMask, memys } );

   UdsWrapperReadDtcInformation wrapper( msgBuffer );

   uint8_t memSelection { 0x00U };
   bool    isNecessary { false };

   EXPECT_EQ( DIA_FAILED, wrapper.getMemSelectionValue( memSelection, isNecessary ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperReadDtcInformation, test_getMemSelectionValue_MessageTooShort_BadCase )
{
   uint8_t const    dtcStatusMask { 0xFFU };
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO, defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK, dtcStatusMask } );

   UdsWrapperReadDtcInformation wrapper( msgBuffer );

   uint8_t memSelection { 0x00U };
   bool    isNecessary { false };

   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, wrapper.getMemSelectionValue( memSelection, isNecessary ) );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
