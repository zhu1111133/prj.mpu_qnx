#include "gtest/gtest.h"
#include "diag_app_read.h"

#ifndef __QNX__
#ifndef SIOCGDRVSPEC
constexpr int SIOCGDRVSPEC = 0x89F0;  
#endif
#endif

using namespace diagapp;
using namespace testing;

class DiagAppReadTest : public ::testing::Test {
// protected:
//     void SetUp() override {
//         // Setup test environment
//     }

//     void TearDown() override {
//         // Cleanup test environment
//     }
};

TEST_F(DiagAppReadTest, ConstructorWithValidStringView) {
    // Arrange
    ara::core::StringView root_ctx("/test/context");
    
    // Act & Assert - Should not throw
    EXPECT_NO_THROW({
        MyReadWrite readWrite(root_ctx);
    });
}
