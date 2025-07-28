/*!
 * \file
 *
 * \brief     Unit test for ValidatorAuthenticationService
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

using namespace ::testing;

namespace dia {

namespace engine {

class UTvalidatorAuthenticationService
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
      Validator::resetCollectedInformation();
      Validator::resetOnValidationResultCallbackFunction();
      m_testObject = ValidatorFactory::getValidatorAuthenticationService();
      ASSERT_NE( nullptr, m_testObject );
   }

   void TearDown() override
   {
   }

   std::shared_ptr<Validator> m_testObject;
};

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationService, test_Name )
{
   EXPECT_EQ( ValidatorFactory::sValidatorAuthenticationService, m_testObject->getName() );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationService, test_Success )
{
   //! simulates the supplier of IValidatorAuthentication
   std::shared_ptr<IMockIValidatorAuthentication> spIMockIValidatorAuthentication { std::make_shared<IMockIValidatorAuthentication>() };

   ASSERT_NE( nullptr, spIMockIValidatorAuthentication );
   ASSERT_EQ( DIA_SUCCESS, ukernel::setInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );

   uint16_t const testerSourceAddress { 0U };
   auto const     serviceId { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL };

   EXPECT_CALL( *spIMockIValidatorAuthentication, validateAuthenticationService( testerSourceAddress, serviceId ) ).WillOnce( Return( DIA_SUCCESS ) );

   MessageBufferUDS msgBuffer( { serviceId, 0x01U } );

   EXPECT_EQ( DIA_SUCCESS, m_testObject->validateMessage( msgBuffer ) );

   ASSERT_EQ( DIA_SUCCESS, ukernel::unsetInterface<IValidatorAuthentication>( spIMockIValidatorAuthentication.get() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTvalidatorAuthenticationService, test_Failed )
{
   auto const serviceId { defsUds::DIA_C_U8_UDS_SID_SESSION_CONTROL };

   MessageBufferUDS msgBuffer( { serviceId, 0x01U } );

   EXPECT_EQ( DIA_FAILED, m_testObject->validateMessage( msgBuffer ) );
}

//-----------------------------------------------------------------------------

/*
 * Test is only for coverage of error branch in addValidatorAuthenticationService
 */
TEST_F( UTvalidatorAuthenticationService, test_addValidatorAuthenticationService_validator_nullptr )
{
   std::shared_ptr<ValidatorComposite> testValidator;
   bool const                          serviceIsSupported_Authentication { true };

   EXPECT_EQ( DIA_E_INVALID_POINTER, ValidatorFactory::addValidatorAuthenticationService( testValidator, serviceIsSupported_Authentication ) );
}

//-----------------------------------------------------------------------------

} // namespace engine

} // namespace dia
