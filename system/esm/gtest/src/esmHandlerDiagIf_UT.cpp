#include "esmHandler.h"
#include "esmHandlerDiagIf.h"
#include "CEsmUr_MOCK.h"
#include "CEsmEfuse_MOCK.h"
#include "CEsmDiag_MOCK.h"
#include "esmHandlerDiagIf_MOCK.h"
#include "CEsm.h"
#include "CEsmServer.h"
#include "eqos_phy.h"
//#include <sys/neutrino.h>

#include <iostream>

#include "gtest/gtest.h"
#include "gmock/gmock.h"

using ::testing::ReturnRef;
using ::testing::Return;
using ::testing::SetArrayArgument;
using ::testing::SetArgPointee;
using ::testing::DoAll;
using ::testing::_;

using namespace std;
using localEsm::esmHandler;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::esmHandlerDiagIf;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::EsmMcuComCmdId;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::urStatus;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::UrRespCode;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::EsmMcuComMsgType;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::TcpdumpDstPort;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

class CEsmUrMock;
class CEsmEfuseMock;
class CEsmDiagMock;
class esmHandlerDiagIf;
class esmHandlerDiagIfMock;

class EsmHandlerDiagIfTest : public ::testing::Test {

public:
CEsmUrMock esmUrMock;
CEsmEfuseMock esmEfuseMock;
CEsmDiagMock esmDiagMock;
esmHandlerDiagIfMock diagIfMock;

void SetUp() override {
    CEsm::getInstance().mEsmUrIf = &esmUrMock;
    CEsm::getInstance().mEsmEfuse = &esmEfuseMock;
    cout << "SetUp runs before each case." << endl;
}

void TearDown() override {
    cout << "TearDown runs after each case." << endl;
}
};

TEST_F(EsmHandlerDiagIfTest, TestDelete) {
    esmHandlerDiagIf *test = new esmHandlerDiagIf();
    test->mcuComSocketId = 100;
    delete test;
}

TEST_F(EsmHandlerDiagIfTest, TestGetReqPktHeader) {
    uint8_t buf[2000];
    const vector_uint8_t SwitchPhyList { 1, 7};
    const vector_PortMode mode {PortMode::MASTER, PortMode::SLAVE};
    uint16_t paraLen = SwitchPhyList.size() + mode.size();
    esmHandlerDiagIf::getInstance().GetReqPktHeader(EsmMcuComCmdId::SET_PORT_MODE, paraLen, buf);

    EXPECT_EQ(buf[0], EsmMcuComMsgType::MSG_REQ);
    EXPECT_EQ(buf[1], (EsmMcuComCmdId::SET_PORT_MODE & 0xFF00) >> 8);
    EXPECT_EQ(buf[2], (EsmMcuComCmdId::SET_PORT_MODE & 0xFF));
    EXPECT_EQ(buf[3], ((paraLen + 2) & 0xFF00) >> 8);
    EXPECT_EQ(buf[4], ((paraLen + 2) & 0xFF));
    EXPECT_EQ(buf[5], 0);
    EXPECT_EQ(buf[6], 1);

    esmHandlerDiagIf::getInstance().GetReqPktHeader(EsmMcuComCmdId::SET_PORT_MODE, paraLen, buf);
    EXPECT_EQ(buf[5], 0);
    EXPECT_EQ(buf[6], 2);
}

TEST_F(EsmHandlerDiagIfTest, TestGetInstance) {
    EXPECT_NE(&(esmHandlerDiagIf::getInstance()), nullptr);
}

TEST_F(EsmHandlerDiagIfTest, TestSwitchFwUpdateState_EOK) {
    urStatus testUrStatus;
    testUrStatus.code = UrRespCode::E_OK;
    testUrStatus.inProgress = true;
    EXPECT_CALL(esmUrMock, GetUpdateState()).WillOnce(Return(testUrStatus));
    FwUpdateState state;
    esmHandlerDiagIf::getInstance().SwitchFwUpdateState(state);
    EXPECT_EQ(state.state, FwUpdateCode::IN_PROGRESS);
    testUrStatus.inProgress = false;
    testUrStatus.percentage = 0;
    EXPECT_CALL(esmUrMock, GetUpdateState()).WillOnce(Return(testUrStatus));
    esmHandlerDiagIf::getInstance().SwitchFwUpdateState(state);
    EXPECT_EQ(state.state, FwUpdateCode::NORMAL);
    EXPECT_EQ(state.percent, testUrStatus.percentage);

    testUrStatus.percentage = 100;
    EXPECT_CALL(esmUrMock, GetUpdateState()).WillOnce(Return(testUrStatus));
    esmHandlerDiagIf::getInstance().SwitchFwUpdateState(state);
    EXPECT_EQ(state.state, FwUpdateCode::COMPLETE_WAIT_FOR_REBOOT);
    EXPECT_EQ(state.percent, testUrStatus.percentage);
}

