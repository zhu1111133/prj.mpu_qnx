//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <AuthenticationStateListenerMock.h>
#include <ClientAuthenticationStateMock.h>
#include <dia/vrteplugin/rbdiag/udsservices/authentication/AuthenticationManager.h>
#include <dia/vrteplugin/rbdiag/udsservices/authentication/AuthenticationTypes.h>

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>
#include <vector>

namespace authentication = dia::vrteplugin::rbdiag::udsservices::authentication;
using ::testing::Return;
using ::testing::_;
using ::testing::Test;

static std::unique_ptr<ClientAuthenticationStateMock> s_clientAuthenticationMock { nullptr };

std::unique_ptr<dia::vrteplugin::rbdiag::udsservices::authentication::IClientAuthenticationState> dia::vrteplugin::rbdiag::udsservices::authentication::IClientAuthenticationState::create( uint16_t /*f_clientAddress */, uint32_t )
{
   // return std::make_unique<ClientAuthenticationStateMock>( f_clientAddress );
   return std::move( s_clientAuthenticationMock );
}

class AuthenticationManager_UT
   : public ::testing::Test
{
public:
   virtual void SetUp()
   {
      // ------------------------------------------------------
      // | Role       | BitPosition | isDefault | encodedRole |
      // |------------|-------------|-----------|-------------|
      // | Developer  | 7           | false     | 0x80        |
      // | AfterSales | 5           | false     | 0x20        |
      // ------------------------------------------------------

      // Configure authentication roles
      EXPECT_CALL( m_authenticationRoleDeveloper, name() ).WillRepeatedly( Return( &m_roleDeveloperName ) );
      EXPECT_CALL( m_authenticationRoleDeveloper, bitPosition() ).WillRepeatedly( Return( 7 ) );
      EXPECT_CALL( m_authenticationRoleDeveloper, isDefault() ).WillRepeatedly( Return( false ) );

      EXPECT_CALL( m_authenticationRoleAfterSales, name() ).WillRepeatedly( Return( &m_roleAfterSalesName ) );
      EXPECT_CALL( m_authenticationRoleAfterSales, bitPosition() ).WillRepeatedly( Return( 5 ) );
      EXPECT_CALL( m_authenticationRoleAfterSales, isDefault() ).WillRepeatedly( Return( true ) );

      m_authenticationRoles.push_back( &m_authenticationRoleDeveloper );
      m_authenticationRoles.push_back( &m_authenticationRoleAfterSales );

      EXPECT_CALL( m_diaVrtepluginRbdiagUdsservice, authenticationRoles() ).Times( 1 ).WillOnce( Return( &m_authenticationRoles ) );

      // ------------------------
      // | SID | Required Roles |
      // ------------------------
      // | 0x22 | 0x80          |
      // | 0x28 | 0x20          |
      // | 0x2E | 0x40          |
      // ------------------------

      // Configure required roles at service id level
      EXPECT_CALL( m_requiredAuthenticationRolesForServiceId0x22, serviceId() ).WillOnce( Return( 0x22 ) );
      EXPECT_CALL( m_requiredAuthenticationRolesForServiceId0x22, requiredRoles() ).WillOnce( Return( 0x80 ) );
      EXPECT_CALL( m_requiredAuthenticationRolesForServiceId0x28, serviceId() ).WillOnce( Return( 0x28 ) );
      EXPECT_CALL( m_requiredAuthenticationRolesForServiceId0x28, requiredRoles() ).WillOnce( Return( 0x20 ) );
      EXPECT_CALL( m_requiredAuthenticationRolesForServiceId0x2E, serviceId() ).WillOnce( Return( 0x2E ) );
      EXPECT_CALL( m_requiredAuthenticationRolesForServiceId0x2E, requiredRoles() ).WillOnce( Return( 0x40 ) );

      m_requiredAuthenticationRolesForServiceIds.push_back( &m_requiredAuthenticationRolesForServiceId0x22 );
      m_requiredAuthenticationRolesForServiceIds.push_back( &m_requiredAuthenticationRolesForServiceId0x28 );
      m_requiredAuthenticationRolesForServiceIds.push_back( &m_requiredAuthenticationRolesForServiceId0x2E );

      EXPECT_CALL( m_diaVrtepluginRbdiagUdsservice, requiredAuthenticationRolesForServiceIds() ).Times( 1 ).WillOnce( Return( &m_requiredAuthenticationRolesForServiceIds ) );

      // ---------------------------------------------
      // | Service with subfunction | Required Roles |
      // | (Service Instance)       |                |
      // ---------------------------------------------
      // | 0x22 1234                | 0x80           |
      // | 0x2E 1234                | 0x40           |
      // | 0x31 01 1234             | 0x20           |
      // ---------------------------------------------

      // Configure required roles at service instance level
      EXPECT_CALL( m_requiredAuthenticationRolesForServiceInstance1, serviceInstanceId() ).WillOnce( Return( 0x221234 ) );
      EXPECT_CALL( m_requiredAuthenticationRolesForServiceInstance1, requiredRoles() ).WillOnce( Return( 0x80 ) );
      EXPECT_CALL( m_requiredAuthenticationRolesForServiceInstance2, serviceInstanceId() ).WillOnce( Return( 0x2E1234 ) );
      EXPECT_CALL( m_requiredAuthenticationRolesForServiceInstance2, requiredRoles() ).WillOnce( Return( 0x40 ) );
      EXPECT_CALL( m_requiredAuthenticationRolesForServiceInstance3, serviceInstanceId() ).WillOnce( Return( 0x31011234 ) );
      EXPECT_CALL( m_requiredAuthenticationRolesForServiceInstance3, requiredRoles() ).WillOnce( Return( 0x20 ) );

      m_requiredAuthenticationRolesForServiceInstances.push_back( &m_requiredAuthenticationRolesForServiceInstance1 );
      m_requiredAuthenticationRolesForServiceInstances.push_back( &m_requiredAuthenticationRolesForServiceInstance2 );
      m_requiredAuthenticationRolesForServiceInstances.push_back( &m_requiredAuthenticationRolesForServiceInstance3 );

      EXPECT_CALL( m_diaVrtepluginRbdiagUdsservice, requiredAuthenticationRolesForServiceInstances() ).Times( 1 ).WillOnce( Return( &m_requiredAuthenticationRolesForServiceInstances ) );

      // Configure authentication timeout
      EXPECT_CALL( m_authenticationTimeout, authenticationTimeoutInMs() ).WillOnce( Return( 5000 ) );
      m_authenticationTimeoutVec.push_back( &m_authenticationTimeout );

      EXPECT_CALL( m_diaVrtepluginRbdiagUdsservice, authenticationTimeoutInMs() ).Times( 1 ).WillOnce( Return( &m_authenticationTimeoutVec ) );
   }

   virtual void TearDown()
   {
      dia::ukernel::ConfigurationManager::ConfigurationManager::deleteInstance();
   }

   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices m_diaVrtepluginRbdiagUdsservice;

   ARADIAGDFlatBuffer::AuthenticationRole                                          m_authenticationRoleDeveloper;
   ARADIAGDFlatBuffer::AuthenticationRole                                          m_authenticationRoleAfterSales;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::AuthenticationRole*> m_authenticationRoles;

   ARADIAGDFlatBuffer::RequiredAuthenticationRolesForServiceId                                          m_requiredAuthenticationRolesForServiceId0x22;
   ARADIAGDFlatBuffer::RequiredAuthenticationRolesForServiceId                                          m_requiredAuthenticationRolesForServiceId0x28;
   ARADIAGDFlatBuffer::RequiredAuthenticationRolesForServiceId                                          m_requiredAuthenticationRolesForServiceId0x2E;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::RequiredAuthenticationRolesForServiceId*> m_requiredAuthenticationRolesForServiceIds;

   ARADIAGDFlatBuffer::RequiredAuthenticationRolesForServiceInstance                                          m_requiredAuthenticationRolesForServiceInstance1;
   ARADIAGDFlatBuffer::RequiredAuthenticationRolesForServiceInstance                                          m_requiredAuthenticationRolesForServiceInstance2;
   ARADIAGDFlatBuffer::RequiredAuthenticationRolesForServiceInstance                                          m_requiredAuthenticationRolesForServiceInstance3;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::RequiredAuthenticationRolesForServiceInstance*> m_requiredAuthenticationRolesForServiceInstances;

   ARADIAGDFlatBuffer::AuthenticationTimeout                                          m_authenticationTimeout;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::AuthenticationTimeout*> m_authenticationTimeoutVec;

   ARADIAGDFlatBuffer::flatbuffer::String m_roleDeveloperName { "Developer" };
   ARADIAGDFlatBuffer::flatbuffer::String m_roleAfterSalesName { "AfterSales" };
};

