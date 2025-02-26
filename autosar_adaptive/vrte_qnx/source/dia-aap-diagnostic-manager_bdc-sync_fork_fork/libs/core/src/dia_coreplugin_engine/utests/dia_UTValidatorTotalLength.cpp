/*!
 * \file
 *
 * \brief     Unit test for ValidatorLength
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_ValidatorFactory.h>
#include <gtest/gtest.h>

#include <dia_MessageBufferUDS.h>
#include <dia_ServiceAccessInfo.h>

namespace dia {

namespace engine {

class UTvalidatorTotalLength
   : public ::testing::Test
{
public:
   UTvalidatorTotalLength()
   {
   }

protected:
   void SetUp() override
   {
      Validator::resetCollectedInformation();
      Validator::resetOnValidationResultCallbackFunction();
      m_testObject = ValidatorFactory::getValidatorTotalLength();
      ASSERT_NE( nullptr, m_testObject );
   }

   void TearDown() override
   {
   }

   std::shared_ptr<Validator> m_testObject;
};

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorTotalLength, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorTotalLength, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

//! Correct length checks
/// Description:
///    Check if MSG length fits with configuration (ServiceAccessInfo).
///
/// Expected result:
///    Return DIA_SUCCESS since: min <= MSG-length <= max
TEST_F( UTvalidatorTotalLength, test_Success )
{
   // generate ConfigurationItem for DID 61849 (0xF199) (Programming_Date_Data_Identifier)
   uint8_t const              sid { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER };
   uint8_t const              didLen { 4U };
   std::vector<uint8_t> const sessions {};
   std::vector<UID> const     secLevels {};

   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap_8_8( { { 0u, std::make_pair( 8U, 8U ) } } );
   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap_0_10( { { 0u, std::make_pair( 0U, 10U ) } } );
   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap_0_8( { { 0u, std::make_pair( 0U, 8U ) } } );
   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap_8_10( { { 0u, std::make_pair( 8U, 10U ) } } );

   std::shared_ptr<ServiceAccessInfo> serviceAccessInfo_8_8 { std::make_shared<ServiceAccessInfo>( sid, didLen, sessions, secLevels, bytesLengthMap_8_8 ) };
   std::shared_ptr<ServiceAccessInfo> serviceAccessInfo_0_10 { std::make_shared<ServiceAccessInfo>( sid, didLen, sessions, secLevels, bytesLengthMap_0_10 ) };
   std::shared_ptr<ServiceAccessInfo> serviceAccessInfo_0_8 { std::make_shared<ServiceAccessInfo>( sid, didLen, sessions, secLevels, bytesLengthMap_0_8 ) };
   std::shared_ptr<ServiceAccessInfo> serviceAccessInfo_8_10 { std::make_shared<ServiceAccessInfo>( sid, didLen, sessions, secLevels, bytesLengthMap_8_10 ) };

   ASSERT_NE( nullptr, serviceAccessInfo_8_8 );
   ASSERT_NE( nullptr, serviceAccessInfo_0_10 );
   ASSERT_NE( nullptr, serviceAccessInfo_0_8 );
   ASSERT_NE( nullptr, serviceAccessInfo_8_10 );

   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER, 0xF1U, 0x99U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U } );

   Validator::setAccessInformationSubFuncLevel( serviceAccessInfo_8_8 );
   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );

   Validator::setAccessInformationSubFuncLevel( serviceAccessInfo_0_10 );
   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );

   Validator::setAccessInformationSubFuncLevel( serviceAccessInfo_0_8 );
   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );

   Validator::setAccessInformationSubFuncLevel( serviceAccessInfo_8_10 );
   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

//! Incorrect length
/// Description:
///    Check if MSG length fits with configuration (ServiceAccessInfo).
///
/// Expected result:
///    Return DIA_E_ACCESS_INVALID_FORMAT since:  MSG-length is outside the range.
TEST_F( UTvalidatorTotalLength, test_Invalid_Format )
{
   // generate ConfigurationItem for DID 61849 (0xF199) (Programming_Date_Data_Identifier)
   uint8_t const              sid { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER };
   uint8_t const              didLen { 4U };
   std::vector<uint8_t> const sessions {};
   std::vector<UID> const     secLevels {};

   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap_8_0( { { 0u, std::make_pair( 8U, 0U ) } } );
   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap_0_7( { { 0u, std::make_pair( 0U, 7U ) } } );
   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap_7_7( { { 0u, std::make_pair( 7U, 7U ) } } );
   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap_9_9( { { 0u, std::make_pair( 9U, 9U ) } } );
   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap_9_10( { { 0u, std::make_pair( 9U, 10U ) } } );

   std::shared_ptr<ServiceAccessInfo> serviceAccessInfo_8_0 { std::make_shared<ServiceAccessInfo>( sid, didLen, sessions, secLevels, bytesLengthMap_8_0 ) };
   std::shared_ptr<ServiceAccessInfo> serviceAccessInfo_0_7 { std::make_shared<ServiceAccessInfo>( sid, didLen, sessions, secLevels, bytesLengthMap_0_7 ) };
   std::shared_ptr<ServiceAccessInfo> serviceAccessInfo_7_7 { std::make_shared<ServiceAccessInfo>( sid, didLen, sessions, secLevels, bytesLengthMap_7_7 ) };
   std::shared_ptr<ServiceAccessInfo> serviceAccessInfo_9_9 { std::make_shared<ServiceAccessInfo>( sid, didLen, sessions, secLevels, bytesLengthMap_9_9 ) };
   std::shared_ptr<ServiceAccessInfo> serviceAccessInfo_9_10 { std::make_shared<ServiceAccessInfo>( sid, didLen, sessions, secLevels, bytesLengthMap_9_10 ) };

   ASSERT_NE( nullptr, serviceAccessInfo_8_0 );
   ASSERT_NE( nullptr, serviceAccessInfo_0_7 );
   ASSERT_NE( nullptr, serviceAccessInfo_7_7 );
   ASSERT_NE( nullptr, serviceAccessInfo_9_9 );
   ASSERT_NE( nullptr, serviceAccessInfo_9_10 );

   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER, 0xF1U, 0x99U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U } );

   Validator::setAccessInformationSubFuncLevel( serviceAccessInfo_8_0 );
   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );

   Validator::setAccessInformationSubFuncLevel( serviceAccessInfo_0_7 );
   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );

   Validator::setAccessInformationSubFuncLevel( serviceAccessInfo_7_7 );
   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );

   Validator::setAccessInformationSubFuncLevel( serviceAccessInfo_9_9 );
   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );

   Validator::setAccessInformationSubFuncLevel( serviceAccessInfo_9_10 );
   EXPECT_EQ( DIA_E_ACCESS_INVALID_FORMAT, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorTotalLength, test_AccessInfoNotAvailable )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER, 0xF1U, 0x99U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U } );

   Validator::setAccessInformationSubFuncLevel( nullptr );
   EXPECT_EQ( DIA_FAILED, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorTotalLength, test_InternalSuppressedMessage )
{
   MessageBufferUDS msgBuffer( { defsUds::DIA_C_U8_UDS_SID_WRITE_DATA_BY_IDENTIFIER, 0xF1U, 0x99U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U } );

   msgBuffer.setIsInternal( true );
   msgBuffer.setValidationSuppressed( true );

   Validator::setAccessInformationSubFuncLevel( nullptr );
   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addValidatorLength
 */
TEST_F( UTvalidatorTotalLength, test_addValidatorLength_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorTotalLength( testValidator ) );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
