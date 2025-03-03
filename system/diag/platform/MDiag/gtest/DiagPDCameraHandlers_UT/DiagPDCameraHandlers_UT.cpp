#include "DiagLCMClient.h"
#include "DiagPDCameraClient.h"
#include "DiagPDCameraHandlers.h"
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
using namespace Diag::MDiag::PDCamera;

class DiagPDCameraHandlerTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
    }

    void TearDown() override
    {
    }
};

TEST(DiagPDCameraHandlerTest, StartDumpCamera_Success)
{
    StartDumpCamera hander;
    DiagPDCameraClient& mockClient = DiagPDCameraClient::getInstance();

    T_VdfPayload request;
    T_VdfPayload response;

    request.push_back(1);

    EXPECT_CALL(mockClient, dumpCameraYuv(_, _, _)).WillOnce(Return(true));
    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagPDCameraHandlerTest, StartDumpCamera_Fail1)
{
    StartDumpCamera hander;
    DiagPDCameraClient& mockClient = DiagPDCameraClient::getInstance();

    T_VdfPayload request;
    T_VdfPayload response;

    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagPDCameraHandlerTest, StartDumpCamera_Fail2)
{
    StartDumpCamera hander;
    DiagPDCameraClient& mockClient = DiagPDCameraClient::getInstance();

    T_VdfPayload request;
    T_VdfPayload response;

    request.push_back(1);

    EXPECT_CALL(mockClient, dumpCameraYuv(_, _, _)).WillOnce(Return(false));
    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagPDCameraHandlerTest, RequestDumpCameraResult_Success)
{
    RequestDumpCameraResult hander;
    DiagPDCameraClient& mockClient = DiagPDCameraClient::getInstance();

    T_VdfPayload request;
    T_VdfPayload response;

    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagPDCameraHandlerTest, ReadCameraGPIOStatus_Success)
{
    ReadCameraGPIOStatus hander;
    DiagPDCameraClient& mockPDClient = DiagPDCameraClient::getInstance();
    DiagLCMClient& mockLCMClient = DiagLCMClient::getInstance();

    T_VdfPayload request;
    T_VdfPayload response;
    uint8_t mode = static_cast<uint8_t>(ara::sm::SysModeType::kSysModeInvalid);
    PD_CAMERA_GPIO_RESULT gpioStatus;
    gpioStatus.soc1_ser1_pd = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_ser2_pd = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_des2_err_local0 = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_des2_err_local1 = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_des2_err_local2 = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_des2_err_local3 = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_des0_lock = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_des1_lock = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_des2_lock = PD_GPIO_TYPE::HIGH;
    EXPECT_CALL(mockLCMClient, getSystemMode(_)).WillOnce(DoAll(SetArgReferee<0>(mode), Return(true)));
    EXPECT_CALL(mockPDClient, queryGPIOStatus(_)).WillOnce(DoAll(SetArgReferee<0>(gpioStatus), Return(true)));

    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagPDCameraHandlerTest, ReadCameraGPIOStatus_Fail1)
{
    ReadCameraGPIOStatus hander;
    DiagPDCameraClient& mockPDClient = DiagPDCameraClient::getInstance();
    DiagLCMClient& mockLCMClient = DiagLCMClient::getInstance();

    T_VdfPayload request;
    T_VdfPayload response;
    uint8_t mode = static_cast<uint8_t>(ara::sm::SysModeType::kSysModeInvalid);
    PD_CAMERA_GPIO_RESULT gpioStatus;
    gpioStatus.soc1_ser1_pd = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_ser2_pd = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_des2_err_local0 = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_des2_err_local1 = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_des2_err_local2 = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_des2_err_local3 = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_des0_lock = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_des1_lock = PD_GPIO_TYPE::HIGH;
    gpioStatus.soc1_des2_lock = PD_GPIO_TYPE::UNDEFINED;
    EXPECT_CALL(mockLCMClient, getSystemMode(_)).WillOnce(DoAll(SetArgReferee<0>(mode), Return(true)));
    EXPECT_CALL(mockPDClient, queryGPIOStatus(_)).WillOnce(DoAll(SetArgReferee<0>(gpioStatus), Return(true)));

    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagPDCameraHandlerTest, ReadCameraGPIOStatus_Fail2)
{
    ReadCameraGPIOStatus hander;
    DiagPDCameraClient& mockPDClient = DiagPDCameraClient::getInstance();
    DiagLCMClient& mockLCMClient = DiagLCMClient::getInstance();

    T_VdfPayload request;
    T_VdfPayload response;
    uint8_t mode = static_cast<uint8_t>(ara::sm::SysModeType::kSysModeInvalid);

    EXPECT_CALL(mockLCMClient, getSystemMode(_)).WillOnce(DoAll(SetArgReferee<0>(mode), Return(true)));
    EXPECT_CALL(mockPDClient, queryGPIOStatus(_)).WillOnce(Return(false));

    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagPDCameraHandlerTest, ReadCameraGPIOStatus_Fail3)
{
    ReadCameraGPIOStatus hander;
    DiagPDCameraClient& mockPDClient = DiagPDCameraClient::getInstance();
    DiagLCMClient& mockLCMClient = DiagLCMClient::getInstance();

    T_VdfPayload request;
    T_VdfPayload response;
    uint8_t mode = static_cast<uint8_t>(ara::sm::SysModeType::kSysModeDV);

    EXPECT_CALL(mockLCMClient, getSystemMode(_)).WillOnce(DoAll(SetArgReferee<0>(mode), Return(true)));
    // EXPECT_CALL(mockPDClient, queryGPIOStatus(_)).WillOnce(Return(false));

    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagPDCameraHandlerTest, ReadCameraGPIOStatus_Fail4)
{
    ReadCameraGPIOStatus hander;
    DiagPDCameraClient& mockPDClient = DiagPDCameraClient::getInstance();
    DiagLCMClient& mockLCMClient = DiagLCMClient::getInstance();

    T_VdfPayload request;
    T_VdfPayload response;
    EXPECT_CALL(mockLCMClient, getSystemMode(_)).WillOnce(Return(false));

    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagPDCameraHandlerTest, ReadCameraPowerStatus_Success)
{
    ReadCameraPowerStatus hander;
    DiagPDCameraClient& mockPDClient = DiagPDCameraClient::getInstance();
    DiagLCMClient& mockLCMClient = DiagLCMClient::getInstance();

    T_VdfPayload request;
    T_VdfPayload response;
    uint8_t mode = static_cast<uint8_t>(ara::sm::SysModeType::kSysModeInvalid);
    PD_CAMERA_POWER_STATUS pocStatus;
    pocStatus.CAM_PWR_POC01 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC02 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC03 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC04 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC05 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC06 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC07 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC08 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC09 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC10 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC11 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC12 = PD_POWER_TYPE::NORMAL;
    EXPECT_CALL(mockLCMClient, getSystemMode(_)).WillOnce(DoAll(SetArgReferee<0>(mode), Return(true)));
    EXPECT_CALL(mockPDClient, queryPocStatus(_)).WillOnce(DoAll(SetArgReferee<0>(pocStatus), Return(true)));

    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagPDCameraHandlerTest, ReadCameraPowerStatus_Fail1)
{
    ReadCameraPowerStatus hander;
    DiagPDCameraClient& mockPDClient = DiagPDCameraClient::getInstance();
    DiagLCMClient& mockLCMClient = DiagLCMClient::getInstance();

    T_VdfPayload request;
    T_VdfPayload response;
    uint8_t mode = static_cast<uint8_t>(ara::sm::SysModeType::kSysModeInvalid);
    PD_CAMERA_POWER_STATUS pocStatus;
    pocStatus.CAM_PWR_POC01 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC02 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC03 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC04 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC05 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC06 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC07 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC08 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC09 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC10 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC11 = PD_POWER_TYPE::NORMAL;
    pocStatus.CAM_PWR_POC12 = PD_POWER_TYPE::UNDEFINED;
    EXPECT_CALL(mockLCMClient, getSystemMode(_)).WillOnce(DoAll(SetArgReferee<0>(mode), Return(true)));
    EXPECT_CALL(mockPDClient, queryPocStatus(_)).WillOnce(DoAll(SetArgReferee<0>(pocStatus), Return(true)));

    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagPDCameraHandlerTest, ReadCameraPowerStatus_Fail2)
{
    ReadCameraPowerStatus hander;
    DiagPDCameraClient& mockPDClient = DiagPDCameraClient::getInstance();
    DiagLCMClient& mockLCMClient = DiagLCMClient::getInstance();

    T_VdfPayload request;
    T_VdfPayload response;
    uint8_t mode = static_cast<uint8_t>(ara::sm::SysModeType::kSysModeInvalid);

    EXPECT_CALL(mockLCMClient, getSystemMode(_)).WillOnce(DoAll(SetArgReferee<0>(mode), Return(true)));
    EXPECT_CALL(mockPDClient, queryPocStatus(_)).WillOnce(Return(false));

    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagPDCameraHandlerTest, ReadCameraPowerStatus_Fail3)
{
    ReadCameraPowerStatus hander;
    DiagPDCameraClient& mockPDClient = DiagPDCameraClient::getInstance();
    DiagLCMClient& mockLCMClient = DiagLCMClient::getInstance();

    T_VdfPayload request;
    T_VdfPayload response;
    uint8_t mode = static_cast<uint8_t>(ara::sm::SysModeType::kSysModeDV);

    EXPECT_CALL(mockLCMClient, getSystemMode(_)).WillOnce(DoAll(SetArgReferee<0>(mode), Return(true)));

    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagPDCameraHandlerTest, ReadCameraPowerStatus_Fail4)
{
    ReadCameraPowerStatus hander;
    DiagPDCameraClient& mockPDClient = DiagPDCameraClient::getInstance();
    DiagLCMClient& mockLCMClient = DiagLCMClient::getInstance();

    T_VdfPayload request;
    T_VdfPayload response;

    EXPECT_CALL(mockLCMClient, getSystemMode(_)).WillOnce(Return(false));

    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagPDCameraHandlerTest, StartRouteAllCameraToDisplay_Success)
{
    StartRouteAllCameraToDisplay hander;
    MockPipe& mockPipe = MockPipe::GetDelegatee();

    T_VdfPayload request{0x00,0x00};
    T_VdfPayload response;
    FILE pipeFile;
    char fgetsRetrun;
    const char* source = "1234567890";
    char* buffer = const_cast<char*>(source);
    EXPECT_CALL(mockPipe, popen(_, _)).WillOnce(Return(&pipeFile));
    EXPECT_CALL(mockPipe, fgets(_, _, _)).WillOnce(DoAll(SetArgPointee<0>(*buffer), Return(&fgetsRetrun)));
    EXPECT_CALL(mockPipe, kill(_,_)).WillOnce(Return(1));
    EXPECT_CALL(mockPipe, pclose(_)).WillOnce(Return(1));
    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagPDCameraHandlerTest, StartRouteAllCameraToDisplay_Success2)
{
    StartRouteAllCameraToDisplay hander;
    MockPipe& mockPipe = MockPipe::GetDelegatee();

    T_VdfPayload request{0x00,0x01};
    T_VdfPayload response;
    FILE pipeFile;
    char fgetsRetrun;
    const char* source = "1234567890";
    char* buffer = const_cast<char*>(source);
    EXPECT_CALL(mockPipe, popen(_, _)).WillOnce(Return(&pipeFile));
    EXPECT_CALL(mockPipe, fgets(_, _, _)).WillOnce(DoAll(SetArgPointee<0>(*buffer), Return(&fgetsRetrun)));
    EXPECT_CALL(mockPipe, kill(_,_)).WillOnce(Return(1));
    EXPECT_CALL(mockPipe, pclose(_)).WillOnce(Return(1));
    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagPDCameraHandlerTest, StartRouteAllCameraToDisplay_Fail1)
{
    StartRouteAllCameraToDisplay hander;
    MockPipe& mockPipe = MockPipe::GetDelegatee();

    T_VdfPayload request{0x00,0x00};
    T_VdfPayload response;
    FILE* pipeFile = nullptr;
    char fgetsRetrun;
    const char* source = "1234567890";
    char* buffer = const_cast<char*>(source);
    EXPECT_CALL(mockPipe, popen(_, _)).WillOnce(Return(pipeFile));
    // EXPECT_CALL(mockPipe, fgets(_, _, _)).WillOnce(DoAll(SetArgPointee<0>(*buffer), Return(&fgetsRetrun)));
    // EXPECT_CALL(mockPipe, pclose(_)).WillOnce(Return(1));
    EXPECT_CALL(mockPipe, kill(_,_)).WillOnce(Return(0));
    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagPDCameraHandlerTest, StartRouteAllCameraToDisplay_Fail2)
{
    StartRouteAllCameraToDisplay hander;
    MockPipe& mockPipe = MockPipe::GetDelegatee();

    T_VdfPayload request{0x00,0x00};
    T_VdfPayload response;
    FILE pipeFile;
    char* fgetsRetrun = nullptr;
    const char* source = "1234567890";
    char* buffer = const_cast<char*>(source);
    EXPECT_CALL(mockPipe, popen(_, _)).WillOnce(Return(&pipeFile));
    EXPECT_CALL(mockPipe, fgets(_, _, _)).WillOnce(DoAll(SetArgPointee<0>(*buffer), Return(fgetsRetrun)));
    EXPECT_CALL(mockPipe, kill(_,_)).WillOnce(Return(0));
    EXPECT_CALL(mockPipe, pclose(_)).WillOnce(Return(1));
    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagPDCameraHandlerTest, StartRouteAllCameraToDisplay_Fail3)
{
    StartRouteAllCameraToDisplay hander;
    T_VdfPayload request{0x00};
    T_VdfPayload response;
    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagPDCameraHandlerTest, StartRouteAllCameraToDisplay_Fail4)
{
    StartRouteAllCameraToDisplay hander;
    MockPipe& mockPipe = MockPipe::GetDelegatee();

    T_VdfPayload request{0x00,0x01};
    T_VdfPayload response;
    FILE* pipeFile = nullptr;
    char fgetsRetrun;
    const char* source = "1234567890";
    char* buffer = const_cast<char*>(source);
    EXPECT_CALL(mockPipe, popen(_, _)).WillOnce(Return(pipeFile));
    // EXPECT_CALL(mockPipe, fgets(_, _, _)).WillOnce(DoAll(SetArgPointee<0>(*buffer), Return(&fgetsRetrun)));
    // EXPECT_CALL(mockPipe, pclose(_)).WillOnce(Return(1));
    EXPECT_CALL(mockPipe, kill(_,_)).WillOnce(Return(0));
    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagPDCameraHandlerTest, StartRouteAllCameraToDisplay_Fail5)
{
    StartRouteAllCameraToDisplay hander;
    MockPipe& mockPipe = MockPipe::GetDelegatee();

    T_VdfPayload request{0x00,0x01};
    T_VdfPayload response;
    FILE pipeFile;
    char* fgetsRetrun = nullptr;
    const char* source = "1234567890";
    char* buffer = const_cast<char*>(source);
    EXPECT_CALL(mockPipe, popen(_, _)).WillOnce(Return(&pipeFile));
    EXPECT_CALL(mockPipe, fgets(_, _, _)).WillOnce(DoAll(SetArgPointee<0>(*buffer), Return(fgetsRetrun)));
    EXPECT_CALL(mockPipe, kill(_,_)).WillOnce(Return(0));
    EXPECT_CALL(mockPipe, pclose(_)).WillOnce(Return(1));
    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}