/// @brief Test fixture for validateRequest for services configured with authentication roles.
class AuthenticationManager_UT_ValidateRequest_ServiceConfiguredForAuthentication
   : public AuthenticationManager_UT,
     public ::testing::WithParamInterface<std::tuple<uint32_t, uint64_t, authentication::AuthenticationLevel, uint32_t>>
{
};

/// @brief Test fixture for validateRequest for services not configured with authentication roles.
class AuthenticationManager_UT_ValidateRequest_ServiceNotConfiguredWithAuthenticationRoles
   : public AuthenticationManager_UT,
     public ::testing::WithParamInterface<std::tuple<uint32_t, authentication::AuthenticationLevel>>
{
};

TEST_F( AuthenticationManager_UT, initial )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );
}


TEST_F( AuthenticationManager_UT, validateRequest_defaultRoles )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x221234, authentication::AuthenticationLevel::enServiceInstance ), dia::DIA_E_AUTHENTICATION_FAILED );
}


TEST_F( AuthenticationManager_UT, authenticateClient )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x747, 5000U );
   EXPECT_CALL( *s_clientAuthenticationMock, setRolesAndAuthenticate( 0x80 ) );

   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, ara::core::Vector<ara::core::String> { "Developer" } ), dia::DIA_SUCCESS );
}

