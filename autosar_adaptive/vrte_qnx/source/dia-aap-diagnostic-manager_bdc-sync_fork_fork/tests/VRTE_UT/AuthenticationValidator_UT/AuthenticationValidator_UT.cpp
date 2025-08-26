//! @copyright 2023 ETAS GmbH. All rights reserved.

#include "dia/vrteplugin/rbdiag/udsservices/authentication/AuthenticationManagerMock.h"
#include <dia/vrteplugin/rbdiag/udsservices/authentication/AuthenticationValidator.h>
#include "dia_InterfaceManager.h"
#include <vector>
#include <memory>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

namespace authentication = dia::vrteplugin::rbdiag::udsservices::authentication;
using ::testing::Return;
using ::testing::_;

class AuthenticationValidator_UT
   : public ::testing::Test
{
public:
   virtual void SetUp()
   {
      EXPECT_CALL( m_setInterfaceManagerMock, setInterface( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
      EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).Times( 1 ).WillOnce( [this](authentication::IAuthenticationManager** arg0)
      {
         *arg0 = &m_authManagerMock;

         return dia::DIA_SUCCESS;
      } );
      m_authenticationValidator = std::make_unique<authentication::AuthenticationValidator>();
   }

   virtual void TearDown()
   {
      m_authenticationValidator.reset( nullptr );
   }

   dia::ukernel::InterfaceManagerMock<dia::engine::IValidatorAuthentication>  m_setInterfaceManagerMock;
   dia::ukernel::InterfaceManagerMock<authentication::IAuthenticationManager> m_interfaceManagerMock;
   std::unique_ptr<authentication::AuthenticationValidator>                   m_authenticationValidator { nullptr };
   authentication::AuthenticationManagerMock                                  m_authManagerMock;
};

class AuthenticationValidator_Fail_UT
   : public AuthenticationValidator_UT
{
public:
   virtual void SetUp()
   {
      EXPECT_CALL( m_setInterfaceManagerMock, setInterface( _ ) ).Times( 1 ).WillOnce( Return( dia::DIA_FAILED ) );
      EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).Times( 1 ).WillOnce( [this](authentication::IAuthenticationManager** arg0)
      {
         *arg0 = nullptr;

         return dia::DIA_FAILED;
      } );
      m_authenticationValidatorFail = std::make_unique<authentication::AuthenticationValidator>();
   }

   virtual void TearDown()
   {
      m_authenticationValidatorFail.reset( nullptr );
   }

   std::unique_ptr<authentication::AuthenticationValidator> m_authenticationValidatorFail { nullptr };
};

/// Test validateAuthenticationService method can be invoked with instance of AuthenticationValidator.
/// Verify that validateRequest method is getting invoked with expected arguments and API returns the same value returned by validateRequest method.
TEST_F( AuthenticationValidator_UT, test_validateAuthenticationService_check_return_val )
{
   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x10, authentication::AuthenticationLevel::enServiceId ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_EQ( m_authenticationValidator->validateAuthenticationService( 0x747, 0x10 ), dia::DIA_SUCCESS );
   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x10, authentication::AuthenticationLevel::enServiceId ) ).Times( 1 ).WillOnce( Return( dia::DIA_E_AUTHENTICATION_FAILED ) );
   EXPECT_EQ( m_authenticationValidator->validateAuthenticationService( 0x747, 0x10 ), dia::DIA_E_AUTHENTICATION_FAILED );
}

/// Test for validateAuthenticationService method when m_authenticationManager_p is nullptr.
/// verify that the method returns DIA_FAILED.
TEST_F( AuthenticationValidator_Fail_UT, test_validateAuthenticationService_DIA_FAILED )
{
   EXPECT_CALL( m_authManagerMock, validateRequest( _, _, _ ) ).Times( 0 );
   EXPECT_EQ( m_authenticationValidatorFail->validateAuthenticationService( 0x747, 0x10 ), dia::DIA_FAILED );
}

/// Test validateAuthenticationServiceAndSubfunction method can be invoked with instance of AuthenticationValidator.
/// Verify that validateRequest method is getting invoked with expected arguments and API returns the same value returned by validateRequest method.
TEST_F( AuthenticationValidator_UT, test_validateAuthenticationServiceAndSubfunction_check_return_val )
{
   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x1102, authentication::AuthenticationLevel::enServiceInstance ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_EQ( m_authenticationValidator->validateAuthenticationServiceAndSubfunction( 0x747, 0x11, 0x02 ), dia::DIA_SUCCESS );
   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x1102, authentication::AuthenticationLevel::enServiceInstance ) ).Times( 1 ).WillOnce( Return( dia::DIA_E_AUTHENTICATION_FAILED ) );
   EXPECT_EQ( m_authenticationValidator->validateAuthenticationServiceAndSubfunction( 0x747, 0x11, 0x02 ), dia::DIA_E_AUTHENTICATION_FAILED );
}

