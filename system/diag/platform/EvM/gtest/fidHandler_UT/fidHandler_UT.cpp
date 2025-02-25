#include <iostream>
#include <memory>
#include <tuple>
#include <vector>
#include <type_traits>
#include <utility>

#include "ara/core/promise.h"

#include "gtest/gtest.h"
#include "evmDispacther.h"
#include "fidHandler.h"

#include "gmock/gmock.h"

using ::testing::AllArgs;
using ::testing::Eq;
using namespace Diag::EvM;

class fidHandlerTest: public ::testing::Test
{
protected:
    void SetUp() override {
        std::cout << "SetUp runs before each case." << std::endl;
        // mpTestee = std::unique_ptr<fidHandler>(new fidHandler(ara::com::InstanceIdentifier("fidHandler_UT")));
    }
    void TearDown() override {
        std::cout << "TearDown runs after each case." << std::endl;
        // std::unique_ptr<fidHandler> mpTestee{nullptr};
    }
};

TEST_F(fidHandlerTest, SingletonBehavior) {
    auto& instance1 = fidHandler::getInstance();
    auto& instance2 = fidHandler::getInstance();

    // Verify that the same instance is returned
    EXPECT_EQ(&instance1, &instance2);
}

TEST_F(fidHandlerTest, receiveIncMsg)
{
    std::vector<uint8_t> dt{1,2,3};
    int32_t msg_status = 0;
    fidHandler& mpTestee = fidHandler::getInstance();

    EXPECT_CALL(mpTestee.ReactionIdList_Data, Send).Times(1);
    mpTestee.receiveIncMsg(dt, msg_status);
}

TEST_F(fidHandlerTest, setEplStatus_passed)
{
    const eplStatus_type st = eplStatus_type::EPL_EVENT_STATUS_PASSED;
    
    fidHandler& mpTestee = fidHandler::getInstance();

    mpTestee.setEplStatus(st);
}

TEST_F(fidHandlerTest, setEplStatus_failed)
{
    const eplStatus_type st = eplStatus_type::EPL_EVENT_STATUS_TIMEOUT_ERROR;
    
    fidHandler& mpTestee = fidHandler::getInstance();

    mpTestee.setEplStatus(st);
}

TEST_F(fidHandlerTest, stop)
{ 
    fidHandler& mpTestee = fidHandler::getInstance();

    mpTestee.stop();
}
