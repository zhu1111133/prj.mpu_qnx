/*!
 * \file
 *
 * \brief     Unit test for ValidatorAuthenticationRoutineControl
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
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <dia_ValidatorFactory.h>
#include <dia_error.h>
#include <dia_MessageBufferUDS.h>
#include <dia_ServiceAccessInfo.h>
#include "dia_InterfaceManager.h"
#include <dia_UdsMessageWrapper.h>
#include <interfaces/dia_IMockIValidatorAuthentication.h>
#include "adapters/dia_ValidatorCompositeAdapter.h"

using namespace ::testing;

namespace dia {

namespace engine {

class UTvalidatorAuthenticationRoutineControl
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
      Validator::resetCollectedInformation();
      Validator::resetOnValidationResultCallbackFunction();
      m_testObject = ValidatorFactory::getValidatorAuthenticationRoutineControl();
      ASSERT_NE( nullptr, m_testObject );
   }

   void TearDown() override
   {
   }

   std::shared_ptr<Validator> m_testObject;
};

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationRoutineControl, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorAuthenticationRoutineControl, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationRoutineControl, test_Success_UserDefMemoryDTCByStatusMask )
{
   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   uint16_t const   testerSourceAddress { 0U };
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint8_t const    subFunc { 0x00U };
   uint8_t const    msb { 0xBEU };
   uint8_t const    lsb { 0xEFU };
   MessageBufferUDS msgBuffer( { serviceId, subFunc, msb, lsb, 0x01U, 0x02U, 0x03U } );

   uint16_t const routineIdentifier { static_cast<uint16_t>( ( msb << 8U ) + lsb ) };

   EXPECT_CALL( *spIMockIValidatorAuthentication, validateAuthenticationRoutineControl( testerSourceAddress, serviceId, subFunc, routineIdentifier ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationRoutineControl, test_UnableToDetermineRoutineIdentifiers_BadCase )
{
   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint8_t const    subFunc { 0x00U };
   uint8_t const    msb { 0xBEU };
   MessageBufferUDS msgBuffer( { serviceId, subFunc, msb } );

   EXPECT_EQ( DIA_FAILED, m_testObject->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationRoutineControl, test_QueryInterfaceFailed_BadCase )
{
   uint8_t const    serviceId { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint8_t const    subFunc { 0x00U };
   uint8_t const    msb { 0xBEU };
   uint8_t const    lsb { 0xEFU };
   MessageBufferUDS msgBuffer( { serviceId, subFunc, msb, lsb, 0x01U, 0x02U, 0x03U } );

   EXPECT_EQ( DIA_FAILED, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationRoutineControl, test_addValidatorAuthenticationRoutineControl )
{
   std::shared_ptr<ValidatorComposite> testValidator { std::make_shared<ValidatorComposite>( "TestValidator" ) };

   ASSERT_NE( nullptr, testValidator );

   bool const serviceIsSupported_Authentication { true };

   EXPECT_EQ( DIA_SUCCESS, ValidatorFactory::addValidatorAuthenticationRoutineControl( testValidator, serviceIsSupported_Authentication ) );

   Validator*                 pValidator { testValidator.get() };
   ValidatorCompositeAdapter* pValidatorAdapter { static_cast<ValidatorCompositeAdapter*>( pValidator ) };

   auto& subValidators { pValidatorAdapter->getSubValidators() };

   ASSERT_EQ( 1U, subValidators.size() );

   auto itSubValidator { subValidators.begin() };

   EXPECT_EQ( ValidatorFactory::sValidatorAuthenticationRoutineControl, ( *itSubValidator )->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationRoutineControl, test_validatorFunction )
{
   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   // Hint: The shared pointer must simply be existing, then the service is supported
   std::shared_ptr<ServiceAccessInfo> dummyServiceAccessInfo { std::make_shared<ServiceAccessInfo>() };

   ASSERT_NE( nullptr, dummyServiceAccessInfo );
   Validator::setAccessInformationServiceLevel( dummyServiceAccessInfo );

   uint8_t const              serviceId { defsUds::DIA_C_U8_UDS_SID_ROUTINE_CONTROL };
   uint8_t const              didLen { 4U };
   std::vector<uint8_t> const sessions {};
   std::vector<UID> const     secLevels {};

   uint8_t const subFunc { 0x00U };
   uint8_t const msb { 0xBEU };
   uint8_t const lsb { 0xEFU };

   std::map<uint16_t, std::pair<uint32_t, uint32_t>> bytesLengthMap( { { 0U, std::make_pair( 3U, 3U ) } } );
   std::shared_ptr<ServiceAccessInfo>                serviceAccessInfo { std::make_shared<ServiceAccessInfo>( serviceId, didLen, sessions, secLevels, bytesLengthMap ) };

   ASSERT_NE( nullptr, serviceAccessInfo );
   Validator::setAccessInformationSubFuncLevel( serviceAccessInfo );

   bool const isPermissionCheckManufacturerOn { false };
   bool const isPermissionCheckSupplierOn { false };
   bool const serviceIsSupported_Authentication { true };
   auto       testObject { ValidatorFactory::getCompositeValidatorRoutineControl( isPermissionCheckManufacturerOn, isPermissionCheckSupplierOn, serviceIsSupported_Authentication ) };

   ASSERT_NE( nullptr, testObject );

   MessageBufferUDS msgBuffer( { serviceId, subFunc, msb, lsb, 0x01U, 0x02U, 0x03U } );

   // validateMessage returns no DIA_SUCCESS but this doesn't matter because in this UT we want only cover the validatorFunction.
   EXPECT_NE( DIA_SUCCESS, testObject->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addValidatorAuthenticationRoutineControl
 */
TEST_F( UTvalidatorAuthenticationRoutineControl, test_addValidatorAuthenticationRoutineControl_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;
   bool const                          serviceIsSupported_Authentication { true };

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorAuthenticationRoutineControl( testValidator, serviceIsSupported_Authentication ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addValidatorAuthenticationRoutineControl
 */
TEST_F( UTvalidatorAuthenticationRoutineControl, test_addValidatorAuthenticationRoutineControl_serviceSupported_false )
{
   auto       testValidator = std::make_shared<ValidatorComposite>( "DummyValidator" );
   bool const serviceIsSupported_Authentication { false };

   EXPECT_EQ( DIA_SUCCESS, ValidatorFactory::addValidatorAuthenticationRoutineControl( testValidator, serviceIsSupported_Authentication ) );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
