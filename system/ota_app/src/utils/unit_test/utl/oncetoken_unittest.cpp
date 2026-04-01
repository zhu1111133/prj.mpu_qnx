#include "gtest/gtest.h"
#include "typesdefine.hpp"
#include "oncetoken.hpp"

namespace {

using bosch::bsw::swupdate::utl::OnceToken;

TEST(OnceTokenTest, ConstructorCallsOnConstructed)
{
    bool constructedCalled = false;
    
    {
        OnceToken token([&constructedCalled]() {
            constructedCalled = true;
        });
        
        EXPECT_TRUE(constructedCalled);
    }
}

TEST(OnceTokenTest, DestructorCallsOnDestructed)
{
    bool destructedCalled = false;
    
    {
        OnceToken token([]() {}, [&destructedCalled]() {
            destructedCalled = true;
        });
        
        EXPECT_FALSE(destructedCalled);
    }
    
    // After scope, destructor should have been called
    EXPECT_TRUE(destructedCalled);
}

}  // namespace
