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
/// @file      IncludeFiles_CT.cpp
/// @brief     This component test case is to verify the correctness of the vrte-fs generated files.
//==============================================================================

#include "com/testing/ct/namespacecheck/verifynamespace_common.h"

#include "gtest/gtest.h"

namespace com
{
namespace templates
{
namespace testing
{
/// @brief Header Files Component Test
///
/// @page CT_HeaderFiles
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: HeaderFiles_CT
///     :id: TS_CT_HeaderFiles
///     :status: accepted
///     :tests: SWS_CM_EXT_01001_1, SWS_CM_EXT_01012_1, SWS_CM_EXT_01013_1, SC_COM_GEN_SERVICE_IF
///     :tags: test_req_based
///
///     **Test Scope**
///
///         This component test is focusing on the generated header files.
///
///     **Test Design**
///
///         Testing that vrte_fs generated files are created with unique
///             inclusion guards (including the HeaderFiles).
///
///     .. doxygenpage:: CT_HeaderFiles_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}
class HeaderFiles_CT : public ::testing::Test
{
};

/// @page CT_HeaderFiles_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Check HeaderFiles Classes.                                                                            Proxy, skeleton, common and ara/com/types Include Guards are defined.
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Check the files.
///     2. If proxy and skeleton and common file and ara/com/types.h Include Guards are not defined, the check fails.
///
/// @endverbatim
/// @}

namespace includeguards
{
TEST_F(HeaderFiles_CT, CheckIncludeGuards)
{
#if defined(COM_TESTING_CT_NAMESPACECHECK_VERIFYNAMESPACE_H_INCLUDED) && defined(ARA_COM_TYPES_H)
    SUCCEED();
#else
    FAIL();
#endif
}

} // namespace includeguards
} // namespace testing
} // namespace templates
} // namespace com
