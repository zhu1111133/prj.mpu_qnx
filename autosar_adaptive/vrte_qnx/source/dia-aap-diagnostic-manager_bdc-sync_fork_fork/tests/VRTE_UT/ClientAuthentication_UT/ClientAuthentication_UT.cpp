//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <ara/core/promise.h>
#include <ara/core/vector.h>
#include <ara/core/instance_specifier.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>
#define private   public
#include <ara/diag/internal/ClientAuthenticationImpl.h>
#undef private
using ::testing::_;
using ::testing::ByMove;
using ::testing::Return;
using ::testing::Test;
#include "AuthenticationNotifierMock.h"
#include <ara/com/com_error_domain.h>
#include <ara/diag/client_authentication.h>
#include <ara/diag/diag_error_domain.h>

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthentication_UT
///    :id: ClientAuthentication_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * ClientAuthentication::Impl(uint16_t f_clientSourceAddress, const ara::core::InstanceSpecifier& f_instanceSpecifier)
///         * Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable since the constructor only initializes some members.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ClientAuthentication::ClientAuthentication(std::shared_ptr<Impl> f_impl)
///         * Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable since the constructor only initializes some members.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ClientAuthentication::~ClientAuthentication()
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the destructor is the default one and
///              it does not have any parameters or any resources to release.
///
///      * ClientAuthentication::ClientAuthentication(ClientAuthentication&&) noexcept = default;
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable, this is the default move constructor.
///
///      * ClientAuthentication::operator=( ClientAuthentication&& )& noexcept->ClientAuthentication& = default;
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable, this is the default move assign operator.
///
///      * ara::core::Result<ClientAuthenticationHandle> ClientAuthentication::Authenticate( ara::core::Vector<DiagnosticAuthRole> userRoles )
///         * Input: m_impl[std::shared_ptr<Impl>]
///            * ValidPtr: success_Authenticate
///            * NullPtr: authenticate_failed_objectNotInitialized
///
///         * Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * ara::core::Result<ClientAuthenticationHandle> ClientAuthentication::Impl::Authenticate( ara::core::Vector<DiagnosticAuthRole>&& f_roles )
///         * Input: f_roles[ara::core::Vector<DiagnosticAuthRole>&&]
///            * Any: success_Authenticate
///         * Input: status[ara::core::future_status]
///            * kReady: success_Authenticate
///            * kTimeout: failure_Authenticate_FutureWaitForTimeout
///         * Input: result.HasValue()[bool]
///            * true: success_Authenticate
///            * false: failure_Authenticate_GetResultError
///         * Input: result.Value().result [authentication::AuthenticationResult]
///            * kSuccess: success_Authenticate
///            * kFailed: failure_Authenticate_GetResultNotkSuccess
///
///         * Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * ara::core::Result<ClientAuthenticationHandle> ClientAuthentication::Impl::OverrideDefaultRoles( ara::core::Vector<DiagnosticAuthRole>&& f_defaultRoles, std::chrono::milliseconds f_timeout )
///         * Input: f_defaultRoles[ara::core::Vector<DiagnosticAuthRole>&&]
///            * Valid: success_OverrideDefaultRoles
///            * Empty: failure_OverrideDefaultRoles_emptyRoles
///         * Input: f_timeout[std::chrono::milliseconds]
///            * Any: success_OverrideDefaultRoles
///         * Input: status[ara::core::future_status]
///            * kReady: success_OverrideDefaultRoles
///            * kTimeout: failure_OverrideDefaultRoles_FutureWaitForTimeout
///         * Input: result.HasValue()[bool]
///            * true: success_OverrideDefaultRoles
///            * false: failure_OverrideDefaultRoles_GetResultError
///         * Input: result.Value().result [authentication::AuthenticationResult]
///            * kSuccess: success_OverrideDefaultRoles
///            * kFailed: failure_OverrideDefaultRoles_GetResultNotSuccess
///
///         * Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * ara::core::Result<ara::diag::ClientAuthentication::DiagnosticAuthState> ClientAuthentication::GetState() const noexcept
///         * Input: m_impl[std::shared_ptr<Impl>]
///            * ValidPtr: success_GetState
///            * NullPtr: getState_failed_objectNotInitialized
///
///         * Test techniques rationale:*
///            * the method does not use input values, therefore boundary testing is not applicable.
///
///      * ara::core::Result<ara::diag::ClientAuthentication::DiagnosticAuthState> ClientAuthentication::Impl::GetState()
///         * Input: status[ara::core::future_status]
///            * kReady: success_GetState
///            * kTimeout: failure_GetState_FutureWaitForTimeout
///         * Input: result.HasValue()[bool]
///            * true: success_GetState
///            * false: failure_GetState_GetResultError
///
///         * Test techniques rationale:*
///            * the method does not use input values, therefore boundary testing is not applicable.
///
///      * ara::core::Result<void> ClientAuthentication::SetNotifier( std::function<void (DiagnosticAuthState)> notifier ) noexcept
///         * Input: m_impl[std::shared_ptr<Impl>]
///            * ValidPtr: success_SetNotifier
///            * NullPtr: setNotifier_failed_objectNotInitialized
///
///         * Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * ara::core::Result<void> ClientAuthentication::Impl::SetNotifier( std::function<void ( DiagnosticAuthState )> f_notifier )
///         * Input: f_notifier[std::function<void (DiagnosticAuthState)>]
///            * ValidPtr: success_SetNotifier_Callback
///            * NullPtr: SetNotifier_nullptr
///         * Input: m_authenticationProxy.m_authenticationStateNotifier.SetReceiveHandler().HasValue()[bool]
///            * true: success_SetNotifier
///            * false: failure_SetNotifier_SetReceiveHandler
///         * Input: m_authenticationProxy.m_authenticationStateNotifier.Subscribe().HasValue()[bool]
///            * true: success_SetNotifier
///            * false: failure_SetNotifier_Subscribe
///
///         * Test techniques rationale:*
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///      * void ClientAuthentication::Impl::authenticationStateCallbackHandler()
///         * Input: samplePtr[ara::com::SamplePtr<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationState> )> samplePtr]
///            * ValidPtr: authenticationStateCallbackHandler
///            * NullPtr: failure_authenticationStateCallbackHandler_InvalidSamplePtr
///         * Input: m_authStateNotifier[std::function<void ( DiagnosticAuthState )>]
///            * ValidPtr: authenticationStateCallbackHandler
///            * NullPtr: failure_authenticationStateCallbackHandler_InvalidStateNotifier
///         * Input: result.HasValue()[bool]
///            * true: authenticationStateCallbackHandler
///            * false: failure_authenticationStateCallbackHandler_GetNewSamples
///
///         * Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * boundary testing was not considered because the method does not manipulate numeric values in a manner that could lead to data loss.
///
///@endverbatim

