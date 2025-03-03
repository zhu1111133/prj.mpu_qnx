#include <memory>

#include "shadowModeHandler.h"
#include "evmDispacther.h"

#include "gmock/gmock.h"

using namespace Diag::EvM;

class shadowModeHandlerTest: public ::testing::Test
{
protected:
    void SetUp() override {
        std::cout << "SetUp runs before each case." << std::endl;
        mpTestee = std::unique_ptr<shadowModeHandler>(new shadowModeHandler(ara::com::InstanceIdentifier("shadowModeHandler_UT")));
    }

    void TearDown() override {
        std::cout << "TearDown runs after each case." << std::endl;
    }
    std::unique_ptr<shadowModeHandler> mpTestee;
};

TEST_F(shadowModeHandlerTest, checkItcMsgStatus)
{
    EXPECT_CALL(evmDispacther::getInstance(), sendIncMsg).Times(1);
    mpTestee->checkItcMsgStatus();
}


TEST_F(shadowModeHandlerTest, receivedItcMsg)
{
    std::vector<uint8_t> dt(31*3,1);    // three itc
    int32_t msg_status = 0;
    mpTestee->receivedItcMsg(dt,msg_status);
    mpTestee->stop();
}

TEST_F(shadowModeHandlerTest, static_functions)
{
    shadowModeHandler::getInstance();
}