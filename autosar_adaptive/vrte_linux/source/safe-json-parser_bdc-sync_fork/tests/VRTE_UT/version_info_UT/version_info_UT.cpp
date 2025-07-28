/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include <gtest/gtest.h>
#include "../../versioninfo/VersionInfo_LibrbJsonParser.h"

/// \brief Test function VersionInfo_LibrbJsonParser
TEST(VersionInfo_LibrbJsonParserTest, VersionInfo_LibrbJsonParser)
{
    EXPECT_STREQ(VersionInfo_LibrbJsonParser(), "{\"name\":\"librb-json-parser\",\"version\":\"1.0.0\"}");
}

int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