using OutputAuthenticate         = bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::Outputauthenticate;
using OutputGetState             = bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::OutputgetState;
using OutputoverrideDefaultRoles = bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::OutputoverrideDefaultRoles;

com::ServiceHandle getClientAuthenticationHandle()
{
   return ::com::ServiceHandle( ara::com::InstanceIdentifier( "1" ) );
}

class ClientAuthentication_UT
   : public Test
{
public:
   virtual ~ClientAuthentication_UT()
   {
   }

protected:
   virtual void SetUp()
   {
      uint16_t                     clientSourceAddress = 0xAABB;
      ara::core::InstanceSpecifier instanceSpecifier { "context0/context1/contextN/myPortName" };

      EXPECT_CALL( m_proxyFactoryMock, getSingleProxyHandle( _ ) ).Times( 1 ).WillOnce( Return( getClientAuthenticationHandle() ) );
      auto implClientAuth = std::make_shared<ara::diag::ClientAuthentication::Impl>( clientSourceAddress, instanceSpecifier );

      m_clientAuthentication = std::make_unique<ara::diag::ClientAuthentication>( implClientAuth );
   }

   virtual void TearDown()
   {
   }

   AuthenticationNotifier                                                                         m_authenticationNotifier;
   std::unique_ptr<ara::diag::ClientAuthentication>                                               m_clientAuthentication;
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::proxy::AuthenticationProxyMock m_authenticationProxyMock;
   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock                             m_proxyFactoryMock;
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthentication_UT::success_Authenticate
///    :id: TS_UT_ClientAuthentication_success_Authenticate
///    :status: accepted
///    :tests: SWS_DM_01132, SWS_DM_01142, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Ensure that the Authenticate method is called with no errors.
///
///    Procedure
///    ~~~~~~~~~
///
///    Set up the necessary mock expectations for the Authenticate method.
///    Call the Authenticate method with required parameters.
///    Ensure that the given parameters are the same parameters that get transferred to the API.
///    Validate the output.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Confirm that the result returned from Authenticate is valid and has no error code.
///
///    Test Steps
///    ----------
///
///    1. Set expectations for the Authenticate method.
///    2. Execute the Authenticate method.
///    3. Validate that the returned result is valid and has no errors.
///
///@endverbatim
TEST_F( ClientAuthentication_UT, success_Authenticate )
{
   OutputAuthenticate                     output { bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationResult::kSuccess };
   ara::core::Promise<OutputAuthenticate> promise;

   EXPECT_CALL( m_authenticationProxyMock, authenticate( _, _ ) ).Times( 1 ).WillOnce( [&promise, output]()
   {
      promise.set_value( output );

      return std::move( promise.get_future() );
   } );

   ara::core::Vector<ara::diag::ClientAuthentication::DiagnosticAuthRole> userRoles { "role1", "role2" };

   auto result = m_clientAuthentication->Authenticate( userRoles );

   EXPECT_EQ( result.HasValue(), true );
}

/// Verify that the Authenticate method fails due to proxy authenticate function timeout
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ClientAuthentication_UT, failure_Authenticate_FutureWaitForTimeout )
{
   ara::core::Promise<OutputAuthenticate> promise;

   EXPECT_CALL( m_authenticationProxyMock, authenticate( _, _ ) ).Times( 1 ).WillOnce( [&promise]()
   {
      return std::move( promise.get_future() );
   } );

   auto result = m_clientAuthentication->Authenticate( { "role1", "role2" } );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kBusy );
}