/// Test for validateAuthenticationServiceAndSubfunction method when m_authenticationManager_p is nullptr.
/// verify that the method returns DIA_FAILED.
TEST_F( AuthenticationValidator_Fail_UT, test_validateAuthenticationServiceAndSubfunction_DIA_FAILED )
{
   EXPECT_CALL( m_authManagerMock, validateRequest( _, _, _ ) ).Times( 0 );
   EXPECT_EQ( m_authenticationValidatorFail->validateAuthenticationServiceAndSubfunction( 0x747, 0x11, 0x02 ), dia::DIA_FAILED );
}

/// Test for validateAuthenticationDataIdentifiers method for single DID.
/// Verify that validateRequest method is getting invoked with expected arguments and API returns the same value returned by validateRequest method.
TEST_F( AuthenticationValidator_UT, test_validateAuthenticationDataIdentifiers_single_DID_check_return_val )
{
   std::vector<uint16_t> didVec { 0xF191 };

   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x22F191, authentication::AuthenticationLevel::enServiceInstance ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_EQ( m_authenticationValidator->validateAuthenticationDataIdentifiers( 0x747, 0x22, didVec ), dia::DIA_SUCCESS );
   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x22F191, authentication::AuthenticationLevel::enServiceInstance ) ).Times( 1 ).WillOnce( Return( dia::DIA_E_AUTHENTICATION_FAILED ) );
   EXPECT_EQ( m_authenticationValidator->validateAuthenticationDataIdentifiers( 0x747, 0x22, didVec ), dia::DIA_E_AUTHENTICATION_FAILED );
}

/// Test for validateAuthenticationDataIdentifiers method when one of the validateRequest fails.
/// Verify that validateRequest method of AuthenticationManager gets invoked with expected arguments.
TEST_F( AuthenticationValidator_UT, test_validateAuthenticationDataIdentifiers_loop_failed )
{
   std::vector<uint16_t> didVec { 0xF191, 0xF192 };

   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x22F191, authentication::AuthenticationLevel::enServiceInstance ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x22F192, authentication::AuthenticationLevel::enServiceInstance ) ).Times( 1 ).WillOnce( Return( dia::DIA_FAILED ) );
   EXPECT_EQ( m_authenticationValidator->validateAuthenticationDataIdentifiers( 0x747, 0x22, didVec ), dia::DIA_FAILED );
   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x22F191, authentication::AuthenticationLevel::enServiceInstance ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x22F192, authentication::AuthenticationLevel::enServiceInstance ) ).Times( 1 ).WillOnce( Return( dia::DIA_E_AUTHENTICATION_FAILED ) );
   EXPECT_EQ( m_authenticationValidator->validateAuthenticationDataIdentifiers( 0x747, 0x22, didVec ), dia::DIA_E_AUTHENTICATION_FAILED );
}

/// Test for validateAuthenticationDataIdentifiers method when m_authenticationManager_p is nullptr.
/// verify that the method returns DIA_FAILED.
TEST_F( AuthenticationValidator_Fail_UT, test_validateAuthenticationDataIdentifiers_DIA_FAILED )
{
   std::vector<uint16_t> didVec { 0xF191, 0xF192 };

   EXPECT_CALL( m_authManagerMock, validateRequest( _, _, _ ) ).Times( 0 );
   EXPECT_EQ( m_authenticationValidatorFail->validateAuthenticationDataIdentifiers( 0x747, 0x22, didVec ), dia::DIA_FAILED );
}

/// Test validateAuthenticationDataIdentifiersDynamicallyDefined method can be invoked with instance of AuthenticationValidator.
/// verify that DIA_FAILED is returned as it is not yet supported.
TEST_F( AuthenticationValidator_UT, test_validateAuthenticationDataIdentifiersDynamicallyDefined_DIA_FAILED )
{
   std::vector<uint16_t> didVec { 0xF191, 0xF192 };

   EXPECT_EQ( m_authenticationValidator->validateAuthenticationDataIdentifiersDynamicallyDefined( 0x747, 0x22, didVec ), dia::DIA_FAILED );
}

