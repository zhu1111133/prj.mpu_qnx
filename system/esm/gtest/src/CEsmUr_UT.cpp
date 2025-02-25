#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "CEsmUr.h"

#include "CRMU_MOCK.h"
#include "CEsmUrIPC_MOCK.h"
#include "CEsm.h"
#include "eqos_phy.h"
//#include <sys/neutrino.h>

#include <iostream>
#include <cstdio>
#include <functional>



using ::testing::Return;
using ::testing::_;

using namespace std;
using localEsm::CEsmUr;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::urStatus;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::UrRespCode;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::PartitionName;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::SecName;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::eFwUpdateState;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

class CRMUMock;
class CEsmServerMock;
class CEsmUr;

class CEsmUrTest : public ::testing::Test {

public:
CRMUMock rmuMock;
CEsmServerMock esmServerMock;
CEsmUr *esmUr_UT;

void SetUp() override {
    EXPECT_CALL(rmuMock, registerClient(_,ESM_CLASS_ID_UR));
    EXPECT_CALL(esmServerMock, onRegister(_,ESM_CLASS_ID_UR)); 
    esmUr_UT = new CEsmUr(&esmServerMock, &rmuMock);
    cout << "SetUp runs before each case." << endl;
}

void TearDown() override {
    delete esmUr_UT;
    cout << "TearDown runs after each case." << endl;
}
};

TEST_F(CEsmUrTest, TestReqBuildString) {
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_UR, GET_BUILD_STR, _, GET_FW_VER_REQ_LEN, RMU_CMD_NA, nullptr));
    esmUr_UT->ReqBuildString();
}

TEST_F(CEsmUrTest, TestReqFwVersion) {
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_UR, GET_FW_VERSION, _, GET_CRC_CONFIG_LEN, RMU_CMD_NA, nullptr));
    esmUr_UT->ReqFwVersion();
}

TEST_F(CEsmUrTest, TestparseFwVersion) {
    esmUr_UT->parseFwVersion(nullptr);
    EXPECT_EQ(esmUr_UT->mFwVersion, "UNKNOWN");

    uint32_t *data = (uint32_t *)"TEST";
    esmUr_UT->parseFwVersion(data);
    EXPECT_NE(esmUr_UT->mFwVersion, "UNKNOWN");
}

TEST_F(CEsmUrTest, TestGetFwVersion) {
    EXPECT_EQ(esmUr_UT->GetFwVersion(), "UNKNOWN");
}

TEST_F(CEsmUrTest, TestprocessResp) {
    //no expect result
    esmUr_UT->processResp(nullptr, GET_BUILD_STR);
    uint32_t *data = (uint32_t *)"000000TEST";
    //no expect result
    esmUr_UT->processResp(data, GET_BUILD_STR);

    esmUr_UT->processResp(data, GET_FW_VERSION);
    EXPECT_NE(esmUr_UT->mFwVersion, "UNKNOWN");

    esmUr_UT->processResp(data, UR_HANDSHAKE);
    EXPECT_EQ(esmUr_UT->mRespType, UR_HANDSHAKE);

    uint32_t success = 0;
    esmUr_UT->processResp(&success, UR_HANDSHAKE);
    EXPECT_EQ(esmUr_UT->mRespType, UR_HANDSHAKE);

    esmUr_UT->processResp(data, UR_DATA);
    EXPECT_EQ(esmUr_UT->mRespType, UR_DATA);

    esmUr_UT->processResp(&success, UR_DATA);
    EXPECT_EQ(esmUr_UT->mRespType, UR_DATA);
    //default, no action
    esmUr_UT->processResp(data, UR_DATA + 1);
}

