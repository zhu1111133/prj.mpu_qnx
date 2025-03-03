#include <iostream>
#include <tuple>
#include <vector>


#include "ara/core/promise.h"

#include "gtest/gtest.h"
#include "evmDispacther.h"
#include "faultLightHandler.h"

#include "gmock/gmock.h"

using ::testing::AllArgs;
using ::testing::Eq;
using namespace Diag::EvM;

class faultLightHandlerTest: public ::testing::Test
{
protected:
    void SetUp() override {
        std::cout << "SetUp runs before each case." << std::endl;
        // EXPECT_CALL(evmDispacther::getInstance(), registCallback).Times(1);
    }

    void TearDown() override {
        std::cout << "TearDown runs after each case." << std::endl;
    }
    faultLightHandler mTestee;
};


TEST_F(faultLightHandlerTest, receiveMsg)
{
    std::vector<uint8_t> dt{1,2,3};
    int32_t msg_status = 0;
    mTestee.receiveMsg(dt,msg_status);
    std::vector<uint8_t> dt1(35,0);
    mTestee.receiveMsg(dt1,msg_status);
}

TEST_F(faultLightHandlerTest, ut_helper)
{
    faultLightHandler::getInstance().get();
    faultLightHandler::getInstance().join();
    faultLightHandler::getInstance().start();
    faultLightHandler::getInstance().start();
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    faultLightHandler::getInstance().stop();
    faultLightHandler::getInstance().join();
    faultLightHandler::getInstance().stop();
    faultLightHandler::getInstance().clear();
}

TEST_F(faultLightHandlerTest, run)
{
    faultLightHandler::getInstance().run();
}

// test static functions to increase coverage of UT
// these tests must be then end of UT to avoid effect other tests
TEST_F(faultLightHandlerTest, static_functions)
{
    // EXPECT_CALL(evmDispacther::getInstance(), registCallback).Times(1);
    faultLightHandler::getInstance();
}