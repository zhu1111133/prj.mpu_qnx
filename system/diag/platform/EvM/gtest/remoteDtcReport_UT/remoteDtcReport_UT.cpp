#include "remoteDtcReport.h"

#include "gmock/gmock.h"

using namespace Diag::EvM;

class remoteDtcReportTest: public ::testing::Test
{
protected:
    void SetUp() override {
        std::cout << "SetUp runs before each case." << std::endl;
        // EXPECT_CALL(evmDispacther::getInstance(), registCallback).Times(1);
    }

    void TearDown() override {
        std::cout << "TearDown runs after each case." << std::endl;
    }
    remoteDtcReport mTestee;
};

TEST_F(remoteDtcReportTest, receiveMsg)
{
    std::vector<uint8_t> dt{1,2,3,4};
    int32_t msg_status = 0;
    mTestee.receiveMsg(dt,msg_status);
}

TEST_F(remoteDtcReportTest, static_functions)
{
    remoteDtcReport::getInstance();
}