/*
TEST_F(CEsmUrTest, TesthandleUrTimeout) {
    esmUr_UT->mUrReqId = 0;
    EXPECT_EQ(esmUr_UT->handleUrTimeout(), false);

    esmUr_UT->mUrReqId = UR_HANDSHAKE;
    EXPECT_CALL(rmuMock, clearMapOnTimeout(ESM_CLASS_ID_UR, UR_HANDSHAKE)).WillOnce(Return(true));
    EXPECT_EQ(esmUr_UT->handleUrTimeout(), true);
}
*/
TEST_F(CEsmUrTest, TesttriggerUr) {
    esmUr_UT->mImagePath = "test.txt";
    esmUr_UT->mImage = nullptr;
    //EXPECT_CALL(esmServerMock, reply(_,_));
    esmUr_UT->triggerUr(nullptr);
    EXPECT_EQ(esmUr_UT->mUrCode, UrRespCode::ESM_UR_FILE_NOT_FOUND);

    esmUr_UT->mImage = nullptr;
    esmUr_UT->mImagePath = nullptr;
    //const char *path = "../../../../3rdparty/firmware/eth_switch/release/version.txt";
    const char *path = "/3rdparty/firmware/eth_switch/release/version.txt";
   // EXPECT_CALL(esmServerMock, reply(_,_));
    esmUr_UT->triggerUr(path);
    EXPECT_EQ(esmUr_UT->mUrCode, UrRespCode::ESM_UR_FILE_NOT_FOUND);
    esmUr_UT->startUr();

    esmUr_UT->mImage = nullptr;
    esmUr_UT->mImagePath = nullptr;
    //const char *fwPath = "../../../../3rdparty/firmware/eth_switch/history/88Q5152_JETOUR_ADCC_0001_V0.21/88Q5152_JETOUR_ADCC_0001_V0.21.bin";
    const char *fwPath = "/3rdparty/firmware/eth_switch/history/88Q5152_JETOUR_ADCC_0001_V0.21/88Q5152_JETOUR_ADCC_0001_V0.21.bin";
    esmUr_UT->triggerUr(fwPath);
    EXPECT_EQ(esmUr_UT->mImageSize, 0); //==SWITCH_IMAGE_SIZE_KB
    EXPECT_EQ(esmUr_UT->mUrCode, UrRespCode::ESM_UR_FILE_NOT_FOUND);

    esmUr_UT->mImage = nullptr;
    esmUr_UT->mImagePath = nullptr;
    //EXPECT_CALL(esmServerMock, reply(_,_));
    esmUr_UT->triggerUr(path);
    EXPECT_NE(esmUr_UT->mImageSize, SWITCH_IMAGE_SIZE_KB);
    EXPECT_EQ(esmUr_UT->mUrCode, UrRespCode::ESM_UR_FILE_NOT_FOUND);
}