TEST_F(EsmHandlerDiagIfTest, TestSwitchFwUpdateState_FAIL) {
    FwUpdateState state;
    urStatus testUrStatus;

    testUrStatus.code = UrRespCode::UR_FILE_OPERATION_ERROR;
    EXPECT_CALL(esmUrMock, GetUpdateState()).WillOnce(Return(testUrStatus));
    esmHandlerDiagIf::getInstance().SwitchFwUpdateState(state);
    EXPECT_EQ(state.state, FwUpdateCode::FW_FILE_OPERATION_ERROR);

    testUrStatus.code = UrRespCode::UR_FILE_READ_ERROR;
    EXPECT_CALL(esmUrMock, GetUpdateState()).WillOnce(Return(testUrStatus));
    esmHandlerDiagIf::getInstance().SwitchFwUpdateState(state);
    EXPECT_EQ(state.state, FwUpdateCode::FW_FILE_READ_ERROR);

    testUrStatus.code = UrRespCode::EN_ESM_FW_UPDATE_FILE_SIZE_ERROR;
    EXPECT_CALL(esmUrMock, GetUpdateState()).WillOnce(Return(testUrStatus));
    esmHandlerDiagIf::getInstance().SwitchFwUpdateState(state);
    EXPECT_EQ(state.state, FwUpdateCode::FW_FILE_SIZE_ERROR);

    testUrStatus.code = UrRespCode::ES_ESM_FW_UPDATE_INTERNAL_ERROR;
    EXPECT_CALL(esmUrMock, GetUpdateState()).WillOnce(Return(testUrStatus));
    esmHandlerDiagIf::getInstance().SwitchFwUpdateState(state);
    EXPECT_EQ(state.state, FwUpdateCode::GENERIC_ERROR);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfGetPortLinkStatus_SUCCESS) {
    const vector_uint8_t SwitchPhyList { 1, 8};
    vector_uint8_t fstRsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN + (int)SwitchPhyList.size();
    uint8_t testBuf[testBufLen];
    memset(testBuf, 1, sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<3>(testBufLen), Return(true)));
    //EXPECT_CALL(diagIfMock,  GetEqosPortPos(SwitchPhyList)).WillOnce(Return(2));
    diagIfMock.DiagIfGetPortLinkStatus(SwitchPhyList, fstRsp);
    EXPECT_EQ(uint8_t(fstRsp[0]), 1);
    EXPECT_EQ(uint8_t(fstRsp[1]), 1);

    vector_uint8_t rsp;
    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<3>(testBufLen), Return(true)));
   // EXPECT_CALL(diagIfMock,  GetEqosPortPos(SwitchPhyList)).WillOnce(Return(1));
    diagIfMock.DiagIfGetPortLinkStatus(SwitchPhyList, rsp);
    EXPECT_EQ(uint8_t(rsp[0]), 1);
    EXPECT_EQ(uint8_t(rsp[1]), EQOS_RETURN_VALUE);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfGetPortCurSqiValue_SUCCESS) {
    const vector_uint8_t SwitchPhyList { 1, 8};
    vector_uint8_t fstRsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN + (int)SwitchPhyList.size();
    uint8_t testBuf[testBufLen];
    memset(testBuf, 1, sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<3>(testBufLen), Return(true)));
   // EXPECT_CALL(diagIfMock,  GetEqosPortPos(SwitchPhyList)).WillOnce(Return(2));
    diagIfMock.DiagIfGetPortCurSqiValue(SwitchPhyList, fstRsp);
    EXPECT_EQ(uint8_t(fstRsp[0]), 1);
    EXPECT_EQ(uint8_t(fstRsp[1]), 1);

    vector_uint8_t rsp;
    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<3>(testBufLen), Return(true)));
    //EXPECT_CALL(diagIfMock,  GetEqosPortPos(SwitchPhyList)).WillOnce(Return(1));
    diagIfMock.DiagIfGetPortCurSqiValue(SwitchPhyList, rsp);
    EXPECT_EQ(uint8_t(rsp[0]), 1);
    EXPECT_EQ(uint8_t(rsp[1]), EQOS_RETURN_VALUE);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfGetPortMinSqiValue_SUCCESS) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    vector_uint8_t fstRsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN + (int)SwitchPhyList.size();
    uint8_t testBuf[testBufLen];
    memset(testBuf, 1, sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<3>(testBufLen), Return(true)));
    diagIfMock.DiagIfGetPortMinSqiValue(SwitchPhyList, fstRsp);
    EXPECT_EQ(uint8_t(fstRsp[0]), 1);
    EXPECT_EQ(uint8_t(fstRsp[1]), 1);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfGetPortPolarityStatus_SUCCESS) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    vector_uint8_t fstRsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN + (int)SwitchPhyList.size();
    uint8_t testBuf[testBufLen];
    memset(testBuf, 1, sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<3>(testBufLen), Return(true)));
    diagIfMock.DiagIfGetPortPolarityStatus(SwitchPhyList, fstRsp);
    EXPECT_EQ(uint8_t(fstRsp[0]), 1);
    EXPECT_EQ(uint8_t(fstRsp[1]), 1);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfGetPortMode_SUCCESS) {
    const vector_uint8_t SwitchPhyList { 1, 8};
    vector_uint8_t fstRsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN + (int)SwitchPhyList.size();
    uint8_t testBuf[testBufLen];
    memset(testBuf, 1, sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<3>(testBufLen), Return(true)));
    //EXPECT_CALL(diagIfMock,  GetEqosPortPos(SwitchPhyList)).WillOnce(Return(2));
    diagIfMock.DiagIfGetPortMode(SwitchPhyList, fstRsp);
    EXPECT_EQ(uint8_t(fstRsp[0]), 1);
    EXPECT_EQ(uint8_t(fstRsp[1]), 1);

    vector_uint8_t rsp;
    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<3>(testBufLen), Return(true)));
   // EXPECT_CALL(diagIfMock,  GetEqosPortPos(SwitchPhyList)).WillOnce(Return(1));
    diagIfMock.DiagIfGetPortMode(SwitchPhyList, rsp);
    EXPECT_EQ(uint8_t(rsp[0]), 1);
    EXPECT_EQ(uint8_t(rsp[1]), EQOS_RETURN_VALUE);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfGetPortSpeed_SUCCESS) {
    const vector_uint8_t SwitchPhyList { 1, 8};
    vector_uint8_t fstRsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN + (int)SwitchPhyList.size();
    uint8_t testBuf[testBufLen];
    memset(testBuf, 1, sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<3>(testBufLen), Return(true)));
    //EXPECT_CALL(diagIfMock,  GetEqosPortPos(SwitchPhyList)).WillOnce(Return(2));
    diagIfMock.DiagIfGetPortSpeed(SwitchPhyList, fstRsp);
    EXPECT_EQ(uint8_t(fstRsp[0]), 1);
    EXPECT_EQ(uint8_t(fstRsp[1]), 1);

    vector_uint8_t rsp;
    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<3>(testBufLen), Return(true)));
    //EXPECT_CALL(diagIfMock,  GetEqosPortPos(SwitchPhyList)).WillOnce(Return(1));
    diagIfMock.DiagIfGetPortSpeed(SwitchPhyList, rsp);
    EXPECT_EQ(uint8_t(rsp[0]), 1);
    EXPECT_EQ(uint8_t(rsp[1]), (uint8_t)(PortSpeed::SPEED_100M));
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfGetPortTestMode_SUCCESS) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    vector_uint8_t fstRsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN + (int)SwitchPhyList.size();
    uint8_t testBuf[testBufLen];
    memset(testBuf, 1, sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<3>(testBufLen), Return(true)));
    diagIfMock.DiagIfGetPortTestMode(SwitchPhyList, fstRsp);
    EXPECT_EQ(uint8_t(fstRsp[0]), 1);
    EXPECT_EQ(uint8_t(fstRsp[1]), 1);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfGetPortLineStatus_SUCCESS) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    vector_uint8_t fstRsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN + (int)SwitchPhyList.size();
    uint8_t testBuf[testBufLen];
    memset(testBuf, 1, sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<3>(testBufLen), Return(true)));
    diagIfMock.DiagIfGetPortLineStatus(SwitchPhyList, fstRsp);
    EXPECT_EQ(uint8_t(fstRsp[0]), 1);
    EXPECT_EQ(uint8_t(fstRsp[1]), 1);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfGetPortDropPktNum_FAIL) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    vector_uint32_t rsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN - 1;

    EXPECT_CALL(diagIfMock, ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(Return(false));
    diagIfMock.DiagIfGetPortDropPktNum(SwitchPhyList, rsp);
    EXPECT_EQ(uint32_t(rsp[0]), uint32_t(EsmResult::FAIL));
    EXPECT_EQ(uint32_t(rsp[1]), uint32_t(EsmResult::FAIL));

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArgPointee<3>(testBufLen), Return(true)));
    diagIfMock.DiagIfGetPortDropPktNum(SwitchPhyList, rsp);
    EXPECT_EQ(uint32_t(rsp[2]), uint32_t(EsmResult::FAIL));
    EXPECT_EQ(uint32_t(rsp[3]), uint32_t(EsmResult::FAIL));
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfGetPortDropPktNum_SUCCESS) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    vector_uint32_t fstRsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN + (int)SwitchPhyList.size() * 4;
    uint8_t testBuf[testBufLen];
    memset(testBuf, 1, sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<3>(testBufLen), Return(true)));
    diagIfMock.DiagIfGetPortDropPktNum(SwitchPhyList, fstRsp);
    uint32_t expect_Rsp_1 = testBuf[ESM_MCU_COM_RSP_HEADER_LEN];
    expect_Rsp_1 = (expect_Rsp_1 << 8) | testBuf[ESM_MCU_COM_RSP_HEADER_LEN + 1];
    expect_Rsp_1 = (expect_Rsp_1 << 8) | testBuf[ESM_MCU_COM_RSP_HEADER_LEN + 2];
    expect_Rsp_1 = (expect_Rsp_1 << 8) | testBuf[ESM_MCU_COM_RSP_HEADER_LEN + 3];
    EXPECT_EQ(uint32_t(fstRsp[0]), expect_Rsp_1);
    uint32_t expect_Rsp_2 = testBuf[ESM_MCU_COM_RSP_HEADER_LEN + 4];
    expect_Rsp_2 = (expect_Rsp_2 << 8) | testBuf[ESM_MCU_COM_RSP_HEADER_LEN + 5];
    expect_Rsp_2 = (expect_Rsp_2 << 8) | testBuf[ESM_MCU_COM_RSP_HEADER_LEN + 6];
    expect_Rsp_2 = (expect_Rsp_2 << 8) | testBuf[ESM_MCU_COM_RSP_HEADER_LEN + 7];
    EXPECT_EQ(uint32_t(fstRsp[1]), expect_Rsp_2);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfSetPortMode_FAIL) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    const vector_PortMode errorModeList {PortMode::SLAVE, PortMode::SLAVE, PortMode::SLAVE};
    vector_EsmResult rsp = {EsmResult::INVALID_PORT_ID, EsmResult::INVALID_PORT_ID};
    vector_EsmResult testRsp;

    diagIfMock.DiagIfSetPortMode(SwitchPhyList, errorModeList, rsp);
    EXPECT_EQ(rsp[0], EsmResult::INVALID_PORT_ID);
    EXPECT_EQ(rsp[1], EsmResult::INVALID_PORT_ID);

    const vector_PortMode modeList {PortMode::SLAVE, PortMode::MASTER};
    EXPECT_CALL(diagIfMock, SendMcuComPkt(_,_)).Times(2);
    EXPECT_CALL(diagIfMock, GetReqPktHeader(_,_,_)).Times(2);
    int testBufLen = (ESM_MCU_COM_RSP_HEADER_LEN - 1) + SwitchPhyList.size() - 1;
    EXPECT_CALL(diagIfMock, WaitForMcuReplay()).WillOnce(Return(true));
    //EXPECT_CALL(diagIfMock,RcvMcuComReplyPkt(_,_)).WillOnce(SetArgPointee<1>(testBufLen));
    diagIfMock.DiagIfSetPortMode(SwitchPhyList, modeList, testRsp);
    EXPECT_EQ(testRsp[0], EsmResult::FAIL);

    testBufLen = (ESM_MCU_COM_RSP_HEADER_LEN - 1) + SwitchPhyList.size();
    uint8_t testBuf[testBufLen];
    memset(testBuf, 1, sizeof(uint8_t)*testBufLen);
    EXPECT_CALL(diagIfMock, WaitForMcuReplay()).WillOnce(Return(true));
    //EXPECT_CALL(diagIfMock, RcvMcuComReplyPkt(_,_)).WillOnce(DoAll(SetArrayArgument<0>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<1>(testBufLen)));
    //EXPECT_CALL(diagIfMock, GetEqosPortPos(SwitchPhyList)).WillOnce(Return(2));
    diagIfMock.DiagIfSetPortMode(SwitchPhyList, modeList, testRsp);
    EXPECT_EQ(testRsp[1], EsmResult::FAIL);
    //EXPECT_EQ(testRsp[2], EsmResult::FAIL);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfSetPortMode_SUCCESS) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    const vector_PortMode modeList {PortMode::SLAVE, PortMode::MASTER};
    vector_EsmResult rsp;
    int testBufLen = (ESM_MCU_COM_RSP_HEADER_LEN - 1) + SwitchPhyList.size();
    uint8_t testBuf[testBufLen];
    memset(testBuf, 0, sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock, SendMcuComPkt(_,_)).Times(1);
    EXPECT_CALL(diagIfMock, GetReqPktHeader(_,_,_)).Times(1);
    EXPECT_CALL(diagIfMock, WaitForMcuReplay()).WillOnce(Return(true));
    //EXPECT_CALL(diagIfMock, RcvMcuComReplyPkt(_,_)).WillOnce(DoAll(SetArrayArgument<0>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<1>(testBufLen)));
    //EXPECT_CALL(diagIfMock, GetEqosPortPos(SwitchPhyList)).WillOnce(Return(1));
    diagIfMock.DiagIfSetPortMode(SwitchPhyList, modeList, rsp);
    EXPECT_EQ(rsp[0], EsmResult::FAIL);
   // EXPECT_EQ(rsp[1], EsmResult::SUCCESS);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfSetPortSpeed_FAIL) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    const vector_PortSpeed errorSpeedList {PortSpeed::SPEED_100M, PortSpeed::SPEED_1G, PortSpeed::SPEED_1G};
    vector_EsmResult rsp = {EsmResult::INVALID_PORT_ID, EsmResult::INVALID_PORT_ID};
    vector_EsmResult testRsp;

    diagIfMock.DiagIfSetPortSpeed(SwitchPhyList, errorSpeedList, rsp);
    EXPECT_EQ(rsp[0], EsmResult::INVALID_PORT_ID);
    EXPECT_EQ(rsp[1], EsmResult::INVALID_PORT_ID);

    const vector_PortSpeed speedList {PortSpeed::SPEED_100M, PortSpeed::SPEED_1G};
    EXPECT_CALL(diagIfMock, SendMcuComPkt(_,_)).Times(2);
    EXPECT_CALL(diagIfMock, GetReqPktHeader(_,_,_)).Times(2);

    int testBufLen = (ESM_MCU_COM_RSP_HEADER_LEN - 1) + SwitchPhyList.size() - 1;
    EXPECT_CALL(diagIfMock, WaitForMcuReplay()).WillOnce(Return(true));
    //EXPECT_CALL(diagIfMock,RcvMcuComReplyPkt(_,_)).WillOnce(SetArgPointee<1>(testBufLen));
    diagIfMock.DiagIfSetPortSpeed(SwitchPhyList, speedList, testRsp);
    EXPECT_EQ(testRsp[0], EsmResult::FAIL);

    testBufLen = (ESM_MCU_COM_RSP_HEADER_LEN - 1) + SwitchPhyList.size();
    uint8_t testBuf[testBufLen];
    memset(testBuf, (uint8_t)(EsmResult::FAIL), sizeof(uint8_t)*testBufLen);
    EXPECT_CALL(diagIfMock, WaitForMcuReplay()).WillOnce(Return(true));
    //EXPECT_CALL(diagIfMock, RcvMcuComReplyPkt(_,_)).WillOnce(DoAll(SetArrayArgument<0>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<1>(testBufLen)));
    diagIfMock.DiagIfSetPortSpeed(SwitchPhyList, speedList, testRsp);
    EXPECT_EQ(testRsp[1], EsmResult::FAIL);
    //EXPECT_EQ(testRsp[2], EsmResult::FAIL);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfSetPortSpeed_SUCCESS) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    const vector_PortSpeed speedList {PortSpeed::SPEED_100M, PortSpeed::SPEED_1G};
    vector_EsmResult rsp;

    int testBufLen = (ESM_MCU_COM_RSP_HEADER_LEN - 1) + SwitchPhyList.size();
    uint8_t testBuf[testBufLen];
    memset(testBuf, (uint8_t)(EsmResult::SUCCESS), sizeof(uint8_t)*testBufLen);
    EXPECT_CALL(diagIfMock, SendMcuComPkt(_,_)).Times(1);
    EXPECT_CALL(diagIfMock, GetReqPktHeader(_,_,_)).Times(1);
    EXPECT_CALL(diagIfMock, WaitForMcuReplay()).WillOnce(Return(true));
   //EXPECT_CALL(diagIfMock, RcvMcuComReplyPkt(_,_)).WillOnce(DoAll(SetArrayArgument<0>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<1>(testBufLen)));
    diagIfMock.DiagIfSetPortSpeed(SwitchPhyList, speedList, rsp);
    //EXPECT_EQ(rsp[0], EsmResult::SUCCESS);
    //EXPECT_EQ(rsp[1], EsmResult::SUCCESS);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfSetPortTestMode_FAIL) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    const vector_uint8_t errorTestMode {0, 0, 0};
    vector_EsmResult rsp = {EsmResult::INVALID_PORT_ID, EsmResult::INVALID_PORT_ID};
    vector_EsmResult testRsp;

    diagIfMock.DiagIfSetPortTestMode(SwitchPhyList, errorTestMode, rsp);
    EXPECT_EQ(rsp[0], EsmResult::INVALID_PORT_ID);
    EXPECT_EQ(rsp[1], EsmResult::INVALID_PORT_ID);

    const vector_uint8_t testMode {0, 0};
    EXPECT_CALL(diagIfMock, SendMcuComPkt(_,_)).Times(2);
    EXPECT_CALL(diagIfMock, GetReqPktHeader(_,_,_)).Times(2);

    int testBufLen = (ESM_MCU_COM_RSP_HEADER_LEN - 1) + SwitchPhyList.size() - 1;
    EXPECT_CALL(diagIfMock, WaitForMcuReplay()).WillOnce(Return(true));
    //EXPECT_CALL(diagIfMock,RcvMcuComReplyPkt(_,_)).WillOnce(SetArgPointee<1>(testBufLen));
    diagIfMock.DiagIfSetPortTestMode(SwitchPhyList, testMode, testRsp);
    EXPECT_EQ(testRsp[0], EsmResult::FAIL);

    testBufLen = (ESM_MCU_COM_RSP_HEADER_LEN - 1) + SwitchPhyList.size();
    uint8_t testBuf[testBufLen];
    memset(testBuf, (uint8_t)(EsmResult::FAIL), sizeof(uint8_t)*testBufLen);
    EXPECT_CALL(diagIfMock, WaitForMcuReplay()).WillOnce(Return(true));
    //EXPECT_CALL(diagIfMock, RcvMcuComReplyPkt(_,_)).WillOnce(DoAll(SetArrayArgument<0>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<1>(testBufLen)));
    diagIfMock.DiagIfSetPortTestMode(SwitchPhyList, testMode, testRsp);
    EXPECT_EQ(testRsp[1], EsmResult::FAIL);
    //EXPECT_EQ(testRsp[2], EsmResult::FAIL);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfSetPortTestMode_SUCCESS) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    const vector_uint8_t testMode {0, 0};
    vector_EsmResult rsp;

    int testBufLen = (ESM_MCU_COM_RSP_HEADER_LEN - 1) + SwitchPhyList.size();
    uint8_t testBuf[testBufLen];
    memset(testBuf, (uint8_t)(EsmResult::SUCCESS), sizeof(uint8_t)*testBufLen);
    EXPECT_CALL(diagIfMock, SendMcuComPkt(_,_)).Times(1);
    EXPECT_CALL(diagIfMock, GetReqPktHeader(_,_,_)).Times(1);
    EXPECT_CALL(diagIfMock, WaitForMcuReplay()).WillOnce(Return(true));
    //EXPECT_CALL(diagIfMock, RcvMcuComReplyPkt(_,_)).WillOnce(DoAll(SetArrayArgument<0>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<1>(testBufLen)));
    diagIfMock.DiagIfSetPortTestMode(SwitchPhyList, testMode, rsp);
    //EXPECT_EQ(rsp[0], EsmResult::SUCCESS);
    //EXPECT_EQ(rsp[1], EsmResult::SUCCESS);
}

