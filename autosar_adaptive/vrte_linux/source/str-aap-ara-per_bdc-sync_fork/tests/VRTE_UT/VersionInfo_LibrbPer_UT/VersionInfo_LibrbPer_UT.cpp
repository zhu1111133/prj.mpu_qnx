/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "versioninfo-librb-per/VersionInfo_LibrbPer.h"

#include <gtest/gtest.h>

/// \brief Test function VersionInfo_LibrbPer
TEST(VersionInfo_LibrbPerTest, VersionInfo_LibrbPer)
{
    EXPECT_STREQ(VersionInfo_LibrbPer(), "{\"name\":\"librb-Per\",\"version\":\"1.0.0\"}");
}

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
