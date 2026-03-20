#include "gtest/gtest.h"
#include "typesdefine.hpp"
#include "timehelper.hpp"

namespace {

using bosch::bsw::swupdate::utl::TimeHelper;

TEST(TimeHelperTest, GetCurrentSecondReturnsNonZero)
{
    auto& timeHelper = TimeHelper::Instance();
    auto second = timeHelper.getCurrentSecond();
    
    // Second should be greater than 0
    EXPECT_GT(second, 0u);
}

TEST(TimeHelperTest, GetCurrentMillisecondReturnsNonZero)
{
    auto& timeHelper = TimeHelper::Instance();
    auto millisecond = timeHelper.getCurrentMillisecond();
    
    // Millisecond should be greater than 0
    EXPECT_GT(millisecond, 0u);
}

}  // namespace