/*
TEST_F(EsmHandlerDiagIfTest, TestGetEqosPortPos) {
    const vector_uint8_t SwitchPhyList { 1, 8};

    EXPECT_EQ(esmHandlerDiagIf::getInstance().GetEqosPortPos(SwitchPhyList), 1);

    const vector_uint8_t NoEqos { 1, 7};
    EXPECT_EQ(esmHandlerDiagIf::getInstance().GetEqosPortPos(NoEqos), 2);
}
*/

TEST_F(EsmHandlerDiagIfTest, TestWaitForMcuReplay) {
    esmHandlerDiagIf::getInstance().mcuComSocketId = -1;
    EXPECT_EQ(esmHandlerDiagIf::getInstance().WaitForMcuReplay(), false);
    esmHandlerDiagIf::getInstance().mcuComSocketId = 1;
    EXPECT_EQ(esmHandlerDiagIf::getInstance().WaitForMcuReplay(), true);
}

TEST_F(EsmHandlerDiagIfTest, TestRcvMcuComReplyPkt) {
    uint8_t buf[2000];
    int bufLen = 0;
    esmHandlerDiagIf::getInstance().mcuComSocketId = -1;
    esmHandlerDiagIf::getInstance().RcvMcuComReplyPkt(buf, &bufLen);
    EXPECT_EQ(bufLen, -1);
    esmHandlerDiagIf::getInstance().mcuComSocketId = 2;
    esmHandlerDiagIf::getInstance().RcvMcuComReplyPkt(buf, &bufLen);
    EXPECT_EQ(bufLen, 10);
}

