/*!
 * \file
 *
 * \brief      Contains unit tests for class
 *             - UdsWrapperReadDataByIdentifier
 *
 * \details    -
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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

class UTudsWrapperReadDataByIdentifier
   : public ::testing::Test
{
public:
   UTudsWrapperReadDataByIdentifier()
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

TEST_F( UTudsWrapperReadDataByIdentifier, test_bIsCorrectServiceId_GoodCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER };
   uint8_t const    msb_1 { 0xDEU };
   uint8_t const    lsb_1 { 0xADU };
   uint8_t const    msb_2 { 0xBEU };
   uint8_t const    lsb_2 { 0xEFU };
   uint8_t const    msb_3 { 0xC0U };
   uint8_t const    lsb_3 { 0xDEU };
   MessageBufferUDS msgBuffer( { serviceId, msb_1, lsb_1, msb_2, lsb_2, msb_3, lsb_3 } );

   UdsWrapperReadDataByIdentifier wrapper( msgBuffer );

   EXPECT_TRUE( wrapper.bIsCorrectServiceId() );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperReadDataByIdentifier, test_bIsCorrectServiceId_BadCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER };
   uint8_t const    msb_1 { 0xDEU };
   uint8_t const    lsb_1 { 0xADU };
   uint8_t const    msb_2 { 0xBEU };
   uint8_t const    lsb_2 { 0xEFU };
   uint8_t const    msb_3 { 0xC0U };
   uint8_t const    lsb_3 { 0xDEU };
   MessageBufferUDS msgBuffer( { serviceId, msb_1, lsb_1, msb_2, lsb_2, msb_3, lsb_3 } );

   UdsWrapperReadDataByIdentifier wrapper( msgBuffer );

   EXPECT_FALSE( wrapper.bIsCorrectServiceId() );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperReadDataByIdentifier, test_u32GetDataLength_BadCase )
{
   uint8_t const         serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER };
   std::vector<uint16_t> dataIDs {};
   std::vector<uint8_t>  byteBuffer { serviceId };

   MessageBufferUDS msgBuffer { byteBuffer };

   UdsWrapperReadDataByIdentifier wrapper( msgBuffer );

   EXPECT_EQ( DIA_FAILED, wrapper.getDataIdentifiers( dataIDs ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperReadDataByIdentifier, test_DataIdMismatch )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER };
   uint8_t const msb_1 { 0xDEU };

   std::vector<uint16_t> dataIDs {};

   MessageBufferUDS msgBuffer( { serviceId, msb_1 } );

   UdsWrapperReadDataByIdentifier wrapper( msgBuffer );

   EXPECT_EQ( DIA_FAILED, wrapper.getDataIdentifiers( dataIDs ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperReadDataByIdentifier, test_getDataIdentifiers_ServiceId_Badcase )
{
   uint8_t const serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const msb_1 { 0xDEU };
   uint8_t const lsb_1 { 0xADU };
   uint8_t const msb_2 { 0xBEU };
   uint8_t const lsb_2 { 0xEFU };
   uint8_t const msb_3 { 0xC0U };
   uint8_t const lsb_3 { 0xDEU };

   std::vector<uint16_t> dataIDs {};

   MessageBufferUDS msgBuffer( { serviceId, msb_1, lsb_1, msb_2, lsb_2, msb_3, lsb_3 } );

   UdsWrapperReadDataByIdentifier wrapper( msgBuffer );

   EXPECT_EQ( DIA_FAILED, wrapper.getDataIdentifiers( dataIDs ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperReadDataByIdentifier, test_getDataIdentifier_Mismatch )
{
   uint8_t const    dtcStatusMask { 0xFFU };
   uint8_t const    memys { 0x55U };
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER, defsUds::UDS_REPORT_DTC_INFORMATION_BY_DTC_READINESS_GROUP_IDENTIFIER, dtcStatusMask, memys } );

   UdsWrapperReadDataByIdentifier wrapper( msgBuffer );

   std::vector<uint16_t> dataIDs {};

   ASSERT_EQ( DIA_FAILED, wrapper.getDataIdentifiers( dataIDs ) );
   EXPECT_TRUE( dataIDs.empty() );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperReadDataByIdentifier, test_bIsSubfunctionAvailable )
{
   uint8_t const    dtcStatusMask { 0xFFU };
   uint8_t const    memys { 0x55U };
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO, defsUds::UDS_REPORT_DTC_INFORMATION_BY_DTC_READINESS_GROUP_IDENTIFIER, dtcStatusMask, memys } );

   UdsWrapperReadDataByIdentifier wrapper( msgBuffer );

   EXPECT_FALSE( wrapper.bIsSubfunctionAvailable() );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
