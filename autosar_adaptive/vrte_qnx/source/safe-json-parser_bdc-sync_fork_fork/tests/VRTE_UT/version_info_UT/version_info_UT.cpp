// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gtest/gtest.h>
#include <versioninfo/VersionInfo_LibrbJsonParser.h>

namespace version_info_ut
{
/// @page VersionInfoUt
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: VersionInfo
///      :id: TS_UT_VERSION_INFO
///      :status: accepted
///      :tags: test_equi_class
///
///  **Test Goal:**
///
///  Checks the VersionIfno_LibRbJsonParser function.
///
/// @endverbatim
/// @}

/// @brief Test function VersionInfo_LibrbJsonParser
/// 
/// **Test Result**: return `{"name": "librb-json-parse", "version": "1.0.0"}`
TEST(VersionInfo_LibrbJsonParserTest, VersionInfo_LibrbJsonParser)
{
    EXPECT_STREQ(VersionInfo_LibrbJsonParser(), "{\"name\":\"librb-json-parser\",\"version\":\"1.0.0\"}");
}

} // namespace version_info_ut

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
