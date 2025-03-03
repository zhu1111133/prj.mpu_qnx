#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "CEsmServer.h"

#include "CEsmUr_MOCK.h"
#include "CEsmDiag_MOCK.h"


using ::testing::Return;
using ::testing::_;

using namespace std;

class CEsmUrMock;
class CEsmDiagMock;
class CEsmServer;

class CEsmServerTest : public ::testing::Test {

public:
CEsmUrMock esmUrMock;
CEsmDiagMock esmDiagMock;
CEsmServer *esmServer_UT;

void SetUp() override {
    esmServer_UT = new CEsmServer();
    esmServer_UT->mEsmUr = &esmUrMock;
    cout << "SetUp runs before each case." << endl;
}

void TearDown() override {
    cout << "TearDown runs after each case." << endl;
}
};
/*
TEST_F(CEsmServerTest, TesthandleUrTimeout) {
    EXPECT_CALL(esmUrMock, handleUrTimeout()).WillOnce(Return(true));
    esmServer_UT->handleUrTimeout();
    EXPECT_CALL(esmUrMock, handleUrTimeout()).WillOnce(Return(false));
    esmServer_UT->handleUrTimeout();
    esmServer_UT->reply(1, nullptr);
}
*/
TEST_F(CEsmServerTest, TestthreadFuncServer) {
   // EXPECT_EQ(esmServer_UT->threadFuncServer(nullptr), nullptr);

    CEsmServer *test;
    test = new CEsmServer();
    test->onRegister(&esmUrMock, ESM_CLASS_ID_UR);
    test->onRegister(&esmDiagMock, ESM_CLASS_ID_DIAG);
    test->onRegister(&esmDiagMock, ESM_CLASS_ID_EFUSE);
    //name_attach_t* attach = new name_attach_t;
    //attach->chid = 0;
   // test->mEsmAttach = attach;
   // EXPECT_CALL(esmUrMock, ReqFwVersion());
   // EXPECT_CALL(esmUrMock, triggerUr(_));
   // EXPECT_CALL(esmDiagMock, triggerDiag(_));
   // EXPECT_CALL(esmDiagMock, getSwitchATUTable());
   // EXPECT_CALL(esmDiagMock, getSwitchMIBInfo(_));
    //esmServer_UT->threadFuncServer(test);
    //delete attach;
}

