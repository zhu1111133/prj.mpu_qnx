#include "gtest/gtest.h"
#include "typesdefine.hpp"
#include "lifecyclecounter.hpp"

namespace {

using bosch::bsw::swupdate::utl::LifeCycleCounter;

TEST(LifeCycleCounterTest, InstanceReturnsSingleton)
{
    auto& instance1 = LifeCycleCounter::Instance();
    auto& instance2 = LifeCycleCounter::Instance();
    
    // Both references should point to the same instance
    EXPECT_EQ(&instance1, &instance2);
}

TEST(LifeCycleCounterTest, ReadLifeCycleCounterDoesNotCrash)
{
    auto& counter = LifeCycleCounter::Instance();
    
    // Should not crash when reading
    counter.readLifeCycleCounter();
    
    SUCCEED();
}

}  // namespace