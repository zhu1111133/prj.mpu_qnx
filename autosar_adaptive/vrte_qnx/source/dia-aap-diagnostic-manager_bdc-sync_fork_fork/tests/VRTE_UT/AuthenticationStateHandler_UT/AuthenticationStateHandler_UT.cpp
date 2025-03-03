//! @copyright 2018-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <ara/com/types.h>
#include <ara/core/result.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/core/string_view.h>
#include <dia/vrteplugin/rbdiag/udsservices/authentication/AuthenticationManagerMock.h>
#include <dia_InterfaceManager.h>

#include <ara/core/string.h>
#include <ara/core/vector.h>

 #define private   public
#include "dia/vrteplugin/rbdiag/udsservices/authentication/AuthenticationStateHandler.h"
 #undef private

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace dia::vrteplugin::rbdiag::udsservices::authentication;
using namespace bosch::vrte::dia::rb_diag_udsservices;

using ::testing::_;
using ::testing::Return;
using ::testing::Test;
using ::testing::Matcher;

/// Matches if the authentication state structs are identical
MATCHER_P( AuthenticationStateIdentical, other, "" )
{
   return arg.clientAddress == other.clientAddress && arg.state == other.state;
}


/// @brief Test fixture for AuthenticationStateHandler class tests
class AuthenticationStateHandler_UT
   : public ::testing::Test
{
public:

   AuthenticationStateHandler_UT()
   {
   }

   void successTestCasesInit( bool isManagerPtrNull = true, bool isOfferServiceFail = false )
   {
      initManagerPtr = ( isManagerPtrNull == true ) ? &m_authenticationManagerMock : nullptr;

      EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).WillOnce( [this]( IAuthenticationManager** arg0 )
      {
         *arg0 = initManagerPtr;

         return dia::DIA_SUCCESS;
      } );

      if( isManagerPtrNull )
      {
         EXPECT_CALL( m_authenticationManagerMock, registerAuthenticationStateListener( _ ) ).Times( 1 );
      }

      if( isOfferServiceFail )
      {
         EXPECT_CALL( m_authenticationSkeleton, OfferService() ).WillOnce( Return( ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError ) ) );
      }
      else
      {
         EXPECT_CALL( m_authenticationSkeleton, OfferService() ).Times( 1 );
      }
   }

   IAuthenticationManager*                                                           initManagerPtr;
   AuthenticationManagerMock                                                         m_authenticationManagerMock;
   dia::ukernel::InterfaceManagerMock<IAuthenticationManager>                        m_interfaceManagerMock;
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessList emptyDynamicAccessList;
   ara::core::String                                                                 m_authenticationPortMappingShortName { "AuthenticationPortMapping" };

   ARADIAGDFlatBuffer::ExternalAuthentication m_externalAuthentication;

   ara_com::authentication::skeleton::AuthenticationSkeletonMock m_authenticationSkeleton;
};


TEST_F( AuthenticationStateHandler_UT, Initial )
{
   successTestCasesInit();

   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );
}

TEST_F( AuthenticationStateHandler_UT, Initial_fail )
{
   successTestCasesInit( true, true );

   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );
}

/// Test authentication method of AuthenticationStateHandler (failure case)
TEST_F( AuthenticationStateHandler_UT, Authentication_failure )
{
   successTestCasesInit();

   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );

   const uint16_t clientAddress = { 0x686 };

   const ara::core::Vector<ara::core::String> roles { "Developer", "AfterSales" };

   const ara_com::authentication::Outputauthenticate outputAuthenticate { ara_com::authentication::AuthenticationResult::kFailed };

   EXPECT_CALL( m_authenticationManagerMock, assignRolesToClient( clientAddress, roles ) ).Times( 1 ).WillOnce( Return( dia::DIA_FAILED ) );

   auto future = authenticationStateHandler.authenticate( clientAddress, roles );

   ASSERT_EQ( future.is_ready(), true );

   auto output = future.get();

   ASSERT_EQ( output.result, outputAuthenticate.result );
}