/// Verify that the Authenticate method fails due to proxy authenticate method returning an invalid future
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ClientAuthentication_UT, failure_Authenticate_GetResultError )
{
   ara::core::Promise<OutputAuthenticate> promise;

   EXPECT_CALL( m_authenticationProxyMock, authenticate( _, _ ) ).Times( 1 ).WillOnce( [&promise]
   {
      promise.SetError( ara::core::future_errc::broken_promise );

      return std::move( promise.get_future() );
   } );

   auto result = m_clientAuthentication->Authenticate( { "role1", "role2" } );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}

/// Verify that the Authenticate method fails due to proxy authenticate method not returning kSuccess
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ClientAuthentication_UT, failure_Authenticate_GetResultNotkSuccess )
{
   // prepare future with kFailed value
   OutputAuthenticate                     output { bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationResult::kFailed };
   ara::core::Promise<OutputAuthenticate> promise;

   EXPECT_CALL( m_authenticationProxyMock, authenticate( _, _ ) ).Times( 1 ).WillOnce( [&promise, output]()
   {
      promise.set_value( output );

      return std::move( promise.get_future() );
   } );

   auto result = m_clientAuthentication->Authenticate( { "role1", "role2" } );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthentication_UT::success_OverrideDefaultRoles
///    :id: TS_UT_ClientAuthentication_success_OverrideDefaultRoles
///    :status: accepted
///    :tests: SWS_DM_01132, SWS_DM_01141, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Ensure that the OverrideDefaultRoles method is called with no errors.
///
///    Procedure
///    ~~~~~~~~~
///
///    Set up the necessary mock expectations for the overrideDefaultRoles method.
///    Call the OverrideDefaultRoles method with specific parameters.
///    Ensure that the given parameters are the same parameters that get transferred to the API.
///    Validate the output.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Confirm that the result returned from overrideDefaultRoles is valid and has no error code.
///
///    Test Steps
///    ----------
///
///    1. Initialize necessary parameters: defaultRoles, timeout, output, and empty promise.
///    2. Set expectations for the overrideDefaultRoles method.
///    3. Execute the OverrideDefaultRoles method.
///    4. Validate that the returned result is valid and has no errors.
///
///@endverbatim
TEST_F( ClientAuthentication_UT, success_OverrideDefaultRoles )
{
   OutputoverrideDefaultRoles                     output { bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationResult::kSuccess };
   ara::core::Promise<OutputoverrideDefaultRoles> promise;

   ara::core::Vector<ara::diag::ClientAuthentication::DiagnosticAuthRole> defaultRoles { "role1", "role2" };
   std::chrono::milliseconds                                              timeout { 500UL };

   EXPECT_CALL( m_authenticationProxyMock, overrideDefaultRoles( _, defaultRoles, timeout.count() ) ).Times( 1 ).WillOnce( [&promise, output]()
   {
      promise.set_value( output );

      return std::move( promise.get_future() );
   } );

   auto result = m_clientAuthentication->OverrideDefaultRoles( defaultRoles, timeout );

   EXPECT_EQ( result.HasValue(), true );
}

/// Verify that the OverrideDefaultRoles method fails due to proxy overrideDefaultRoles method returning busy status because of waiting for future timeout
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ClientAuthentication_UT, failure_OverrideDefaultRoles_FutureWaitForTimeout )
{
   ara::core::Promise<OutputoverrideDefaultRoles>                         promise;
   ara::core::Vector<ara::diag::ClientAuthentication::DiagnosticAuthRole> defaultRoles { "role1", "role2" };
   std::chrono::milliseconds                                              timeout { 500UL };

   EXPECT_CALL( m_authenticationProxyMock, overrideDefaultRoles( _, _, _ ) ).Times( 1 ).WillOnce( [&promise]()
   {
      return std::move( promise.get_future() );
   } );

   auto result = m_clientAuthentication->OverrideDefaultRoles( defaultRoles, timeout );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kBusy );
}

