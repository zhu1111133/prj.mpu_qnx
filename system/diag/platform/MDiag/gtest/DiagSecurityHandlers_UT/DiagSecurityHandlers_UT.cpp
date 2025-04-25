#include "DiagSecurityClient.h"
#include "DiagSecurityHandlers.h"
#include "DiagType.h"
#include "Dispatcher.h"
#include "mock_pipe.hpp"
#include <gmock/gmock.h>
#include <gtest/gtest.h>
using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SaveArg;
using ::testing::SetArgPointee;
using ::testing::SetArgReferee;
using namespace diag::rbcommon::proxy;
using namespace Diag::MDiag::Security;

class DiagSecurityHandlerTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
    }

    void TearDown() override
    {
    }
};

TEST(DiagSecurityHandlerTest, FirewallControl_Fail1)
{
    FirewallControl hander;
    MockPipe& mockPipe = MockPipe::GetDelegatee();

    T_VdfPayload request;
    T_VdfPayload response;

    // request.push_back(1);

    // EXPECT_CALL(mockPipe, popen(_,_)).WillOnce(Return(nullptr));
    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagSecurityHandlerTest, FirewallControl_Fail2)
{
    FirewallControl hander;
    MockPipe& mockPipe = MockPipe::GetDelegatee();

    T_VdfPayload request;
    T_VdfPayload response;

    request.push_back(2);

    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagSecurityHandlerTest, FirewallControl_Fail3)
{
    FirewallControl hander;
    MockPipe& mockPipe = MockPipe::GetDelegatee();

    T_VdfPayload request;
    T_VdfPayload response;

    request.push_back(1);

    EXPECT_CALL(mockPipe, popen(_,_)).WillOnce(Return(nullptr));
    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagSecurityHandlerTest, FirewallControl_Success_on)
{
    FirewallControl hander;
    MockPipe& mockPipe = MockPipe::GetDelegatee();

    T_VdfPayload request;
    T_VdfPayload response;
    FILE pipeFile;

    request.push_back(0);

    EXPECT_CALL(mockPipe, popen(_,_)).WillOnce(Return(&pipeFile));
    EXPECT_CALL(mockPipe, fread(_,_,_,_)).WillOnce(Return(0));
    EXPECT_CALL(mockPipe, pclose(_)).WillOnce(Return(0));
    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);

    EXPECT_CALL(mockPipe, popen(_,_)).WillOnce(Return(&pipeFile));
    EXPECT_CALL(mockPipe, fread(_,_,_,_)).WillOnce(Return(10));
    EXPECT_CALL(mockPipe, pclose(_)).WillOnce(Return(0));
    retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);

    EXPECT_CALL(mockPipe, popen(_,_)).WillOnce(Return(&pipeFile));
    EXPECT_CALL(mockPipe, fread(_,_,_,_)).WillOnce(Return(10));
    EXPECT_CALL(mockPipe, pclose(_)).WillOnce(Return(-1));
    retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagSecurityHandlerTest, FirewallControl_Success_off)
{
    FirewallControl hander;
    MockPipe& mockPipe = MockPipe::GetDelegatee();

    T_VdfPayload request;
    T_VdfPayload response;
    FILE pipeFile;

    request.push_back(1);

    EXPECT_CALL(mockPipe, popen(_,_)).WillOnce(Return(&pipeFile));
    EXPECT_CALL(mockPipe, fread(_,_,_,_)).WillOnce(Return(10));
    EXPECT_CALL(mockPipe, pclose(_)).WillOnce(Return(0));
    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagSecurityHandlerTest, SetLifeCycle_Success) {
    // Arrange

    SetLifeCycle handler;

    DiagSecurityClient& mockClient = DiagSecurityClient::getInstance();

    T_VdfPayload vendor_request = {1, 2, 0x12, 0x34, 5};

    EXPECT_CALL(mockClient, SetLifecycle(vendor_request))
        .WillOnce(testing::DoAll(testing::Return(true)));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request,vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
}

TEST(DiagSecurityHandlerTest, SetLifeCycle_Failure) {
    // Arrange
    SetLifeCycle handler;
    DiagSecurityClient& mockClient = DiagSecurityClient::getInstance();

    T_VdfPayload vendor_request = {1, 2, 0x12, 0x34, 2};
    std::vector<uint8_t> resp;

    EXPECT_CALL(mockClient, SetLifecycle(vendor_request))
        .WillOnce(testing::Return(false));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST(DiagSecurityHandlerTest, GetLifeCycle_Success) {
    // Arrange

    GetLifeCycle handler;

    DiagSecurityClient& mockClient = DiagSecurityClient::getInstance();

    T_VdfPayload vendor_request;
    uint8_t lifecycleValue = 0x01;
    EXPECT_CALL(mockClient, GetLifecycle(testing::_))
        .WillOnce(testing::Invoke([&](uint8_t& resp) {
            resp = lifecycleValue;  // Set the response
            return true;  // Simulate success
        }));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request,vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response[0], lifecycleValue);
    EXPECT_EQ(vendor_response.size(), 1);
}

