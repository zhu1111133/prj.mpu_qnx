/*!
 * \file
 *
 * \brief      Contains unit tests for class
 *             - UdsWrapperDataByIdentifier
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

class UTudsWrapperDataByIdentifier
   : public ::testing::Test
{
public:
   UTudsWrapperDataByIdentifier()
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

class MyUdsWrapperDataByIdentifier
   : public UdsWrapperDataByIdentifier
{
public:
   MyUdsWrapperDataByIdentifier( MessageBuffer const& msgBuffer )
      : UdsWrapperDataByIdentifier( msgBuffer )
   {
   }

   ~MyUdsWrapperDataByIdentifier() override
   {
   }

   bool bIsCorrectServiceId() const override
   {
      return true;
   }
};

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperDataByIdentifier, test_getDataIdentifiers_GoodCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER };
   uint8_t const    msb_1 { 0xDEU };
   uint8_t const    lsb_1 { 0xADU };
   uint8_t const    msb_2 { 0xBEU };
   uint8_t const    lsb_2 { 0xEFU };
   uint8_t const    msb_3 { 0xC0U };
   uint8_t const    lsb_3 { 0xDEU };
   MessageBufferUDS msgBuffer( { serviceId, msb_1, lsb_1, msb_2, lsb_2, msb_3, lsb_3 } );

   MyUdsWrapperDataByIdentifier wrapper( msgBuffer );

   std::vector<uint16_t> dataIDs;

   ASSERT_EQ( DIA_SUCCESS, wrapper.getDataIdentifiers( dataIDs ) );

   ASSERT_EQ( 3U, dataIDs.size() );

   uint16_t const dataIdentifier_1 { static_cast<uint16_t>( ( msb_1 << 8U ) + lsb_1 ) };
   uint16_t const dataIdentifier_2 { static_cast<uint16_t>( ( msb_2 << 8U ) + lsb_2 ) };
   uint16_t const dataIdentifier_3 { static_cast<uint16_t>( ( msb_3 << 8U ) + lsb_3 ) };

   EXPECT_EQ( dataIdentifier_1, dataIDs[0] );
   EXPECT_EQ( dataIdentifier_2, dataIDs[1] );
   EXPECT_EQ( dataIdentifier_3, dataIDs[2] );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperDataByIdentifier, test_getDataIdentifiers_MessageTooShort_BadCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER };
   MessageBufferUDS msgBuffer( { serviceId } );

   MyUdsWrapperDataByIdentifier wrapper( msgBuffer );

   std::vector<uint16_t> dataIDs;

   ASSERT_EQ( DIA_FAILED, wrapper.getDataIdentifiers( dataIDs ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTudsWrapperDataByIdentifier, test_getDataIdentifiers_DataIdentifiersMismatch_BadCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DATA_BY_IDENTIFIER };
   uint8_t const    msb_1 { 0xDEU };
   uint8_t const    lsb_1 { 0xADU };
   uint8_t const    msb_2 { 0xBEU };
   uint8_t const    lsb_2 { 0xEFU };
   uint8_t const    msb_3 { 0xC0U };
   MessageBufferUDS msgBuffer( { serviceId, msb_1, lsb_1, msb_2, lsb_2, msb_3 } );

   MyUdsWrapperDataByIdentifier wrapper( msgBuffer );

   std::vector<uint16_t> dataIDs;

   ASSERT_EQ( DIA_FAILED, wrapper.getDataIdentifiers( dataIDs ) );
}

} // namespace engine

} // namespace dia