/// Verify that the OverrideDefaultRoles method fails due to proxy overrideDefaultRoles method returning an invalid future
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ClientAuthentication_UT, failure_OverrideDefaultRoles_GetResultError )
{
   ara::core::Promise<OutputoverrideDefaultRoles>                         promise;
   ara::core::Vector<ara::diag::ClientAuthentication::DiagnosticAuthRole> defaultRoles { "role1", "role2" };
   std::chrono::milliseconds                                              timeout { 500UL };

   EXPECT_CALL( m_authenticationProxyMock, overrideDefaultRoles( _, _, _ ) ).Times( 1 ).WillOnce( [&promise]
   {
      promise.SetError( ara::core::future_errc::broken_promise );

      return std::move( promise.get_future() );
   } );

   auto result = m_clientAuthentication->OverrideDefaultRoles( defaultRoles, timeout );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthentication_UT::failure_OverrideDefaultRoles_GetResultNotSuccess
///    :id: TS_UT_ClientAuthentication_failure_OverrideDefaultRoles_GetResultNotSuccess
///    :status: accepted
///    :tests: SWS_DM_01132, SWS_DM_01141, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Ensure that the OverrideDefaultRoles returns error if request cannot be processed by DM (for ex. role not configured).
///
///    Procedure
///    ~~~~~~~~~
///
///    Set up the necessary mock expectations for the overrideDefaultRoles method.
///    Call the OverrideDefaultRoles method.
///    Validate the output.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Confirm that the result returned from overrideDefaultRoles contains error.
///
///    Test Steps
///    ----------
///
///    1. Initialize necessary parameters: defaultRoles, timeout.
///    2. Execute the OverrideDefaultRoles method.
///    3. Validate that the returned result is valid and contains error ara::diag::kGenericError.
///
///@endverbatim
TEST_F( ClientAuthentication_UT, failure_OverrideDefaultRoles_GetResultNotSuccess )
{
   // prepare future with kFailed value
   OutputoverrideDefaultRoles                                             output { bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationResult::kFailed };
   ara::core::Promise<OutputoverrideDefaultRoles>                         promise;
   ara::core::Vector<ara::diag::ClientAuthentication::DiagnosticAuthRole> defaultRoles { "role1", "role2" };
   std::chrono::milliseconds                                              timeout { 500UL };

   EXPECT_CALL( m_authenticationProxyMock, overrideDefaultRoles( _, _, _ ) ).Times( 1 ).WillOnce( [&promise, output]()
   {
      promise.set_value( output );

      return std::move( promise.get_future() );
   } );

   auto result = m_clientAuthentication->OverrideDefaultRoles( defaultRoles, timeout );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthentication_UT::failure_OverrideDefaultRoles_emptyRoles
///    :id: TS_UT_ClientAuthentication_failure_OverrideDefaultRoles_emptyRoles
///    :status: accepted
///    :tests: SWS_DM_01132, SWS_DM_01141, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Ensure that the OverrideDefaultRoles returns error if list of roles is empty.
///
///    Procedure
///    ~~~~~~~~~
///
///    Set up the necessary mock expectations for the overrideDefaultRoles method.
///    Call the OverrideDefaultRoles method with an empty roles vector as parameter.
///    Validate the output.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Confirm that the result returned from overrideDefaultRoles contains error.
///
///    Test Steps
///    ----------
///
///    1. Initialize necessary parameters: defaultRoles, timeout.
///    2. Execute the OverrideDefaultRoles method.
///    3. Validate that the returned result is valid and contains error ara::diag::kInvalidArgument.
///
///@endverbatim
TEST_F( ClientAuthentication_UT, failure_OverrideDefaultRoles_emptyRoles )
{
   ara::core::Promise<OutputoverrideDefaultRoles>                         promise;
   ara::core::Vector<ara::diag::ClientAuthentication::DiagnosticAuthRole> defaultRoles {};
   std::chrono::milliseconds                                              timeout { 500UL };

   EXPECT_CALL( m_authenticationProxyMock, overrideDefaultRoles( _, _, _ ) ).Times( 0 );

   auto result = m_clientAuthentication->OverrideDefaultRoles( defaultRoles, timeout );

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kInvalidArgument );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthentication_UT::success_GetState
///    :id: TS_UT_ClientAuthentication_success_GetState
///    :status: accepted
///    :tests: SWS_DM_01132, SWS_DM_01143, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Verify that the GetState method is called with no errors.
///
///    Procedure
///    ~~~~~~~~~
///
///    Set up the necessary mock expectations for the GetState method.
///    Call the GetState method.
///    Validate the output.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the injected Authentication state is returned by GetState API.
///
///    Test Steps
///    ----------
///
///    1. Set expectations for the GetState method.
///    2. Call the GetState API().
///    3. Validate that the returned result is same as the injected value.
///
///@endverbatim
TEST_F( ClientAuthentication_UT, success_GetState )
{
   OutputGetState                     output { bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthState::kAuthenticated };
   ara::core::Promise<OutputGetState> promise;

   EXPECT_CALL( m_authenticationProxyMock, getState( _ ) ).Times( 1 ).WillOnce( [&promise, output]()
   {
      promise.set_value( output );

      return std::move( promise.get_future() );
   } );

   auto result = m_clientAuthentication->GetState();

   EXPECT_EQ( result.HasValue(), true );
   EXPECT_EQ( result.Value(), ara::diag::ClientAuthentication::DiagnosticAuthState::kAuthenticated );
}

/// Verify that the GetState method fails due to proxy getState function timeout
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ClientAuthentication_UT, failure_GetState_FutureWaitForTimeout )
{
   ara::core::Promise<OutputGetState> promise;

   EXPECT_CALL( m_authenticationProxyMock, getState( _ ) ).Times( 1 ).WillOnce( [&promise]()
   {
      return std::move( promise.get_future() );
   } );

   auto result = m_clientAuthentication->GetState();

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kBusy );
}

