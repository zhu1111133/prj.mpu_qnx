#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "DiagCameraClient.h"
#include "DiagCameraHandlers.h"
#include "Dispatcher.h"
#include "DiagType.h"

using ::testing::_;
using ::testing::Return;
using namespace diag::rbcommon::proxy;
using namespace Diag::MDiag::Camera;

enum class Request_Type : uint8_t
{   
    CAMERA_LINK_STATUS = 0,
    CAMERA_FIRMWARE,
    READ_CAMERA_REG,
    WRITE_CAMERA_REG,
 
    UNKNOWN_ACTION = 255
};

class DiagCameraHandlerTest : public ::testing::Test {
protected:
    void SetUp() override {
    }

    void TearDown() override {
    }
};

TEST(DiagCameraHandlerTest, WriteCameraRegisterValue_Success) {
    // Arrange

    WriteCameraRegisterValue handler;

    DiagCameraClient& mockClient = DiagCameraClient::getInstance();

    T_VdfPayload vendor_request = {1, 2, 0x12, 0x34, 5};

    std::vector<uint8_t> response = {0x10,0x20};

    EXPECT_CALL(mockClient, cameraDiagInfo(static_cast<uint8_t>(Request_Type::WRITE_CAMERA_REG), vendor_request, testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<2>(response), testing::Return(true)));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request,vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
}

TEST(DiagCameraHandlerTest, WriteCameraRegisterValue_Failure) {
    // Arrange
    WriteCameraRegisterValue handler;
    DiagCameraClient& mockClient = DiagCameraClient::getInstance();

    T_VdfPayload vendor_request = {1, 2, 0x12, 0x34, 5};
    std::vector<uint8_t> resp;

    EXPECT_CALL(mockClient, cameraDiagInfo(static_cast<uint8_t>(Request_Type::WRITE_CAMERA_REG), vendor_request, testing::_))
        .WillOnce(testing::Return(false));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST(DiagCameraHandlerTest, WriteCameraRegisterValue_InvalidRequestLength) {
    // Arrange
    WriteCameraRegisterValue handler;

    T_VdfPayload vendor_request = {1, 2, 0x12, 0x34};  // Less than 5 bytes
    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

// Test cases
TEST(DiagCameraHandlerTest, ReadCameraRegisterValue_Success) {
    // Arrange
    ReadCameraRegisterValue handler;
    DiagCameraClient& mockClient = DiagCameraClient::getInstance();
    T_VdfPayload vendor_request = {1, 2, 0x12, 0x34};
    std::vector<uint8_t> expectedResp = {0xAB, 0xCD};

    EXPECT_CALL(mockClient, cameraDiagInfo(static_cast<uint8_t>(Request_Type::READ_CAMERA_REG), vendor_request, testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<2>(expectedResp), testing::Return(true)));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, expectedResp);
}

TEST(DiagCameraHandlerTest, ReadCameraRegisterValue_Failure) {
    // Arrange
    ReadCameraRegisterValue handler;
    DiagCameraClient& mockClient = DiagCameraClient::getInstance();
    T_VdfPayload vendor_request = {1, 2, 0x12, 0x34};
    std::vector<uint8_t> resp;

    EXPECT_CALL(mockClient, cameraDiagInfo(static_cast<uint8_t>(Request_Type::READ_CAMERA_REG), vendor_request, testing::_))
        .WillOnce(testing::Return(false));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST(DiagCameraHandlerTest, ReadCameraRegisterValue_InvalidRequestLength) {
    // Arrange
    ReadCameraRegisterValue handler;

    T_VdfPayload vendor_request = {1, 2, 0x12};  // Less than 4 bytes
    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

// Test cases
TEST(DiagCameraHandlerTest, ReadCameraFirewareVersion_Success) {
    // Arrange
    ReadCameraFirewareVersion handler;
    DiagCameraClient& mockClient = DiagCameraClient::getInstance();
    T_VdfPayload vendor_request = {1};
    std::vector<uint8_t> expectedResp = {0xAB, 0xCD};

    EXPECT_CALL(mockClient, cameraDiagInfo(static_cast<uint8_t>(Request_Type::CAMERA_FIRMWARE), vendor_request, testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<2>(expectedResp), testing::Return(true)));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    EXPECT_EQ(vendor_response, expectedResp);
}

TEST(DiagCameraHandlerTest, ReadCameraFirewareVersion_Failure) {
    // Arrange
    ReadCameraFirewareVersion handler;
    DiagCameraClient& mockClient = DiagCameraClient::getInstance();
    T_VdfPayload vendor_request = {1};
    std::string resp;

    EXPECT_CALL(mockClient, cameraDiagInfo(static_cast<uint8_t>(Request_Type::CAMERA_FIRMWARE), vendor_request, testing::_))
        .WillOnce(testing::Return(false));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST(DiagCameraHandlerTest, ReadCameraFirewareVersion_EmptyRequest) {
    // Arrange
    ReadCameraFirewareVersion handler;

    T_VdfPayload vendor_request;  // Empty request
    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}