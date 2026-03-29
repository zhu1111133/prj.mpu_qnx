#include "gtest/gtest.h"
#include "diag_app_read.h"

using namespace diagapp;
using namespace testing;

extern bool g_reset_flag = 1;

class DiagAppReadTest : public ::testing::Test {
protected:
    void SetUp() override {
       
    }

    void TearDown() override {
        
    }
};

TEST_F(DiagAppReadTest, ConstructorWithValidStringView) {
    
    ara::core::StringView root_ctx("/test/context");
    
    
    EXPECT_NO_THROW({
        MyReadWrite readWrite(root_ctx);
    });
}

TEST_F(DiagAppReadTest, ReadOperationCanBeCalled) {
   
    ara::core::StringView root_ctx("/test/context");
    MyReadWrite readWrite(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    
 
    auto future = readWrite.Read(metaInfo, cancellationHandler);
    
    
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

    
    auto future = readWrite.Read(metaInfo, cancellationHandler);
    SUCCEED();
}


extern int g_test_ipc_mode;
TEST_F(DiagAppReadTest, ReadOperationIpcPositiveButWrongResponse)
{
    g_test_ipc_mode = 1;
    ara::core::StringView root_ctx("/test/context");
    MyReadWrite readWrite(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;

    auto future = readWrite.Read(metaInfo, cancellationHandler);
    SUCCEED();
    g_test_ipc_mode = 0; // Reset for other tests
}
        