/// Verify that the GetState method fails due to proxy getState method returning an invalid future.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ClientAuthentication_UT, failure_GetState_GetResultError )
{
   ara::core::Promise<OutputGetState> promise;

   EXPECT_CALL( m_authenticationProxyMock, getState( _ ) ).Times( 1 ).WillOnce( [&promise]()
   {
      promise.SetError( ara::core::future_errc::broken_promise );

      return std::move( promise.get_future() );
   } );

   auto result = m_clientAuthentication->GetState();

   EXPECT_FALSE( result.HasValue() );
   EXPECT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthentication_UT::success_SetNotifier
///    :id: TS_UT_ClientAuthentication_success_SetNotifier
///    :status: accepted
///    :tests: SWS_DM_01132, SWS_DM_01144, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Verify that the SetNotifier method is called with no errors
///
///    Procedure
///    ~~~~~~~~~
///
///    Set up the necessary mock expectations for the SetNotifier method.
///    Call the SetNotifier method.
///    Validate the API returns no error.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the SetNotifier API returns no error.
///
///    Test Steps
///    ----------
///
///    1. Set expectations for the SetNotifier method.
///    2. Call the SetNotifier API().
///    3. Validate that the returned result contains no error.
///
///@endverbatim
TEST_F( ClientAuthentication_UT, success_SetNotifier )
{
   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, Subscribe( _ ) ).Times( 1 );

   ara::core::Result<void> result = m_clientAuthentication->SetNotifier( [this] (auto arg0)
   {
      return m_authenticationNotifier.onAuthStateChanged( arg0 );
   } );

   EXPECT_TRUE( result.HasValue() );
}