/// Test authentication method of AuthenticationStateHandler (success case)
TEST_F( AuthenticationStateHandler_UT, Authentication_success )
{
   successTestCasesInit();

   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );

   const uint16_t clientAddress = { 0x686 };

   const ara::core::Vector<ara::core::String> roles { "Developer", "AfterSales" };

   const ara_com::authentication::Outputauthenticate outputAuthenticate { ara_com::authentication::AuthenticationResult::kSuccess };

   EXPECT_CALL( m_authenticationManagerMock, assignRolesToClient( clientAddress, roles ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );

   auto future = authenticationStateHandler.authenticate( clientAddress, roles );

   ASSERT_EQ( future.is_ready(), true );

   auto output = future.get();

   ASSERT_EQ( output.result, outputAuthenticate.result );
}

/// Test getState method of AuthenticationStateHandler
TEST_F( AuthenticationStateHandler_UT, GetState )
{
   successTestCasesInit();

   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );

   const uint16_t clientAddress = { 0x686 };

   DiagnosticAuthState state { DiagnosticAuthState::kDeAuthenticated };

   EXPECT_CALL( m_authenticationManagerMock, getState( clientAddress, state ) ).Times( 1 ).WillOnce( [](auto, auto& arg2)
   {
      arg2 = DiagnosticAuthState::kAuthenticated;
   } );

   auto future = authenticationStateHandler.getState( clientAddress );

   ASSERT_EQ( future.is_ready(), true );

   auto output = future.get();

   ASSERT_EQ( output.state, ara_com::authentication::DiagnosticAuthState::kAuthenticated );
}

/// Test onAuthenticationStateChange method of AuthenticationStateHandler
TEST_F( AuthenticationStateHandler_UT, onAuthenticationStateChange )
{
   successTestCasesInit();

   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );

   const uint16_t clientAddress = { 0x686 };

   DiagnosticAuthState authState { DiagnosticAuthState::kDeAuthenticated };

   ara_com::authentication::AuthenticationState authenticationState { clientAddress, static_cast<ara_com::authentication::DiagnosticAuthState>( authState ) };

   EXPECT_CALL( authenticationStateHandler.m_authenticationStateNotifier, Send( Matcher<const ara_com::authentication::AuthenticationState&>( AuthenticationStateIdentical( authenticationState ) ) ) ).Times( 1 );

   authenticationStateHandler.onAuthenticationStateChange( clientAddress, authState );
}

/// Test onAuthenticationStateChange method of AuthenticationStateHandler for failure case
TEST_F( AuthenticationStateHandler_UT, onAuthenticationStateChange_failcase )
{
   successTestCasesInit();

   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );

   const uint16_t clientAddress = { 0x686 };

   DiagnosticAuthState authState { DiagnosticAuthState::kDeAuthenticated };

   ara_com::authentication::AuthenticationState authenticationState { clientAddress, static_cast<ara_com::authentication::DiagnosticAuthState>( authState ) };

   EXPECT_CALL( authenticationStateHandler.m_authenticationStateNotifier, Send( Matcher<const ara_com::authentication::AuthenticationState&>( AuthenticationStateIdentical( authenticationState ) ) ) ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError ) ) );

   authenticationStateHandler.onAuthenticationStateChange( clientAddress, authState );
}

/// Test the case of queryInterface() returning a DIA_FAILED
TEST_F( AuthenticationStateHandler_UT, queryInterface_failed )
{
   EXPECT_CALL( m_authenticationSkeleton, OfferService() ).Times( 1 );

   EXPECT_CALL( m_interfaceManagerMock, queryInterface( _ ) ).WillOnce( [this]( IAuthenticationManager** arg0 )
   {
      *arg0 = &m_authenticationManagerMock;

      return dia::DIA_FAILED;
   } );

   EXPECT_CALL( m_authenticationManagerMock, registerAuthenticationStateListener( _ ) ).Times( 0 );

   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );
}


/// Test OverrideDefaultRoles for the failed case.
/// Verify for failure.
TEST_F( AuthenticationStateHandler_UT, overrideDefaultRoles_failure )
{
   successTestCasesInit();

   ara::core::Vector<ara::core::String> roles { "Default" };
   AuthenticationStateHandler           authenticationStateHandler( m_authenticationPortMappingShortName );

   EXPECT_CALL( m_authenticationManagerMock, assignOverrideDefaultRolesToClient( 0x767, roles, 5000 ) ).Times( 1 ).WillOnce( Return( dia::DIA_FAILED ) );
   auto future = authenticationStateHandler.overrideDefaultRoles( 0x767, roles, 5000 );

   EXPECT_EQ( future.get().result, ara_com::authentication::AuthenticationResult::kFailed );
}