/*
TEST_F(CEsmUrTest, TestthreadFuncUr) {
   // EXPECT_EQ(esmUr_UT->threadFuncUr(nullptr), nullptr);

    CEsmUr *esmUrTest;
    CRMUMock rmuMock_Test;
    CEsmServerMock esmServerMock_Test;
    EXPECT_CALL(rmuMock_Test, registerClient(_,ESM_CLASS_ID_UR));
    EXPECT_CALL(esmServerMock_Test, onRegister(_,ESM_CLASS_ID_UR)); 
    esmUrTest = new CEsmUr(&esmServerMock_Test, &rmuMock_Test);
    esmUrTest->mPartition = PartitionName::PARTITION_END;
    EXPECT_EQ(esmUr_UT->threadFuncUr(esmUrTest), nullptr);

    esmUrTest->mPartition = PartitionName::PARTITION_PRI;
    esmUrTest->mImage = fopen("/usr/local/marvell_ethernet/E0X_EEA4_X/debug/88Q6113_CHERY_ADCC_0002_V1.4.bin", "r");
    esmUrTest->mUrCfg.imageBuf = nullptr;
    esmUrTest->mImagePath = nullptr;
    esmUrTest->mRespType = UR_HANDSHAKE;
    esmUrTest->mRespCode = UrRespCode::RESPCODE_SUCCESS;
    esmUrTest->mTotalChunks = 0;
    esmUrTest->mPercent = 0;
    esmUrTest->mUrCode = UrRespCode::ESM_UR_SUCCESS;
    EXPECT_CALL(rmuMock_Test, sendRMURequest(ESM_CLASS_ID_UR, _, _, _, RMU_CMD_NA, nullptr)).WillRepeatedly(Return(ESM_SUCCESS));
    EXPECT_CALL(esmServerMock_Test, reply(_,_));
    EXPECT_EQ(esmUr_UT->threadFuncUr(esmUrTest), nullptr);
}


TEST_F(CEsmUrTest, TestthreadFuncUr_2) {
    CEsmUr *esmUrTest;
    CRMUMock rmuMock_Test;
    CEsmServerMock esmServerMock_Test;
    EXPECT_CALL(rmuMock_Test, registerClient(_,ESM_CLASS_ID_UR));
    EXPECT_CALL(esmServerMock_Test, onRegister(_,ESM_CLASS_ID_UR)); 
    esmUrTest = new CEsmUr(&esmServerMock_Test, &rmuMock_Test);

    esmUrTest->mPartition = PartitionName::PARTITION_2ND;
    esmUrTest->mImage = fopen("/usr/local/marvell_ethernet/E0X_EEA4_X/debug/88Q6113_CHERY_ADCC_0002_V1.4.bin", "r");;
    esmUrTest->mUrCfg.imageBuf = nullptr;
    esmUrTest->mImagePath = nullptr;
    esmUrTest->mRespType = UR_HANDSHAKE;
    esmUrTest->mRespCode = UrRespCode::RESPCODE_SUCCESS;
    esmUrTest->mTotalChunks = 0;
    esmUrTest->mPercent = 0;
    esmUrTest->mUrCode = UrRespCode::ESM_UR_SUCCESS;
    EXPECT_CALL(rmuMock_Test, sendRMURequest(ESM_CLASS_ID_UR, _, _, _, RMU_CMD_NA, nullptr)).WillRepeatedly(Return(ESM_SUCCESS));
    //EXPECT_CALL(esmServerMock_Test, reply(_,_));
    EXPECT_EQ(esmUr_UT->threadFuncUr(esmUrTest), nullptr);

    esmUrTest->mPartition = PartitionName::PARTITION_2ND;
    esmUrTest->mUrCode = UrRespCode::ESM_UR_ERROR;
    EXPECT_CALL(esmServerMock_Test, reply(_,_));
    EXPECT_EQ(esmUr_UT->threadFuncUr(esmUrTest), nullptr);
}
*/
TEST_F(CEsmUrTest, TesthandleSecReady) {
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_UR, UR_HANDSHAKE, _, _, RMU_CMD_NA, nullptr)).WillOnce(Return(ESM_SUCCESS));
    esmUr_UT->handleSecReady();
    EXPECT_EQ(esmUr_UT->mStateNext, eFwUpdateState::STATE_ACK_WAIT);


    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_UR, UR_HANDSHAKE, _, _, RMU_CMD_NA, nullptr)).WillOnce(Return(ESM_FAILURE));
    esmUr_UT->handleSecReady();
    EXPECT_EQ(esmUr_UT->mUrCode, UrRespCode::ESM_UR_SEND_RMU_ERROR);
    EXPECT_EQ(esmUr_UT->mStateNow, eFwUpdateState::STATE_INVALID);
}