/// Verify that when SetNotifier is called with a nullptr function pointer then UnsetReceiveHandler is called on the proxy
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ClientAuthentication_UT, SetNotifier_nullptr )
{
   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, UnsetReceiveHandler() ).Times( 1 );
   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, SetReceiveHandler( _ ) ).Times( 0 );
   ara::core::Result<void> result = m_clientAuthentication->SetNotifier( nullptr );

   EXPECT_TRUE( result.HasValue() );
}

/// Verify the case that when SetNotifier is called then on the proxy SetReceiveHandler fails
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ClientAuthentication_UT, failure_SetNotifier_SetReceiveHandler )
{
   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, SetReceiveHandler( _ ) )
   .Times( 1 )
   .WillOnce( Return( ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError ) ) );

   m_clientAuthentication->SetNotifier( [this] (auto arg0)
   {
      return m_authenticationNotifier.onAuthStateChanged( arg0 );
   } );
}

/// Verify the case that when authenticationStateCallbackHandler is called and GetNewSamples proxy call fails
///
/// Test Methods:
/// test_equi_class
TEST_F( ClientAuthentication_UT, failure_authenticationStateCallbackHandler_GetNewSamples )
{
   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( m_authenticationNotifier, onAuthStateChanged( _ ) ).Times( 1 );

   ara::core::Result<void> result = m_clientAuthentication->SetNotifier( [this] (auto arg0)
   {
      return m_authenticationNotifier.onAuthStateChanged( arg0 );
   } );

   std::function<void ( ara::com::SamplePtr<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationState> )> lambda;

   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( testing::SaveArg<0>( &lambda ), Return( ara::core::Result<size_t>::FromError( ara::com::ComErrc::kMaxSamplesExceeded ) ) ) );
   m_clientAuthentication->m_impl->authenticationStateCallbackHandler();
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationState var;

   var.clientAddress = 0xAABB;
   var.state         = bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthState::kDeAuthenticated;
   auto sample = std::make_unique<const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationState>( var );

   lambda( move( sample ) );
}

/// Verify the case that when authenticationStateCallbackHandler is called and GetNewSamples call on proxy fails due to invalid sample pointer
///
/// Test Methods:
/// test_equi_class
TEST_F( ClientAuthentication_UT, failure_authenticationStateCallbackHandler_InvalidSamplePtr )
{
   // prepare notifier
   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( m_authenticationNotifier, onAuthStateChanged( _ ) ).Times( 0 );

   ara::core::Result<void> result = m_clientAuthentication->SetNotifier( [this] (auto arg0)
   {
      return m_authenticationNotifier.onAuthStateChanged( arg0 );
   } );

   ASSERT_TRUE( result.HasValue() );

   // test callback
   std::function<void ( ara::com::SamplePtr<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationState> )> lambda;
   auto                                                                                                                             result2 = ara::core::Result<size_t>::FromValue();

   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( testing::SaveArg<0>( &lambda ), Return( result2 ) ) );
   m_clientAuthentication->m_impl->authenticationStateCallbackHandler();
   std::unique_ptr<const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationState> sample;

   // call lambda with empty sample
   lambda( move( sample ) );
}


/// Verify the case that when authenticationStateCallbackHandler is called and GetNewSamples call on proxy fails due to invalid state notifier
///
/// Test Methods:
/// test_equi_class
TEST_F( ClientAuthentication_UT, failure_authenticationStateCallbackHandler_InvalidStateNotifier )
{
   std::function<void ( ara::com::SamplePtr<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationState> )> lambda;
   auto                                                                                                                             result2 = ara::core::Result<size_t>::FromValue();

   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( testing::SaveArg<0>( &lambda ), Return( result2 ) ) );
   m_clientAuthentication->m_impl->authenticationStateCallbackHandler();

   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationState var;

   var.clientAddress = 0xAABB;
   var.state         = bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthState::kDeAuthenticated;
   auto sample = std::make_unique<const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationState>( var );

   lambda( move( sample ) );
}