/// Test OverrideDefaultRoles for the successful case.
/// Verify for successful execution.
TEST_F( AuthenticationStateHandler_UT, overrideDefaultRoles_success )
{
   successTestCasesInit();

   const ara::core::Vector<ara::core::String> roles { "Default" };
   AuthenticationStateHandler                 authenticationStateHandler( m_authenticationPortMappingShortName );

   EXPECT_CALL( m_authenticationManagerMock, assignOverrideDefaultRolesToClient( 0x767, roles, 5000 ) ).Times( 1 ).WillOnce( Return( dia::DIA_SUCCESS ) );
   auto future = authenticationStateHandler.overrideDefaultRoles( 0x767, roles, 5000 );

   ASSERT_EQ( future.is_ready(), true );
   ASSERT_EQ( future.get().result, ara_com::authentication::AuthenticationResult::kSuccess );
}

/// Test OverrideDefaultRoles for the failed case when authentication manager object is not created successfully.
/// Verify that the call is discarded and error is logged as authentication manager object is not created successfully.
TEST_F( AuthenticationStateHandler_UT, overrideDefaultRoles_failure_manger_nullptr )
{
   successTestCasesInit( false );

   const ara::core::Vector<ara::core::String> roles { "Default" };
   AuthenticationStateHandler                 authenticationStateHandler( m_authenticationPortMappingShortName );

   auto future = authenticationStateHandler.overrideDefaultRoles( 0x767, roles, 5000 );

   ASSERT_EQ( future.is_ready(), true );
   ASSERT_EQ( future.get().result, ara_com::authentication::AuthenticationResult::kFailed );
}

/// Test refresh functionality.
/// Verify that the call is forwarded to manager.
TEST_F( AuthenticationStateHandler_UT, refresh_success )
{
   successTestCasesInit();

   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );

   EXPECT_CALL( m_authenticationManagerMock, refresh( 0x767 ) ).Times( 1 );
   authenticationStateHandler.refresh( 0x767 );
}

/// Test revoke functionality.
/// Verify that the call is forwarded to manager.
TEST_F( AuthenticationStateHandler_UT, revoke_success )
{
   successTestCasesInit();

   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );

   EXPECT_CALL( m_authenticationManagerMock, revoke( 0x767 ) ).Times( 1 );
   authenticationStateHandler.revoke( 0x767 );
}

/// Test refresh functionality if authentication manager object is not created successfully.
/// Verify that the call is discarded and error is logged as authentication manager object is not created successfully.
TEST_F( AuthenticationStateHandler_UT, refresh_with_manager_nullptr )
{
   successTestCasesInit( false );

   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );

   EXPECT_CALL( m_authenticationManagerMock, refresh( 0x767 ) ).Times( 0 );
   authenticationStateHandler.refresh( 0x767 );
}

/// Test revoke functionality if authentication manager object is not created successfully.
/// Verify that the call is discarded and error is logged as authentication manager object is not created successfully.
TEST_F( AuthenticationStateHandler_UT, revoke_with_manager_nullptr )
{
   successTestCasesInit( false );

   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );

   EXPECT_CALL( m_authenticationManagerMock, revoke( 0x767 ) ).Times( 0 );
   authenticationStateHandler.revoke( 0x767 );
}

/// Test setDynamicAccessList functionality if authentication manager object is not created successfully.
/// Verify that the call is discarded and error is logged as authentication manager object is not created successfully.
TEST_F( AuthenticationStateHandler_UT, setDynamicAccessList_with_manager_nullptr )
{
   successTestCasesInit( false );

   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );

   EXPECT_CALL( m_authenticationManagerMock, assignDynamicAccessListToClient( _, testing::_ ) ).Times( 0 );

   ASSERT_EQ( authenticationStateHandler.setDynamicAccessList( 0x767, emptyDynamicAccessList ).get().result, ara_com::authentication::AuthenticationResult::kFailed );
}