TEST(DiagSecurityHandlerTest, GetLifeCycle_Failure) {
    // Arrange
    GetLifeCycle handler;
    DiagSecurityClient& mockClient = DiagSecurityClient::getInstance();

    T_VdfPayload vendor_request;

    EXPECT_CALL(mockClient, GetLifecycle(testing::_))
        .WillOnce(testing::Return(false));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
    EXPECT_TRUE(vendor_response.empty());
}

TEST(DiagSecurityHandlerTest, InjectKey_Success) {
    // Arrange

    InjectKey handler;

    DiagSecurityClient& mockClient = DiagSecurityClient::getInstance();

    T_VdfPayload vendor_request = {1, 2, 0x12, 0x34, 5};
    std::vector<uint8_t> expectedResp = {0xAB, 0xCD};
    EXPECT_CALL(mockClient, InjectKey(vendor_request[0],vendor_request,testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<2>(expectedResp)));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request,vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, expectedResp);
}

TEST(DiagSecurityHandlerTest, InjectKey_Success_length) {
    // Arrange

    InjectKey handler;

    DiagSecurityClient& mockClient = DiagSecurityClient::getInstance();

    T_VdfPayload vendor_request = {1, 2, 0x12};
    std::vector<uint8_t> expectedResp = {0xAB, 0xCD};
    EXPECT_CALL(mockClient, InjectKey(vendor_request[0],vendor_request,testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<2>(expectedResp)));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request,vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, expectedResp);
}

TEST(DiagSecurityHandlerTest, InjectKey_RespemptyFailure) {
    // Arrange
    InjectKey handler;

    DiagSecurityClient& mockClient = DiagSecurityClient::getInstance();

    T_VdfPayload vendor_request = {1, 2, 0x12, 0x34, 5};
    std::vector<uint8_t> expectedResp;
    EXPECT_CALL(mockClient, InjectKey(vendor_request[0],vendor_request,testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<2>(expectedResp)));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request,vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST(DiagCameraHandlerTest, InjectKey_EmptyRequest) {
    // Arrange
    InjectKey handler;

    T_VdfPayload vendor_request;  // Empty request
    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST(DiagCameraHandlerTest, InjectKey_InvalidRequestLength) {
    // Arrange
    InjectKey handler;

    T_VdfPayload vendor_request = {1};  // Less than 2 bytes
    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST(DiagSecurityHandlerTest, GetKeyInjectResult_Success) {
    // Arrange

    GetKeyInjectResult handler;

    DiagSecurityClient& mockClient = DiagSecurityClient::getInstance();

    T_VdfPayload vendor_request = {1, 2};
    std::vector<uint8_t> expectedResp = {0xAB, 0xCD};
    EXPECT_CALL(mockClient, GetKeyInjectResult(vendor_request[0],vendor_request[1],testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<2>(expectedResp)));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request,vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, expectedResp);
}

TEST(DiagSecurityHandlerTest, GetKeyInjectResult_RespemptyFailure) {
    // Arrange
    GetKeyInjectResult handler;

    DiagSecurityClient& mockClient = DiagSecurityClient::getInstance();

    T_VdfPayload vendor_request = {1, 2};
    std::vector<uint8_t> expectedResp;
    EXPECT_CALL(mockClient, GetKeyInjectResult(vendor_request[0],vendor_request[1],testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<2>(expectedResp)));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request,vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST(DiagCameraHandlerTest, GetKeyInjectResult_EmptyRequest) {
    // Arrange
    GetKeyInjectResult handler;

    T_VdfPayload vendor_request;  // Empty request
    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST(DiagCameraHandlerTest, GetKeyInjectResult_InvalidRequestLength) {
    // Arrange
    GetKeyInjectResult handler;

    T_VdfPayload vendor_request = {1};  // Less than 2 bytes
    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST(DiagSecurityHandlerTest, GetALLKeyInjectResult_Success) {
    // Arrange

    GetALLKeyInjectResult handler;

    DiagSecurityClient& mockClient = DiagSecurityClient::getInstance();

    std::vector<uint8_t> key_list = {0x01, 0x02, 0x03, 0x04,
                                     0x05, 0x06, 0x07, 0x08};
    std::vector<uint8_t> expectedResp = {0x04, 0x04,0x04,0x04,0x04,0x04,0x04,0x004};
    EXPECT_CALL(mockClient, GetALLKeyInjectResult(key_list,testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<1>(expectedResp), testing::Return(true)));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request,vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, expectedResp);
}

TEST(DiagSecurityHandlerTest, GetALLKeyInjectResult_RespemptyFailure) {
    // Arrange
    GetALLKeyInjectResult handler;

    DiagSecurityClient& mockClient = DiagSecurityClient::getInstance();

    std::vector<uint8_t> key_list = {0x01, 0x02, 0x03, 0x04,
                                     0x05, 0x06, 0x07, 0x08};
    std::vector<uint8_t> expectedResp;
    EXPECT_CALL(mockClient, GetALLKeyInjectResult(key_list,testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<1>(expectedResp), testing::Return(false)));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request,vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}