TEST_F( AuthenticationManager_UT, authenticateClient_invalidRole )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x747, 5000U );

   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, ara::core::Vector<ara::core::String> { "Developer_xxxx" } ), dia::DIA_FAILED );
}

TEST_F( AuthenticationManager_UT, authenticateClientWithMultipleRoles )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x747, 5000U );
   EXPECT_CALL( *s_clientAuthenticationMock, setRolesAndAuthenticate( 0xA0 ) ); // 0x80 | 0x20

   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, ara::core::Vector<ara::core::String> { "Developer", "AfterSales" } ), dia::DIA_SUCCESS );
}

TEST_F( AuthenticationManager_UT, reAuthenticateClient )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x747, 5000U );
   EXPECT_CALL( *s_clientAuthenticationMock, setRolesAndAuthenticate( 0x80 ) ).Times( 2 );

   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, ara::core::Vector<ara::core::String> { "Developer" } ), dia::DIA_SUCCESS );
   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, ara::core::Vector<ara::core::String> { "Developer" } ), dia::DIA_SUCCESS );
}


TEST_F( AuthenticationManager_UT, validateRequest_authenticatedClient_requiredRolesAvailable )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x747, 5000U );
   EXPECT_CALL( *s_clientAuthenticationMock, setRolesAndAuthenticate( 0x80 ) );

   EXPECT_CALL( *s_clientAuthenticationMock, hasRole( 0x80 ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, ara::core::Vector<ara::core::String> { "Developer" } ), dia::DIA_SUCCESS );

   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x22, authentication::AuthenticationLevel::enServiceId ), dia::DIA_SUCCESS );
   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x221234, authentication::AuthenticationLevel::enServiceInstance ), dia::DIA_SUCCESS );
}

