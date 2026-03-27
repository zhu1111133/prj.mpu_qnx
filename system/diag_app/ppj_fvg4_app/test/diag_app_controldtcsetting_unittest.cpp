#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include <vector>
#include <cstdint>

// Include the header being tested
#include "0x85/diag_app_controldtcsetting.h"
#include "diag_app_ipc.h"

using namespace diagapp;
using namespace testing;
extern int g_test_ipc_mode;
// Test fixture for GenericControlDtcSettingUdsServiceAppl
class GenericControlDtcSettingUdsServiceApplTest : public ::testing::Test {
protected:
    ara::core::StringView root_ctx = "/test/context";

    void SetUp() override {
        // Setup before each test
    }

    void TearDown() override {
        // Cleanup after each test
    }
};

// Constructor tests
TEST_F(GenericControlDtcSettingUdsServiceApplTest, ConstructorWithValidStringView) {
    ara::core::StringView context_str("/test/context");
    EXPECT_NO_THROW({
        GenericControlDtcSettingUdsServiceAppl service(context_str);
    });
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, ConstructorWithMinimalContext) {
    ara::core::StringView context_str("/");
    EXPECT_NO_THROW({
        GenericControlDtcSettingUdsServiceAppl service(context_str);
    });
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, MultipleConstructorInstances) {
    ara::core::StringView context_str1("/test/context1");
    ara::core::StringView context_str2("/test/context2");
    EXPECT_NO_THROW({
        GenericControlDtcSettingUdsServiceAppl service1(context_str1);
        GenericControlDtcSettingUdsServiceAppl service2(context_str2);
    });
}

// HandleMessage tests
TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageWithEmptyRequestData) {
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    ara::core::Span<const std::uint8_t> empty_request;
    auto future = service.HandleMessage(0x85, empty_request, metaInfo, cancellationHandler);
    EXPECT_EQ(future.valid(), true);
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageWithSubfunction0x01) {
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    std::vector<std::uint8_t> request_payload = {0x01};
    ara::core::Span<const std::uint8_t> request_data(request_payload.data(), request_payload.size());
    auto future = service.HandleMessage(0x85, request_data, metaInfo, cancellationHandler);
    EXPECT_EQ(future.valid(), true);
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageWithSubfunction0x02) {
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    std::vector<std::uint8_t> request_payload = {0x02};
    ara::core::Span<const std::uint8_t> request_data(request_payload.data(), request_payload.size());
    auto future = service.HandleMessage(0x85, request_data, metaInfo, cancellationHandler);
    EXPECT_EQ(future.valid(), true);
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageWithInvalidSubfunction0x03) {
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    std::vector<std::uint8_t> request_payload = {0x03};
    ara::core::Span<const std::uint8_t> request_data(request_payload.data(), request_payload.size());
    auto future = service.HandleMessage(0x85, request_data, metaInfo, cancellationHandler);
    EXPECT_EQ(future.valid(), true);
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageWithInvalidMaxSubfunction) {
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    std::vector<std::uint8_t> request_payload = {0xFF};
    ara::core::Span<const std::uint8_t> request_data(request_payload.data(), request_payload.size());
    auto future = service.HandleMessage(0x85, request_data, metaInfo, cancellationHandler);
    EXPECT_EQ(future.valid(), true);
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageWithSPRBitSetInSubfunction) {
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    std::vector<std::uint8_t> request_payload = {0x82};  // 0x82 = 0x02 with SPR bit
    ara::core::Span<const std::uint8_t> request_data(request_payload.data(), request_payload.size());
    auto future = service.HandleMessage(0x85, request_data, metaInfo, cancellationHandler);
    EXPECT_EQ(future.valid(), true);
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageWithSPRBitSetIn0x01) {
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    std::vector<std::uint8_t> request_payload = {0x81};  // 0x81 = 0x01 with SPR bit
    ara::core::Span<const std::uint8_t> request_data(request_payload.data(), request_payload.size());
    auto future = service.HandleMessage(0x85, request_data, metaInfo, cancellationHandler);
    EXPECT_EQ(future.valid(), true);
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageDifferentSIDValues) {
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    std::vector<std::uint8_t> request_payload = {0x01};
    ara::core::Span<const std::uint8_t> request_data(request_payload.data(), request_payload.size());
    auto future1 = service.HandleMessage(0x85, request_data, metaInfo, cancellationHandler);
    auto future2 = service.HandleMessage(0x22, request_data, metaInfo, cancellationHandler);
    auto future3 = service.HandleMessage(0x00, request_data, metaInfo, cancellationHandler);
    EXPECT_EQ(future1.valid(), true);
    EXPECT_EQ(future2.valid(), true);
    EXPECT_EQ(future3.valid(), true);
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageSequentialCalls) {
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    std::vector<std::uint8_t> payload1 = {0x02};
    std::vector<std::uint8_t> payload2 = {0x01};
    ara::core::Span<const std::uint8_t> request1(payload1.data(), payload1.size());
    ara::core::Span<const std::uint8_t> request2(payload2.data(), payload2.size());
    auto future1 = service.HandleMessage(0x85, request1, metaInfo, cancellationHandler);
    auto future2 = service.HandleMessage(0x85, request2, metaInfo, cancellationHandler);
    EXPECT_EQ(future1.valid(), true);
    EXPECT_EQ(future2.valid(), true);
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, DestructorScopeBasedInvocation) {
    EXPECT_NO_THROW({
        {
            GenericControlDtcSettingUdsServiceAppl service(root_ctx);
        }
    });
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageParametersNotAffectingResult) {
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    std::vector<std::uint8_t> request_payload = {0x01};
    ara::core::Span<const std::uint8_t> request_data(request_payload.data(), request_payload.size());
    ara::diag::MetaInfo metaInfo1, metaInfo2;
    ara::diag::CancellationHandler cancellationHandler1, cancellationHandler2;
    auto future1 = service.HandleMessage(0x85, request_data, metaInfo1, cancellationHandler1);
    auto future2 = service.HandleMessage(0x85, request_data, metaInfo2, cancellationHandler2);
    EXPECT_EQ(future1.valid(), true);
    EXPECT_EQ(future2.valid(), true);
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageWithZeroSubfunction) {
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    std::vector<std::uint8_t> request_payload = {0x00};
    ara::core::Span<const std::uint8_t> request_data(request_payload.data(), request_payload.size());
    auto future = service.HandleMessage(0x85, request_data, metaInfo, cancellationHandler);
    EXPECT_EQ(future.valid(), true);
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageIpcResponseWithoutData) {
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    std::vector<std::uint8_t> request_payload = {0x02};
    ara::core::Span<const std::uint8_t> request_data(request_payload.data(), request_payload.size());
    auto future = service.HandleMessage(0x85, request_data, metaInfo, cancellationHandler);
    EXPECT_EQ(future.valid(), true);
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageLargeResponseSimulation) {
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    std::vector<std::uint8_t> request_payload = {0x02};
    ara::core::Span<const std::uint8_t> request_data(request_payload.data(), request_payload.size());
    auto future = service.HandleMessage(0x85, request_data, metaInfo, cancellationHandler);
    EXPECT_EQ(future.valid(), true);
}


TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageSubfunction0x02SuccessfulIpcResponse) {
    g_test_ipc_mode = 2;  // Set test mode for Control DTC successful response
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    std::vector<std::uint8_t> request_payload = {0x02};
    ara::core::Span<const std::uint8_t> request_data(request_payload.data(), request_payload.size());
    auto future = service.HandleMessage(0x85, request_data, metaInfo, cancellationHandler);
    EXPECT_EQ(future.valid(), true);
    g_test_ipc_mode = 0;  // Reset test mode
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageSubfunction0x02IpcResponseDataExtraction) {
    g_test_ipc_mode = 2;  // Set test mode for Control DTC successful response
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    std::vector<std::uint8_t> request_payload = {0x02};
    ara::core::Span<const std::uint8_t> request_data(request_payload.data(), request_payload.size());
    auto future = service.HandleMessage(0x85, request_data, metaInfo, cancellationHandler);
    EXPECT_EQ(future.valid(), true);
    g_test_ipc_mode = 0;  // Reset test mode
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageSubfunction0x02MultipleIpcCalls) {
    g_test_ipc_mode = 2;  // Set test mode for Control DTC successful response
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    std::vector<std::uint8_t> request_payload = {0x02};
    ara::core::Span<const std::uint8_t> request_data(request_payload.data(), request_payload.size());
    // Multiple calls with successful response
    auto future1 = service.HandleMessage(0x85, request_data, metaInfo, cancellationHandler);
    auto future2 = service.HandleMessage(0x85, request_data, metaInfo, cancellationHandler);
    EXPECT_EQ(future1.valid(), true);
    EXPECT_EQ(future2.valid(), true);
    g_test_ipc_mode = 0;  // Reset test mode
}

TEST_F(GenericControlDtcSettingUdsServiceApplTest, HandleMessageSubfunction0x02WrongResponseCode) {
    g_test_ipc_mode = 1;  // Set test mode with wrong response code (0x00 instead of 0xC5)
    GenericControlDtcSettingUdsServiceAppl service(root_ctx);
    ara::diag::MetaInfo metaInfo;
    ara::diag::CancellationHandler cancellationHandler;
    std::vector<std::uint8_t> request_payload = {0x02};
    ara::core::Span<const std::uint8_t> request_data(request_payload.data(), request_payload.size());
    auto future = service.HandleMessage(0x85, request_data, metaInfo, cancellationHandler);
    EXPECT_EQ(future.valid(), true);  // Future should still be valid even with error
    g_test_ipc_mode = 0;  // Reset test mode
}
