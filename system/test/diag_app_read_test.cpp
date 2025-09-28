#include "diag_app_read.h"
#include <gtest/gtest.h>
#include <future>

using namespace diagapp;

// Mock MetaInfo and CancellationHandler since they are not used
namespace ara {
namespace diag {
    struct MetaInfo {};
    struct CancellationHandler {};
} // namespace diag
} // namespace ara

// Test fixture for MyReadWrite
class MyReadWriteTest : public ::testing::Test {
protected:
    std::unique_ptr<MyReadWrite> myReadWrite;

    void SetUp() override {
        myReadWrite = std::make_unique<MyReadWrite>("TestContext");
    }

    void TearDown() override {
        myReadWrite.reset();
    }
};

// Test: Constructor does not throw
TEST_F(MyReadWriteTest, Constructor_NoThrow) {
    EXPECT_NO_THROW(MyReadWrite("AnotherContext"));
}

// Test: Read returns future with correct value
TEST_F(MyReadWriteTest, Read_ReturnsExpectedValue) {
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancelHandler;

    auto future = myReadWrite->Read(metaInfo, cancelHandler);
    ASSERT_EQ(future.wait_for(std::chrono::seconds(1)), std::future_status::ready);

    auto output = future.get();
    EXPECT_EQ(output.value, 0x04);
}
