/*!
 * \file
 *
 * \brief     Unit test for ValidatorServiceSupportedInActiveSession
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
#include <dia_MockServiceAccessInfo.h>

namespace dia {

namespace engine {

class UTvalidatorServiceSupportedInActiveSession
   : public ::testing::Test
{
public:
   UTvalidatorServiceSupportedInActiveSession()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<Validator> m_testObject;
};

//-----------------------------------------------------------------------------

void UTvalidatorServiceSupportedInActiveSession::SetUp()
{
   Validator::resetCollectedInformation();
   Validator::resetOnValidationResultCallbackFunction();
   m_testObject = ValidatorFactory::getValidatorServiceSupportedInActiveSession();
   ASSERT_NE( nullptr, m_testObject );
}

//-----------------------------------------------------------------------------

void UTvalidatorServiceSupportedInActiveSession::TearDown()
{
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorServiceSupportedInActiveSession, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorServiceSupportedInActiveSession, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorServiceSupportedInActiveSession, test_ServiceSupportedInActiveSession )
{
   std::shared_ptr<ServiceAccessInfo> mockServiceAccessInfo { std::make_shared<MockServiceAccessInfo>() };

   Validator::setAccessInformationServiceLevel( mockServiceAccessInfo );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( messageVector.data(), static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_CALL( (MockServiceAccessInfo&) *mockServiceAccessInfo, checkSession( testing::An<uint8_t>() ) ).WillOnce( testing::Return( true ) );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( requestMessageBuffer ) );

   // cleanup
   Validator::setAccessInformationServiceLevel( nullptr );
   mockServiceAccessInfo = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorServiceSupportedInActiveSession, test_ServiceSupportedInActiveSession_NoAccessInfoAvailable )
{
   Validator::setAccessInformationServiceLevel( nullptr );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( messageVector.data(), static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorServiceSupportedInActiveSession, test_ServiceSupportedInActiveSession_ServiceNotSupportedInActiveSessionByErrorCode )
{
   Validator::setErrorCodeAccessInfoServiceLevel( DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION );
   Validator::setAccessInformationServiceLevel( nullptr );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( messageVector.data(), static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorServiceSupportedInActiveSession, test_ServiceNotSupportedInActiveSession )
{
   std::shared_ptr<ServiceAccessInfo> mockServiceAccessInfo { std::make_shared<MockServiceAccessInfo>() };

   Validator::setAccessInformationServiceLevel( mockServiceAccessInfo );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( messageVector.data(), static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_CALL( (MockServiceAccessInfo&) *mockServiceAccessInfo, checkSession( testing::An<uint8_t>() ) ).WillOnce( testing::Return( false ) );

   EXPECT_EQ( DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION, m_testObject->validateMessage( requestMessageBuffer ) );

   // cleanup
   Validator::setAccessInformationServiceLevel( nullptr );
   mockServiceAccessInfo = nullptr;
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addValidatorServiceSupportedInActiveSession
 */
TEST_F( UTvalidatorServiceSupportedInActiveSession, test_addValidatorServiceSupportedInActiveSession_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorServiceSupportedInActiveSession( testValidator ) );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
