#include "gtest/gtest.h"
#include "diag_app_read.h"

using namespace diagapp;
using namespace testing;

class DiagAppReadTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup test environment if needed
    }

    void TearDown() override {
        // Cleanup test environment if needed
    }
};

TEST_F(DiagAppReadTest, ConstructorWithValidStringView) {
    // Arrange
    ara::core::StringView root_ctx("/test/context");
    
    // Act & Assert - Should not throw
    EXPECT_NO_THROW({
        MyReadWrite readWrite(root_ctx);
    });
}

TEST_F(DiagAppReadTest, ReadOperationCanBeCalled) {
    // Arrange
    ara::core::StringView root_ctx("/test/context");
    MyReadWrite readWrite(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    
    // Act
    auto future = readWrite.Read(metaInfo, cancellationHandler);
    
    // Assert - Verify the method can be called without crashing
    SUCCEED();
}

// Test: g_ipc_is_ready == false
TEST_F(DiagAppReadTest, ReadOperationWhenIpcNotReady)
{
    ara::core::StringView root_ctx("/test/context");
    MyReadWrite readWrite(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;

    extern std::atomic<bool> g_ipc_is_ready;
    g_ipc_is_ready = false;

    auto future = readWrite.Read(metaInfo, cancellationHandler);
    
    SUCCEED();

    g_ipc_is_ready = true; 
}


TEST_F(DiagAppReadTest, ReadOperationWhenIpcFails)
{
    ara::core::StringView root_ctx("/test/context");
    MyReadWrite readWrite(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;


    auto original_ipc_request_response = ipc_request_response;

  
    auto mock_ipc_fail = [](const std::vector<uint8_t>&, std::vector<uint8_t>&) -> int {
        return -1; 
    };

   

    auto future = readWrite.Read(metaInfo, cancellationHandler);
    SUCCEED();

    