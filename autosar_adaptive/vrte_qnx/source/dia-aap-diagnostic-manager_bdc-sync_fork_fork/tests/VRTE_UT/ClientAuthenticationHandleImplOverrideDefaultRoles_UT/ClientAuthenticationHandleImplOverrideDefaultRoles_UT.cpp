//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <ara/diag/internal/ClientAuthenticationHandleImplOverrideDefaultRoles.h>

#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>

#include <gtest/gtest.h>

///@verbatim embed:rst:leading-slashes
///.. test_spec:: ClientAuthenticationHandleImplOverrideDefaultRoles_UT
///    :id: ClientAuthenticationHandleImplOverrideDefaultRoles_UT
///    :status: accepted
///
///    Test_equi_class / Test_boundary - Equivalence Classes and Boundaries of Interfaces with Test Case
///    =================================================================================================
///
///      * ClientAuthenticationHandleImplOverrideDefaultRoles(uint16_t f_clientSourceAddress, const ara::core::InstanceSpecifier& f_instanceSpecifier)
///         * Test techniques rationale:*
///            * equivalence classes/boundary testing methods are not applicable since the constructor only initializes some members.
///            * requirements based testing method is not applicable as there are no dedicated requirements for the method.
///
///@endverbatim

/// Test construction of ClientAuthenticationHandleImplOverrideDefaultRoles class
TEST( ClientAuthenticationHandleImplOverrideDefaultRoles, constructor )
{
   bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactoryMock araComProxyFactoryMock;
   ara::com::InstanceIdentifier                                       instanceIdentifier { "1" };
   ara::core::InstanceSpecifier                                       instanceSpecifier { "context0/context1/contextN/myPortName" };

   EXPECT_CALL( araComProxyFactoryMock, getSingleProxyHandle( instanceSpecifier ) ).WillOnce( ::testing::Return( ::com::ServiceHandle( instanceIdentifier ) ) );

   ara::diag::ClientAuthenticationHandleImplOverrideDefaultRoles clientAuthenticationHandle { 0xABCD, instanceSpecifier };
}