TEST_F(CEsmUrTest, TesthandleDataSending) {
    esmUr_UT->mUrCfg.chunksSent = 10;
    esmUr_UT->mUrCfg.chunksCnt = 10;
    esmUr_UT->handleDataSending();
    EXPECT_EQ(esmUr_UT->mStateNext, eFwUpdateState::STATE_SEC_PREPARE);

    esmUr_UT->mUrCfg.chunksCnt = 11;
    esmUr_UT->mUrCfg.imageBuf = nullptr;
    esmUr_UT->handleDataSending();
    EXPECT_EQ(esmUr_UT->mUrCfg.chunksSent, 11);
    EXPECT_EQ(esmUr_UT->mStateNext, eFwUpdateState::STATE_ACK_WAIT);

    esmUr_UT->mUrCfg.chunksSent = 10;
    esmUr_UT->mUrCfg.imageBuf = "TEST";
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_UR, UR_DATA, _, _, RMU_CMD_NA, nullptr)).WillOnce(Return(ESM_SUCCESS));  
    esmUr_UT->handleDataSending();
    EXPECT_EQ(esmUr_UT->mUrCfg.chunksSent, 11);
    EXPECT_EQ(esmUr_UT->mStateNext, eFwUpdateState::STATE_ACK_WAIT);

    esmUr_UT->mUrCfg.chunksSent = 10;
    esmUr_UT->mUrCfg.imageBuf = "TEST";
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_UR, UR_DATA, _, _, RMU_CMD_NA, nullptr)).WillOnce(Return(ESM_FAILURE));  
    esmUr_UT->handleDataSending();
    EXPECT_EQ(esmUr_UT->mUrCode, UrRespCode::E_NOK);
    EXPECT_EQ(esmUr_UT->mStateNow, eFwUpdateState::STATE_INVALID);
}

TEST_F(CEsmUrTest, TesthandleACKWait) {
    esmUr_UT->mRespType = UR_HANDSHAKE;
    esmUr_UT->mRespCode = UrRespCode::RESPCODE_SUCCESS;
    esmUr_UT->mUrCode = UrRespCode::ESM_UR_SUCCESS;
    esmUr_UT->mTotalChunks = 0;
    esmUr_UT->handleACKWait();
    EXPECT_EQ(esmUr_UT->mStateNext, eFwUpdateState::STATE_DATA_SEND);

    esmUr_UT->mRespCode = UrRespCode::RESPCODE_GENERIC_ERROR;
    esmUr_UT->mUrCfg.imageBuf = nullptr;
    esmUr_UT->mImagePath = nullptr;
    //EXPECT_CALL(esmServerMock, reply(_,_));
    esmUr_UT->handleACKWait();
    EXPECT_EQ(esmUr_UT->mStateNow, eFwUpdateState::STATE_INVALID);
    EXPECT_EQ(esmUr_UT->mUrCode, UrRespCode::RESPCODE_GENERIC_ERROR);

    esmUr_UT->mRespType = UR_DATA;
    esmUr_UT->mRespCode = UrRespCode::RESPCODE_SUCCESS;
    esmUr_UT->mUrCode = UrRespCode::ESM_UR_SUCCESS;
    esmUr_UT->mTotalChunks = 0;
    esmUr_UT->handleACKWait();
    EXPECT_EQ(esmUr_UT->mStateNext, eFwUpdateState::STATE_DATA_SEND);

    esmUr_UT->mRespCode = UrRespCode::RESPCODE_GENERIC_ERROR;
    esmUr_UT->mUrCfg.imageBuf = nullptr;
    esmUr_UT->mImagePath = nullptr;
   // EXPECT_CALL(esmServerMock, reply(_,_));
    esmUr_UT->handleACKWait();
    EXPECT_EQ(esmUr_UT->mStateNow, eFwUpdateState::STATE_INVALID);
    EXPECT_EQ(esmUr_UT->mUrCode, UrRespCode::RESPCODE_GENERIC_ERROR);

    esmUr_UT->mRespType = UR_DATA + 1;
    esmUr_UT->mUrCode = UrRespCode::ESM_UR_SUCCESS;
    esmUr_UT->handleACKWait();
    EXPECT_EQ(esmUr_UT->mStateNow, eFwUpdateState::STATE_INVALID); 
}

