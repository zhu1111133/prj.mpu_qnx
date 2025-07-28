/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "versioninfo-librb-per/VersionInfo_LibrbPer.h"

#include <gtest/gtest.h>

namespace vers_info_ut
{

/// @brief Unit Tests of the Version Info class implementation
///
/// @page VersInfoUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: VersInfo_UT
///      :id: TS_UT_VERSINFO
///      :status: accepted
///      :tags: test_equiv_class
///
///  **Test Goal:**
///
///  Version Info Framework implementation together with its Functions are
///  tested.
///
/// @endverbatim
/// @}

/// @brief Test function VersionInfo_LibrbPer
TEST(VersionInfo_LibrbPerTest, VersionInfo_LibrbPer)
{
    EXPECT_STREQ(VersionInfo_LibrbPer(), "{\"name\":\"librb-Per\",\"version\":\"1.0.0\"}");
}

}  // namespace vers_info_ut

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
