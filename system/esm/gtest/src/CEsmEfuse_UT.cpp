#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "CEsmEfuse.h"

#include "CRMU_MOCK.h"
#include "CEsmEfuse_MOCK.h"

#include <arpa/inet.h>

using ::testing::Return;
using ::testing::_;
using ::testing::InSequence;

using namespace std;
using localEsm::CEsmEfuse;   /* PRQA S 2523 #RB_DEVIATION_PJ-W3_qac_2523 */

class CRMUMock;
class CEsmEfuse;

class CEsmEfuseTest : public ::testing::Test {

public:
CRMUMock rmuMock;
CEsmEfuseMock esmEfuseMock;
CEsmEfuse *esmEfuse_UT;

void SetUp() override {
    EXPECT_CALL(rmuMock, registerClient(_,ESM_CLASS_ID_EFUSE));
    esmEfuse_UT = new CEsmEfuse(&rmuMock);
    cout << "SetUp runs before each case." << endl;
}

void TearDown() override {
    delete esmEfuse_UT;
    cout << "TearDown runs after each case." << endl;
}
};

TEST_F(CEsmEfuseTest, TestCEsmEfuse) {
    CEsmEfuse *testEsmEfuse;
    testEsmEfuse = new CEsmEfuse(nullptr);
    EXPECT_EQ(testEsmEfuse->efuseStatus, EFUSE_NOT_FLASHED);
}

TEST_F(CEsmEfuseTest, TestprocessResp) {
    esmEfuse_UT->processResp(nullptr, GET_EFUSE_INFO);
    uint32_t data = 1;
    esmEfuse_UT->processResp(&data, GET_BUILD_STR);
    esmEfuse_UT->processResp(&data, GET_EFUSE_INFO);
}

/*
TEST_F(CEsmEfuseTest, TestdumpEfuseKey_Fail) {
   // EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_EFUSE, GET_EFUSE_INFO, _, EFUSE_RMU_PAYLOAD_SIZE, RMU_REG_R, nullptr)).WillOnce(Return(ESM_FAILURE));
    EXPECT_CALL(rmuMock, setRegCmd(_,_,_,_)).WillRepeatedly(Return(0x1234));
    esmEfuse_UT->dumpEfuseKey(READ_EFUSE_CONFIG);

    //EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_EFUSE, GET_EFUSE_INFO, _, EFUSE_RMU_PAYLOAD_SIZE, RMU_REG_R, nullptr)).WillOnce(Return(ESM_SUCCESS)).WillRepeatedly(Return(ESM_FAILURE));
    esmEfuse_UT->dumpEfuseKey(READ_EFUSE_CONFIG);
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_EFUSE, GET_EFUSE_INFO, _, EFUSE_RMU_PAYLOAD_SIZE, RMU_REG_R, nullptr)).WillOnce(Return(ESM_FAILURE));
   // esmEfuse_UT->dumpEfuseKey(READ_EFUSE_LCM);
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_EFUSE, GET_EFUSE_INFO, _, EFUSE_RMU_PAYLOAD_SIZE, RMU_REG_R, nullptr)).WillOnce(Return(ESM_FAILURE));
    //esmEfuse_UT->dumpEfuseKey(READ_EFUSE_KEY1);
    //EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_EFUSE, GET_EFUSE_INFO, _, EFUSE_RMU_PAYLOAD_SIZE, RMU_REG_R, nullptr)).WillOnce(Return(ESM_SUCCESS)).WillRepeatedly(Return(ESM_FAILURE));
    esmEfuse_UT->dumpEfuseKey(READ_EFUSE_KEY1);
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_EFUSE, GET_EFUSE_INFO, _, EFUSE_RMU_PAYLOAD_SIZE, RMU_REG_R, nullptr))
        .WillOnce(Return(ESM_FAILURE));
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_EFUSE, GET_EFUSE_INFO, _, EFUSE_RMU_PAYLOAD_SIZE, RMU_REG_R, nullptr))
        .Times(9).WillRepeatedly(Return(ESM_SUCCESS)).RetiresOnSaturation();
    esmEfuse_UT->dumpEfuseKey(READ_EFUSE_KEY1);
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_EFUSE, GET_EFUSE_INFO, _, EFUSE_RMU_PAYLOAD_SIZE, RMU_REG_R, nullptr)).WillOnce(Return(ESM_FAILURE));
    esmEfuse_UT->dumpEfuseKey(READ_EFUSE_KEY2);
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_EFUSE, GET_EFUSE_INFO, _, EFUSE_RMU_PAYLOAD_SIZE, RMU_REG_R, nullptr))
        .WillOnce(Return(ESM_SUCCESS)).WillRepeatedly(Return(ESM_FAILURE));
    esmEfuse_UT->dumpEfuseKey(READ_EFUSE_KEY2);
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_EFUSE, GET_EFUSE_INFO, _, EFUSE_RMU_PAYLOAD_SIZE, RMU_REG_R, nullptr))
        .WillOnce(Return(ESM_FAILURE));
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_EFUSE, GET_EFUSE_INFO, _, EFUSE_RMU_PAYLOAD_SIZE, RMU_REG_R, nullptr))
        .Times(9).WillRepeatedly(Return(ESM_SUCCESS)).RetiresOnSaturation();
    esmEfuse_UT->dumpEfuseKey(READ_EFUSE_KEY2);
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_EFUSE, GET_EFUSE_INFO, _, EFUSE_RMU_PAYLOAD_SIZE, RMU_REG_R, nullptr))
        .WillOnce(Return(ESM_FAILURE));
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_EFUSE, GET_EFUSE_INFO, _, EFUSE_RMU_PAYLOAD_SIZE, RMU_REG_R, nullptr))
        .Times(17).WillRepeatedly(Return(ESM_SUCCESS)).RetiresOnSaturation();
    esmEfuse_UT->dumpEfuseKey(READ_EFUSE_KEY2);
    EXPECT_CALL(rmuMock, sendRMURequest(ESM_CLASS_ID_EFUSE, GET_EFUSE_INFO, _, EFUSE_RMU_PAYLOAD_SIZE, RMU_REG_R, nullptr))
        .WillRepeatedly(Return(ESM_SUCCESS));
    esmEfuse_UT->dumpEfuseKey(READ_EFUSE_KEY2);
}
*/
TEST_F(CEsmEfuseTest, TestGetEfuseStatus) {
    esmEfuse_UT->efuseStatus = EFUSE_FLASHED;
    EXPECT_EQ(esmEfuse_UT->GetEfuseStatus(), EFUSE_FLASHED);
}

