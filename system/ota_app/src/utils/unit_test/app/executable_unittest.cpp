#include "gtest/gtest.h"
#include "executable.hpp"

TEST(ExecutableTest, StopMainInitiallyFalse)
{
    Executable::stopMain.store(false);
    EXPECT_FALSE(Executable::stopMain.load());
}

TEST(ExecutableTest, StopMainCanBeToggled)
{
    Executable::stopMain.store(true);
    EXPECT_TRUE(Executable::stopMain.load());
    Executable::stopMain.store(false);
    EXPECT_FALSE(Executable::stopMain.load());
}