TEST(DiagPDCameraHandlerTest, StopRouteAllCameraToDisplay_Success)
{
    StopRouteAllCameraToDisplay hander;
    MockPipe& mockPipe = MockPipe::GetDelegatee();

    T_VdfPayload request;
    T_VdfPayload response;
    FILE pipeFile;
    char fgetsRetrun;
    const char* source = "1234567890";
    char* buffer = const_cast<char*>(source);
    EXPECT_CALL(mockPipe, popen(_, _)).WillOnce(Return(&pipeFile));
    EXPECT_CALL(mockPipe, fgets(_, _, _)).WillOnce(DoAll(SetArgPointee<0>(*buffer), Return(&fgetsRetrun)));
    EXPECT_CALL(mockPipe, kill(_,_)).WillOnce(Return(0));
    EXPECT_CALL(mockPipe, pclose(_)).WillOnce(Return(1));
    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagPDCameraHandlerTest, StopRouteAllCameraToDisplay_Fail1)
{
    StopRouteAllCameraToDisplay hander;
    MockPipe& mockPipe = MockPipe::GetDelegatee();

    T_VdfPayload request;
    T_VdfPayload response;
    FILE* pipeFile = nullptr;
    char fgetsRetrun;
    const char* source = "1234567890";
    char* buffer = const_cast<char*>(source);
    EXPECT_CALL(mockPipe, popen(_, _)).WillOnce(Return(pipeFile));
    // EXPECT_CALL(mockPipe, fgets(_, _, _)).WillOnce(DoAll(SetArgPointee<0>(*buffer), Return(&fgetsRetrun)));
    // EXPECT_CALL(mockPipe, pclose(_)).WillOnce(Return(1));
    EXPECT_CALL(mockPipe, kill(_,_)).WillOnce(Return(0));
    int retCode = hander.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}