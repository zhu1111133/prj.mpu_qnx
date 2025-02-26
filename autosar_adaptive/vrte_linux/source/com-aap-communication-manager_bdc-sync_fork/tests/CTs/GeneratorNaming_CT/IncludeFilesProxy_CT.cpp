/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// _common.h is included in _proxy.h & _skeleton.h (check SWS_CM_01004)
#include "com/testing/ct/namespacecheck/verifynamespace_proxy.h"

#include "gtest/gtest.h"

namespace com
{
namespace templates
{
namespace testing
{
///
/// @defgroup CT_ProxyHeaderFiles_Test ProxyHeaderFiles tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProxyHeaderFiles_CT
///     :id: TS_ProxyHeaderFiles
///     :status: accepted
///     :tests: SWS_CM_01002, SWS_CM_01004
///
///         **Test Design**
///             Testing that vrte_fs generated files are created with unique
///             inclusion guards (including the ProxyHeaderFiles).
///
///         .. doxygengroup:: CT_ProxyHeaderFiles_Test_Cases
///             :project: VRTE
/// @endverbatim
class ProxyHeaderFiles_CT : public ::testing::Test
{
};

/// @addtogroup CT_ProxyHeaderFiles_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check ProxyHeaderFiles Classes
///
/// **Test Steps**
///
///     1. Check if proxy, common file & ara/com/types Include Guards are defined
///
/// **Expected Result:**
///
///     1. proxy, common & ara/com/types Include Guards are defined.
///
/// @endverbatim
//@ID{[SWS_CM_01002]}
//@ID{[SWS_CM_01004]}
TEST_F(ProxyHeaderFiles_CT, CheckNamespaceClasses)
{
#if defined(COM_TESTING_CT_NAMESPACECHECK_VERIFYNAMESPACE_PROXY_INCLUDED) \
    && defined(COM_TESTING_CT_NAMESPACECHECK_VERIFYNAMESPACE_H_INCLUDED) && defined(ARA_COM_TYPES_H)
    SUCCEED();
#else
    FAIL();
#endif
}

} // namespace testing
} // namespace templates
} // namespace com