TEST_F(EsmHandlerDiagIfTest, TestSendMcuComPkt) {
    uint8_t pkt[2000];
    uint32_t pktLen = 2000;
    esmHandlerDiagIf::getInstance().mcuComSocketId = -1;
    esmHandlerDiagIf::getInstance().SendMcuComPkt(pkt, pktLen);
    EXPECT_EQ(pktLen, 2000);
    esmHandlerDiagIf::getInstance().mcuComSocketId = 1;
    esmHandlerDiagIf::getInstance().SendMcuComPkt(pkt, pktLen);
    EXPECT_EQ(pktLen, 2000);
}

/* */
TEST_F(EsmHandlerDiagIfTest, TestReqDiagInfoFromMcu) {
    const vector_uint8_t SwitchPhyList { 1, 8};
    uint8_t buf[2000];
    int bufLen = sizeof(buf);
    esmHandlerDiagIf::getInstance().mcuComSocketId = -1;
    bool ret = esmHandlerDiagIf::getInstance().ReqDiagInfoFromMcu(EsmMcuComCmdId::GET_PORT_LINK_STATUS, SwitchPhyList, buf, &bufLen);
    EXPECT_EQ(ret, false);
    esmHandlerDiagIf::getInstance().mcuComSocketId = 2;
    ret = esmHandlerDiagIf::getInstance().ReqDiagInfoFromMcu(EsmMcuComCmdId::GET_PORT_LINK_STATUS, SwitchPhyList, buf, &bufLen);
    EXPECT_EQ(ret, true);
    esmHandlerDiagIf::getInstance().mcuComSocketId = 1;
    ret = esmHandlerDiagIf::getInstance().ReqDiagInfoFromMcu(EsmMcuComCmdId::GET_PORT_LINK_STATUS, SwitchPhyList, buf, &bufLen);
    EXPECT_EQ(ret, false);
}

