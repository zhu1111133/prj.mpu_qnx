#include "DiagComGatewayClient.h"
#include "DiagComGatewayClient.h"
#include "DiagPDCameraClient.h"
#include "DiagDVClient.h"
#include "DiagDVHandlers.h"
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
using namespace Diag::MDiag::Dv;

class DiagDVHandlerTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
        mockDVClient = &DiagDVClient::getInstance();
        mockComClient = &DiagComGatewayClient::getInstance();
    }

    void TearDown() override
    {
    }
    DiagDVClient* mockDVClient;
    DiagComGatewayClient* mockComClient;
};


TEST_F(DiagDVHandlerTest,EnableCameraDmsLed_Success)
{
    EnableCameraDmsLed handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, SetLedState(_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,EnableCameraDmsLed_Fail1)
{
    EnableCameraDmsLed handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    // EXPECT_CALL(*mockDVClient, SetLedState(_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,EnableCameraDmsLed_Fail2)
{
    EnableCameraDmsLed handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, SetLedState(_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}


TEST_F(DiagDVHandlerTest,SetDutIpAddress_Success)
{
    SetDutIpAddress handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, SetVlan69Ip(_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,SetDutIpAddress_Fail)
{
    SetDutIpAddress handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, SetVlan69Ip(_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}


TEST_F(DiagDVHandlerTest,ReadGPSInfo_Success)
{
    ReadGPSInfo handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, GnssAvailableSatellites(_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,ReadGPSInfo_Fail)
{
    ReadGPSInfo handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, GnssAvailableSatellites(_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}


TEST_F(DiagDVHandlerTest,ReadGPSLocalStatus_Success)
{
    ReadGPSLocalStatus handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, GnssPositionInfo(_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,ReadGPSLocalStatus_Fail)
{
    ReadGPSLocalStatus handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, GnssPositionInfo(_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,ReadGPSGyroStatus_Success)
{
    ReadGPSGyroStatus handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockComClient, getImuInfo(_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,ReadGPSGyroStatus_Fail)
{
    ReadGPSGyroStatus handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockComClient, getImuInfo(_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,ReadGNSSReceiverStatus_Success)
{
    ReadGNSSReceiverStatus handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockComClient, getGnssInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockComClient, getGnssLBandInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockComClient, getGnssMEDataInfo(_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,ReadGNSSReceiverStatus_Fail1)
{
    ReadGNSSReceiverStatus handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockComClient, getGnssInfo(_)).WillOnce(Return(false));
    // EXPECT_CALL(*mockComClient, getGnssLBandInfo(_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,ReadGNSSReceiverStatus_Fail2)
{
    ReadGNSSReceiverStatus handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockComClient, getGnssInfo(_)).WillOnce(Return(true));
    EXPECT_CALL(*mockComClient, getGnssLBandInfo(_)).WillOnce(Return(false));
    EXPECT_CALL(*mockComClient, getGnssMEDataInfo(_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}


TEST_F(DiagDVHandlerTest,ReadSecurityChipStatus_Success)
{
    ReadSecurityChipStatus handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, HsmStatus(_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,ReadSecurityChipStatus_Fail)
{
    ReadSecurityChipStatus handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, HsmStatus(_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}


TEST_F(DiagDVHandlerTest,KillCameraUpperService_Success)
{
    KillCameraUpperService handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, SlayCamera(_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,KillCameraUpperService_Fail)
{
    KillCameraUpperService handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, SlayCamera(_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,StartCameraTestPattern_Success)
{
    StartCameraTestPattern handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, SetCameraTestPattern(_,_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StartCameraTestPattern_Fail1)
{
    StartCameraTestPattern handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    // EXPECT_CALL(*mockDVClient, SetCameraTestPattern(_,_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,StartCameraTestPattern_Fail2)
{
    StartCameraTestPattern handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, SetCameraTestPattern(_,_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}


TEST_F(DiagDVHandlerTest,StopCameraTestPattern_Success)
{
    StopCameraTestPattern handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, SetCameraTestPattern(_,_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StopCameraTestPattern_Fail1)
{
    StopCameraTestPattern handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    // EXPECT_CALL(*mockDVClient, SetCameraTestPattern(_,_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,StopCameraTestPattern_Fail2)
{
    StopCameraTestPattern handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, SetCameraTestPattern(_,_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}



TEST_F(DiagDVHandlerTest,StartRouteCameraToDisplay_Success)
{
    StartRouteCameraToDisplay handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);
    vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, ShowCameraOnDisplay(_,_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StartRouteCameraToDisplay_Fail1)
{
    StartRouteCameraToDisplay handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    // EXPECT_CALL(*mockDVClient, ShowCameraOnDisplay(_,_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,StartRouteCameraToDisplay_Fail2)
{
    StartRouteCameraToDisplay handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, ShowCameraOnDisplay(_,_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}



TEST_F(DiagDVHandlerTest,StopRouteCameraToDisplay_Success)
{
    StopRouteCameraToDisplay handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, StopCameraPreview(_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StopRouteCameraToDisplay_Fail1)
{
    StopRouteCameraToDisplay handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, StopCameraPreview(_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}


TEST_F(DiagDVHandlerTest,StartRouteCameraGroupToDisplay_Success)
{
    StartRouteCameraGroupToDisplay handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);
    vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, CombineCameraGroupToDisplay(_,_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StartRouteCameraGroupToDisplay_Fail1)
{
    StartRouteCameraGroupToDisplay handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    // EXPECT_CALL(*mockDVClient, CombineCameraGroupToDisplay(_,_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,StartRouteCameraGroupToDisplay_Fail2)
{
    StartRouteCameraGroupToDisplay handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, CombineCameraGroupToDisplay(_,_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}


TEST_F(DiagDVHandlerTest,StopRouteCameraGroupToDisplay_Success)
{
    StopRouteCameraGroupToDisplay handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, StopCameraPreview(_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StopRouteCameraGroupToDisplay_Fail1)
{
    StopRouteCameraGroupToDisplay handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, StopCameraPreview(_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}




TEST_F(DiagDVHandlerTest,StartDisplayColorBar_Success)
{
    StartDisplayColorBar handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);
    vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, SetDisplayTestPattern(_,_,_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StartDisplayColorBar_Fail1)
{
    StartDisplayColorBar handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    // EXPECT_CALL(*mockDVClient, SetDisplayTestPattern(_,_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,StartDisplayColorBar_Fail2)
{
    StartDisplayColorBar handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, SetDisplayTestPattern(_,_,_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}


TEST_F(DiagDVHandlerTest,StopDisplayColorBar_Success)
{
    StopDisplayColorBar handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, SetDisplayTestPattern(_,_,_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StopDisplayColorBar_Fail1)
{
    StopDisplayColorBar handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, SetDisplayTestPattern(_,_,_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}


TEST_F(DiagDVHandlerTest,StartDumpCameraInputPattern_Success)
{
    StartDumpCameraInputPattern handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, DumpCameraYuv(_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StartDumpCameraInputPattern_Fail1)
{
    StartDumpCameraInputPattern handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, DumpCameraYuv(_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,StartDumpCameraInputPattern_Fail2)
{
    StartDumpCameraInputPattern handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    // EXPECT_CALL(*mockDVClient, DumpCameraYuv(_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,RequestDumpCameraInputPatternResult_Success)
{
    RequestDumpCameraInputPatternResult handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, RequestDumpResult(_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,RequestDumpCameraInputPatternResult_Fail1)
{
    RequestDumpCameraInputPatternResult handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    vendor_request.push_back(0);
    EXPECT_CALL(*mockDVClient, RequestDumpResult(_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,RequestDumpCameraInputPatternResult_Fail2)
{
    RequestDumpCameraInputPatternResult handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    // vendor_request.push_back(0);
    // EXPECT_CALL(*mockDVClient, RequestDumpResult(_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}


TEST_F(DiagDVHandlerTest,StartPullDumpCameraInputPattern_Success)
{
    StartPullDumpCameraInputPattern handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    for(int i=0;i<61;i++)
    {
        vendor_request.push_back(0);
    }
    EXPECT_CALL(*mockDVClient, PullCameraYuv(_,_,_,_,_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StartPullDumpCameraInputPattern_Fail1)
{
    StartPullDumpCameraInputPattern handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    // for(int i=0;i<61;i++)
    // {
    //     vendor_request.push_back(0);
    // }
    // EXPECT_CALL(*mockDVClient, PullCameraYuv(_,_,_,_,_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,StartPullDumpCameraInputPattern_Fail2)
{
    StartPullDumpCameraInputPattern handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    for(int i=0;i<61;i++)
    {
        vendor_request.push_back(0);
    }
    EXPECT_CALL(*mockDVClient, PullCameraYuv(_,_,_,_,_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}


TEST_F(DiagDVHandlerTest,StartDelPullDumpCameraInputPattern_Success)
{
    StartDelPullDumpCameraInputPattern handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    EXPECT_CALL(*mockDVClient, DeleteCameraYuv(_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StartDelPullDumpCameraInputPattern_Fail1)
{
    StartDelPullDumpCameraInputPattern handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    EXPECT_CALL(*mockDVClient, DeleteCameraYuv(_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest, ReadCameraFrameCheckResult)
{
    ReadCameraFrameCheckResult handler;
    DiagPDCameraClient& mockClient = DiagPDCameraClient::getInstance();

    T_VdfPayload request;
    T_VdfPayload response;
    std::vector<CAMERA_TEST_RESULT> result = {CAMERA_TEST_RESULT::SUCCESS, CAMERA_TEST_RESULT::FAIL, CAMERA_TEST_RESULT::IN_PROGESSS};

    EXPECT_CALL(mockClient, GetFrameLostInfo(_)).WillOnce(DoAll(SetArgReferee<0>(result)));
    EXPECT_CALL(mockClient, GetFrameRateInfo(_)).WillOnce(DoAll(SetArgReferee<0>(result)));

    int retCode = handler.IMessageIdHandler(request, response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}


TEST_F(DiagDVHandlerTest,StartGPUStressTest_Success)
{
    StartGPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    vendor_request.push_back(static_cast<uint8_t>(LOAD_LEVEL::LOAD_LEVEL_MAX));

    EXPECT_CALL(*mockDVClient, SetGpuLoad(_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StartGPUStressTest_Fail1)
{
    StartGPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,StartGPUStressTest_Fail2)
{
    StartGPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    vendor_request.push_back(static_cast<uint8_t>(LOAD_LEVEL::LOAD_LEVEL_MAX)+1);
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,StartGPUStressTest_Fail3)
{
    StartGPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    vendor_request.push_back(static_cast<uint8_t>(LOAD_LEVEL::LOAD_LEVEL_MAX));
    EXPECT_CALL(*mockDVClient, SetGpuLoad(_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,StopGPUStressTest_Success)
{
    StopGPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    EXPECT_CALL(*mockDVClient, StopGpuLoad(_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StopGPUStressTest_Fail1)
{
    StopGPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    EXPECT_CALL(*mockDVClient, StopGpuLoad(_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,StartCPUStressTest_Success)
{
    StartCPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    vendor_request.push_back(static_cast<uint8_t>(LOAD_LEVEL::LOAD_LEVEL_MIN));

    EXPECT_CALL(*mockDVClient, SetCpuLoad(_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StartCPUStressTest_Fail1)
{
    StartCPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    vendor_request.push_back(static_cast<uint8_t>(LOAD_LEVEL::LOAD_LEVEL_MAX)+1);

    // EXPECT_CALL(*mockDVClient, SetCpuLoad(_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,StartCPUStressTest_Fail2)
{
    StartCPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    vendor_request.push_back(static_cast<uint8_t>(LOAD_LEVEL::LOAD_LEVEL_MIN));

    EXPECT_CALL(*mockDVClient, SetCpuLoad(_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,StopCPUStressTest_Success)
{
    StopCPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    EXPECT_CALL(*mockDVClient, StopCpuLoad(_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StopCPUStressTest_Fail1)
{
    StopCPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    EXPECT_CALL(*mockDVClient, StopCpuLoad(_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}



TEST_F(DiagDVHandlerTest,StartBPUStressTest_Success)
{
    StartBPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    vendor_request.push_back(0);

    EXPECT_CALL(*mockDVClient, SetBpuLoad(_,_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StartBPUStressTest_Fail1)
{
    StartBPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST_F(DiagDVHandlerTest,StartBPUStressTest_Fail2)
{
    StartBPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    vendor_request.push_back(0);

    EXPECT_CALL(*mockDVClient, SetBpuLoad(_,_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}





TEST_F(DiagDVHandlerTest,StopBPUStressTest_Success)
{
    StopBPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    EXPECT_CALL(*mockDVClient, StopBpuLoad(_)).WillOnce(Return(true));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST_F(DiagDVHandlerTest,StopBPUStressTest_Fail1)
{
    StopBPUStressTest handler;

    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;

    EXPECT_CALL(*mockDVClient, StopBpuLoad(_)).WillOnce(Return(false));
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}









