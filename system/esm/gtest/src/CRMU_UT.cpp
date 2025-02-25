#include <gtest/gtest.h>
#include <gmock/gmock.h>


#include "CRMU.h"

#include "CNetif_MOCK.h"
#include "CEsmEfuse_MOCK.h"
#include "CEsmUr_MOCK.h"
#include "CEsmDiag_MOCK.h"
#include "CEsmUrIPC_MOCK.h"
#include "CEsm.h"


using ::testing::Return;
using ::testing::_;

using namespace std;
using localEsm::CRMU;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::SwitchRegInfo;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::RMUFrame;

class CNetifMock;
class CEsmEfuseMock;
class CEsmUrMock;
class CEsmDiagMock;
class CEsmServerMock;
class CRMU;

class CRMUTest : public ::testing::Test {

public:
CNetifMock netifMock;
CRMU *rmu_UT= new CRMU(&netifMock);

void SetUp() override {
    //EXPECT_CALL(netifMock, registerClient(_));
    //rmu_UT = new CRMU(&netifMock);
    cout << "SetUp runs before each case." << endl;
}

void TearDown() override {
    delete rmu_UT;
    cout << "TearDown runs after each case." << endl;
}
};

TEST_F(CRMUTest, Testoperator) {
    EXPECT_CALL(netifMock, registerClient(_)).Times(2);
    CRMU test1(&netifMock);
    CRMU test2(&netifMock);
    //test1 = test2;
}
/*
TEST_F(CRMUTest, TestregisterClient) {
    rmu_UT->registerClient(nullptr, ESM_CLASS_ID_EFUSE);
    EXPECT_EQ(rmu_UT->mClientEfuse, nullptr);

    rmu_UT->registerClient(nullptr, ESM_CLASS_ID_DIAG);
    EXPECT_EQ(rmu_UT->mClientDiag, nullptr);

    rmu_UT->registerClient(nullptr, ESM_CLASS_ID_UR);
    EXPECT_EQ(rmu_UT->mClientUr, nullptr);

    rmu_UT->registerClient(nullptr, ESM_CLASS_ID_UR + 1);
}
*/
/*
TEST_F(CRMUTest, TestthreadFuncRmuRx) {
    EXPECT_EQ(rmu_UT->threadFuncRmuRx(nullptr), nullptr);

    EXPECT_CALL(netifMock, registerClient(_)).Times(2);
    CRMU test(&netifMock);
    rmu_UT->threadFuncRmuRx(&test);
    CRMU test2(&netifMock);
    RMUFrame rmu_frame = {0};
    test2.mRMUFrameQ.push(rmu_frame);
    rmu_UT->threadFuncRmuRx(&test2);
}


TEST_F(CRMUTest, Testinit) {
    EXPECT_EQ(rmu_UT->init(), true);
    EXPECT_EQ(rmu_UT->init(), true);
}
*/
/*
TEST_F(CRMUTest, TestgetSwitchDevID) {
    rmu_UT->mSwitchIDFound = false;
    EXPECT_CALL(netifMock, sendData(_, _)).WillOnce(Return(ESM_SUCCESS)).WillRepeatedly(Return(ESM_FAILURE));
    EXPECT_EQ(rmu_UT->getSwitchDevID(), false);

    rmu_UT->mSwitchIDFound = true;
    EXPECT_CALL(netifMock, sendData(_, _)).WillOnce(Return(ESM_SUCCESS)).WillRepeatedly(Return(ESM_SUCCESS));
    EXPECT_EQ(rmu_UT->getSwitchDevID(), true);
}
*/

TEST_F(CRMUTest, TestparseSwitchDevID) {
    rmu_UT->mRMUFrameResp.dsatag = 0;
    rmu_UT->parseSwitchDevID();
    EXPECT_EQ(rmu_UT->mSwitchID, 0);
}

TEST_F(CRMUTest, TestsendRMURequest) {
    EXPECT_EQ(rmu_UT->sendRMURequest(0, 0, nullptr, 1, 0, nullptr), 0);

    uint8_t data = 11;
    EXPECT_CALL(netifMock, sendData(_, _)).WillOnce(Return(ESM_FAILURE));
    EXPECT_EQ(rmu_UT->sendRMURequest(ESM_CLASS_ID_EFUSE, GET_DEV_ID, &data, 3, 0, nullptr), ESM_FAILURE);

    EXPECT_CALL(netifMock, sendData(_, _)).WillOnce(Return(ESM_FAILURE));
    EXPECT_EQ(rmu_UT->sendRMURequest(ESM_CLASS_ID_EFUSE, UR_HANDSHAKE, &data, 3, 0, nullptr), ESM_FAILURE);

    EXPECT_EQ(rmu_UT->sendRMURequest(ESM_CLASS_ID_EFUSE, UR_HANDSHAKE, &data, 1500, 0, nullptr), ESM_FAILURE);

    EXPECT_EQ(rmu_UT->sendRMURequest(ESM_CLASS_ID_DIAG, RW_SWITCH_REG, &data, 3, 0, nullptr), ESM_FAILURE);

    SwitchRegInfo reg = {1, 2, 3, 4};
    
    EXPECT_CALL(netifMock, sendData(_, _)).WillOnce(Return(ESM_SUCCESS));
    EXPECT_EQ(rmu_UT->sendRMURequest(ESM_CLASS_ID_DIAG, RW_SWITCH_REG, &data, 3, 0, &reg), ESM_SUCCESS);
}

