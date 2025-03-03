//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <ara/diag/diag_error_domain.h>
#include <ara/diag/internal/ClientAuthenticationHandleImplAuthenticate.h>
#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>
#include <gtest/gtest.h>

using ::testing::_;
using OutputsetDynamicAccessList = bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::OutputsetDynamicAccessList;

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthenticationHandleImplAuthenticate_UT
///    :id: ClientAuthenticationHandleImplAuthenticate_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * ClientAuthenticationHandleImplAuthenticate::ClientAuthenticationHandleImplAuthenticate( uint16_t f_clientSourceAddress, const ara::core::InstanceSpecifier& f_instanceSpecifier )
///         * Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable since the constructor only initializes some members.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ClientAuthenticationHandleImplAuthenticate::~ClientAuthenticationHandleImplAuthenticate() = default;
///         *Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable in this case because the destructor is the default one and
///              it does not have any parameters or any resources to release.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///      * ara::core::Result<void> ClientAuthenticationHandleImplAuthenticate::Set( DiagnosticServiceDynamicAccessList DynamicAccessList )
///         * Input: impl[std::shared_ptr<DiagnosticServiceDynamicAccessList::Impl>]
///            * ValidPtr: Set_success
///            * NullPtr: Set_invalid
///         * Input: DynamicAccessList[DiagnosticServiceDynamicAccessList]
///            * Any: Set_success
///         * Input: status[ara::core::future_status]
///            * kReady: Set_success
///            * kTimeout: Set_timeout
///         * Input: result.HasValue()[bool]
///            * true: Set_success
///            * false: Set_error
///
///         * Test techniques rationale:*
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///            * the method does not use numeric input values, therefore boundary testing is not applicable.
///
///@endverbatim

class ClientAuthenticationHandleImplAuthenticate_UT
   : public ::testing::Test
{
public:
   ClientAuthenticationHandleImplAuthenticate_UT() = default;

   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock                             m_araComProxyFactoryMock;
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::proxy::AuthenticationProxyMock m_authenticationProxyMock;
   ara::com::InstanceIdentifier                                                                   m_instanceIdentifier { "1" };
   ara::core::InstanceSpecifier                                                                   m_instanceSpecifier { "context0/context1/contextN/myPortName" };
};

// Test construction of ClientAuthenticationHandleImplAuthenticate class
TEST_F( ClientAuthenticationHandleImplAuthenticate_UT, constructor )
{
   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( m_instanceSpecifier ) ).WillOnce( ::testing::Return( ::com::ServiceHandle( m_instanceIdentifier ) ) );

   ara::diag::ClientAuthenticationHandleImplAuthenticate clientAuthenticationHandle { 0xABCD, m_instanceSpecifier };
}

/// Test Set method of ClientAuthenticationHandleImplAuthenticate class when impl is not nullptr, future is ready and has a result (success)
///
/// Test Methods:
/// test_equi_class
TEST_F( ClientAuthenticationHandleImplAuthenticate_UT, Set_success )
{
   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( m_instanceSpecifier ) ).WillOnce( ::testing::Return( ::com::ServiceHandle( m_instanceIdentifier ) ) );

   auto                                              impl { std::make_shared<ara::diag::Impl>() };
   ara::diag::DiagnosticServiceDynamicAccessListMock diagnosticServiceDynamicAccessListMock;

   EXPECT_CALL( diagnosticServiceDynamicAccessListMock, getImpl( _ ) ).WillOnce( ::testing::Return( impl ) );
   EXPECT_CALL( *impl, getDynamicAccessList() ).WillOnce( [] ()
   {
      bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessList dynamicList {};

      return dynamicList;
   } );

   OutputsetDynamicAccessList                     output { bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationResult::kSuccess };
   ara::core::Promise<OutputsetDynamicAccessList> promise;

   EXPECT_CALL( m_authenticationProxyMock, setDynamicAccessList( 0xABCD, _ ) ).Times( 1 ).WillOnce( [&promise, output]()
   {
      promise.set_value( output );

      return std::move( promise.get_future() );
   } );

   ara::diag::ClientAuthenticationHandleImplAuthenticate clientAuthenticationHandle { 0xABCD, m_instanceSpecifier };
   ara::diag::DiagnosticServiceDynamicAccessList         list;

   auto result { clientAuthenticationHandle.Set( list ) };

   ASSERT_TRUE( result.HasValue() );
}

