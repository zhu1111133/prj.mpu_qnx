/*!
 * \file
 *
 * \brief     Unit test for ValidatorAuthenticationSubfunction
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <dia_ValidatorFactory.h>
#include <dia_error.h>
#include <dia_MessageBufferUDS.h>
#include <dia_ServiceAccessInfo.h>
#include "dia_InterfaceManager.h"
#include <interfaces/dia_IMockIValidatorAuthentication.h>
#include "adapters/dia_ValidatorCompositeAdapter.h"

using namespace ::testing;

namespace dia {

namespace engine {

class UTvalidatorAuthenticationSubfunction
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
      Validator::resetCollectedInformation();
      Validator::resetOnValidationResultCallbackFunction();
      m_testObject = ValidatorFactory::getValidatorAuthenticationSubfunction();
      ASSERT_NE( nullptr, m_testObject );
   }

   void TearDown() override
   {
   }

   std::shared_ptr<Validator> m_testObject;
};

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationSubfunction, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorAuthenticationSubfunction, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationSubfunction, test_Success )
{
   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   uint16_t const testerSourceAddress { 0U };
   auto const     serviceId { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL };
   auto const     subFunc { 0x01U };

   EXPECT_CALL( *spIMockIValidatorAuthentication, validateAuthenticationServiceAndSubfunction( testerSourceAddress, serviceId, subFunc ) ).WillOnce( Return( DIA_SUCCESS ) );

   MessageBufferUDS msgBuffer( { serviceId, subFunc } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationSubfunction, test_Failed )
{
   auto const serviceId { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL };
   auto const subFunc { 0x01U };

   MessageBufferUDS msgBuffer( { serviceId, subFunc } );

   EXPECT_EQ( DIA_FAILED, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationSubfunction, test_addCompositeValidatorAuthenticationSubfunction )
{
   std::shared_ptr<ValidatorComposite> testValidator { std::make_shared<ValidatorComposite>( "TestValidator" ) };

   ASSERT_NE( nullptr, testValidator );
   bool const serviceIsSupported_Authentication { true };

   ValidatorFactory::addCompositeValidatorAuthenticationSubfunction( testValidator, serviceIsSupported_Authentication );

   Validator*                 pValidator { testValidator.get() };
   ValidatorCompositeAdapter* pValidatorAdapter { static_cast<ValidatorCompositeAdapter*>( pValidator ) };

   auto& subValidators { pValidatorAdapter->getSubValidators() };

   ASSERT_EQ( 1U, subValidators.size() );

   std::shared_ptr<Validator> spFirstElement { *subValidators.begin() };
   Validator*                 pFirstSubValidator { spFirstElement.get() };
   ValidatorCompositeAdapter* pFirstSubValidatorAdapter { static_cast<ValidatorCompositeAdapter*>( pFirstSubValidator ) };

   auto& subSubValidators { pFirstSubValidatorAdapter->getSubValidators() };

   ASSERT_EQ( 3U, subSubValidators.size() );
   auto itSubSubValidator { subSubValidators.begin() };

   EXPECT_EQ( ValidatorFactory::sValidatorAuthenticationSubfunction, ( *itSubSubValidator )->getName() );
   ++itSubSubValidator;
   EXPECT_EQ( ValidatorFactory::sCompositeValidatorAuthenticationReadDTC, ( *itSubSubValidator )->getName() );
   ++itSubSubValidator;
   EXPECT_EQ( ValidatorFactory::sCompositeValidatorAuthenticationClearDTC, ( *itSubSubValidator )->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationSubfunction, test_addCompositeValidatorAuthenticationSubfunction_validatorFunction_ReadDTC )
{
   std::shared_ptr<ValidatorComposite> testValidator { std::make_shared<ValidatorComposite>( "TestValidator" ) };

   ASSERT_NE( nullptr, testValidator );
   bool const serviceIsSupported_Authentication { true };

   ValidatorFactory::addCompositeValidatorAuthenticationSubfunction( testValidator, serviceIsSupported_Authentication );

   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   uint16_t const testerSourceAddress { 0U };
   uint8_t const  serviceId { defsUds::DIA_C_U8_UDS_SID_READ_DTC_INFO };
   uint8_t const  subFunc { defsUds::UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK };
   uint8_t const  dtcStatusMask { 0xFFU };
   uint8_t const  memSelection { 0x55U };

   EXPECT_CALL( *spIMockIValidatorAuthentication, validateAuthenticationReadDTC( testerSourceAddress, memSelection ) ).WillOnce( Return( DIA_SUCCESS ) );

   MessageBufferUDS msgBuffer( { serviceId, subFunc, dtcStatusMask, memSelection } );

   EXPECT_EQ( DIA_SUCCESS, testValidator->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addValidatorAuthenticationSubfunction
 */
TEST_F( UTvalidatorAuthenticationSubfunction, test_addValidatorAuthenticationSubfunction_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;
   bool const                          serviceIsSupported_Authentication { true };

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorAuthenticationSubfunction( testValidator, serviceIsSupported_Authentication ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in CompositeValidatorAuthenticationSubfunction
 */
TEST_F( UTvalidatorAuthenticationSubfunction, test_CompositeValidatorAuthenticationSubfunction_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;
   bool const                          serviceIsSupported_Authentication { true };

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addCompositeValidatorAuthenticationSubfunction( testValidator, serviceIsSupported_Authentication ) );
}

} // namespace engine

} // namespace dia