/*
TEST_F(CEsmUrTest, TestprepareSec) {
    EXPECT_EQ(esmUr_UT->prepareSec(PartitionName::PARTITION_END, SecName::SEC_TIM), UrRespCode::ESM_UR_ERROR);
    EXPECT_EQ(esmUr_UT->prepareSec(PartitionName::PARTITION_2ND, SecName::SEC_END), UrRespCode::ESM_UR_ERROR);
    esmUr_UT->mImage = fopen("/usr/local/marvell_ethernet/E0X_EEA4_X/debug/version.txt", "r");
    EXPECT_EQ(esmUr_UT->prepareSec(PartitionName::PARTITION_2ND, SecName::SEC_TIM), UrRespCode::ESM_UR_ERROR);
    EXPECT_EQ(esmUr_UT->mUrCode, UrRespCode::UR_FILE_OPERATION_ERROR);

    esmUr_UT->mUrCfg.imageBuf = nullptr;
    esmUr_UT->mImagePath = nullptr;
    EXPECT_CALL(esmServerMock, reply(_,_));
    esmUr_UT->mImage = fopen("/usr/local/marvell_ethernet/E0X_EEA4_X/debug/version.txt", "r");
    EXPECT_EQ(esmUr_UT->prepareSec(PartitionName::PARTITION_2ND, SecName::SEC_TIM), UrRespCode::ESM_UR_ERROR);
    EXPECT_EQ(esmUr_UT->mUrCode, UrRespCode::UR_FILE_READ_ERROR);
}
*/
TEST_F(CEsmUrTest, TestupdateProgress) {
    esmUr_UT->mTotalChunks = 30;
    esmUr_UT->mUrCode = UrRespCode::ESM_UR_SUCCESS;
    esmUr_UT->updateProgress();
    EXPECT_EQ(esmUr_UT->mPercent, 2);

    esmUr_UT->mTotalChunks = 31;
    esmUr_UT->mUrCode = UrRespCode::ESM_UR_SUCCESS;
    esmUr_UT->updateProgress();
    EXPECT_EQ(esmUr_UT->mPercent, 2);

    esmUr_UT->mTotalChunks = TOTAL_CHUNKS_PER_PARTITION;
    esmUr_UT->mUrCode = UrRespCode::ESM_UR_SUCCESS;
    esmUr_UT->updateProgress();
    EXPECT_EQ(esmUr_UT->mPercent, UR_PERCENTAGE_50);

    esmUr_UT->mTotalChunks = TOTAL_CHUNKS_ALL_PARTITION;
    esmUr_UT->mUrCode = UrRespCode::ESM_UR_SUCCESS;
    esmUr_UT->mUrCfg.imageBuf = nullptr;
    esmUr_UT->mImagePath = nullptr;
    //EXPECT_CALL(esmServerMock, reply(_,_));
    esmUr_UT->updateProgress();
    EXPECT_EQ(esmUr_UT->mPercent, UR_PERCENTAGE_100);
    EXPECT_EQ(esmUr_UT->mPartition, PartitionName::PARTITION_END);
}

TEST_F(CEsmUrTest, TestGetUpdateState) {
    esmUr_UT->mUrStatus.percentage = 0;
    EXPECT_EQ(esmUr_UT->GetUpdateState().percentage, 0);
}

TEST_F(CEsmUrTest, TestwaitAck) {
    EXPECT_EQ(esmUr_UT->waitAck(), true);
}

TEST_F(CEsmUrTest, TesthandleTimeout) {
    uint16_t reqid = 0;
    EXPECT_CALL(rmuMock, clearMapOnTimeout(ESM_CLASS_ID_UR, reqid)).WillOnce(Return(true));
    EXPECT_EQ(esmUr_UT->handleTimeout(reqid), true);
}

TEST_F(CEsmUrTest, TestclearUrData) {
    esmUr_UT->mImagePath = new char[2];
    esmUr_UT->mUrCfg.imageBuf = nullptr;
    esmUr_UT->clearUrData();
}

TEST_F(CEsmUrTest, TestresetUrCfg) {
    esmUr_UT->mUrCfg.imageBuf = new char[2];
    esmUr_UT->resetUrCfg();
}
