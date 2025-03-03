//#include "ara/core/promise.h"

#include "esmHandler.h"
#include "CEsm.h"
#include "CEsmServer.h"
#include "CEsmDiag_MOCK.h"
#include "CEsmUr_MOCK.h"
#include "CEsmEfuse_MOCK.h"
//#include "esmHandlerDiagIf_MOCK.h"
//#include "com/bosch/wave3/esm/esminterface_common.h"
//#include "com/bosch/wave3/esm/esminterface_proxy.h"

#include <iostream>

#include "gtest/gtest.h"
#include "gmock/gmock.h"

//--jarvis add
//#include "ara/com/mock_instanceidentifier.h"

using ::testing::AnyNumber;
using ::testing::ReturnRef;
using ::testing::Return;
using ::testing::SetArrayArgument;
using ::testing::SetArgPointee;
using ::testing::DoAll;
using ::testing::_;
using ::testing::ByRef;

using namespace std;
using localEsm::esmHandler;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::TcpdumpDstPort;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
//using localEsm::esmHandlerDiagIf;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

//class esmHandlerDiagIfMock;
//class esmHandlerDiagIf;
class esmHandler;
class CEsmDiagMock;
class CEsmUrMock;
class CEsmEfuseMock;

class EsmHandlerTest : public ::testing::Test {

public:
CEsmDiagMock esmDiagMock;
CEsmEfuseMock esmEfuseMock;
CEsmUrMock esmUrMock;

void SetUp() override {
    CEsm::getInstance().mEsmUrIf = &esmUrMock;
    CEsm::getInstance().mEsmEfuse = &esmEfuseMock;
    cout << "SetUp runs before each case." << endl;
}

void TearDown() override {
    cout << "TearDown runs after each case." << endl;
}
};

TEST_F(EsmHandlerTest, TestgetInstance) {
    esmHandler::getInstance();
}

TEST_F(EsmHandlerTest, TestOfferEsmService) {
    ara::com::InstanceIdentifier iden("test");
    esmHandler *esmHandlerUT = new esmHandler(iden);
    EXPECT_CALL(*esmHandlerUT, OfferService).Times(1);
    esmHandlerUT->OfferEsmService();

   // EXPECT_CALL(*esmHandlerUT, StopOfferService).Times(1);
    delete esmHandlerUT;
}
/**/
/*
TEST_F(EsmHandlerTest, TestDiagIfGetSwitchEfuseStatus) {
    EXPECT_CALL(esmEfuseMock, GetEfuseStatus()).WillOnce(Return(EFUSE_FLASHED));
    ara::core::Future<com::bosch::wave3::esm::OutputGetSwitchEfuseStatus> res = esmHandler::getInstance().GetSwitchEfuseStatus();
    EXPECT_EQ(res.get().status, EfuseStatus::EFUSE);
    EXPECT_CALL(esmEfuseMock, GetEfuseStatus()).WillOnce(Return(EFUSE_NOT_FLASHED));
    res = esmHandler::getInstance().GetSwitchEfuseStatus();
    EXPECT_EQ(res.get().status, EfuseStatus::NONE_EFUSE);
}
*/
TEST_F(EsmHandlerTest, TestGetPortLinkStatus) {
    const vector_uint8_t SwitchPhyList { 1, 8};
    vector_uint8_t rsp = {0};
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN - 1;

    ara::core::Future<com::bosch::wave3::esm::OutputGetPortLinkStatus> res = esmHandler::getInstance().GetPortLinkStatus(SwitchPhyList);
    rsp = res.get().status;
    EXPECT_EQ(uint8_t(rsp[0]), uint8_t(EsmResult::FAIL));
    EXPECT_EQ(uint8_t(rsp[1]), uint8_t(EsmResult::FAIL));
}

TEST_F(EsmHandlerTest, TestDiagIfGetPortMibStatistics) {
    const uint8_t port = 1;
    CEsmServer::getInstance()->mEsmDiag = &esmDiagMock;
    esmDiagMock.mDiagData.push_back(123);
    EXPECT_CALL(esmDiagMock,  getSwitchMIBInfo(_));
    ara::core::Future<com::bosch::wave3::esm::OutputGetPortMibStatistics> res = esmHandler::getInstance().GetPortMibStatistics(port);
    const vector_uint32_t v_info = res.get().mib;
    EXPECT_EQ(v_info.empty(), false);
}

