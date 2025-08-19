/*!
 * \file
 *
 * \brief      Contains unit tests for class
 *             - UdsWrapperClearDtcInformation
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

class UTudsWrapperClearDtcInformation
   : public ::testing::Test
{
public:
   UTudsWrapperClearDtcInformation()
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

TEST_F( UTudsWrapperClearDtcInformation, test_bIsCorrectServiceId_GoodCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO };
   uint8_t const    groupOfDTCHighByte { 0xDEU };
   uint8_t const    groupOfDTCMiddleByte { 0xADU };
   uint8_t const    groupOfDTCLowByte { 0xBEU };
   uint8_t const    memys { 0xEFU };
   MessageBufferUDS msgBuffer( { serviceId, groupOfDTCHighByte, groupOfDTCMiddleByte, groupOfDTCLowByte, memys } );

   UdsWrapperClearDtcInformation wrapper( msgBuffer );

   EXPECT_TRUE( wrapper.bIsCorrectServiceId() );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperClearDtcInformation, test_bIsCorrectServiceId_BadCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const    groupOfDTCHighByte { 0xDEU };
   uint8_t const    groupOfDTCMiddleByte { 0xADU };
   uint8_t const    groupOfDTCLowByte { 0xBEU };
   uint8_t const    memys { 0xEFU };
   MessageBufferUDS msgBuffer( { serviceId, groupOfDTCHighByte, groupOfDTCMiddleByte, groupOfDTCLowByte, memys } );

   UdsWrapperClearDtcInformation wrapper( msgBuffer );

   EXPECT_FALSE( wrapper.bIsCorrectServiceId() );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperClearDtcInformation, test_getMemSelectionValue_GoodCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO };
   uint8_t const    groupOfDTCHighByte { 0xDEU };
   uint8_t const    groupOfDTCMiddleByte { 0xADU };
   uint8_t const    groupOfDTCLowByte { 0xBEU };
   uint8_t const    memys { 0xEFU };
   MessageBufferUDS msgBuffer( { serviceId, groupOfDTCHighByte, groupOfDTCMiddleByte, groupOfDTCLowByte, memys } );

   UdsWrapperClearDtcInformation wrapper( msgBuffer );

   uint8_t memSelection { 0x00U };
   bool    available { false };

   ASSERT_EQ( DIA_SUCCESS, wrapper.getMemSelectionValue( memSelection, available ) );
   EXPECT_EQ( memys, memSelection );
   EXPECT_TRUE( available );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperClearDtcInformation, test_getMemSelectionValue_WrongServiceId_BadCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const    groupOfDTCHighByte { 0xDEU };
   uint8_t const    groupOfDTCMiddleByte { 0xADU };
   uint8_t const    groupOfDTCLowByte { 0xBEU };
   uint8_t const    memys { 0xEFU };
   MessageBufferUDS msgBuffer( { serviceId, groupOfDTCHighByte, groupOfDTCMiddleByte, groupOfDTCLowByte, memys } );


   UdsWrapperClearDtcInformation wrapper( msgBuffer );

   uint8_t memSelection { 0x00U };
   bool    available { true };

   EXPECT_EQ( DIA_FAILED, wrapper.getMemSelectionValue( memSelection, available ) );
   EXPECT_FALSE( available );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperClearDtcInformation, test_getMemSelectionValue_MessageTooShort_BadCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO };
   uint8_t const    groupOfDTCHighByte { 0xDEU };
   MessageBufferUDS msgBuffer( { serviceId, groupOfDTCHighByte } );

   UdsWrapperClearDtcInformation wrapper( msgBuffer );

   uint8_t memSelection { 0x00U };
   bool    available { true };

   EXPECT_EQ( DIA_SUCCESS, wrapper.getMemSelectionValue( memSelection, available ) );
   EXPECT_FALSE( available );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