/// Test Set method of ClientAuthenticationHandleImplAuthenticate class when impl is nullptr
///
/// Test Methods:
/// test_equi_class
TEST_F( ClientAuthenticationHandleImplAuthenticate_UT, Set_invalid )
{
   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( m_instanceSpecifier ) ).WillOnce( ::testing::Return( ::com::ServiceHandle( m_instanceIdentifier ) ) );

   ara::diag::DiagnosticServiceDynamicAccessListMock diagnosticServiceDynamicAccessListMock;

   EXPECT_CALL( diagnosticServiceDynamicAccessListMock, getImpl( _ ) ).WillOnce( ::testing::Return( nullptr ) );
   EXPECT_CALL( m_authenticationProxyMock, setDynamicAccessList( _, _ ) ).Times( 0 );

   ara::diag::ClientAuthenticationHandleImplAuthenticate clientAuthenticationHandle { 0xABCD, m_instanceSpecifier };
   ara::diag::DiagnosticServiceDynamicAccessList         list;

   auto result { clientAuthenticationHandle.Set( list ) };

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}

/// Test Set method of ClientAuthenticationHandleImplAuthenticate class when impl is not nullptr, future is not read (timeout)
///
/// Test Methods:
/// test_equi_class
TEST_F( ClientAuthenticationHandleImplAuthenticate_UT, Set_timeout )
{
   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( m_instanceSpecifier ) ).WillOnce( ::testing::Return( ::com::ServiceHandle( m_instanceIdentifier ) ) );

   auto                                              impl { std::make_shared<ara::diag::Impl>() };
   ara::diag::DiagnosticServiceDynamicAccessListMock diagnosticServiceDynamicAccessListMock;

   EXPECT_CALL( diagnosticServiceDynamicAccessListMock, getImpl( _ ) ).WillOnce( ::testing::Return( impl ) );
   EXPECT_CALL( *impl, getDynamicAccessList() ).WillOnce( [] ()
   {
      bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessList dynamicList {};

      return dynamicList;
   } );

   ara::core::Promise<OutputsetDynamicAccessList> promise;

   EXPECT_CALL( m_authenticationProxyMock, setDynamicAccessList( 0xABCD, _ ) ).Times( 1 ).WillOnce( [&promise]()
   {
      return std::move( promise.get_future() );
   } );

   ara::diag::ClientAuthenticationHandleImplAuthenticate clientAuthenticationHandle { 0xABCD, m_instanceSpecifier };
   ara::diag::DiagnosticServiceDynamicAccessList         list;

   auto result { clientAuthenticationHandle.Set( list ) };

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( result.Error(), ara::diag::DiagErrc::kBusy );
}

/// Test Set method of ClientAuthenticationHandleImplAuthenticate class when impl is not nullptr, future is ready without result (error)
///
/// Test Methods:
/// test_equi_class
TEST_F( ClientAuthenticationHandleImplAuthenticate_UT, Set_error )
{
   EXPECT_CALL( m_araComProxyFactoryMock, getSingleProxyHandle( m_instanceSpecifier ) ).WillOnce( ::testing::Return( ::com::ServiceHandle( m_instanceIdentifier ) ) );

   auto                                              impl { std::make_shared<ara::diag::Impl>() };
   ara::diag::DiagnosticServiceDynamicAccessListMock diagnosticServiceDynamicAccessListMock;

   EXPECT_CALL( diagnosticServiceDynamicAccessListMock, getImpl( _ ) ).WillOnce( ::testing::Return( impl ) );
   EXPECT_CALL( *impl, getDynamicAccessList() ).WillOnce( [] ()
   {
      bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessList dynamicList {};

      return dynamicList;
   } );

   ara::core::Promise<OutputsetDynamicAccessList> promise;

   EXPECT_CALL( m_authenticationProxyMock, setDynamicAccessList( 0xABCD, _ ) ).Times( 1 ).WillOnce( [&promise]()
   {
      promise.SetError( ara::core::future_errc::broken_promise );

      return std::move( promise.get_future() );
   } );

   ara::diag::ClientAuthenticationHandleImplAuthenticate clientAuthenticationHandle { 0xABCD, m_instanceSpecifier };
   ara::diag::DiagnosticServiceDynamicAccessList         list;

   auto result { clientAuthenticationHandle.Set( list ) };

   ASSERT_FALSE( result.HasValue() );
   ASSERT_EQ( result.Error(), ara::diag::DiagErrc::kGenericError );
}