TEST_F( AuthenticationManager_UT, validateRequest_authenticatedClient_serviceAllowedViaDefaultRole )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x747, 5000U );
   EXPECT_CALL( *s_clientAuthenticationMock, setRolesAndAuthenticate( 0x80 ) );

   EXPECT_CALL( *s_clientAuthenticationMock, hasRole( _ ) ).Times( 0 );

   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, ara::core::Vector<ara::core::String> { "Developer" } ), dia::DIA_SUCCESS );

   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x28, authentication::AuthenticationLevel::enServiceId ), dia::DIA_SUCCESS );
   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x31011234, authentication::AuthenticationLevel::enServiceInstance ), dia::DIA_SUCCESS );
}

TEST_F( AuthenticationManager_UT, validateRequest_deauthenticatedClient_serviceAllowedViaDefaultRole )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x747, 5000U );

   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x28, authentication::AuthenticationLevel::enServiceId ), dia::DIA_SUCCESS );
   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x31011234, authentication::AuthenticationLevel::enServiceInstance ), dia::DIA_SUCCESS );
}

TEST_F( AuthenticationManager_UT, validateRequest_serviceNotConfiguredWithAuthRoles )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x747, 5000U );
   EXPECT_CALL( *s_clientAuthenticationMock, setRolesAndAuthenticate( 0x80 ) );

   EXPECT_CALL( *s_clientAuthenticationMock, hasRole( _ ) ).Times( 0 );

   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, ara::core::Vector<ara::core::String> { "Developer" } ), dia::DIA_SUCCESS );

   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x38, authentication::AuthenticationLevel::enServiceId ), dia::DIA_SUCCESS );
   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x31023663, authentication::AuthenticationLevel::enServiceInstance ), dia::DIA_SUCCESS );
}

TEST_F( AuthenticationManager_UT, validateRequest_authenticatedClient_requiredRoleNotAvailable )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x747, 5000U );
   EXPECT_CALL( *s_clientAuthenticationMock, setRolesAndAuthenticate( 0x80 ) );
   EXPECT_CALL( *s_clientAuthenticationMock, hasRole( 0x40 ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_FAILED ) );
   EXPECT_CALL( *s_clientAuthenticationMock, isRequestSupportedInDynamicList( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_FAILED ) );

   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, ara::core::Vector<ara::core::String> { "Developer" } ), dia::DIA_SUCCESS );

   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x2E, authentication::AuthenticationLevel::enServiceId ), dia::DIA_E_AUTHENTICATION_FAILED );
   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x2E1234, authentication::AuthenticationLevel::enServiceInstance ), dia::DIA_E_AUTHENTICATION_FAILED );
}

TEST_F( AuthenticationManager_UT, validateRequest_authenticatedClient_roleNotAvailable_serviceAvailableInDynamicAccessList )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x747, 5000U );
   EXPECT_CALL( *s_clientAuthenticationMock, setRolesAndAuthenticate( 0x80 ) );
   EXPECT_CALL( *s_clientAuthenticationMock, hasRole( 0x40 ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_FAILED ) );
   EXPECT_CALL( *s_clientAuthenticationMock, isRequestSupportedInDynamicList( _ ) ).Times( 2 ).WillRepeatedly( Return( dia::DIA_SUCCESS ) );

   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, ara::core::Vector<ara::core::String> { "Developer" } ), dia::DIA_SUCCESS );

   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x2E, authentication::AuthenticationLevel::enServiceId ), dia::DIA_SUCCESS );
   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x2E1234, authentication::AuthenticationLevel::enServiceInstance ), dia::DIA_SUCCESS );
}

TEST_F( AuthenticationManager_UT, validateRequest_incorrectRequestType )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x767, 5000U );

   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x11, static_cast<authentication::AuthenticationLevel>( 0x03 ) ), dia::DIA_FAILED );
}

TEST_F( AuthenticationManager_UT, deauthenticate_authenticatedClient )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x767, 5000U );
   EXPECT_CALL( *s_clientAuthenticationMock, setRolesAndAuthenticate( 0x80 ) );
   EXPECT_CALL( *s_clientAuthenticationMock, executeDeauthentication() ).Times( 1 );

   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, ara::core::Vector<ara::core::String> { "Developer" } ), dia::DIA_SUCCESS );
   authenticationManager.deauthenticate( 0x767 );
}

