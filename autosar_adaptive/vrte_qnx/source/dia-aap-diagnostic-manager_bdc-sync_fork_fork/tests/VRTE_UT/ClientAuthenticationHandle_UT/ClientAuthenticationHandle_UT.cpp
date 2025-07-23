//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <ara/diag/client_authentication_handle.h>
#include <ara/diag/internal/ClientAuthenticationHandleImpl.h>

#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/authentication_proxy.h>
#include <ara/diag/diag_error_domain.h>
#include <gtest/gtest.h>

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthenticationHandle_UT
///    :id: ClientAuthenticationHandle_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * ClientAuthenticationHandle( std::shared_ptr<Impl> f_impl )
///         *Test techniques rationale:*
///            * the method does nothing with its input parameters, it just initializes some members,
///              therefore equivalence classes/boundary test technique could not be applied.
///
///      * ara::core::Result<void> ClientAuthenticationHandle::Refresh() noexcept
///         * Input: m_impl[std::shared_ptr<Impl>]
///            * Valid: refresh
///            * nullptr: refresh_objectNotInitialized
///
///         * Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
////     * ara::core::Result<void> ClientAuthenticationHandle::Revoke() noexcept
///         * Input: m_impl[std::shared_ptr<Impl>]
///            * Valid: revoke
///            * nullptr: revoke_objectNotInitialized
///
///         * Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///      * ara::core::Result<void> ClientAuthenticationHandle::Set( DiagnosticServiceDynamicAccessList list ) noexcept
///         * Input: m_impl[std::shared_ptr<Impl>]
///            * Valid: set
///            * nullptr: set_objectNotInitialized
///
///         * Test techniques rationale:*
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///@endverbatim

class ClientAuthenticationHandle_UT
   : public ::testing::Test
{
public:
   ClientAuthenticationHandle_UT() = default;

   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock                             m_araComProxyFactoryMock;
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::proxy::AuthenticationProxyMock m_authenticationProxyMock;
   ara::com::InstanceIdentifier                                                                   m_instanceIdentifier { "1" };
   ara::core::InstanceSpecifier                                                                   m_instanceSpecifier { "context0/context1/contextN/myPortName" };
};

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthenticationHandle_UT::refresh
///    :id: TS_UT_ClientAuthenticationHandle_UT_refresh
///    :status: accepted
///    :tests: SWS_DM_01145, SWS_DM_01155, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the Refresh API of ClientAuthenticationHandle class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the ClientAuthenticationHandle class and call the Refresh API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that a valid result is received.
///
///    Test Steps
///    ----------
///
///    1. Create instance of ClientAuthenticationHandle class with required parameters.
///    2. Call Refresh API and verify that a valid result is received.
///
///@endverbatim
TEST_F( ClientAuthenticationHandle_UT, refresh )
{
   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( m_instanceSpecifier ) ).WillOnce( ::testing::Return( ::com::ServiceHandle( m_instanceIdentifier ) ) );
   EXPECT_CALL( m_authenticationProxyMock, refresh( 0xABCD ) ).Times( 1 );

   ara::diag::ClientAuthenticationHandle handle( std::make_shared<ara::diag::ClientAuthenticationHandle::Impl>( 0xABCD, m_instanceSpecifier ) );

   EXPECT_TRUE( handle.Refresh().HasValue() );
}

/// Verify that ara::core::Abort is called if Refresh is called with uninitialized ClientAuthenticationHandle object.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST( ClientAuthenticationHandle, refresh_objectNotInitialized )
{
   ara::diag::ClientAuthenticationHandle handle { nullptr };

   EXPECT_DEATH( handle.Refresh(), "ClientAuthenticationHandle object not initialized" );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthenticationHandle_UT::revoke
///    :id: TS_UT_ClientAuthenticationHandle_UT_revoke
///    :status: accepted
///    :tests: SWS_DM_01145, SWS_DM_01154, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the Revoke API of ClientAuthenticationHandle class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the ClientAuthenticationHandle class and call the Revoke API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that a valid result is received.
///
///    Test Steps
///    ----------
///
///    1. Create instance of ClientAuthenticationHandle class with required parameters.
///    2. Call Revoke API and verify that a valid result is received.
///
///@endverbatim
TEST_F( ClientAuthenticationHandle_UT, revoke )
{
   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( m_instanceSpecifier ) ).WillOnce( ::testing::Return( ::com::ServiceHandle( m_instanceIdentifier ) ) );
   EXPECT_CALL( m_authenticationProxyMock, revoke( 0xABCD ) ).Times( 1 );

   ara::diag::ClientAuthenticationHandle handle( std::make_shared<ara::diag::ClientAuthenticationHandle::Impl>( 0xABCD, m_instanceSpecifier ) );

   handle.Revoke();
}

/// Verify that ara::core::Abort is called if Revoke is called with uninitialized ClientAuthenticationHandle object.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST( ClientAuthenticationHandle, revoke_objectNotInitialized )
{
   ara::diag::ClientAuthenticationHandle handle { nullptr };

   EXPECT_DEATH( handle.Revoke(), "ClientAuthenticationHandle object not initialized" );
}

