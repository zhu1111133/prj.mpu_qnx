#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "diag_app_read.h"
#include "test_utilities.h"

using namespace diagapp;
using namespace testing;

class DiagAppReadTest : public diagapp_test::DataIdentifierTestBase {
protected:
    void SetUp() override {
        DataIdentifierTestBase::SetUp();
        test_root_ctx_ = "/test/context";
    }

    void TearDown() override {
        DataIdentifierTestBase::TearDown();
    }

    ara::core::StringView test_root_ctx_;
};

// MyReadWrite_DID_F120 Tests
TEST_F(DiagAppReadTest, MyReadWrite_DID_F120_ConstructorInitializesCorrectly) {
    // Arrange & Act
    MyReadWrite_DID_F120 did_f120(test_root_ctx_);
    
    // Assert - Verify instance path is constructed correctly
    auto instance = did_f120.GetInstance();
    std::string expected_path = std::string(test_root_ctx_.data()) + 
                               "/diag_app_ApplicationComponent/pMyPort";
    EXPECT_STREQ(instance.GetPath().c_str(), expected_path.c_str());
}

TEST_F(DiagAppReadTest, MyReadWrite_DID_F120_ReadReturnsFixedValue) {
    // Arrange
    MyReadWrite_DID_F120 did_f120(test_root_ctx_);
    auto meta_info = CreateStandardMetaInfo();
    auto cancellation_handler = CreateCancellationHandler();
    
    // Capture stdout
    testing::internal::CaptureStdout();
    
    // Act
    auto future = did_f120.Read(meta_info, cancellation_handler);
    
    // Assert
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_THAT(output, HasSubstr("[INFO] Read operation called"));
    EXPECT_THAT(output, HasSubstr("[INFO] Returning value: 4"));
    
    // Verify the future contains the expected value
    auto result = future.get();
    VerifyOutputValue(result, 0x04);
}

TEST_F(DiagAppReadTest, MyReadWrite_DID_F120_ReentrancyTypesSetCorrectly) {
    // Arrange & Act
    MyReadWrite_DID_F120 did_f120(test_root_ctx_);
    
    // Assert
    auto reentrancy_types = did_f120.GetReentrancyTypes();
    VerifyReentrancyTypes(reentrancy_types);
}

// MyReadWrite_DID_F122 Tests
TEST_F(DiagAppReadTest, MyReadWrite_DID_F122_ConstructorInitializesCorrectly) {
    // Arrange & Act
    MyReadWrite_DID_F122 did_f122(test_root_ctx_);
    
    // Assert - Verify instance path is constructed correctly
    auto instance = did_f122.GetInstance();
    std::string expected_path = std::string(test_root_ctx_.data()) + 
                               "/diag_app_ApplicationComponent/pETASPort";
    EXPECT_STREQ(instance.GetPath().c_str(), expected_path.c_str());
}

TEST_F(DiagAppReadTest, MyReadWrite_DID_F122_ReadReturnsFixedValue) {
    // Arrange
    MyReadWrite_DID_F122 did_f122(test_root_ctx_);
    auto meta_info = CreateStandardMetaInfo();
    auto cancellation_handler = CreateCancellationHandler();
    
    // Capture stdout
    testing::internal::CaptureStdout();
    
    // Act
    auto future = did_f122.Read(meta_info, cancellation_handler);
    
    // Assert
    std::string output = testing::internal::GetCapturedStdout();
    EXPECT_THAT(output, HasSubstr("[INFO] Read operation called"));
    EXPECT_THAT(output, HasSubstr("[INFO] Returning value: 4"));
    
    // Verify the future contains the expected value
    auto result = future.get();
    VerifyOutputValue(result, 0x04);
}

TEST_F(DiagAppReadTest, MyReadWrite_DID_F122_ReentrancyTypesSetCorrectly) {
    // Arrange & Act
    MyReadWrite_DID_F122 did_f122(test_root_ctx_);
    
    // Assert
    auto reentrancy_types = did_f122.GetReentrancyTypes();
    VerifyReentrancyTypes(reentrancy_types);
}

// Comparative Tests
TEST_F(DiagAppReadTest, BothClassesHaveDifferentInstancePaths) {
    // Arrange & Act
    MyReadWrite_DID_F120 did_f120(test_root_ctx_);
    MyReadWrite_DID_F122 did_f122(test_root_ctx_);
    
    // Assert
    auto instance_f120 = did_f120.GetInstance();
    auto instance_f122 = did_f122.GetInstance();
    
    EXPECT_STRNE(instance_f120.GetPath().c_str(), instance_f122.GetPath().c_str());
    EXPECT_THAT(instance_f120.GetPath().c_str(), HasSubstr("pMyPort"));
    EXPECT_THAT(instance_f122.GetPath().c_str(), HasSubstr("pETASPort"));
}

TEST_F(DiagAppReadTest, BothClassesReturnSameValue) {
    // Arrange
    MyReadWrite_DID_F120 did_f120(test_root_ctx_);
    MyReadWrite_DID_F122 did_f122(test_root_ctx_);
    auto meta_info = CreateStandardMetaInfo();
    auto cancellation_handler = CreateCancellationHandler();
    
    // Act
    auto future_f120 = did_f120.Read(meta_info, cancellation_handler);
    auto future_f122 = did_f122.Read(meta_info, cancellation_handler);
    
    // Assert
    auto result_f120 = future_f120.get();
    auto result_f122 = future_f122.get();
    
    EXPECT_EQ(result_f120.value, result_f122.value);
    EXPECT_EQ(result_f120.value, 0x04);
    EXPECT_EQ(result_f122.value, 0x04);
}

