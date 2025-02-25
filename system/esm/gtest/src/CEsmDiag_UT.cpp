#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "CEsmDiag.h"

#include "CRMU_MOCK.h"
#include "CEsmServer_MOCK.h"

using ::testing::Return;
using ::testing::_;

using namespace std;
using localEsm::CEsmDiag;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */
using localEsm::SwitchRegInfo;    /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

class CRMUMock;
class CEsmServerMock;
class CEsmDiag;

class CEsmDiagTest : public ::testing::Test {

public:
CRMUMock rmuMock;
CEsmServerMock esmServerMock;
CEsmDiag *esmDiag_UT;

void SetUp() override {
    EXPECT_CALL(rmuMock, registerClient(_,ESM_CLASS_ID_DIAG));
    EXPECT_CALL(esmServerMock, onRegister(_,ESM_CLASS_ID_DIAG));
    esmDiag_UT = new CEsmDiag(&esmServerMock, &rmuMock);
    cout << "SetUp runs before each case." << endl;
}

void TearDown() override {
    delete esmDiag_UT;
    cout << "TearDown runs after each case." << endl;
}
};

TEST_F(CEsmDiagTest, TestgetSwitchATUTable) {
    esmDiag_UT->mDiagData.clear();
    esmDiag_UT->mATUCfgFailPortNo.clear();
    EXPECT_CALL(rmuMock, dumpATU(DUMP_ATU,ESM_CLASS_ID_DIAG,_,0)).WillOnce(Return(ESM_SUCCESS));
    EXPECT_EQ(esmDiag_UT->getSwitchATUTable(), true);
    esmDiag_UT->mDiagData.push_back(123);
    esmDiag_UT->mATUCfgFailPortNo.push_back(1);
    EXPECT_CALL(rmuMock, dumpATU(DUMP_ATU,ESM_CLASS_ID_DIAG,_,0)).WillOnce(Return(ESM_FAILURE));
    EXPECT_EQ(esmDiag_UT->getSwitchATUTable(), false);
}

TEST_F(CEsmDiagTest, TestparseSwitchATUTable) {
    esmDiag_UT->mATUFirstReq = true;
    esmDiag_UT->mDiagRespTimeout = false;
    uint32_t data[14] = { 0 };
    esmDiag_UT->parseSwitchATUTable(&data[0]);
    EXPECT_EQ(esmDiag_UT->mATUFirstReq, false);

    data[5] = 0x1E7F0000;
    esmDiag_UT->mDiagRespTimeout = true;
    EXPECT_CALL(rmuMock, dumpATU(DUMP_ATU,ESM_CLASS_ID_DIAG,_,0)).WillOnce(Return(ESM_SUCCESS));
    esmDiag_UT->parseSwitchATUTable(&data[0]);
    EXPECT_EQ(esmDiag_UT->mATUFirstReq, false);

    data[5] = 0x1E7F0000;
    data[6] = 0x01000000;
    EXPECT_CALL(rmuMock, dumpATU(DUMP_ATU,ESM_CLASS_ID_DIAG,_,0)).WillOnce(Return(ESM_SUCCESS));
    esmDiag_UT->parseSwitchATUTable(&data[0]);
    EXPECT_EQ(esmDiag_UT->mATUFirstReq, false);

    data[5] = 0x01000000;
    EXPECT_CALL(rmuMock, dumpATU(DUMP_ATU,ESM_CLASS_ID_DIAG,_,0)).WillOnce(Return(ESM_FAILURE));
    esmDiag_UT->parseSwitchATUTable(&data[0]);
    EXPECT_EQ(esmDiag_UT->mATUFirstReq, false);
}

TEST_F(CEsmDiagTest, TestgetSwitchMIBInfo) {
    uint8_t buf[2] = { 0 };
    EXPECT_CALL(rmuMock, dumpMIBInfo(ESM_CLASS_ID_DIAG,FLUSH_MIB,_,false)).WillOnce(Return(ESM_FAILURE));
    EXPECT_EQ(esmDiag_UT->getSwitchMIBInfo(&buf[0]), false);

    buf[0] = 1;
    EXPECT_CALL(rmuMock, dumpMIBInfo(ESM_CLASS_ID_DIAG,DUMP_MIB,_,true)).WillOnce(Return(ESM_SUCCESS));
    EXPECT_EQ(esmDiag_UT->getSwitchMIBInfo(&buf[0]), true);   
}

TEST_F(CEsmDiagTest, TestparseSwitchMIBInfo) {
    uint32_t data[80] = { 0 };
    esmDiag_UT->mDiagData.clear();
    esmDiag_UT->parseSwitchMIBInfo(&data[0]);
    EXPECT_EQ(esmDiag_UT->mDiagData.empty(), false);

    esmDiag_UT->parseSwitchMIBInfo(&data[0]);
    EXPECT_EQ(esmDiag_UT->mDiagData.empty(), false);   
}

TEST_F(CEsmDiagTest, TestprocessResp) {
    uint32_t data[80] = { 0 };
    SwitchRegInfo initData = {0, 0, 0, 0};
    esmDiag_UT->mSwitchRegInfo = &initData;
    esmDiag_UT->processResp(&data[0], RW_SWITCH_REG);
    EXPECT_EQ(esmDiag_UT->mSwitchRegInfo->reg_value, data[0]);
    esmDiag_UT->mATUFirstReq = true;
    esmDiag_UT->mDiagRespTimeout = false;
    esmDiag_UT->processResp(&data[0], DUMP_ATU);
    EXPECT_EQ(esmDiag_UT->mATUCfgFailPortNo.empty(), true);
    esmDiag_UT->processResp(&data[0], WRITE_ATU);
    esmDiag_UT->processResp(&data[0], DUMP_MIB);
    EXPECT_EQ(esmDiag_UT->mDiagData.empty(), false);
    esmDiag_UT->processResp(&data[0], FLUSH_MIB);
    esmDiag_UT->processResp(&data[0], GET_BUILD_STR);
}

TEST_F(CEsmDiagTest, TesttriggerDiag) {
    uint8_t data = 0;
    SwitchRegInfo *initData;
    esmDiag_UT->mSwitchRegInfo = initData;
    esmDiag_UT->mDiagData.clear();
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_DIAG,RW_SWITCH_REG,_,2,RMU_CMD_NA,_)).Times(1);
    esmDiag_UT->mDiagData.push_back(123);
    esmDiag_UT->triggerDiag(&data);
}

TEST_F(CEsmDiagTest, TesthandleDiagTimeout) {
    EXPECT_EQ(esmDiag_UT->handleDiagTimeout(), true);   
}

TEST_F(CEsmDiagTest, TestInit) {
    CEsmDiag *esmDiag_Test;
    EXPECT_CALL(esmServerMock, onRegister(_,ESM_CLASS_ID_DIAG));
    esmDiag_Test = new CEsmDiag(&esmServerMock, nullptr);  
}

TEST_F(CEsmDiagTest, TestATUCfgLoadFailRepair) {
    esmDiag_UT->mATUCfgFailPortNo.push_back(1);
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_DIAG,RW_SWITCH_REG,_,2,RMU_CMD_NA,_)).Times(1);
    esmDiag_UT->ATUCfgLoadFailRepair();
}

