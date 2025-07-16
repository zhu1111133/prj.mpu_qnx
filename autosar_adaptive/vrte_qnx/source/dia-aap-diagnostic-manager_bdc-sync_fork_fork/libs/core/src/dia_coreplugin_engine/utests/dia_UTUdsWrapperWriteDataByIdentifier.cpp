/*!
 * \file
 *
 * \brief      Contains unit tests for class
 *             - UdsWrapperWriteDataByIdentifier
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

class UTudsWrapperWriteDataByIdentifier
   : public ::testing::Test
{
public:
   UTudsWrapperWriteDataByIdentifier()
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

TEST_F( UTudsWrapperWriteDataByIdentifier, test_bIsCorrectServiceId_GoodCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER };
   uint8_t const    msb_1 { 0xDEU };
   uint8_t const    lsb_1 { 0xADU };
   uint8_t const    msb_2 { 0xBEU };
   uint8_t const    lsb_2 { 0xEFU };
   uint8_t const    msb_3 { 0xC0U };
   uint8_t const    lsb_3 { 0xDEU };
   MessageBufferUDS msgBuffer( { serviceId, msb_1, lsb_1, msb_2, lsb_2, msb_3, lsb_3 } );

   UdsWrapperWriteDataByIdentifier wrapper( msgBuffer );

   EXPECT_TRUE( wrapper.bIsCorrectServiceId() );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperWriteDataByIdentifier, test_bIsCorrectServiceId_BadCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER };
   uint8_t const    msb_1 { 0xDEU };
   uint8_t const    lsb_1 { 0xADU };
   uint8_t const    msb_2 { 0xBEU };
   uint8_t const    lsb_2 { 0xEFU };
   uint8_t const    msb_3 { 0xC0U };
   uint8_t const    lsb_3 { 0xDEU };
   MessageBufferUDS msgBuffer( { serviceId, msb_1, lsb_1, msb_2, lsb_2, msb_3, lsb_3 } );

   UdsWrapperWriteDataByIdentifier wrapper( msgBuffer );

   EXPECT_FALSE( wrapper.bIsCorrectServiceId() );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperWriteDataByIdentifier, test_getDataIdentifiers_WrongLength )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER };
   std::vector<uint16_t> dataIDs {};

   MessageBufferUDS msgBuffer( { serviceId} );

   UdsWrapperWriteDataByIdentifier wrapper( msgBuffer );

   EXPECT_EQ( DIA_FAILED, wrapper.getDataIdentifiers(dataIDs) );
}

//-----------------------------------------------------------------------------


TEST_F( UTudsWrapperWriteDataByIdentifier, test_getDataIdentifiers_ServiceId_Badcase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const    msb_1 { 0xDEU };
   uint8_t const    lsb_1 { 0xADU };
   uint8_t const    msb_2 { 0xBEU };
   uint8_t const    lsb_2 { 0xEFU };
   uint8_t const    msb_3 { 0xC0U };
   uint8_t const    lsb_3 { 0xDEU };
   
   std::vector<uint16_t> dataIDs {};
   
   MessageBufferUDS msgBuffer( { serviceId, msb_1, lsb_1, msb_2, lsb_2, msb_3, lsb_3 } );

   UdsWrapperWriteDataByIdentifier wrapper( msgBuffer );

   EXPECT_EQ( DIA_FAILED, wrapper.getDataIdentifiers(dataIDs) );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
