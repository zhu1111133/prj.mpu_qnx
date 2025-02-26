//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================
//
/// @file      IncludeFilesProxy_CT.cpp
/// @brief     This component test case is to verify the correctness of the vrte-fs generated proxy files.
//==============================================================================

// _common.h is included in _proxy.h & _skeleton.h (check SWS_CM_EXT_01004_1)
#include "com/testing/ct/namespacecheck/verifynamespace_proxy.h"

#include "gtest/gtest.h"

namespace com
{
namespace templates
{
namespace testing
{
/// @brief Proxy Header Files Component Test
///
/// @page CT_ProxyHeaderFiles
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProxyHeaderFiles_CT
///     :id: TS_CT_ProxyHeaderFiles
///     :status: accepted
///     :tests: SWS_CM_EXT_01002_1, SWS_CM_EXT_01004_1, SC_COM_GEN_SERVICE_IF, PUB_COM_PROXY_SKELETON
///     :tags: test_req_based
///
///     **Test Scope**
///
///         This component test is focusing on the generated proxy header files.
///
///     **Test Design**
///
///         Testing that vrte_fs generated files are created with unique
///             inclusion guards (including the ProxyHeaderFiles).
///
///     .. doxygenpage:: CT_ProxyHeaderFiles_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}
class ProxyHeaderFiles_CT : public ::testing::Test
{
};

/// @page CT_ProxyHeaderFiles_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Check ProxyHeaderFiles Classes.                                                                        Proxy, common and ara/com/types Include Guards are defined.
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Check if proxy, common file & ara/com/types Include Guards are defined
///
/// @endverbatim
/// @}

namespace proxyguards
{
TEST_F(ProxyHeaderFiles_CT, CheckNamespaceClasses)
{
#if defined(COM_TESTING_CT_NAMESPACECHECK_VERIFYNAMESPACE_PROXY_INCLUDED) \
    && defined(COM_TESTING_CT_NAMESPACECHECK_VERIFYNAMESPACE_H_INCLUDED) && defined(ARA_COM_TYPES_H)
    SUCCEED();
#else
    FAIL();
#endif
}
} // namespace proxyguards
} // namespace testing
} // namespace templates
} // namespace com
