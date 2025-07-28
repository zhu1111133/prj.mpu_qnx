// Unit(s) under Test
#include "com/testing/ct/s2s/iappcts2s_common.h"

// Other includes
#include "gtest/gtest.h"

namespace com
{
namespace templates
{
namespace testing
{
using namespace com::testing::ct::s2s;
using namespace ::testing;

///
/// @defgroup CT_CommonIntf_tests Common Templates tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CT_CommonIntf
///     :id: TS_CommonIntf
///     :status: accepted
///     :tests: SC_COM_GEN_SERVICE_IF
///
///         **Test Design**
///             Test that GetMajorVersion and GetMinorVersion are working correctly.
///
///         **Test Steps**
///             1. Call GetMajorVersion and GetMinorVersion
///             2. Verify major version and minor version
///
///         .. doxygengroup:: CT_CommonIntf_Test_Cases
///             :project: VRTE
/// @endverbatim
class CT_CommonIntf : public ::testing::Test
{
public:
    CT_CommonIntf()
    {
    }
};

/// @addtogroup CT_CommonIntf_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call GetMajorVersion and GetMinorVersion**
///
/// **Expected Result:**
///     1. Major version and minor version are correct.
///
/// @endverbatim
TEST_F(CT_CommonIntf, TestGetMajorMinorVersion)
{
    uint8_t majorVer  = IAppCTS2S::GetMajorVersion();
    uint32_t minorVer = IAppCTS2S::GetMinorVersion();

    EXPECT_EQ(majorVer, 1);
    EXPECT_EQ(minorVer, 0);
}

} // namespace testing
} // namespace templates
} // namespace com