TEST_F(EsmHandlerTest, TestGetSwitchFwVersion) {
    std::string fwVersion = "TEST";
    EXPECT_CALL(esmUrMock, GetFwVersion()).WillOnce(ReturnRef(fwVersion));
    ara::core::Future<com::bosch::wave3::esm::OutputGetEsmSwitchFwVersion> res = esmHandler::getInstance().GetEsmSwitchFwVersion();
    EXPECT_EQ(res.get().switchFwVer, fwVersion);
}

TEST_F(EsmHandlerTest, TestGetPortCurSqiValue) {
    const vector_uint8_t SwitchPhyList(199, 1);
    vector_uint8_t rsp = {0};
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN - 1;

    ara::core::Future<com::bosch::wave3::esm::OutputGetPortCurSqiValue> res = esmHandler::getInstance().GetPortCurSqiValue(SwitchPhyList);
    rsp = res.get().sqi;
    EXPECT_EQ(uint8_t(rsp[0]), uint8_t(EsmResult::FAIL));
}

TEST_F(EsmHandlerTest, TestGetPortMinSqiValue) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    vector_uint8_t rsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN - 1;

    ara::core::Future<com::bosch::wave3::esm::OutputGetPortMinSqiValue> res = esmHandler::getInstance().GetPortMinSqiValue(SwitchPhyList);
    rsp = res.get().sqi;
    EXPECT_EQ(uint8_t(rsp[0]), uint8_t(EsmResult::FAIL));
    EXPECT_EQ(uint8_t(rsp[1]), uint8_t(EsmResult::FAIL));
}

TEST_F(EsmHandlerTest, TestGetPortPolarityStatus) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    vector_uint8_t rsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN - 1;

    ara::core::Future<com::bosch::wave3::esm::OutputGetPortPolarityStatus> res = esmHandler::getInstance().GetPortPolarityStatus(SwitchPhyList);
    rsp = res.get().status;
    EXPECT_EQ(uint8_t(rsp[0]), uint8_t(EsmResult::FAIL));
    EXPECT_EQ(uint8_t(rsp[1]), uint8_t(EsmResult::FAIL));
}

TEST_F(EsmHandlerTest, TestGetPortMode) {
    const vector_uint8_t SwitchPhyList { 1, 8};
    vector_uint8_t rsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN - 1;

    ara::core::Future<com::bosch::wave3::esm::OutputGetPortMode> res = esmHandler::getInstance().GetPortMode(SwitchPhyList);
    rsp = res.get().mode;
    EXPECT_EQ(uint8_t(rsp[0]), uint8_t(EsmResult::FAIL));
    EXPECT_EQ(uint8_t(rsp[1]), uint8_t(EsmResult::FAIL));
}

TEST_F(EsmHandlerTest, TestGetPortSpeed) {
    const vector_uint8_t SwitchPhyList { 1, 8};
    vector_uint8_t rsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN - 1;

    ara::core::Future<com::bosch::wave3::esm::OutputGetPortSpeed> res = esmHandler::getInstance().GetPortSpeed(SwitchPhyList);
    rsp = res.get().speed;
    EXPECT_EQ(uint8_t(rsp[0]), uint8_t(EsmResult::FAIL));
    EXPECT_EQ(uint8_t(rsp[1]), uint8_t(EsmResult::FAIL));
}

TEST_F(EsmHandlerTest, TestGetPortTestMode) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    vector_uint8_t rsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN - 1;

    ara::core::Future<com::bosch::wave3::esm::OutputGetPortTestMode> res = esmHandler::getInstance().GetPortTestMode(SwitchPhyList);
    rsp = res.get().mode;
    EXPECT_EQ(uint8_t(rsp[0]), uint8_t(EsmResult::FAIL));
    EXPECT_EQ(uint8_t(rsp[1]), uint8_t(EsmResult::FAIL));
}

TEST_F(EsmHandlerTest, TestGetPortLineStatus) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    vector_uint8_t rsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN - 1;

    ara::core::Future<com::bosch::wave3::esm::OutputGetPortLineStatus> res = esmHandler::getInstance().GetPortLineStatus(SwitchPhyList);
    rsp = res.get().status;
    EXPECT_EQ(uint8_t(rsp[0]), uint8_t(EsmResult::FAIL));
    EXPECT_EQ(uint8_t(rsp[1]), uint8_t(EsmResult::FAIL));
}

