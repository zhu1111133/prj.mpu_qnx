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
/// @file      IncludeFilesSkeleton_CT.cpp
/// @brief     This component test case is to verify the correctness of the vrte-fs generated skeleton files.
//==============================================================================

// _common.h is included in _proxy.h & _skeleton.h (check SWS_CM_EXT_01004_1)
#include "com/testing/ct/namespacecheck/verifynamespace_skeleton.h"

#include "gtest/gtest.h"

namespace com
{
namespace templates
{
namespace testing
{
/// @brief Skeleton Header Files Component Test
///
/// @page CT_SkeletonHeaderFiles
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: SkeletonHeaderFiles_CT
///     :id: TS_CT_SkeletonHeaderFiles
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
///             inclusion guards (including the SkeletonHeaderFiles).
///
///     .. doxygenpage:: CT_SkeletonHeaderFiles_TestCases
///        :project: VRTE
///
/// @endverbatim
/// @}
class SkeletonHeaderFiles_CT : public ::testing::Test
{
};

/// @page CT_SkeletonHeaderFiles_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// ========= ================================================================================================== ==================================================================================
/// Case      Test Case                                                                                          Expected result
/// ========= ================================================================================================== ==================================================================================
///     1     Check SkeletonHeaderFiles Classes.                                                                    Skeleton, common and ara/com/types Include Guards are defined.
/// ========= ================================================================================================== ==================================================================================
///
/// **Test Steps**
///     1. Check if skeleton, common file & ara/com/types Include Guards are defined
///
/// @endverbatim
/// @}

namespace skeletonguards
{
TEST_F(SkeletonHeaderFiles_CT, CheckIncludeGuards)
{
#if defined(COM_TESTING_CT_NAMESPACECHECK_VERIFYNAMESPACE_SKELETON_H_INCLUDED) \
    && defined(COM_TESTING_CT_NAMESPACECHECK_VERIFYNAMESPACE_H_INCLUDED) && defined(ARA_COM_TYPES_H)
    SUCCEED();
#else
    FAIL();
#endif
}
} // namespace skeletonguards
} // namespace testing
} // namespace templates
} // namespace com
