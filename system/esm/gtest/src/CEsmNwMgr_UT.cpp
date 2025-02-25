#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "esmHandler.h"
#include "CEsmNwMgr.h"
#include "CEsmServer.h"

#include "CEsm_MOCK.h"
#include "CRMU_MOCK.h"
#include "CEsmDiag_MOCK.h"
#include "CEsmUr_MOCK.h"
#include "CEsmEfuse_MOCK.h"


using ::testing::Return;
using ::testing::_;

using namespace std;
using localEsm::eNwState;
using localEsm::CEsmNwMgr;
using localEsm::eNwState;
using localEsm::esmHandler;

class CEsmMock;
class CRMUMock;
class CEsmUrMock;
class CEsmDiagMock;
class CEsmEfuseMock;
class CEsmNwMgr;

class CEsmNwMgrTest : public ::testing::Test {

public:
CEsmMock esmMock;
CEsmUrMock esmUrMock;
CEsmEfuseMock esmEfuseMock;
CRMUMock rmuMock;
CEsmDiagMock esmDiagMock;
CEsmNwMgr *esmNwMgr_UT= new CEsmNwMgr(&esmMock);

void SetUp() override {
    esmMock.mEsmUrIf = &esmUrMock;
    //esmMock.mEsmRMUIf = &rmuMock;
    esmMock.mEsmEfuse = &esmEfuseMock;
    //esmNwMgr_UT = new CEsmNwMgr(&esmMock);
    cout << "SetUp runs before each case." << endl;
}

void TearDown() override {
    delete esmNwMgr_UT;
    cout << "TearDown runs after each case." << endl;
}
};

TEST_F(CEsmNwMgrTest, Testoperator) {
    CEsmNwMgr test1(&esmMock);
    CEsmNwMgr test2(&esmMock);
    //test1 = test2;
}

TEST_F(CEsmNwMgrTest, TestcheckNetifStatus) {
    EXPECT_EQ(esmNwMgr_UT->checkNetifStatus(), false);
    EXPECT_EQ(esmNwMgr_UT->checkNetifStatus(), false);
    EXPECT_EQ(esmNwMgr_UT->checkNetifStatus(), false);
}

/*
TEST_F(CEsmNwMgrTest, TestthreadNwStateMachine) {
    CEsmServer::getInstance()->mEsmDiag = &esmDiagMock;
    esmNwMgr_UT->mNwState = eNwState::E_NW_STATE_IDLE;
    esmNwMgr_UT->mLcmSigState = eNwState::E_NW_STATE_EXIT;
    EXPECT_CALL(esmDiagMock, ATUCfgLoadFailRepair()).Times(1);
    EXPECT_CALL(esmHandler::getInstance(), OfferService()).Times(1);
    EXPECT_EQ(esmNwMgr_UT->threadNwStateMachine(), true);

    esmNwMgr_UT->mNwState = eNwState::E_NW_STATE_INIT;
    esmNwMgr_UT->mLcmSigState = eNwState::E_NW_STATE_EXIT;
    EXPECT_CALL(rmuMock, init()).WillOnce(Return(true));
    EXPECT_CALL(rmuMock, getSwitchDevID()).WillOnce(Return(true));
    EXPECT_CALL(esmUrMock, ReqBuildString()).Times(1);
    EXPECT_CALL(esmUrMock, ReqFwVersion()).Times(1);
    EXPECT_CALL(esmDiagMock, getSwitchATUTable()).Times(1);
    EXPECT_CALL(esmEfuseMock, dumpEfuseKey(_)).Times(4);
    EXPECT_CALL(esmDiagMock, ATUCfgLoadFailRepair()).Times(1);
    EXPECT_EQ(esmNwMgr_UT->threadNwStateMachine(), true);

    esmNwMgr_UT->mNwState = eNwState::E_NW_STATE_INIT;
    esmNwMgr_UT->mLcmSigState = eNwState::E_NW_STATE_EXIT;
    EXPECT_CALL(esmEfuseMock, dumpEfuseKey(_)).Times(4);
    EXPECT_CALL(esmDiagMock, ATUCfgLoadFailRepair()).Times(1);
    EXPECT_EQ(esmNwMgr_UT->threadNwStateMachine(), true);

    esmNwMgr_UT->mNwState = eNwState::E_NW_STATE_INVALID;
    EXPECT_EQ(esmNwMgr_UT->threadNwStateMachine(), false);

    esmNwMgr_UT->mNwState = eNwState(7);
    EXPECT_EQ(esmNwMgr_UT->threadNwStateMachine(), false);

    esmNwMgr_UT->mNwState = eNwState::E_NW_STATE_ON;
    esmNwMgr_UT->mLcmSigState = eNwState::E_NW_STATE_EXIT;
    EXPECT_CALL(esmDiagMock, ATUCfgLoadFailRepair()).Times(1);
    EXPECT_CALL(esmEfuseMock, dumpEfuseKey(_)).Times(4);
    EXPECT_EQ(esmNwMgr_UT->threadNwStateMachine(), true);

    esmNwMgr_UT->mNwState = eNwState::E_NW_STATE_WAIT_OFF;
    esmNwMgr_UT->mLcmSigState = eNwState::E_NW_STATE_EXIT;
    EXPECT_CALL(esmDiagMock, ATUCfgLoadFailRepair()).Times(1);
    EXPECT_EQ(esmNwMgr_UT->threadNwStateMachine(), true);
}
*/
TEST_F(CEsmNwMgrTest, TesthandleNwIdle) {
    CEsmServer::getInstance()->mEsmDiag = &esmDiagMock;
    //EXPECT_CALL(esmDiagMock, ATUCfgLoadFailRepair()).Times(1);
    esmNwMgr_UT->mLcmSigState = eNwState::E_NW_STATE_IDLE;
    esmNwMgr_UT->handleNwIdle();
    EXPECT_EQ(esmNwMgr_UT->mNwState, eNwState::E_NW_STATE_IDLE);
}

TEST_F(CEsmNwMgrTest, TestlistenLcmState) {
    esmNwMgr_UT->listenLcmState(eNwState::E_NW_STATE_IDLE);
    EXPECT_EQ(esmNwMgr_UT->mLcmSigState, eNwState::E_NW_STATE_IDLE);
}
/*
TEST_F(CEsmNwMgrTest, TesthandleNwInit) {
    EXPECT_CALL(rmuMock, init()).WillOnce(Return(true));
    EXPECT_CALL(rmuMock, getSwitchDevID()).WillOnce(Return(false));
    esmNwMgr_UT->handleNwInit();
    EXPECT_EQ(esmNwMgr_UT->mNwState, eNwState::E_NW_STATE_INVALID);
    esmNwMgr_UT->handleNwInit();
    EXPECT_EQ(esmNwMgr_UT->mNwState, eNwState::E_NW_STATE_ON);
    EXPECT_CALL(rmuMock, init()).WillOnce(Return(false));
    esmNwMgr_UT->handleNwInit();
    EXPECT_EQ(esmNwMgr_UT->mNwState, eNwState::E_NW_STATE_INVALID);
}
*/
