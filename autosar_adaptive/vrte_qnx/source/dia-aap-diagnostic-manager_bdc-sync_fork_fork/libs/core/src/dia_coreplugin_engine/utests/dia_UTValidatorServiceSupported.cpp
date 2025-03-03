/*!
 * \file
 *
 * \brief     Unit test for ValidatorServiceSupported
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_ValidatorFactory.h>
#include <gtest/gtest.h>

#include <dia_MessageBufferUDS.h>
#include <dia_ServiceAccessInfo.h>

namespace dia {

namespace engine {

class UTvalidatorServiceSupported
   : public ::testing::Test
{
public:
   UTvalidatorServiceSupported()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<Validator> m_testObject;
};

void UTvalidatorServiceSupported::SetUp()
{
   Validator::resetCollectedInformation();
   Validator::resetOnValidationResultCallbackFunction();
   m_testObject = ValidatorFactory::getValidatorServiceSupported();
   ASSERT_NE( nullptr, m_testObject );
}

void UTvalidatorServiceSupported::TearDown()
{
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorServiceSupported, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorServiceSupported, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorServiceSupported, test_Error_ServiceNotSupported )
{
   Validator::setAccessInformationServiceLevel( nullptr );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( messageVector.data(), static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_E_ACCESS_SERVICE_NOT_SUPPORTED, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorServiceSupported, test_ServiceSupported )
{
   // Hint: The shared pointer must simply be existing, then the service is supported
   std::shared_ptr<ServiceAccessInfo> dummyServiceAccessInfo { std::make_shared<ServiceAccessInfo>() };

   ASSERT_NE( nullptr, dummyServiceAccessInfo );

   Validator::setAccessInformationServiceLevel( dummyServiceAccessInfo );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( messageVector.data(), static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorServiceSupported, test_ServiceSupportedButNotInActiveSession )
{
   Validator::setErrorCodeAccessInfoServiceLevel( DIA_E_ACCESS_SERVICE_NOT_SUPPORTED_BY_SESSION );

   std::shared_ptr<ServiceAccessInfo> dummyServiceAccessInfo;

   ASSERT_EQ( nullptr, dummyServiceAccessInfo );

   Validator::setAccessInformationServiceLevel( dummyServiceAccessInfo );

   // create the MessageBufferUDS
   uint8_t const        serviceId { defsUds::DIA_C_U8_UDS_SID_ECU_RESET };
   uint8_t const        subServiceId { 0x01U };
   std::vector<uint8_t> messageVector { serviceId, subServiceId };
   MessageBufferUDS     requestMessageBuffer( messageVector.data(), static_cast<uint32_t>( messageVector.size() ), nullptr );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( requestMessageBuffer ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addValidatorServiceSupported
 */
TEST_F( UTvalidatorServiceSupported, test_addValidatorServiceSupported_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorServiceSupported( testValidator ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addValidatorSubfunctionSupported
 */
TEST_F( UTvalidatorServiceSupported, test_addValidatorSubfunctionSupported_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorSubfunctionSupported( testValidator ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addValidatorMaxLength_0x22
 */
TEST_F( UTvalidatorServiceSupported, test_addValidatorMaxLength_0x22_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorMaxLength_0x22( testValidator ) );
}
//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