TEST_F(EsmHandlerTest, TestGetPortDropPktNum) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    vector_uint32_t rsp;
    int testBufLen = ESM_MCU_COM_RSP_HEADER_LEN - 1;

    ara::core::Future<com::bosch::wave3::esm::OutputGetPortDropPktNum> res = esmHandler::getInstance().GetPortDropPktNum(SwitchPhyList);
    rsp = res.get().pktNum;
    EXPECT_EQ(uint8_t(rsp[0]), uint8_t(EsmResult::FAIL));
    EXPECT_EQ(uint8_t(rsp[1]), uint8_t(EsmResult::FAIL));
}

TEST_F(EsmHandlerTest, TestSetPortMode) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    const vector_PortMode modeList {PortMode::SLAVE, PortMode::MASTER};

    ara::core::Future<com::bosch::wave3::esm::OutputSetPortMode> res = esmHandler::getInstance().SetPortMode(SwitchPhyList, modeList);
    vector<EsmResult> esmRes = res.get().result;
    EXPECT_EQ(esmRes[0], EsmResult::FAIL);
}

TEST_F(EsmHandlerTest, TestSetPortSpeed) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    const vector_PortSpeed speedList {PortSpeed::SPEED_100M, PortSpeed::SPEED_1G};

    ara::core::Future<com::bosch::wave3::esm::OutputSetPortSpeed> res = esmHandler::getInstance().SetPortSpeed(SwitchPhyList, speedList);
    vector<EsmResult> esmRes = res.get().result;
    EXPECT_EQ(esmRes[0], EsmResult::FAIL);
}

TEST_F(EsmHandlerTest, TestSetPortTestMode) {
    const vector_uint8_t SwitchPhyList { 1, 7};
    const vector_uint8_t testMode {0, 0};

    ara::core::Future<com::bosch::wave3::esm::OutputSetPortTestMode> res = esmHandler::getInstance().SetPortTestMode(SwitchPhyList, testMode);
    vector<EsmResult> esmRes = res.get().result;
    EXPECT_EQ(esmRes[0], EsmResult::FAIL);
}

TEST_F(EsmHandlerTest, TestEnableSwitchPortMirror) {
    const uint8_t port = 1;
    const uint16_t srcPortMask = 0x04;
    const uint16_t time = 5;

    ara::core::Future<com::bosch::wave3::esm::OutputEnableSwitchPortMirror> res = esmHandler::getInstance().EnableSwitchPortMirror(port, srcPortMask, time);
    EXPECT_EQ(res.get().result, EsmResult::SUCCESS);
}

TEST_F(EsmHandlerTest, TestDisableSwitchPortMirror) {
    ara::core::Future<com::bosch::wave3::esm::OutputDisableSwitchPortMirror> res = esmHandler::getInstance().DisableSwitchPortMirror();
    EXPECT_EQ(res.get().result, EsmResult::SUCCESS);
}

/* no mgbe0 network card,no need to test!
TEST_F(EsmHandlerTest, TestGetMgbe0_0WorkState) {
    ara::core::Future<com::bosch::wave3::esm::OutputGetMgbe0_0WorkState> res = esmHandler::getInstance().GetMgbe0_0WorkState();
    EXPECT_EQ(res.get().result, EsmResult::FAIL);
    res = esmHandler::getInstance().GetMgbe0_0WorkState();
    EXPECT_EQ(res.get().result, EsmResult::SUCCESS);
}
*/
TEST_F(EsmHandlerTest, TestReadSwitchReg) {
    const uint8_t port = 1;
    const uint16_t regAddr = 0x04;

    ara::core::Future<com::bosch::wave3::esm::OutputReadSwitchReg> res = esmHandler::getInstance().ReadSwitchReg(port, regAddr);
    EXPECT_EQ(res.get().regVal, 0xFFFFFFFF);
}

TEST_F(EsmHandlerTest, TestWriteSwitchReg) {
    const uint8_t port = 1;
    const uint16_t regAddr = 0x04;
    const uint32_t regVal = 0x1010101;

    ara::core::Future<com::bosch::wave3::esm::OutputWriteSwitchReg> res = esmHandler::getInstance().WriteSwitchReg(port, regAddr, regVal);
    EXPECT_EQ(res.get().result, EsmResult::FAIL);
}