TEST_F( AuthenticationManager_UT, deauthenticate_clientNotAuthenticated )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x747, 5000U );
   EXPECT_CALL( *s_clientAuthenticationMock, executeDeauthentication() ).Times( 0 );

   authenticationManager.deauthenticate( 0x747 );
}

TEST_F( AuthenticationManager_UT, getState_clientAuthenticated )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x747, 5000U );
   EXPECT_CALL( *s_clientAuthenticationMock, setRolesAndAuthenticate( 0x80 ) );
   EXPECT_CALL( *s_clientAuthenticationMock, getState() ).WillOnce( Return( authentication::DiagnosticAuthState::kAuthenticated ) );

   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, ara::core::Vector<ara::core::String> { "Developer" } ), dia::DIA_SUCCESS );
   authentication::DiagnosticAuthState state;

   authenticationManager.getState( 0x767, state );
   EXPECT_EQ( state, authentication::DiagnosticAuthState::kAuthenticated );
}

TEST_F( AuthenticationManager_UT, getState_clientNotAuthenticated )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );
   authentication::DiagnosticAuthState   state;

   authenticationManager.getState( 0x767, state );
   EXPECT_EQ( state, authentication::DiagnosticAuthState::kDeAuthenticated );
}

TEST_F( AuthenticationManager_UT, registerAndNotifyListener )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );
   AuthenticationStateListenerMock       authenticationStateListenerMock;

   EXPECT_CALL( authenticationStateListenerMock, onAuthenticationStateChange( 0x747, authentication::DiagnosticAuthState::kAuthenticated ) ).Times( 1 );

   authenticationManager.registerAuthenticationStateListener( &authenticationStateListenerMock );
   authenticationManager.notifyState( 0x747, authentication::DiagnosticAuthState::kAuthenticated );
}

TEST_F( AuthenticationManager_UT, registerAndNotifyListener_listenerIsNullptr )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );
   AuthenticationStateListenerMock       authenticationStateListenerMock;

   EXPECT_CALL( authenticationStateListenerMock, onAuthenticationStateChange( 0x747, authentication::DiagnosticAuthState::kAuthenticated ) ).Times( 0 );

   authenticationManager.registerAuthenticationStateListener( nullptr );
   authenticationManager.notifyState( 0x747, authentication::DiagnosticAuthState::kAuthenticated );
}

TEST_F( AuthenticationManager_UT, unregisterListener )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   authenticationManager.unregisterAuthenticationStateListener();
}

/// Test Method:
/// test_interface
/// Test revoke functionality in case of overriding default roles is not done.
/// Verify that the call is discarded as defaults roles for the clients are not yet overriden.
TEST_F( AuthenticationManager_UT, revoke_without_override )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );
   authentication::DiagnosticAuthState   state;

   authenticationManager.getState( 0x767, state );
   EXPECT_EQ( state, authentication::DiagnosticAuthState::kDeAuthenticated );
   authenticationManager.revoke( 0x767 );
}

/// Test Method:
/// test_interface
/// Test functionality of revoke after overriding default roles.
/// Verify that the calls are forwarded to clientAuthentication class.
TEST_F( AuthenticationManager_UT, revoke_with_override )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x767, 5000U );
   EXPECT_CALL( *s_clientAuthenticationMock, setRolesAndAuthenticate( 0x80 ) );
   EXPECT_CALL( *s_clientAuthenticationMock, executeDeauthentication() ).Times( 1 );
   EXPECT_CALL( *s_clientAuthenticationMock, revokeOverriddenDefaultRoles() ).Times( 1 );

   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, ara::core::Vector<ara::core::String> { "Developer" } ), dia::DIA_SUCCESS );

   authenticationManager.revoke( 0x767 );
}