/// Test validateAuthenticationRoutineControl method can be invoked with instance of AuthenticationValidator.
/// Verify that validateRequest method is getting invoked with expected arguments and API returns the same value returned by validateRequest method.
TEST_F( AuthenticationValidator_UT, test_validateAuthenticationRoutineControl_check_return_val )
{
   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x3101F00C, authentication::AuthenticationLevel::enServiceInstance ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_EQ( m_authenticationValidator->validateAuthenticationRoutineControl( 0x747, 0x31, 0x01, 0xF00C ), dia::DIA_SUCCESS );
   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x3101F00C, authentication::AuthenticationLevel::enServiceInstance ) ).Times( 1 ).WillOnce( Return( dia::DIA_E_AUTHENTICATION_FAILED ) );
   EXPECT_EQ( m_authenticationValidator->validateAuthenticationRoutineControl( 0x747, 0x31, 0x01, 0xF00C ), dia::DIA_E_AUTHENTICATION_FAILED );
}

/// Test for validateAuthenticationRoutineControl method when m_authenticationManager_p is nullptr.
/// verify that the method returns DIA_FAILED.
TEST_F( AuthenticationValidator_Fail_UT, test_validateAuthenticationRoutineControl_DIA_FAILED )
{
   EXPECT_CALL( m_authManagerMock, validateRequest( _, _, _ ) ).Times( 0 );
   EXPECT_EQ( m_authenticationValidatorFail->validateAuthenticationRoutineControl( 0x747, 0x31, 0x02, 0xF00C ), dia::DIA_FAILED );
}

/// Test validateAuthenticationReadDTC method can be invoked with instance of AuthenticationValidator.
/// Verify that validateRequest method is getting invoked with expected arguments and API returns the same value returned by validateRequest method.
TEST_F( AuthenticationValidator_UT, test_validateAuthenticationReadDTC_check_return_val )
{
   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x19FF, authentication::AuthenticationLevel::enServiceInstance ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_EQ( m_authenticationValidator->validateAuthenticationReadDTC( 0x747, 0xFF ), dia::DIA_SUCCESS );
   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x19FF, authentication::AuthenticationLevel::enServiceInstance ) ).Times( 1 ).WillOnce( Return( dia::DIA_E_AUTHENTICATION_FAILED ) );
   EXPECT_EQ( m_authenticationValidator->validateAuthenticationReadDTC( 0x747, 0xFF ), dia::DIA_E_AUTHENTICATION_FAILED );
}

/// Test for validateAuthenticationReadDTC method when m_authenticationManager_p is nullptr.
/// verify that the method returns DIA_FAILED.
TEST_F( AuthenticationValidator_Fail_UT, test_validateAuthenticationReadDTC_DIA_FAILED )
{
   EXPECT_CALL( m_authManagerMock, validateRequest( _, _, _ ) ).Times( 0 );
   EXPECT_EQ( m_authenticationValidatorFail->validateAuthenticationReadDTC( 0x747, 0xFF ), dia::DIA_FAILED );
}

/// Test validateAuthenticationClearDTC method can be invoked with instance of AuthenticationValidator.
/// Verify that validateRequest method is getting invoked with expected arguments and API returns the same value returned by validateRequest method.
TEST_F( AuthenticationValidator_UT, test_validateAuthenticationClearDTC_check_return_val )
{
   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x14FF, authentication::AuthenticationLevel::enServiceInstance ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   EXPECT_EQ( m_authenticationValidator->validateAuthenticationClearDTC( 0x747, 0xFF ), dia::DIA_SUCCESS );
   EXPECT_CALL( m_authManagerMock, validateRequest( 0x747, 0x14FF, authentication::AuthenticationLevel::enServiceInstance ) ).Times( 1 ).WillOnce( Return( dia::DIA_E_AUTHENTICATION_FAILED ) );
   EXPECT_EQ( m_authenticationValidator->validateAuthenticationClearDTC( 0x747, 0xFF ), dia::DIA_E_AUTHENTICATION_FAILED );
}

/// Test for validateAuthenticationClearDTC method when m_authenticationManager_p is nullptr.
/// verify that the method returns DIA_FAILED.
TEST_F( AuthenticationValidator_Fail_UT, test_validateAuthenticationClearDTC_DIA_FAILED )
{
   EXPECT_CALL( m_authManagerMock, validateRequest( _, _, _ ) ).Times( 0 );
   EXPECT_EQ( m_authenticationValidatorFail->validateAuthenticationClearDTC( 0x747, 0xFF ), dia::DIA_FAILED );
}