// Edge Cases for Both Classes
TEST_F(DiagAppReadTest, BothClassesHandleEmptyContext) {
    // Arrange
    ara::core::StringView empty_ctx("");
    
    // Act & Assert
    EXPECT_NO_THROW({
        MyReadWrite_DID_F120 did_f120(empty_ctx);
        MyReadWrite_DID_F122 did_f122(empty_ctx);
        
        // Should still create valid instance paths
        EXPECT_FALSE(did_f120.GetInstance().GetPath().empty());
        EXPECT_FALSE(did_f122.GetInstance().GetPath().empty());
    });
}

TEST_F(DiagAppReadTest, BothClassesHandleLongContext) {
    // Arrange
    std::string long_path(500, 'x');
    ara::core::StringView long_ctx(long_path);
    
    // Act & Assert
    EXPECT_NO_THROW({
        MyReadWrite_DID_F120 did_f120(long_ctx);
        MyReadWrite_DID_F122 did_f122(long_ctx);
        
        // Instance paths should contain the long context
        EXPECT_THAT(did_f120.GetInstance().GetPath().c_str(), HasSubstr("pMyPort"));
        EXPECT_THAT(did_f122.GetInstance().GetPath().c_str(), HasSubstr("pETASPort"));
    });
}

// Performance Tests for Both Classes
TEST_F(DiagAppReadTest, BothClassesHandleMultipleReads) {
    // Arrange
    MyReadWrite_DID_F120 did_f120(test_root_ctx_);
    MyReadWrite_DID_F122 did_f122(test_root_ctx_);
    auto meta_info = CreateStandardMetaInfo();
    auto cancellation_handler = CreateCancellationHandler();
    
    const int iterations = 50;
    
    // Act & Assert - Multiple rapid reads should not fail for either class
    for (int i = 0; i < iterations; ++i) {
        EXPECT_NO_THROW({
            auto future_f120 = did_f120.Read(meta_info, cancellation_handler);
            auto future_f122 = did_f122.Read(meta_info, cancellation_handler);
            
            auto result_f120 = future_f120.get();
            auto result_f122 = future_f122.get();
            
            EXPECT_EQ(result_f120.value, 0x04);
            EXPECT_EQ(result_f122.value, 0x04);
        });
    }
}

// Test Constructor Logging
TEST_F(DiagAppReadTest, BothClassesLogConstructorCalls) {
    // Capture stdout
    testing::internal::CaptureStdout();
    
    // Arrange & Act
    MyReadWrite_DID_F120 did_f120(test_root_ctx_);
    MyReadWrite_DID_F122 did_f122(test_root_ctx_);
    
    // Assert
    std::string output = testing::internal::GetCapturedStdout();
    
    // Should see constructor logs for both instances
    EXPECT_THAT(output, HasSubstr("[INFO] MyReadWrite constructor called"));
}

// Test MetaInfo and CancellationHandler Ignored Properly
TEST_F(DiagAppReadTest, BothClassesIgnoreParameters) {
    // Arrange
    MyReadWrite_DID_F120 did_f120(test_root_ctx_);
    MyReadWrite_DID_F122 did_f122(test_root_ctx_);
    
    // Create meta info with some values
    ara::diag::MetaInfo meta_info;
    meta_info.SetValue("key1", "value1");
    meta_info.SetValue("key2", "value2");
    
    // Create cancellation handler
    ara::diag::CancellationHandler cancellation_handler;
    
    // Act & Assert - Should handle without issues despite parameter values
    EXPECT_NO_THROW({
        auto future_f120 = did_f120.Read(meta_info, cancellation_handler);
        auto future_f122 = did_f122.Read(meta_info, cancellation_handler);
        
        auto result_f120 = future_f120.get();
        auto result_f122 = future_f122.get();
        
        EXPECT_EQ(result_f120.value, 0x04);
        EXPECT_EQ(result_f122.value, 0x04);
    });
}

// Test Multiple Instances
TEST_F(DiagAppReadTest, MultipleInstancesIndependent) {
    // Arrange
    ara::core::StringView ctx1("/context1");
    ara::core::StringView ctx2("/context2");
    
    // Act
    MyReadWrite_DID_F120 instance1(ctx1);
    MyReadWrite_DID_F120 instance2(ctx2);
    MyReadWrite_DID_F122 instance3(ctx1);
    MyReadWrite_DID_F122 instance4(ctx2);
    
    // Assert - All instances should be independent
    EXPECT_STRNE(instance1.GetInstance().GetPath().c_str(), 
                 instance2.GetInstance().GetPath().c_str());
    EXPECT_STRNE(instance3.GetInstance().GetPath().c_str(), 
                 instance4.GetInstance().GetPath().c_str());
}

// Test with different context formats
TEST_F(DiagAppReadTest, DifferentContextFormats) {
    // Test various context formats
    std::vector<std::string> test_contexts = {
        "/simple",
        "/path/with/multiple/levels",
        "/path/with_underscores",
        "/path/with-dashes",
        "/path/with.numbers123"
    };
    
    for (const auto& context : test_contexts) {
        ara::core::StringView ctx(context);
        
        EXPECT_NO_THROW({
            MyReadWrite_DID_F120 did_f120(ctx);
            MyReadWrite_DID_F122 did_f122(ctx);
            
            // Verify instances are created with correct paths
            EXPECT_THAT(did_f120.GetInstance().GetPath().c_str(), HasSubstr("pMyPort"));
            EXPECT_THAT(did_f122.GetInstance().GetPath().c_str(), HasSubstr("pETASPort"));
        });
    }
}