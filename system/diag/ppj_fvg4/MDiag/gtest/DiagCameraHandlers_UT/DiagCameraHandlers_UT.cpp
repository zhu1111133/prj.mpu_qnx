#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "DiagCameraClient.h"
#include "DiagCameraHandlers.h"
#include "Dispacther.h"
#include "DiagType.h"

using ::testing::_;
using ::testing::Return;
using namespace diag::rbcommon::proxy;
using namespace Diag::MDiag::Camera;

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

    T_VdfPayload vendor_request = {1, 2, 0x12, 0x34, 5};
    std::vector<uint8_t> resp;

    EXPECT_CALL(DiagCameraClient::getInstance(), writeCameraRegVal(1, 2, 0x1234, 5, testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<4>(resp), testing::Return(true)));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
}

TEST(DiagCameraHandlerTest, WriteCameraRegisterValue_Failure) {
    // Arrange
    WriteCameraRegisterValue handler;

    T_VdfPayload vendor_request = {1, 2, 0x12, 0x34, 5};
    std::vector<uint8_t> resp;

    EXPECT_CALL(DiagCameraClient::getInstance(), writeCameraRegVal(1, 2, 0x1234, 5, testing::_))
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

    T_VdfPayload vendor_request = {1, 2, 0x12, 0x34};
    std::vector<uint8_t> expectedResp = {0xAB, 0xCD};

    EXPECT_CALL(DiagCameraClient::getInstance(), readCameraRegVal(1, 2, 0x1234, testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<3>(expectedResp), testing::Return(true)));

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

    T_VdfPayload vendor_request = {1, 2, 0x12, 0x34};
    std::vector<uint8_t> resp;

    EXPECT_CALL(DiagCameraClient::getInstance(), readCameraRegVal(1, 2, 0x1234, testing::_))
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

    T_VdfPayload vendor_request = {1};
    std::string expectedResp = "v1.0.0";

    EXPECT_CALL(DiagCameraClient::getInstance(), getCameraFirmware(1, testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<1>(expectedResp), testing::Return(true)));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler(vendor_request, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);
    T_VdfPayload expectedVendorResponse(expectedResp.begin(), expectedResp.end());
    EXPECT_EQ(vendor_response, expectedVendorResponse);
}

TEST(DiagCameraHandlerTest, ReadCameraFirewareVersion_Failure) {
    // Arrange
    ReadCameraFirewareVersion handler;

    T_VdfPayload vendor_request = {1};
    std::string resp;

    EXPECT_CALL(DiagCameraClient::getInstance(), getCameraFirmware(1, testing::_))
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