/// Verify the case that when SetNotifier is called and Subscribe call on proxy fails
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ClientAuthentication_UT, failure_SetNotifier_Subscribe )
{
   auto result = ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );

   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, SetReceiveHandler( _ ) ).Times( 1 );
   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, Subscribe( _ ) ).Times( 1 ).WillOnce( Return( result ) );

   m_clientAuthentication->SetNotifier( [this] (auto arg0)
   {
      return m_authenticationNotifier.onAuthStateChanged( arg0 );
   } );
}

/// Verify that SetNotifier method callback function is called.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST_F( ClientAuthentication_UT, success_SetNotifier_Callback )
{
   std::function<void ( void )> notifierCallback = nullptr;

   // prepare notifier
   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, SetReceiveHandler( _ ) )
   .Times( 1 )
   .WillOnce( [&notifierCallback]( auto arg )
   {
      notifierCallback = arg;

      return ara::core::Result<void>();
   } );
   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, Subscribe( _ ) ).Times( 1 );
   EXPECT_CALL( m_authenticationNotifier, onAuthStateChanged( static_cast<ara::diag::ClientAuthentication::DiagnosticAuthState>( bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthState::kDeAuthenticated ) ) ).Times( 1 );

   ara::core::Result<void> result = m_clientAuthentication->SetNotifier( [this] (auto arg0)
   {
      return m_authenticationNotifier.onAuthStateChanged( arg0 );
   } );

   ASSERT_TRUE( result.HasValue() );

   // test callback
   std::function<void ( ara::com::SamplePtr<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationState> )> lambda;
   auto                                                                                                                             result2 = ara::core::Result<size_t>::FromValue();

   EXPECT_CALL( m_clientAuthentication->m_impl->m_authenticationProxy.m_authenticationStateNotifier, GetNewSamplesMock( _, _ ) )
   .Times( 1 )
   .WillOnce( ::testing::DoAll( testing::SaveArg<0>( &lambda ), Return( result2 ) ) );

   ASSERT_NE( notifierCallback, nullptr );
   notifierCallback();

   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationState var;

   var.clientAddress = 0xAABB;
   var.state         = bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthState::kDeAuthenticated;

   auto sample = std::make_unique<const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationState>( var );

   lambda( move( sample ) );
}

/// Verify that ara::core::Abort is called when authenticate is called if ClientAuthentication is not properly initialized.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST( ClientAuthentication, authenticate_failed_objectNotInitialized )
{
   ara::diag::ClientAuthentication clientAuthentication { nullptr };

   EXPECT_DEATH(
   {
      auto result = clientAuthentication.Authenticate( {} );
   },
      "ClientAuthentication object not initialized" );
}

/// Verify that ara::core::Abort is called when GetState is called if ClientAuthentication is not properly initialized.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST( ClientAuthentication, getState_failed_objectNotInitialized )
{
   ara::diag::ClientAuthentication clientAuthentication { nullptr };

   EXPECT_DEATH(
   {
      auto result = clientAuthentication.GetState();
   },
      "ClientAuthentication object not initialized" );
}

