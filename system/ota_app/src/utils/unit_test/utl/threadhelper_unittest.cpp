#include "gtest/gtest.h"
#include "typesdefine.hpp"
#include "threadhelper.hpp"

namespace {

using bosch::bsw::swupdate::utl::ThreadHelper;

TEST(ThreadHelperTest, GetCurrentThreadIdReturnsValidId)
{
    auto threadId = ThreadHelper::getCurrentThreadId();
    
    // Thread ID should be greater than 0
    EXPECT_GT(threadId, 0u);
}

TEST(ThreadHelperTest, GetThreadNameReturnsNonEmpty)
{
    auto threadName = ThreadHelper::getThreadName();
    
    // Thread name should not be empty
    EXPECT_FALSE(threadName.empty());
}

}  // namespace
