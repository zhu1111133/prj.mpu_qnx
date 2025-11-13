#ifndef TEST_UTILITIES_H_
#define TEST_UTILITIES_H_

#include "dataidentifier_myport.h"
#include "dataidentifier_etasport.h"
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <functional>
#include <vector>

namespace diagapp_test {

class DataIdentifierTestBase : public ::testing::Test {
protected:
    void SetUp() override {
        // Common setup for all data identifier tests
    }

    void TearDown() override {
        // Common cleanup for all data identifier tests
    }

    // Helper method to create standard meta info
    ara::diag::MetaInfo CreateStandardMetaInfo() {
        ara::diag::MetaInfo meta_info;
        // Add any standard meta info values here
        return meta_info;
    }

    // Helper method to create cancellation handler
    ara::diag::CancellationHandler CreateCancellationHandler() {
        return ara::diag::CancellationHandler();
    }

    // Verify output value for MyPort
    void VerifyOutputValue(const DataIdentifier_MyPort::Output& output, int expected_value) {
        EXPECT_EQ(output.value, expected_value);
    }

    // Verify output value for ETASPort
    void VerifyOutputValue(const DataIdentifier_ETASPort::Output& output, int expected_value) {
        EXPECT_EQ(output.value, expected_value);
    }

    // Verify instance path contains expected components
    void VerifyInstancePath(const ara::core::InstanceSpecifier& instance, 
                           const std::string& expected_component) {
        std::string path = instance.GetPath().c_str();
        EXPECT_THAT(path, testing::HasSubstr(expected_component));
    }

    // Verify reentrancy types are all kNot
    void VerifyReentrancyTypes(const std::vector<ara::diag::ReentrancyType>& reentrancy_types) {
        EXPECT_EQ(reentrancy_types.size(), 3);
        for (const auto& type : reentrancy_types) {
            EXPECT_EQ(type, ara::diag::ReentrancyType::kNot);
        }
    }

    // Capture and verify stdout contains expected messages
    void VerifyStdoutContains(const std::function<void()>& function, 
                             const std::vector<std::string>& expected_messages) {
        testing::internal::CaptureStdout();
        function();
        std::string output = testing::internal::GetCapturedStdout();
        
        for (const auto& message : expected_messages) {
            EXPECT_THAT(output, testing::HasSubstr(message));
        }
    }

    // Create test context with specific path
    ara::core::StringView CreateTestContext(const std::string& path) {
        return ara::core::StringView(path);
    }
};

// Mock classes for advanced testing
class MockDataIdentifier_MyPort : public DataIdentifier_MyPort {
public:
    MockDataIdentifier_MyPort(ara::core::InstanceSpecifier instance, 
                             std::initializer_list<ara::diag::ReentrancyType> reentrancy)
        : DataIdentifier_MyPort(instance, reentrancy) {}
    
    MOCK_METHOD(ara::core::Future<Output>, Read, (
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler), (override));
};

class MockDataIdentifier_ETASPort : public DataIdentifier_ETASPort {
public:
    MockDataIdentifier_ETASPort(ara::core::InstanceSpecifier instance, 
                               std::initializer_list<ara::diag::ReentrancyType> reentrancy)
        : DataIdentifier_ETASPort(instance, reentrancy) {}
    
    MOCK_METHOD(ara::core::Future<Output>, Read, (
        const ara::diag::MetaInfo& meta_info,
        ara::diag::CancellationHandler cancellation_handler), (override));
};

} // namespace diagapp_test

#endif // TEST_UTILITIES_H_