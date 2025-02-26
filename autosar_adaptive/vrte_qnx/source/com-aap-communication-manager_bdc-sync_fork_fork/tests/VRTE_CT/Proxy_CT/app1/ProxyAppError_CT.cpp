//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
//
/// @file      ProxyAppError_CT.cpp
/// @brief     This component test case is to verify the behaviour of the proxy
///            class with respect to application errors.
//==============================================================================

// Unit(s) under Test
#include "com/testing/ct/proxy/iproxycterrorset_proxy.cpp"
#include "com/testing/ct/proxy/iproxyctmultierrordomain_proxy.cpp"
#include "com/testing/ct/proxy/iproxyctsingleerrordomain_proxy.cpp"

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace testing
{
namespace ct
{
namespace proxy
{
using namespace com::testing::ct::proxy::proxy;
using namespace ::testing;

/// @page CT_ProxyAppError
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CT_ProxyAppError
///     :id: TS_CT_ProxyAppError
///     :status: accepted
///     :tests: SWS_CM_EXT_10370, SC_COM_GEN_SERVICE_IF
///     :tags: test_req_based
///
///     **Test Scope**
///
///         This component test is focusing on the behaviour of the proxy with regards
///         to application errors.
///
///     **Test Design**
///
///         Test that Proxy functions are working correctly with regards to
///         application errors.
///
///     .. doxygenpage:: CT_ProxyAppError_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}

/// @page CT_ProxyAppError_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check generated includes of the referenced error domains**
///
/// **Test Steps**
///     #. Check for defined include guards of the error domains via the common header
///        in the proxy header.
///
/// **Expected Result:**
///     #. Include guards of both error domains "Domain1" and "Domain2" exist,
///        as both are referenced in the service interfaces.
/// @endverbatim
/// @ID{[SWS_CM_EXT_10370]}
/// @}
TEST(CT_ProxyAppError, AppErrorIncludes)
{
#if defined(DOMAIN1_ERROR_DOMAIN_HPP) && defined(DOMAIN2_ERROR_DOMAIN_HPP)
    SUCCEED();
#else
    FAIL();
#endif
}

/// @page CT_ProxyAppError_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check generated ResolveErrorCode functions for methods**
///
/// **Test Steps**
///     #. Check back resolution of all modelled possibleApErrors for each method
///     #. Check for COM error upon back resolution of unmodelled possibleApErrors
///
/// **Expected Result:**
///     #. Given the domain ID and condition ID the correct ErrorCode is returned for
///        modelled possibleApErrors.
///     #. A COM error "kCommunicationStackError" is returned for unmodelled
///        possibleApErrors.
/// @endverbatim
/// @}
TEST(CT_ProxyAppError, ResolveErrorCode)
{
    // Check the resolution for all modelled errors of the method "SingleErrorDomain1"
    {
        EXPECT_EQ(ara::core::ErrorCode(com::testing::ct::proxy::domain1::Domain1Errc::error1Domain1),
                  SingleErrorDomain1_ResolveErrorCode(42, 1));
        EXPECT_EQ(ara::core::ErrorCode(com::testing::ct::proxy::domain1::Domain1Errc::error2Domain1),
                  SingleErrorDomain1_ResolveErrorCode(42, 2));
    }

    // Check the resolution for all modelled errors of the method "SingleErrorDomain2"
    {
        EXPECT_EQ(ara::core::ErrorCode(com::testing::ct::proxy::domain2::Domain2Errc::error2Domain2),
                  SingleErrorDomain2_ResolveErrorCode(24, 2));
        EXPECT_EQ(ara::core::ErrorCode(com::testing::ct::proxy::domain2::Domain2Errc::error3Domain2),
                  SingleErrorDomain2_ResolveErrorCode(24, 3));
    }

    // Check for COM error upon resolution for unmodelled error conditions of "SingleErrorDomain1" and "SingleErrorDomain2"
    {
        EXPECT_EQ(ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError),
                  SingleErrorDomain1_ResolveErrorCode(42, 3));
        EXPECT_EQ(ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError),
                  SingleErrorDomain2_ResolveErrorCode(24, 1));
    }

    // Check the resolution for all modelled errors of the method "MultiErrorDomain1"
    {
        EXPECT_EQ(ara::core::ErrorCode(com::testing::ct::proxy::domain1::Domain1Errc::error1Domain1),
                  MultiErrorDomain1_ResolveErrorCode(42, 1));
        EXPECT_EQ(ara::core::ErrorCode(com::testing::ct::proxy::domain2::Domain2Errc::error1Domain2),
                  MultiErrorDomain1_ResolveErrorCode(24, 1));
    }

    // Check the resolution for all modelled errors of the method "MultiErrorDomain2"
    {
        EXPECT_EQ(ara::core::ErrorCode(com::testing::ct::proxy::domain1::Domain1Errc::error2Domain1),
                  MultiErrorDomain2_ResolveErrorCode(42, 2));
        EXPECT_EQ(ara::core::ErrorCode(com::testing::ct::proxy::domain2::Domain2Errc::error3Domain2),
                  MultiErrorDomain2_ResolveErrorCode(24, 3));
    }

    // Check the resolution for unmodelled errors in terms of unknown error domain
    {
        EXPECT_EQ(ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError),
                  MultiErrorDomain2_ResolveErrorCode(5, 3));
        EXPECT_EQ(ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError),
                  MultiErrorDomain2_ResolveErrorCode(10, 1));
    }
}

/// @page CT_ProxyAppError_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check generated ResolveErrorCode functions for a method referencing an error set**
///
/// **Test Steps**
///     #. Check back resolution of all modelled ApApplicationErrors of the error set
///     #. Check for COM error upon back resolution of unmodelled ApApplicationErrors
///
/// **Expected Result:**
///     #. Given the domain ID and condition ID the correct ErrorCode is returned for
///        modelled ApApplicationErrors of the error set.
///     #. A COM error "kCommunicationStackError" is returned for unmodelled
///        ApApplicationErrors.
/// @endverbatim
/// @}
TEST(CT_ProxyAppError, ResolveErrorCodeErrorset)
{
    // Check the resolution for all modelled errors of the error set
    {
        EXPECT_EQ(ara::core::ErrorCode(com::testing::ct::proxy::domain1::Domain1Errc::error1Domain1),
                  ErrorsetMethod_ResolveErrorCode(42, 1));
        EXPECT_EQ(ara::core::ErrorCode(com::testing::ct::proxy::domain1::Domain1Errc::error3Domain1),
                  ErrorsetMethod_ResolveErrorCode(42, 3));
        EXPECT_EQ(ara::core::ErrorCode(com::testing::ct::proxy::domain2::Domain2Errc::error1Domain2),
                  ErrorsetMethod_ResolveErrorCode(24, 1));
        EXPECT_EQ(ara::core::ErrorCode(com::testing::ct::proxy::domain2::Domain2Errc::error3Domain2),
                  ErrorsetMethod_ResolveErrorCode(24, 3));
        EXPECT_EQ(ara::core::ErrorCode(com::testing::ct::proxy::domain3::Domain3Errc::error1Domain3),
                  ErrorsetMethod_ResolveErrorCode(111, 1));
    }

    // Check the resolution of unmodelled errors not part of the error set
    {
        EXPECT_EQ(ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError),
                  ErrorsetMethod_ResolveErrorCode(24, 2));
        EXPECT_EQ(ara::core::ErrorCode(ara::com::ComErrc::kCommunicationStackError),
                  ErrorsetMethod_ResolveErrorCode(42, 2));
    }
}

} // namespace proxy
} // namespace ct
} // namespace testing
} // namespace com