/// Verify that ara::core::Abort is called when SetNotifier is called if ClientAuthentication is not properly initialized.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST( ClientAuthentication, setNotifier_failed_objectNotInitialized )
{
   ara::diag::ClientAuthentication clientAuthentication { nullptr };

   EXPECT_DEATH(
   {
      auto result = clientAuthentication.SetNotifier( nullptr );
   },
      "ClientAuthentication object not initialized" );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthentication::destructor
///    :id: TS_UT_ClientAuthentication_destructor
///    :status: accepted
///    :tests: SWS_DM_01132, SWS_DM_01136, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ClientAuthentication is destructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_destructible with ClientAuthentication as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true
///
///    Test Steps
///    ----------
///
///    1. Call std::is_destructible with ClientAuthentication as template type.
///    2. Verify that the function returns true.
///
///@endverbatim
TEST( ClientAuthentication, destructor )
{
   EXPECT_TRUE( std::is_destructible<ara::diag::ClientAuthentication>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthentication::copy_constructor
///    :id: TS_UT_ClientAuthentication_copy_constructor
///    :status: accepted
///    :tests: SWS_DM_01132, SWS_DM_01139, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ClientAuthentication is not copy constructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_copy_constructible with ClientAuthentication as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns false
///
///    Test Steps
///    ----------
///
///    1. Call std::is_copy_constructible with ClientAuthentication as template type.
///    2. Verify that the function returns false.
///
///@endverbatim
TEST( ClientAuthentication, copy_constructor )
{
   EXPECT_FALSE( std::is_copy_constructible<ara::diag::ClientAuthentication>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthentication::move_constructor
///    :id: TS_UT_ClientAuthentication_move_constructor
///    :status: accepted
///    :tests: SWS_DM_01132, SWS_DM_01137, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ClientAuthentication is move constructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_move_constructible with ClientAuthentication as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_move_constructible with ClientAuthentication as template type.
///    2. Verify that the function returns true.
///
///@endverbatim
TEST( ClientAuthentication, move_constructor )
{
   EXPECT_TRUE( std::is_move_constructible<ara::diag::ClientAuthentication>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthentication::copy_assignment
///    :id: TS_UT_ClientAuthentication_copy_assignment
///    :status: accepted
///    :tests: SWS_DM_01132, SWS_DM_01140, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ClientAuthentication is not copy assignable.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_copy_assignable with ClientAuthentication as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns false.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_copy_assignable with ClientAuthentication as template type.
///    2. Verify that the function returns false.
///
///@endverbatim
TEST( ClientAuthentication, copy_assignment )
{
   EXPECT_FALSE( std::is_copy_assignable<ara::diag::ClientAuthentication>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthentication::move_assignment
///    :id: TS_UT_ClientAuthentication_move_assignment
///    :status: accepted
///    :tests: SWS_DM_01132, SWS_DM_01138, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ClientAuthentication is move assignable.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_move_assignable with ClientAuthentication as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_move_assignable with ClientAuthentication as template type.
///    2. Verify that the function returns true.
///
///@endverbatim
TEST( ClientAuthentication, move_assignment )
{
   EXPECT_TRUE( std::is_move_assignable<ara::diag::ClientAuthentication>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthentication::DiagnosticAuthState
///    :id: TS_UT_ClientAuthentication_DiagnosticAuthState
///    :status: accepted
///    :tests: SWS_DM_01132, SWS_DM_01133, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ClientAuthentication::DiagnosticAuthState is as per specification
///
///    Procedure
///    ~~~~~~~~~
///
///    Assert the values of ClientAuthentication::DiagnosticAuthState enumeration against the specified values.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the assertion succeeds.
///
///    Test Steps
///    ----------
///
///    1. Assert that ClientAuthentication::DiagnosticAuthState::kDeAuthenticated= has value 0.
///    2. Assert that ClientAuthentication::DiagnosticAuthState::kAuthenticated= has value 1.
///@endverbatim
TEST( ClientAuthentication, DiagnosticAuthState )
{
   ASSERT_EQ( 0U, static_cast<uint8_t>( ara::diag::ClientAuthentication::DiagnosticAuthState::kDeAuthenticated ) );
   ASSERT_EQ( 1U, static_cast<uint8_t>( ara::diag::ClientAuthentication::DiagnosticAuthState::kAuthenticated ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthentication::DiagnosticAuthRole
///    :id: TS_UT_ClientAuthentication_DiagnosticAuthRole
///    :status: accepted
///    :tests: SWS_DM_01132, SWS_DM_01134, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ClientAuthentication::DiagnosticAuthRole is as per specification
///
///    Procedure
///    ~~~~~~~~~
///
///    Assert the type of ClientAuthentication::DiagnosticAuthRole is as per specification
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the assertion succeeds.
///
///    Test Steps
///    ----------
///
///    1. Assert that ClientAuthentication::DiagnosticAuthRole is of type ara::core::String
///@endverbatim
TEST( ClientAuthentication, DiagnosticAuthRole )
{
   bool isSame = std::is_same<ara::core::String, ara::diag::ClientAuthentication::DiagnosticAuthRole>::value;

   ASSERT_TRUE( isSame );
}
