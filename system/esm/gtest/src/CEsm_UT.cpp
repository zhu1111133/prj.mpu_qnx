#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include "CEsm.h"
#include "CEsm_MOCK.h"
#include "CEsmNwMgr_MOCK.h"

using ::testing::Return;
using ::testing::_;

using namespace std;
using localEsm::eNwState;

class CEsmNwMgrMOCK;
class CEsm;
class CEsmMock;

class CEsmTest : public ::testing::Test {

public:
CEsmNwMgrMOCK esmNwMgrMock;
CEsm *esm_UT;
CEsmMock *esmMock;

void SetUp() override {
    esm_UT = new CEsm();
    esm_UT->mEsmNwMgr = &esmNwMgrMock;
    cout << "SetUp runs before each case." << endl;
}

void TearDown() override {
    delete esm_UT;
    cout << "TearDown runs after each case." << endl;
}
};

TEST_F(CEsmTest, TestEsmExit) {
    EXPECT_CALL(esmNwMgrMock, listenLcmState(eNwState::E_NW_STATE_EXIT)).Times(1);
    esm_UT->EsmExit();
}

/*
TEST_F(CEsmTest, Testinit) {
    EXPECT_CALL(esmNwMgrMock, threadNwStateMachine()).WillOnce(Return(true));
    EXPECT_EQ(esm_UT->init(), true);
    EXPECT_CALL(esmNwMgrMock, threadNwStateMachine()).WillOnce(Return(false));
    EXPECT_EQ(esm_UT->init(), false);
}

TEST_F(CEsmTest, TestSwitchMgrStart) {
    CEsm::getInstance().mEsmNwMgr = &esmNwMgrMock;
    EXPECT_CALL(esmNwMgrMock, threadNwStateMachine()).WillOnce(Return(false));
    EXPECT_EQ(SwitchMgrStart(), 0);
    EXPECT_CALL(esmNwMgrMock, threadNwStateMachine()).WillOnce(Return(true));
    EXPECT_EQ(SwitchMgrStart(), 0);
    //&(CEsm::getInstance()) = esmMock;
    //CEsm::getInstance() = esmMock;
    //EXPECT_EQ(SwitchMgrStart(), 0);
}
*/
