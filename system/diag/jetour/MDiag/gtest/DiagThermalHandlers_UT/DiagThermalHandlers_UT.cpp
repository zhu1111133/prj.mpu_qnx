#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "DiagThermalClient.h"
#include "DiagThermalHandlers.h"
#include "Dispacther.h"
#include "DiagType.h"

using ::testing::_;
using ::testing::Return;
using namespace diag::rbcommon::proxy;


class DiagThermalHandlerTest : public ::testing::Test {
protected:
    void SetUp() override {
    }

    void TearDown() override {
    }
};


TEST(DiagThermalHandlerTest, ReadSocTemperature_Success) {
    // Arrange

    Diag::MDiag::Thermal::ReadSocTemperature handler;

    vector_OrinTemperatureData orinTempValue = {
        {"Sensor1", 50},
        {"Sensor2", 60}
    };

    EXPECT_CALL(DiagThermalClient::getInstance(), getOrinTemperature(testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<0>(orinTempValue), testing::Return(true)));

    float fsiTempVal = 70.0F;
    EXPECT_CALL(DiagThermalClient::getInstance(), getFSITemperature(Sensor::FSI, testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<1>(fsiTempVal), testing::Return(true)));

    T_VdfPayload vendor_response;
    // Act
    int32_t result = handler.IMessageIdHandler({},vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);

    // Verify the content of vendor_response (you might need to adjust this part based on how vendor_response is accessible)
    std::vector<uint8_t> expectedResponse = {
        0, 90,   // 50 + 40 = 90 -> 0x005A
        0, 100,  // 60 + 40 = 100 -> 0x0064
        0, 110   // 70 + 40 = 110 -> 0x006E
    };
    EXPECT_EQ(vendor_response, expectedResponse);
}

TEST(DiagThermalHandlerTest, ReadSocTemperature_Failure_Orin) {
    // Arrange
    Diag::MDiag::Thermal::ReadSocTemperature handler;

    EXPECT_CALL(DiagThermalClient::getInstance(), getOrinTemperature(testing::_))
        .WillOnce(testing::Return(false));

    T_VdfPayload vendor_response;
    // Act
    int32_t result = handler.IMessageIdHandler({},vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST(DiagThermalHandlerTest, ReadSocTemperature_Failure_FSI) {
    // Arrange
    Diag::MDiag::Thermal::ReadSocTemperature handler;

    vector_OrinTemperatureData orinTempValue = {
        {"Sensor1", 50},
        {"Sensor2", 60}
    };

    EXPECT_CALL(DiagThermalClient::getInstance(), getOrinTemperature(testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<0>(orinTempValue), testing::Return(true)));

    EXPECT_CALL(DiagThermalClient::getInstance(), getFSITemperature(Sensor::FSI, testing::_))
        .WillOnce(testing::Return(false));

    T_VdfPayload vendor_response;
    // Act
    int32_t result = handler.IMessageIdHandler({},vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}

TEST(DiagThermalHandlerTest, ReadUSSHeathStatus_Success) {
    // Arrange

    Diag::MDiag::Thermal::ReadUSSHeathStatus handler;

    OverheatStatus status = OverheatStatus::NORMAL;

    EXPECT_CALL(DiagThermalClient::getInstance(), getOverheatStatus(Sensor::TB185, testing::_))
        .WillOnce(testing::DoAll(testing::SetArgReferee<1>(status), testing::Return(true)));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler({}, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_SUCCESS);

    // Verify the content of vendor_response
    std::vector<uint8_t> expectedResponse = { static_cast<uint8_t>(status) };
    EXPECT_EQ(vendor_response, expectedResponse);
}

TEST(DiagThermalHandlerTest, ReadUSSHeathStatus_Failure) {
    // Arrange

    Diag::MDiag::Thermal::ReadUSSHeathStatus handler;

    EXPECT_CALL(DiagThermalClient::getInstance(), getOverheatStatus(Sensor::TB185, testing::_))
        .WillOnce(testing::Return(false));

    T_VdfPayload vendor_response;

    // Act
    int32_t result = handler.IMessageIdHandler({}, vendor_response);

    // Assert
    EXPECT_EQ(result, eDiaResult::DIA_FAILED);
}