TEST_F(EsmHandlerDiagIfTest, TestTcpdumpManageCycTask) {
    esmHandlerDiagIf::getInstance().DiagIfEnableTcpdump(TcpdumpDstPort::PORT_ETH_1, 1);
    esmHandlerDiagIf::getInstance().DiagIfEnableTcpdump(TcpdumpDstPort::PORT_ETH_1, 1);
    esmHandlerDiagIf::getInstance().DiagIfEnableTcpdump(TcpdumpDstPort::PORT_ETH_1, 1);
    esmHandlerDiagIf::getInstance().TcpdumpManageCycTask();
    esmHandlerDiagIf::getInstance().DiagIfDisableTcpDump();
    for (int i = 0; i <= 10; i++)
    {
        esmHandlerDiagIf::getInstance().TcpdumpManageCycTask();
    }
    esmHandlerDiagIf::getInstance().DiagIfEnableTcpdump(TcpdumpDstPort::PORT_ETH_0, 1);
    esmHandlerDiagIf::getInstance().TcpdumpManageCycTask();
    esmHandlerDiagIf::getInstance().DiagIfDisableTcpDump();
    for (int i = 0; i <= 10; i++)
    {
        esmHandlerDiagIf::getInstance().TcpdumpManageCycTask();
    }
    esmHandlerDiagIf::getInstance().DiagIfEnableTcpdump(TcpdumpDstPort::PORT_ETH_0, 5);
    esmHandlerDiagIf::getInstance().TcpdumpManageCycTask();
    esmHandlerDiagIf::getInstance().DiagIfDisableTcpDump();
    for (int i = 0; i <= 10; i++)
    {
        esmHandlerDiagIf::getInstance().TcpdumpManageCycTask();
    }
    esmHandlerDiagIf::getInstance().DiagIfEnableTcpdump((TcpdumpDstPort)(3), 5);
    esmHandlerDiagIf::getInstance().TcpdumpManageCycTask();
}
/**/
TEST_F(EsmHandlerDiagIfTest, TestDiagIfEnableTcpdump_2) {
    const TcpdumpDstPort dumpPort = TcpdumpDstPort::PORT_ETH_1;
    esmHandlerDiagIf::getInstance().DiagIfEnableTcpdump(dumpPort, 5);
    esmHandlerDiagIf::getInstance().DiagIfDisableTcpDump();
    esmHandlerDiagIf::getInstance().DiagIfEnableTcpdump(dumpPort, 5);
    for (int i = 0; i <= 10; i++)
    {
        esmHandlerDiagIf::getInstance().TcpdumpManageCycTask();
    }
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfReadSwitchReg_FAIL) {
    const uint8_t port = 1;
    const uint16_t regAddr = 0x04;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN + 3;

    uint32_t ret = 0;
    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArgPointee<3>(testBufLen), Return(true)));
    ret = diagIfMock.DiagIfReadSwitchReg(port, regAddr);
    EXPECT_EQ(ret, 0xFFFFFFFF);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfReadSwitchReg_SUCCESS) {
    const uint8_t port = 1;
    const uint16_t regAddr = 0x04;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN + 4;
    uint8_t testBuf[testBufLen];
    memset(testBuf, 1, sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen),SetArgPointee<3>(testBufLen), Return(true)));
    uint32_t ret = diagIfMock.DiagIfReadSwitchReg(port, regAddr);
    EXPECT_EQ(ret, 0x1010101);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfWriteSwitchReg_FAIL) {
    const uint8_t port = 1;
    const uint16_t regAddr = 0x04;
    const uint32_t regVal = 0x1010101;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN - 1;

    EsmResult ret = EsmResult::SUCCESS;
    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArgPointee<3>(testBufLen), Return(true)));
    ret = diagIfMock.DiagIfWriteSwitchReg(port, regAddr, regVal);
    EXPECT_EQ(ret, EsmResult::FAIL);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfWriteSwitchReg_SUCCESS) {
    const uint8_t port = 1;
    const uint16_t regAddr = 0x04;
    const uint32_t regVal = 0x1010101;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN;
    uint8_t testBuf[testBufLen];
    memset(testBuf, (uint8_t)(EsmResult::SUCCESS), sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen),SetArgPointee<3>(testBufLen), Return(true)));
    EsmResult ret = diagIfMock.DiagIfWriteSwitchReg(port, regAddr, regVal);
    EXPECT_EQ(ret, EsmResult::SUCCESS);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfReadPhyReg_FAIL) {
    const uint8_t port = 1;
    const uint8_t devAddr = 1;
    const uint16_t regAddr = 0x04;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN + 3;

    uint32_t ret = 0;
    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArgPointee<3>(testBufLen), Return(true)));
    ret = diagIfMock.DiagIfReadPhyReg(port, devAddr, regAddr);
    EXPECT_EQ(ret, 0xFFFFFFFF);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfReadPhyReg_SUCCESS) {
    const uint8_t port = 1;
    const uint8_t devAddr = 1;
    const uint16_t regAddr = 0x04;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN + 4;
    uint8_t testBuf[testBufLen];
    memset(testBuf, 1, sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen),SetArgPointee<3>(testBufLen), Return(true)));
    uint32_t ret = diagIfMock.DiagIfReadPhyReg(port, devAddr, regAddr);
    EXPECT_EQ(ret, 0x1010101);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfWritePhyReg_FAIL) {
    const uint8_t port = 1;
    const uint8_t devAddr = 1;
    const uint16_t regAddr = 0x04;
    const uint32_t regVal = 0x1010101;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN - 1;

    EsmResult ret = EsmResult::SUCCESS;
    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArgPointee<3>(testBufLen), Return(true)));
    ret = diagIfMock.DiagIfWritePhyReg(port, devAddr, regAddr, regVal);
    EXPECT_EQ(ret, EsmResult::FAIL);
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfWritePhyReg_SUCCESS) {
    const uint8_t port = 1;
    const uint8_t devAddr = 1;
    const uint16_t regAddr = 0x04;
    const uint32_t regVal = 0x1010101;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN;
    uint8_t testBuf[testBufLen];
    memset(testBuf, (uint8_t)(EsmResult::SUCCESS), sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen),SetArgPointee<3>(testBufLen), Return(true)));
    EsmResult ret = diagIfMock.DiagIfWritePhyReg(port, devAddr, regAddr, regVal);
    EXPECT_EQ(ret, EsmResult::SUCCESS);
}