TEST_F(CRMUTest, TestdumpATU) {
    EXPECT_CALL(netifMock, sendData(_, _)).WillOnce(Return(ESM_SUCCESS));
    EXPECT_EQ(rmu_UT->dumpATU(ESM_CLASS_ID_DIAG, RW_SWITCH_REG, true, 0), ESM_SUCCESS);

    rmu_UT->mSeqNum = 0xFF;
    EXPECT_CALL(netifMock, sendData(_, _)).WillOnce(Return(ESM_FAILURE));
    EXPECT_EQ(rmu_UT->dumpATU(DUMP_ATU, ESM_CLASS_ID_DIAG, false, 0), ESM_FAILURE);

    uint64_t macAddr = 0x02515200000B;
    EXPECT_CALL(netifMock, sendData(_, _)).WillOnce(Return(ESM_FAILURE));
    EXPECT_EQ(rmu_UT->dumpATU(DUMP_ATU, ESM_CLASS_ID_DIAG, false, macAddr), ESM_FAILURE);
}

TEST_F(CRMUTest, TestdumpATU_2) {
    EXPECT_CALL(netifMock, sendData(_, _)).WillOnce(Return(ESM_SUCCESS));
    EXPECT_EQ(rmu_UT->dumpMIBInfo(DUMP_MIB, DUMP_MIB, false, 0), ESM_SUCCESS);

    rmu_UT->mSeqNum = 0xFF;
    EXPECT_CALL(netifMock, sendData(_, _)).WillRepeatedly(Return(ESM_FAILURE));
    EXPECT_EQ(rmu_UT->dumpATU(DUMP_ATU, ESM_CLASS_ID_DIAG, true, 0), ESM_FAILURE);
    EXPECT_EQ(rmu_UT->dumpATU(DUMP_ATU, DUMP_ATU, true, 0), ESM_ERR_REQID);
}

TEST_F(CRMUTest, TestdumpMIBInfo) {
    EXPECT_CALL(netifMock, sendData(_, _)).WillOnce(Return(ESM_SUCCESS));
    EXPECT_EQ(rmu_UT->dumpMIBInfo(DUMP_MIB, DUMP_MIB, 0, false), ESM_SUCCESS);


    rmu_UT->mSeqNum = 0xFF;
    EXPECT_CALL(netifMock, sendData(_, _)).WillRepeatedly(Return(ESM_FAILURE));
    EXPECT_EQ(rmu_UT->dumpMIBInfo(ESM_CLASS_ID_DIAG, DUMP_MIB, 0, true), ESM_FAILURE);
    EXPECT_EQ(rmu_UT->dumpMIBInfo(DUMP_MIB, DUMP_MIB, 0, true), ESM_ERR_REQID);
}

TEST_F(CRMUTest, TestdumpMIBInfo_2) {
    EXPECT_CALL(netifMock, sendData(_, _)).WillOnce(Return(ESM_SUCCESS));
    EXPECT_EQ(rmu_UT->dumpMIBInfo(RW_SWITCH_REG, ESM_CLASS_ID_DIAG, 0, true), ESM_SUCCESS);
}


TEST_F(CRMUTest, TestenqueueRxFrame) {
    rmu_UT->enqueueRxFrame(nullptr, 0);
    sem_t test;
    rmu_UT->mSemRMURx = test;
    while (!rmu_UT->mRMUFrameQ.empty())
    {
        rmu_UT->mRMUFrameQ.pop();
    }
    uint8_t buf = 0x10;
    rmu_UT->enqueueRxFrame(&buf, 1500);
    EXPECT_EQ(rmu_UT->mRMUFrameQ.empty(), true);

    rmu_UT->enqueueRxFrame(&buf, 10);
    EXPECT_EQ(rmu_UT->mRMUFrameQ.empty(), false);
}

TEST_F(CRMUTest, TestwaitResp) {
    sem_t test;
    rmu_UT->mSemRMURx = test;    
    EXPECT_EQ(rmu_UT->waitResp(), true);
}