TEST_F(EsmHandlerTest, TestReadPhyReg) {
    const uint8_t port = 1;
    const uint8_t devAddr = 1;
    const uint16_t regAddr = 0x04;

    ara::core::Future<com::bosch::wave3::esm::OutputReadPhyReg> res = esmHandler::getInstance().ReadPhyReg(port, devAddr, regAddr);
    EXPECT_EQ(res.get().regVal, 0xFFFFFFFF);
}

TEST_F(EsmHandlerTest, TestWritePhyReg) {
    const uint8_t port = 1;
    const uint8_t devAddr = 1;
    const uint16_t regAddr = 0x04;
    const uint32_t regVal = 0x1010101;

    ara::core::Future<com::bosch::wave3::esm::OutputWritePhyReg> res = esmHandler::getInstance().WritePhyReg(port, devAddr, regAddr, regVal);
    EXPECT_EQ(res.get().result, EsmResult::FAIL);
}

TEST_F(EsmHandlerTest, TestEthWildcardCmd) {
    std::string req = "mcuTEST";

    ara::core::Future<com::bosch::wave3::esm::OutputEthWildcardCmd> res = esmHandler::getInstance().EthWildcardCmd(req);
    EXPECT_EQ(res.get().rsp, "Cmd ret error\n");
}

TEST_F(EsmHandlerTest, TestDiagIfEnableTcpdump) {
    const TcpdumpDstPort dumpPort = TcpdumpDstPort::PORT_ETH_1;
    ara::core::Future<com::bosch::wave3::esm::OutputEnableTcpdump> res = esmHandler::getInstance().EnableTcpdump(dumpPort, 0);
    EXPECT_EQ(res.get().result, EsmResult::SUCCESS);
}

TEST_F(EsmHandlerTest, TestDiagIfDisableTcpdump) {
    const TcpdumpDstPort dumpPort = TcpdumpDstPort::PORT_ETH_1;
    ara::core::Future<com::bosch::wave3::esm::OutputDisableTcpDump> res = esmHandler::getInstance().DisableTcpDump();
    EXPECT_EQ(res.get().result, EsmResult::SUCCESS);
}

TEST_F(EsmHandlerTest, TestDiagIfGetSwitchATU) {
    vector_SwitchATU atu;
    CEsmServer::getInstance()->mEsmDiag = &esmDiagMock;
    esmDiagMock.mDiagData.push_back(12345);
    EXPECT_CALL(esmDiagMock, getSwitchATUTable()).WillOnce(Return(false));
    ara::core::Future<com::bosch::wave3::esm::OutputGetSwitchATU> res = esmHandler::getInstance().GetSwitchATU();
    vector_SwitchATU v_info = res.get().atu;
    EXPECT_EQ(v_info.empty(), true);
}

TEST_F(EsmHandlerTest, TestReadPortFramLoseRate) {
    const vector_uint8_t SwitchPhyList { 1, 8};
    vector_uint8_t rsp;

    ara::core::Future<com::bosch::wave3::esm::OutputReadPortFramLoseRate> res = esmHandler::getInstance().ReadPortFramLoseRate(SwitchPhyList);
    rsp = res.get().rate;
    EXPECT_EQ(rsp.empty(), false);
}

TEST_F(EsmHandlerTest, TestSwitchFwUpdate) {
    std::string fwPath = "TEST_PATH";
    EXPECT_CALL(esmUrMock, triggerUr(_)).Times(1);
    esmHandler::getInstance().SwitchFwUpdate(fwPath.c_str());
}

TEST_F(EsmHandlerTest, TestGetSwitchFwUpdateState) {
    FwUpdateState state;
    urStatus testUrStatus;
    testUrStatus.code = UrRespCode::ESM_UR_FILE_NOT_FOUND;
    EXPECT_CALL(esmUrMock, GetUpdateState()).WillOnce(Return(testUrStatus));
    ara::core::Future<com::bosch::wave3::esm::OutputGetSwitchFwUpdateState> res = esmHandler::getInstance().GetSwitchFwUpdateState();
    EXPECT_EQ(res.get().updateState.state, FwUpdateCode::FW_FILE_NOT_FOUND);
}

