#include "gtest/gtest.h"
#include "gtest_context.hpp"

#include "version.hpp"

namespace stm
{
namespace testing
{

TEST(Version_Test, GitHash__notNull)
{
    EXPECT_NE(GitHash(), nullptr);
}

}
}