TEST_F(CRMUTest, TestmapSeqnumWithClient) {
    EXPECT_EQ(rmu_UT->mapSeqnumWithClient(DUMP_MIB, ESM_CLASS_ID_DIAG), false);

    rmu_UT->mSeqNum = 0xFF;
    EXPECT_EQ(rmu_UT->mapSeqnumWithClient(DUMP_MIB, DUMP_MIB), true);

    EXPECT_EQ(rmu_UT->mapSeqnumWithClient(ESM_CLASS_ID_DIAG, DUMP_MIB), true);
}

TEST_F(CRMUTest, TestprocessRxData) {
    rmu_UT->SeqnumClientMapList.clear();
    rmu_UT->processRxData();

    CEsmEfuseMock esmEfuseMock;
    CEsmUrMock esmUrMock;
    CEsmDiagMock esmDiagMock;

    rmu_UT->registerClient(&esmEfuseMock, ESM_CLASS_ID_EFUSE);
    rmu_UT->registerClient(&esmUrMock, ESM_CLASS_ID_UR);
    rmu_UT->registerClient(&esmDiagMock, ESM_CLASS_ID_DIAG);

    rmu_UT->mSeqNum = ntohl(0x10000000);
    rmu_UT->mapSeqnumWithClient(ESM_CLASS_ID_EFUSE, GET_DEV_ID);
    rmu_UT->mRMUFrameResp.dsatag = 0x10000000;
    rmu_UT->mRMUFrameResp.code = ntohs(RMU_RESP_FORMAT);
    EXPECT_CALL(esmEfuseMock, processResp(_, GET_DEV_ID));
    rmu_UT->processRxData();
    EXPECT_EQ(rmu_UT->mSwitchIDFound, false);

    rmu_UT->SeqnumClientMapList.clear();
    rmu_UT->mSeqNum = ntohl(0x20000000);
    rmu_UT->mapSeqnumWithClient(ESM_CLASS_ID_UR, GET_FW_VERSION);
    rmu_UT->mRMUFrameResp.dsatag = 0x20000000;
    EXPECT_CALL(esmUrMock, processResp(_, GET_FW_VERSION));
    rmu_UT->processRxData();

    rmu_UT->SeqnumClientMapList.clear();
    rmu_UT->mSeqNum = ntohl(0x30000000);
    rmu_UT->mapSeqnumWithClient(ESM_CLASS_ID_DIAG, DUMP_MIB);
    rmu_UT->mRMUFrameResp.dsatag = 0x30000000;
    EXPECT_CALL(esmDiagMock, processResp(_, DUMP_MIB));
    rmu_UT->processRxData();

    rmu_UT->SeqnumClientMapList.clear();
    rmu_UT->mSeqNum = ntohl(0x40000000);
    rmu_UT->mapSeqnumWithClient(DUMP_MIB, DUMP_MIB);
    rmu_UT->mRMUFrameResp.dsatag = 0xFF;
    rmu_UT->processRxData();
    rmu_UT->mRMUFrameResp.dsatag = 0x40000000;
    rmu_UT->processRxData();

    rmu_UT->SeqnumClientMapList.clear();
    rmu_UT->mSeqNum = ntohl(0x50000000);
    rmu_UT->mapSeqnumWithClient(ESM_CLASS_ID_EFUSE, GET_DEV_ID);
    rmu_UT->mRMUFrameResp.dsatag = 0x50000000;
    rmu_UT->mRMUFrameResp.code = ntohs(MSG_RMU_GETID);
    rmu_UT->mRMUFrameResp.format_pad = ntohs(RMU_RESP_FORMAT);
    EXPECT_CALL(esmEfuseMock, processResp(_, GET_DEV_ID));
    rmu_UT->processRxData();
    EXPECT_EQ(rmu_UT->mSwitchIDFound, true);
}

TEST_F(CRMUTest, TestclearMapOnTimeout) {
    rmu_UT->mSeqNum = 1;
    rmu_UT->mapSeqnumWithClient(ESM_CLASS_ID_EFUSE, GET_DEV_ID);
    EXPECT_EQ(rmu_UT->clearMapOnTimeout(ESM_CLASS_ID_EFUSE, GET_DEV_ID), true);
    EXPECT_EQ(rmu_UT->clearMapOnTimeout(ESM_CLASS_ID_EFUSE, GET_DEV_ID), false);
    rmu_UT->mSeqNum = 1;
    rmu_UT->mapSeqnumWithClient(ESM_CLASS_ID_EFUSE, GET_DEV_ID);
    EXPECT_EQ(rmu_UT->clearMapOnTimeout(ESM_CLASS_ID_EFUSE, GET_FW_VERSION), false);
}

TEST_F(CRMUTest, TestsetRegCmd) {
    EXPECT_EQ(rmu_UT->setRegCmd(3, 0, 0, 0), 0x1C);
    uint8_t cmd = 0xFF;
    uint32_t ret = (uint32_t)cmd << 26;
    EXPECT_EQ(rmu_UT->setRegCmd(cmd, 0, 0, 0), APP_NTOHL(ret));
}