/// Test setDynamicAccessList functionality for empty dynamicaccesslist.
/// Verify that the call is discarded and error is logged as the dynamicaccesslist is empty.
TEST_F( AuthenticationStateHandler_UT, setDynamicAccessList_with_empty_dynamicAccessList )
{
   successTestCasesInit();

   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );

   EXPECT_CALL( m_authenticationManagerMock, assignDynamicAccessListToClient( _, testing::_ ) ).Times( 0 );

   ASSERT_EQ( authenticationStateHandler.setDynamicAccessList( 0x767, emptyDynamicAccessList ).get().result, ara_com::authentication::AuthenticationResult::kFailed );
}

/// Test setDynamicAccessList functionality.
/// Verify that the call to assignDynamicAccessListToClient is forwarded.
TEST_F( AuthenticationStateHandler_UT, setDynamicAccessList_success )
{
   successTestCasesInit();
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessList     dynamicAccessList;
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType dynamicAccessListType;

   dynamicAccessListType.bytePattern               = { 0x22, 0xF1, 0x01, 0xFF };
   dynamicAccessListType.byteMatchOperationPattern = { bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch,
                                                       bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch,
                                                       bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch,
                                                       bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid };
   dynamicAccessList.push_back( dynamicAccessListType );

   dynamicAccessListType.bytePattern               = { 0x22, 0x00, 0x08, 0xFF };
   dynamicAccessListType.byteMatchOperationPattern = { bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch,
                                                       bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enIgnore,
                                                       bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid,
                                                       bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid };

   dynamicAccessList.push_back( dynamicAccessListType );

   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );

   EXPECT_CALL( m_authenticationManagerMock, assignDynamicAccessListToClient( 0x767, _ ) ).Times( 1 ).WillOnce( testing::Invoke( [&](auto f_clientAddress, auto f_accessList)
   {
      EXPECT_EQ( f_clientAddress, 0x767 );
      bool result { true };

      for(uint8_t i = 0; i < f_accessList.size(); ++i)
      {
         result = ( std::equal( f_accessList[i].bytePattern.begin(), f_accessList[i].bytePattern.end(), dynamicAccessList[i].bytePattern.begin() ) ) &&
                  ( std::equal(
                       f_accessList[i].byteMatchOperationPattern.begin(),
                       f_accessList[i].byteMatchOperationPattern.end(),
                       dynamicAccessList[i].byteMatchOperationPattern.begin(),
                       dynamicAccessList[i].byteMatchOperationPattern.end(), // Ensure both ranges are provided for safety
                       [&](auto& elem1, auto& elem2)
         {
            return elem1 == static_cast<dia::vrteplugin::rbdiag::udsservices::authentication::ByteMatchOperationType>( elem2 );
         } ) );

         if( !result )
         {
            break;
         }
      }
      EXPECT_TRUE( result );

      return dia::DIA_SUCCESS;
   } ) );

   ASSERT_EQ( authenticationStateHandler.setDynamicAccessList( 0x767, dynamicAccessList ).get().result, ara_com::authentication::AuthenticationResult::kSuccess );
}
/// Test setDynamicAccessList functionality.
/// Verify that the call to assignDynamicAccessListToClient is forwarded to the manager and the result is DIA_FAILED.
TEST_F( AuthenticationStateHandler_UT, setDynamicAccessList_assignDynamicAccessListToClient_failed )
{
   successTestCasesInit();
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessList     dynamicAccessList;
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessListType dynamicAccessListType;

   dynamicAccessListType.bytePattern               = { 0x22, 0xF1, 0x01, 0xFF };
   dynamicAccessListType.byteMatchOperationPattern = { bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch,
                                                       bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch,
                                                       bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enMatch,
                                                       bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::ByteMatchOperationType::enInvalid };
   dynamicAccessList.push_back( dynamicAccessListType );
   AuthenticationStateHandler authenticationStateHandler( m_authenticationPortMappingShortName );

   EXPECT_CALL( m_authenticationManagerMock, assignDynamicAccessListToClient( 0x767, _ ) ).Times( 1 ).WillOnce( testing::Return( dia::DIA_FAILED ) );
   ASSERT_EQ( authenticationStateHandler.setDynamicAccessList( 0x767, dynamicAccessList ).get().result, ara_com::authentication::AuthenticationResult::kFailed );
}