/* */
TEST_F(EsmHandlerDiagIfTest, TestDiagIfEthWildcardCmd) {
    std::string req = "mcuTEST";
    std::string rsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN;
    uint8_t testBuf[testBufLen];
    memset(testBuf, 1, sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(Return(false));
    diagIfMock.DiagIfEthWildcardCmd(req, rsp);
    EXPECT_EQ(rsp, "Cmd ret error\n");

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen),SetArgPointee<3>(testBufLen), Return(true)));
    diagIfMock.DiagIfEthWildcardCmd(req, rsp);
    EXPECT_EQ((uint8_t)rsp[0], 1);

    rsp = "NoRspUpdate";
    req = "soc_test";
    diagIfMock.DiagIfEthWildcardCmd(req, rsp);
    EXPECT_EQ(rsp, "NoRspUpdate");

    rsp = "NoRspUpdate";
    req = "soc_ifconfig";
    diagIfMock.DiagIfEthWildcardCmd(req, rsp);
    bool containsEther = (rsp.find("ether") != std::string::npos);
    EXPECT_EQ(containsEther, true);
    //EXPECT_EQ(rsp, "rsp");

    rsp = "NoRspUpdate";
    req = "ERROR_TEST";
    diagIfMock.DiagIfEthWildcardCmd(req, rsp);
    EXPECT_EQ(rsp, "NoRspUpdate");    
}
/* */
TEST_F(EsmHandlerDiagIfTest, TestSwitchPortMirror) {
    const uint8_t port = 1;
    const uint16_t srcPortMask = 0x04;
    const uint16_t time = 5;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN;
    uint8_t testBuf[testBufLen];
    memset(testBuf, (uint8_t)(EsmResult::SUCCESS), sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillRepeatedly(Return(false));
    //enable mirror, send to MCU fail, cause info clear
    diagIfMock.DiagIfEnableSwitchPortMirror(port, srcPortMask, time);
    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillRepeatedly(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen - 1),Return(true)));
    //send to MCU succeed, mirror enabled
    diagIfMock.DiagIfEnableSwitchPortMirror(port, srcPortMask, time);
    //mirror enabled twice, result in mirror disable
    diagIfMock.DiagIfEnableSwitchPortMirror(port, srcPortMask, time);
    //mirror not enabled, cannot disable
    diagIfMock.DiagIfDisableSwitchPortMirror();
    diagIfMock.DiagIfDisableSwitchPortMirror();

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen - 1),Return(true)));
    //send to MCU succeed, mirror enabled
    diagIfMock.DiagIfEnableSwitchPortMirror(port, srcPortMask, time);
    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(Return(false));
    //send to mcu failed, disable mirror fail
    diagIfMock.DiagIfDisableSwitchPortMirror();
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfGetSwitchATU) {
    vector_SwitchATU atu;
    CEsmServer::getInstance()->mEsmDiag = &esmDiagMock;
    esmDiagMock.mDiagData.push_back(12345);

    EXPECT_CALL(esmDiagMock,  getSwitchATUTable()).WillOnce(Return(true));
    esmHandlerDiagIf::getInstance().DiagIfGetSwitchATU(atu);
}

