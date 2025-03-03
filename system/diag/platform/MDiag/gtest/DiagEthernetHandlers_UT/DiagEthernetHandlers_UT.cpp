#include "DiagEthernetClient.h"
#include "DiagEthernetHandlers.h"
#include "DiagType.h"
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::SaveArg;
using ::testing::SetArgReferee;
using namespace Diag::MDiag::Ethernet;
using namespace diag::rbcommon::proxy;

class DiagEthernetHandlersTest : public ::testing::Test
{
protected:
    void SetUp() override
    {
    }

    void TearDown() override
    {
    }
};

TEST(DiagEthernetHandlersTest, ReadPHYStatus_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadPHYStatus handler;

    std::vector<uint8_t> status;
    status.push_back(0);
    EXPECT_CALL(mockClient, getPortLinkStatus(_, _)).WillOnce(DoAll(SetArgReferee<1>(status)));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, ReadPHYStatus_Fail)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadPHYStatus handler;

    std::vector<uint8_t> status;
    EXPECT_CALL(mockClient, getPortLinkStatus(_, _)).WillOnce(DoAll(SetArgReferee<1>(status)));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, ReadSQIValues_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadSQIValues handler;

    std::vector<uint8_t> status;
    status.push_back(0);
    EXPECT_CALL(mockClient, getPortCurSqiValue(_, _)).WillOnce(DoAll(SetArgReferee<1>(status)));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, ReadSQIValues_Fail)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadSQIValues handler;

    std::vector<uint8_t> status;
    EXPECT_CALL(mockClient, getPortCurSqiValue(_, _)).WillOnce(DoAll(SetArgReferee<1>(status)));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, ReadPolarityDetectionStatus_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadPolarityDetectionStatus handler;

    std::vector<uint8_t> status;
    status.push_back(0);
    EXPECT_CALL(mockClient, getPortPolarityStatus(_, _)).WillOnce(DoAll(SetArgReferee<1>(status)));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, ReadPolarityDetectionStatus_Fail)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadPolarityDetectionStatus handler;

    std::vector<uint8_t> status;
    EXPECT_CALL(mockClient, getPortPolarityStatus(_, _)).WillOnce(DoAll(SetArgReferee<1>(status)));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, ReadPHYSpeedMode_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadPHYSpeedMode handler;

    std::vector<uint8_t> status;
    status.push_back(0);
    EXPECT_CALL(mockClient, getPortSpeed(_, _)).WillOnce(DoAll(SetArgReferee<1>(status)));
    EXPECT_CALL(mockClient, getPortMode(_, _)).WillOnce(DoAll(SetArgReferee<1>(status)));

    EXPECT_CALL(mockClient, getPortSpeedMode(_, _)).WillOnce(Return(1));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, ReadPHYSpeedMode_Fail1)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadPHYSpeedMode handler;

    std::vector<uint8_t> status;
    // status.push_back(0);
    EXPECT_CALL(mockClient, getPortSpeed(_, _)).WillOnce(DoAll(SetArgReferee<1>(status)));
    // EXPECT_CALL(mockClient,getPortMode(_,_)).WillOnce(DoAll(SetArgReferee<1>(status)));
    // EXPECT_CALL(mockClient,getPortSpeedMode(_,_)).WillOnce(Return(1));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, ReadPHYSpeedMode_Fail2)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadPHYSpeedMode handler;

    std::vector<uint8_t> status;
    status.push_back(0);
    std::vector<uint8_t> status2;
    EXPECT_CALL(mockClient, getPortSpeed(_, _)).WillOnce(DoAll(SetArgReferee<1>(status)));
    EXPECT_CALL(mockClient, getPortMode(_, _)).WillOnce(DoAll(SetArgReferee<1>(status2)));
    // EXPECT_CALL(mockClient,getPortSpeedMode(_,_)).WillOnce(Return(1));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, ReadPingTestStatus_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadPingTestStatus handler;

    EXPECT_CALL(mockClient, getPingTest(_)).WillOnce(Return(true));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, ReadPingTestStatus_Fail)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadPingTestStatus handler;

    EXPECT_CALL(mockClient, getPingTest(_)).WillOnce(Return(false));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, ReadSwitchSWVersion_Success1)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadSwitchSWVersion handler;
    std::string switch_swVer = "123";
    EXPECT_CALL(mockClient, getEsmSwitchFwVersion()).WillOnce(Return(switch_swVer));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, ReadSwitchSWVersion_Success2)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadSwitchSWVersion handler;
    std::string switch_swVer = "1234567890123456789012345678901234567890";
    EXPECT_CALL(mockClient, getEsmSwitchFwVersion()).WillOnce(Return(switch_swVer));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, ReadSwitchSWVersion_Fail)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadSwitchSWVersion handler;
    std::string switch_swVer = "";
    EXPECT_CALL(mockClient, getEsmSwitchFwVersion()).WillOnce(Return(switch_swVer));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, ReadSwitchEFuseStatus_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadSwitchEFuseStatus handler;

    EXPECT_CALL(mockClient, getSwitchEfuseStatus(_)).WillOnce(Return(true));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, ReadSwitchEFuseStatus_Fail)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadSwitchEFuseStatus handler;

    EXPECT_CALL(mockClient, getSwitchEfuseStatus(_)).WillOnce(Return(false));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, ReadSwitchChipID_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadSwitchChipID handler;

    EXPECT_CALL(mockClient, getSwitchReg(_, _, _)).WillOnce(Return(true));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, ReadSwitchChipID_Fail)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    ReadSwitchChipID handler;

    EXPECT_CALL(mockClient, getSwitchReg(_, _, _)).WillOnce(Return(false));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, StartPHYTestMode_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartPHYTestMode handler;
    std::vector<uint8_t> respStatus;
    respStatus.push_back(0);
    EXPECT_CALL(mockClient, setPortTestMode(_, _, _)).WillOnce(DoAll(SetArgReferee<2>(respStatus)));
    T_VdfPayload vendor_request;
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, StartPHYTestMode_Fail1)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartPHYTestMode handler;
    // std::vector<uint8_t> respStatus;
    // respStatus.push_back(0);
    // EXPECT_CALL(mockClient, setPortTestMode(_,_,_)).WillOnce(DoAll(SetArgReferee<2>(respStatus)));
    T_VdfPayload vendor_request;
    // vendor_request.push_back(0);vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, StartPHYTestMode_Fail2)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartPHYTestMode handler;
    std::vector<uint8_t> respStatus;
    // respStatus.push_back(0);
    EXPECT_CALL(mockClient, setPortTestMode(_, _, _)).WillOnce(DoAll(SetArgReferee<2>(respStatus)));
    T_VdfPayload vendor_request;
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, StartPHYSpeedAndMasterSlave_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartPHYSpeedAndMasterSlave handler;
    std::vector<uint8_t> respSpeedStatus;
    std::vector<uint8_t> respModeStatus;
    respSpeedStatus.push_back(0);
    respModeStatus.push_back(0);
    EXPECT_CALL(mockClient, setPortSpeed(_, _, _)).WillOnce(DoAll(SetArgReferee<2>(respSpeedStatus)));
    EXPECT_CALL(mockClient, setPortMode(_, _, _)).WillOnce(DoAll(SetArgReferee<2>(respModeStatus)));
    T_VdfPayload vendor_request;
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, StartPHYSpeedAndMasterSlave_Fail1)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartPHYSpeedAndMasterSlave handler;
    // std::vector<uint8_t> respSpeedStatus;
    // std::vector<uint8_t> respModeStatus;
    // respSpeedStatus.push_back(0);
    // respModeStatus.push_back(0);
    // EXPECT_CALL(mockClient, setPortSpeed(_,_,_)).WillOnce(DoAll(SetArgReferee<2>(respSpeedStatus)));
    // EXPECT_CALL(mockClient, setPortMode(_,_,_)).WillOnce(DoAll(SetArgReferee<2>(respModeStatus)));
    T_VdfPayload vendor_request;
    // vendor_request.push_back(0);vendor_request.push_back(0);vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, StartPHYSpeedAndMasterSlave_Fail2)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartPHYSpeedAndMasterSlave handler;
    std::vector<uint8_t> respSpeedStatus;
    std::vector<uint8_t> respModeStatus;
    // respSpeedStatus.push_back(0);
    respModeStatus.push_back(0);
    EXPECT_CALL(mockClient, setPortSpeed(_, _, _)).WillOnce(DoAll(SetArgReferee<2>(respSpeedStatus)));
    EXPECT_CALL(mockClient, setPortMode(_, _, _)).WillOnce(DoAll(SetArgReferee<2>(respModeStatus)));
    T_VdfPayload vendor_request;
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, StartPHYSpeedAndMasterSlave_Fail3)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartPHYSpeedAndMasterSlave handler;
    std::vector<uint8_t> respSpeedStatus;
    std::vector<uint8_t> respModeStatus;
    respSpeedStatus.push_back(0);
    // respModeStatus.push_back(0);
    EXPECT_CALL(mockClient, setPortSpeed(_, _, _)).WillOnce(DoAll(SetArgReferee<2>(respSpeedStatus)));
    EXPECT_CALL(mockClient, setPortMode(_, _, _)).WillOnce(DoAll(SetArgReferee<2>(respModeStatus)));
    T_VdfPayload vendor_request;
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, StartTCPDumpAction_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartTCPDumpAction handler;

    EXPECT_CALL(mockClient, enableTcpdump(_, _, _)).WillOnce(Return(true));
    T_VdfPayload vendor_request;
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, StartTCPDumpAction_Fail1)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartTCPDumpAction handler;

    // EXPECT_CALL(mockClient, enableTcpdump(_,_,_)).WillOnce(Return(true));
    T_VdfPayload vendor_request;
    // vendor_request.push_back(0);vendor_request.push_back(0);vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, StartTCPDumpAction_Fail2)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartTCPDumpAction handler;

    EXPECT_CALL(mockClient, enableTcpdump(_, _, _)).WillOnce(Return(false));
    T_VdfPayload vendor_request;
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, StopTCPDumpAction_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StopTCPDumpAction handler;

    EXPECT_CALL(mockClient, disableTcpDump(_)).WillOnce(Return(true));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, StopTCPDumpAction_Fail1)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StopTCPDumpAction handler;

    EXPECT_CALL(mockClient, disableTcpDump(_)).WillOnce(Return(false));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, StartPortMirror_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartPortMirror handler;

    EXPECT_CALL(mockClient, enableSwitchPortMirror(_, _, _, _)).WillOnce(Return(true));
    T_VdfPayload vendor_request;
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, StartPortMirror_Fail1)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartPortMirror handler;

    // EXPECT_CALL(mockClient, enableSwitchPortMirror(_,_,_,_)).WillOnce(Return(true));
    T_VdfPayload vendor_request;
    // vendor_request.push_back(0);vendor_request.push_back(0);vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, StartPortMirror_Fail2)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartPortMirror handler;

    EXPECT_CALL(mockClient, enableSwitchPortMirror(_, _, _, _)).WillOnce(Return(false));
    T_VdfPayload vendor_request;
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, StopPortMirror_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StopPortMirror handler;

    EXPECT_CALL(mockClient, disableSwitchPortMirror(_)).WillOnce(Return(true));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, StopPortMirror_Fail1)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StopPortMirror handler;

    EXPECT_CALL(mockClient, disableSwitchPortMirror(_)).WillOnce(Return(false));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}