/// Test Method:
/// test_interface
/// Test refresh functionality in case of client is not authenticated.
/// Verify that the call is discarded as either defaults roles for the clients are not yet overriden or client is not authenticated.
TEST_F( AuthenticationManager_UT, refresh_without_authentication )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );
   authentication::DiagnosticAuthState   state;

   authenticationManager.getState( 0x767, state );
   EXPECT_EQ( state, authentication::DiagnosticAuthState::kDeAuthenticated );
   authenticationManager.refresh( 0x767 );
}

/// Test Method:
/// test_interface
/// Test functionality of refresh.
/// Verify that the call is forwarded to clientAuthentication class.
TEST_F( AuthenticationManager_UT, refresh_success )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x767, 5000U );
   EXPECT_CALL( *s_clientAuthenticationMock, setRolesAndAuthenticate( 0x80 ) );
   EXPECT_CALL( *s_clientAuthenticationMock, refreshTimer() ).Times( 1 );

   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, ara::core::Vector<ara::core::String> { "Developer" } ), dia::DIA_SUCCESS );

   authenticationManager.refresh( 0x767 );
}

/// Test Method:
/// test_boundary
/// Test assignOverrideDefaultRolesToClient when timeout is out of range.
/// Verify failure.
TEST_F( AuthenticationManager_UT, assignOverrideDefaultRolesToClient_timeout_out_of_range )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );
   ara::core::Vector<ara::core::String>  roles { "Developer" };

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x767, 5000U );

   EXPECT_CALL( *s_clientAuthenticationMock, overrideDefaultRoles( 128U, 5000U ) ).Times( 0 );
   ASSERT_EQ( dia::DIA_FAILED, authenticationManager.assignOverrideDefaultRolesToClient( 0x767, roles, 0xFFFFFFFFF ) );
   ASSERT_EQ( dia::DIA_FAILED, authenticationManager.assignOverrideDefaultRolesToClient( 0x767, roles, -1 ) );
   ASSERT_EQ( dia::DIA_FAILED, authenticationManager.assignOverrideDefaultRolesToClient( 0x767, roles, 0 ) );
}

/// Test Method:
/// test_interface, test_equi_class
/// Test assignOverrideDefaultRolesToClient when the role to be overriden is not a configured role.
/// Verify failure.
TEST_F( AuthenticationManager_UT, assignOverrideDefaultRolesToClient_role_invalid )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x767, 5000U );
   ara::core::Vector<ara::core::String> roles { "Developer_xxxx" };

   EXPECT_CALL( *s_clientAuthenticationMock, overrideDefaultRoles( 128U, 5000U ) ).Times( 0 );
   ASSERT_EQ( dia::DIA_FAILED, authenticationManager.assignOverrideDefaultRolesToClient( 0x767, roles, 5000 ) );
}

/// Test Method:
/// test_interface, test_equi_class
/// Test assignOverrideDefaultRolesToClient for the successful execution.
/// Verify Successful execution.
TEST_F( AuthenticationManager_UT, assignOverrideDefaultRolesToClient_multipleCalls )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x767, 5000U );
   ara::core::Vector<ara::core::String> roles { "Developer" };

   EXPECT_CALL( *s_clientAuthenticationMock, overrideDefaultRoles( 128U, 5000U ) ).Times( 2 );
   ASSERT_EQ( dia::DIA_SUCCESS, authenticationManager.assignOverrideDefaultRolesToClient( 0x767, roles, 5000 ) );
   ASSERT_EQ( dia::DIA_SUCCESS, authenticationManager.assignOverrideDefaultRolesToClient( 0x767, roles, 5000 ) );
}

/// Test Method:
/// test_interface, test_equi_class
/// Test assignOverrideDefaultRolesToClient for the successful execution.
/// Verify Successful execution.
TEST_F( AuthenticationManager_UT, assignOverrideDefaultRolesToClient_success )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x767, 5000U );
   ara::core::Vector<ara::core::String> roles { "Developer" };

   EXPECT_CALL( *s_clientAuthenticationMock, overrideDefaultRoles( 128U, 5000U ) );
   ASSERT_EQ( dia::DIA_SUCCESS, authenticationManager.assignOverrideDefaultRolesToClient( 0x767, roles, 5000 ) );
}

