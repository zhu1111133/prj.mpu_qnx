#include "gtest/gtest.h"
#include "typesdefine.hpp"
#include "lifecyclecounter.hpp"

namespace {

using bosch::bsw::swupdate::utl::LifeCycleCounter;

TEST(LifeCycleCounterTest, InstanceReturnsSameSingleton)
{
    auto& a = LifeCycleCounter::Instance();
    auto& b = LifeCycleCounter::Instance();

    EXPECT_EQ(&a, &b);
}

TEST(LifeCycleCounterTest, ReadLifeCycleCounterReturnsZeroOnFreshInit)
{
    auto& counter = LifeCycleCounter::Instance();

    EXPECT_EQ(counter.readLifeCycleCounter(), 0u);
}

}  // namespace