/// Verify that ara::core::Abort is called if Set is called with uninitialized ClientAuthenticationHandle object.
///
/// Test Methods:
/// test_interface, test_equi_class
TEST( ClientAuthenticationHandle, set_objectNotInitialized )
{
   ara::diag::ClientAuthenticationHandle         handle { nullptr };
   ara::diag::DiagnosticServiceDynamicAccessList list;

   EXPECT_DEATH( handle.Set( list ), "ClientAuthenticationHandle object not initialized" );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthenticationHandle_UT::set
///    :id: TS_UT_ClientAuthenticationHandle_UT_set
///    :status: accepted
///    :tests: SWS_DM_01145, SWS_DM_01153, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface, test_equi_class
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test the Set API of ClientAuthenticationHandle class.
///
///    Procedure
///    ~~~~~~~~~
///
///    Create an instance of the ClientAuthenticationHandle class and call the Set API.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that when Set(DynamicAccessList) is called on an object of type ClientAuthenticationHandle, it returns a result with error code kGenericError
///
///    Test Steps
///    ----------
///
///    1. Create instance of ClientAuthenticationHandle class with required parameters.
///    2. Call SetSet(DynamicAccessList) API and verify that an error code kGenericError is received.
///
///@endverbatim
TEST_F( ClientAuthenticationHandle_UT, set )
{
   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( m_instanceSpecifier ) ).WillOnce( ::testing::Return( ::com::ServiceHandle( m_instanceIdentifier ) ) );
   ara::diag::ClientAuthenticationHandle         handle { std::make_shared<ara::diag::ClientAuthenticationHandle::Impl>( 0xABCD, m_instanceSpecifier ) };
   ara::diag::DiagnosticServiceDynamicAccessList list;

   auto result = handle.Set( list );

   EXPECT_TRUE( result.CheckError( ara::diag::DiagErrc::kGenericError ) );
}

/// Test that ClientAuthentication is not default constructible
/// Test Methods:
/// test_interface, test_equi_class
TEST( ClientAuthenticationHandle, defaultConstructor )
{
   EXPECT_FALSE( std::is_default_constructible<ara::diag::ClientAuthenticationHandle>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthenticationHandle::destructor
///    :id: TS_UT_ClientAuthenticationHandle_destructor
///    :status: accepted
///    :tests: SWS_DM_01145, SWS_DM_01147, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ClientAuthenticationHandle is destructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_destructible with ClientAuthenticationHandle as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true
///
///    Test Steps
///    ----------
///
///    1. Call std::is_destructible with ClientAuthenticationHandle as template type.
///    2. Verify that the function returns true.
///
///@endverbatim
TEST( ClientAuthenticationHandle, destructor )
{
   EXPECT_TRUE( std::is_destructible<ara::diag::ClientAuthenticationHandle>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthenticationHandle::copy_constructor
///    :id: TS_UT_ClientAuthenticationHandle_copy_constructor
///    :status: accepted
///    :tests: SWS_DM_01145, SWS_DM_01150, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ClientAuthenticationHandle is not copy constructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_copy_constructible with ClientAuthenticationHandle as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns false
///
///    Test Steps
///    ----------
///
///    1. Call std::is_copy_constructible with ClientAuthenticationHandle as template type.
///    2. Verify that the function returns false.
///
///@endverbatim
TEST( ClientAuthenticationHandle, copy_constructor )
{
   EXPECT_FALSE( std::is_copy_constructible<ara::diag::ClientAuthenticationHandle>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthenticationHandle::move_constructor
///    :id: TS_UT_ClientAuthenticationHandle_move_constructor
///    :status: accepted
///    :tests: SWS_DM_01145, SWS_DM_01148, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ClientAuthenticationHandle is move constructible.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_move_constructible with ClientAuthenticationHandle as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_move_constructible with ClientAuthenticationHandle as template type.
///    2. Verify that the function returns true.
///
///@endverbatim
TEST( ClientAuthenticationHandle, move_constructor )
{
   EXPECT_TRUE( std::is_move_constructible<ara::diag::ClientAuthenticationHandle>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthenticationHandle::copy_assignment
///    :id: TS_UT_ClientAuthenticationHandle_copy_assignment
///    :status: accepted
///    :tests: SWS_DM_01145, SWS_DM_01151, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ClientAuthenticationHandle is not copy assignable.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_copy_assignable with ClientAuthenticationHandle as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns false.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_copy_assignable with ClientAuthenticationHandle as template type.
///    2. Verify that the function returns false.
///
///@endverbatim
TEST( ClientAuthenticationHandle, copy_assignment )
{
   EXPECT_FALSE( std::is_copy_assignable<ara::diag::ClientAuthenticationHandle>() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthenticationHandle::move_assignment
///    :id: TS_UT_ClientAuthenticationHandle_move_assignment
///    :status: accepted
///    :tests: SWS_DM_01145, SWS_DM_01149, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based, test_interface
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that ClientAuthenticationHandle is move assignable.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call std::is_move_assignable with ClientAuthenticationHandle as template type.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns true.
///
///    Test Steps
///    ----------
///
///    1. Call std::is_move_assignable with ClientAuthenticationHandle as template type.
///    2. Verify that the function returns true.
///
///@endverbatim
TEST( ClientAuthenticationHandle, move_assignment )
{
   EXPECT_TRUE( std::is_move_assignable<ara::diag::ClientAuthenticationHandle>() );
}