/// Test Method:
/// test_interface, test_equi_class
/// Test assignDynamicAccessListToClient for the successful execution.
/// Verify successful execution.
TEST_F( AuthenticationManager_UT, assignDynamicAccessListToClient )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   dia::vrteplugin::rbdiag::udsservices::authentication::DynamicAccessListType                    accessList { { 0x31, 0x01, 0xF1, 0x22 }, { dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch, dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch, dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch, dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch } };
   ara::core::Vector<dia::vrteplugin::rbdiag::udsservices::authentication::DynamicAccessListType> accessListVec;

   accessListVec.push_back( accessList );
   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x767, 5000U );
   ClientAuthenticationStateMock* clientHandlerMock_p = s_clientAuthenticationMock.get(); // we need to copy because the mock create method moves s_clientAuthenticationMock

   // make sure client is authenticated before assigning dynamic access list
   EXPECT_CALL( *s_clientAuthenticationMock, setRolesAndAuthenticate( 0x80 ) );
   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, ara::core::Vector<ara::core::String> { "Developer" } ), dia::DIA_SUCCESS );

   EXPECT_CALL( *clientHandlerMock_p, getState() ).WillOnce( Return( authentication::DiagnosticAuthState::kAuthenticated ) );
   EXPECT_CALL( *clientHandlerMock_p, assignDynamicAccessList( _ ) ).Times( 1 ).WillOnce( ::testing::Invoke( [](std::vector<dia::vrteplugin::rbdiag::udsservices::authentication::DynamicAccessListType>&& f_dynamicAccessList)
   {
      EXPECT_EQ( f_dynamicAccessList.size(), 1 );
      EXPECT_THAT( f_dynamicAccessList[0].bytePattern, ::testing::ElementsAre( 0x31, 0x01, 0xF1, 0x22 ) );
      EXPECT_THAT( f_dynamicAccessList[0].byteMatchOperationPattern, ::testing::ElementsAre( dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch, dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch, dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch, dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch ) );
   } ) );
   EXPECT_EQ( dia::DIA_SUCCESS, authenticationManager.assignDynamicAccessListToClient( 0x767, std::move( accessListVec ) ) );
}

/// Test Method:
/// test_interface, test_equi_class
/// Test assignDynamicAccessListToClient when client is available in m_clients but is not authenticated.
/// Verify failure.
TEST_F( AuthenticationManager_UT, assignDynamicAccessListToClient_getState_DeAuthenticated_Error )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   dia::vrteplugin::rbdiag::udsservices::authentication::DynamicAccessListType                    accessList { { 0x31, 0x01, 0xF1, 0x22 }, { dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch, dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch, dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch, dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch } };
   ara::core::Vector<dia::vrteplugin::rbdiag::udsservices::authentication::DynamicAccessListType> accessListVec;

   accessListVec.push_back( accessList );
   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x767, 5000U );
   ClientAuthenticationStateMock* clientHandlerMock_p = s_clientAuthenticationMock.get();

   ara::core::Vector<ara::core::String> roles { "Developer" };

   EXPECT_CALL( *s_clientAuthenticationMock, overrideDefaultRoles( 128U, 5000U ) ).Times( 1 );
   ASSERT_EQ( dia::DIA_SUCCESS, authenticationManager.assignOverrideDefaultRolesToClient( 0x767, roles, 5000 ) );

   EXPECT_CALL( *clientHandlerMock_p, getState() ).WillOnce( Return( authentication::DiagnosticAuthState::kDeAuthenticated ) );
   EXPECT_CALL( *clientHandlerMock_p, assignDynamicAccessList( _ ) ).Times( 0 );
   ASSERT_EQ( dia::DIA_FAILED, authenticationManager.assignDynamicAccessListToClient( 0x767, std::move( accessListVec ) ) );
}

