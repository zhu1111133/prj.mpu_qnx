#include "gtest/gtest.h"
#include "typesdefine.hpp"
#include "timehelper.hpp"

namespace {

using bosch::bsw::swupdate::utl::TimeHelper;

TEST(TimeHelperTest, GetTimeStrReturnsFormattedString)
{
    auto& th = TimeHelper::Instance();
    const time_t knownTime = 1700000000;
    const auto result = th.getTimeStr("%Y-%m-%d", knownTime);

    EXPECT_NE(result, "%Y-%m-%d");
    EXPECT_EQ(result.size(), 10u);
}

TEST(TimeHelperTest, GetYearOffsetStringReturnsReasonableOffset)
{
    auto& th = TimeHelper::Instance();
    const auto result = th.getYearOffsetString();
    const int offset = std::stoi(result);

    EXPECT_GE(offset, 20);
    EXPECT_LE(offset, 50);
}

}  // namespace