TEST(DiagEthernetHandlersTest, StartReadPHYMibStatistics_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartReadPHYMibStatistics handler;
    std::vector<uint32_t> status;
    status.push_back(0);
    EXPECT_CALL(mockClient, getPortMibStatistics(_, _)).WillOnce(DoAll(SetArgReferee<1>(status)));
    T_VdfPayload vendor_request;
    vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, StartReadPHYMibStatistics_Fail1)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartReadPHYMibStatistics handler;
    // std::vector<uint32_t> status;
    // status.push_back(0);
    // EXPECT_CALL(mockClient, getPortMibStatistics(_, _)).WillOnce(DoAll(SetArgReferee<1>(status)));
    T_VdfPayload vendor_request;
    // vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, StartReadPHYMibStatistics_Fail2)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartReadPHYMibStatistics handler;
    std::vector<uint32_t> status;
    EXPECT_CALL(mockClient, getPortMibStatistics(_, _)).WillOnce(DoAll(SetArgReferee<1>(status)));
    T_VdfPayload vendor_request;
    vendor_request.push_back(0);
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, StartReadPHYLineStatus_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartReadPHYLineStatus handler;
    std::vector<uint8_t> status;
    status.push_back(0);
    EXPECT_CALL(mockClient, getPortLineStatus(_, _)).WillOnce(DoAll(SetArgReferee<1>(status)));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, StartReadPHYLineStatus_Fail)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartReadPHYLineStatus handler;
    std::vector<uint8_t> status;
    // status.push_back(0);
    EXPECT_CALL(mockClient, getPortLineStatus(_, _)).WillOnce(DoAll(SetArgReferee<1>(status)));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}

TEST(DiagEthernetHandlersTest, StartEsmTest_Success)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartEsmTest handler;
    std::string result = "123";
    EXPECT_CALL(mockClient, ethWildcardCmd(_)).WillOnce(Return(result));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_SUCCESS);
}

TEST(DiagEthernetHandlersTest, StartEsmTest_Fail)
{
    DiagEthernetClient& mockClient = DiagEthernetClient::getInstance();
    StartEsmTest handler;
    std::string result = "";
    EXPECT_CALL(mockClient, ethWildcardCmd(_)).WillOnce(Return(result));
    T_VdfPayload vendor_request;
    T_VdfPayload vendor_response;
    int32_t retCode = handler.IMessageIdHandler(vendor_request, vendor_response);
    EXPECT_EQ(retCode, eDiaResult::DIA_FAILED);
}