/// Test Method:
/// test_interface, test_equi_class
/// Test assignDynamicAccessListToClient when client is not authenticated.
/// Verify failure.
TEST_F( AuthenticationManager_UT, assignDynamicAccessListToClient_Error )
{
   authentication::AuthenticationManager authenticationManager( m_diaVrtepluginRbdiagUdsservice );

   dia::vrteplugin::rbdiag::udsservices::authentication::DynamicAccessListType                    accessList { { 0x31, 0x01, 0xF1, 0x22 }, { dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch, dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch, dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch, dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType::enMatch } };
   ara::core::Vector<dia::vrteplugin::rbdiag::udsservices::authentication::DynamicAccessListType> accessListVec;

   accessListVec.push_back( accessList );
   s_clientAuthenticationMock = std::make_unique<ClientAuthenticationStateMock>( 0x767, 5000U );
   EXPECT_CALL( *s_clientAuthenticationMock, assignDynamicAccessList( _ ) ).Times( 0 );
   ASSERT_EQ( dia::DIA_FAILED, authenticationManager.assignDynamicAccessListToClient( 0x767, std::move( accessListVec ) ) );
}

/// Test AuthenticationManager with no configuration
/// Verify that an authetication check always succeeds and that a client cannot be authenticated.
TEST( AuthenticationManager_noConfig, noConfigurationProvided )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices diaVrtepluginRbdiagUdsservice;

   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, authenticationRoles() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, requiredAuthenticationRolesForServiceIds() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, requiredAuthenticationRolesForServiceInstances() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, authenticationTimeoutInMs() ).Times( 1 ).WillOnce( Return( nullptr ) );

   authentication::AuthenticationManager authenticationManager( diaVrtepluginRbdiagUdsservice );

   // If no config is provided, the authentication check always succeeds. A client cannot be authenticated as roles are not configured.
   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x22, authentication::AuthenticationLevel::enServiceId ), dia::DIA_SUCCESS );
   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x221234, authentication::AuthenticationLevel::enServiceInstance ), dia::DIA_SUCCESS );
   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, { "Developer" } ), dia::DIA_FAILED );
}

/// Test AuthenticationManager with invalid role name
/// Verify that an authetication check always succeeds and that a client cannot be authenticated.
TEST( AuthenticationManager_invalidAuthRole, invalidAuthenticationRoleName )
{
   ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices                              diaVrtepluginRbdiagUdsservice;
   ARADIAGDFlatBuffer::AuthenticationRole                                          authenticationRole;
   ARADIAGDFlatBuffer::flatbuffer::Vector<ARADIAGDFlatBuffer::AuthenticationRole*> authenticationRoles;

   EXPECT_CALL( authenticationRole, name() ).WillOnce( Return( nullptr ) );
   authenticationRoles.push_back( &authenticationRole );

   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, authenticationRoles() ).Times( 1 ).WillOnce( Return( &authenticationRoles ) );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, requiredAuthenticationRolesForServiceIds() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, requiredAuthenticationRolesForServiceInstances() ).Times( 1 ).WillOnce( Return( nullptr ) );
   EXPECT_CALL( diaVrtepluginRbdiagUdsservice, authenticationTimeoutInMs() ).Times( 1 ).WillOnce( Return( nullptr ) );

   authentication::AuthenticationManager authenticationManager( diaVrtepluginRbdiagUdsservice );

   // If no config is provided, the authentication check always succeeds. A client cannot be authenticated as roles are not configured.
   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x22, authentication::AuthenticationLevel::enServiceId ), dia::DIA_SUCCESS );
   EXPECT_EQ( authenticationManager.validateRequest( 0x767, 0x221234, authentication::AuthenticationLevel::enServiceInstance ), dia::DIA_SUCCESS );
   EXPECT_EQ( authenticationManager.assignRolesToClient( 0x767, { "Developer" } ), dia::DIA_FAILED );
}

// Get the interface id of IAuthenticationManager interface
TEST( IAuthenticationManager, getUID )
{
   // get the interface id.
   EXPECT_EQ( authentication::IAuthenticationManager::getUID(), 0xdc70ea4e );
}