TEST_F(EsmHandlerDiagIfTest, TestNetworkMonitor) {
    for (int i = 0; i < 199; i++)
    {
        esmHandlerDiagIf::getInstance().NetworkMonitor();
    }
    CEsmServer::getInstance()->mEsmDiag = &esmDiagMock;
    esmHandlerDiagIf::getInstance().swKeepAliveSocketId = 4;

    for (int i = 0; i < 300; i++)
    {
        esmHandlerDiagIf::getInstance().NetworkMonitor();
    }
    #undef ESM_ETH_POWER_ON_MONITOR_TIMEOUT
    #define ESM_ETH_POWER_ON_MONITOR_TIMEOUT 600
    for (int i = 0; i < 200; i++)
    {
        esmHandlerDiagIf::getInstance().NetworkMonitor();
    }
}

TEST_F(EsmHandlerDiagIfTest, TestDiagIfReadPortFramLoseRate) {

    const vector_uint8_t emptyList;
    vector_uint8_t rate;
    esmHandlerDiagIf::getInstance().DiagIfReadPortFramLoseRate(emptyList, rate);
    const vector_uint8_t SwitchPhyList { 1, 8};
    CEsmServer::getInstance()->mEsmDiag = &esmDiagMock;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN + (int)SwitchPhyList.size();
    uint8_t testBuf[testBufLen];
    memset(testBuf, 1, sizeof(uint8_t)*testBufLen);

    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<3>(testBufLen), Return(true)));
   // EXPECT_CALL(diagIfMock,  GetEqosPortPos(SwitchPhyList)).WillOnce(Return(2));
    diagIfMock.DiagIfReadPortFramLoseRate(SwitchPhyList, rate);
    EXPECT_EQ(uint8_t(rate[0]), 1);
    EXPECT_EQ(uint8_t(rate[1]), 1);

    vector_uint8_t rsp;
    EXPECT_CALL(diagIfMock,  ReqDiagInfoFromMcu(_,_,_,_)).WillOnce(DoAll(SetArrayArgument<2>(&testBuf[0],&testBuf[0] + testBufLen), SetArgPointee<3>(testBufLen), Return(true)));
   // EXPECT_CALL(diagIfMock,  GetEqosPortPos(SwitchPhyList)).WillOnce(Return(1));
    diagIfMock.DiagIfReadPortFramLoseRate(SwitchPhyList, rsp);
    EXPECT_EQ(uint8_t(rsp[2]), 0);
    EXPECT_EQ(uint8_t(rsp[3]), 0);
}

TEST_F(EsmHandlerDiagIfTest, TestEnableComChannel) {
    for (int i = 0; i < 15; i++){
        esmHandlerDiagIf::getInstance().EnableComChannel();
    }
}



TEST_F(EsmHandlerDiagIfTest, TestTickCycTimerThread) {
    for (int i = 0; i < 5; i++)
    {
        EXPECT_EQ(esmHandlerDiagIf::getInstance().TickCycTimerThread(nullptr), nullptr);
    }
}




