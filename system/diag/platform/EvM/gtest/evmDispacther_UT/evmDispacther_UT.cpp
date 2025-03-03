#include <iostream>
#include <tuple>
#include <vector>

#include "gtest/gtest.h"
#include "evmDispacther.h"
#include "evmIncHandler.h"

#include "gmock/gmock.h"

using namespace Diag::EvM;

class evmDispactherTest: public ::testing::Test
{
protected:
    void SetUp() override {
        std::cout << "SetUp runs before each case." << std::endl;
    }

    void TearDown() override {
        std::cout << "TearDown runs after each case." << std::endl;
    }
    evmDispacther mTestee;
};

TEST_F(evmDispactherTest, registerCallback)
{
    using Cbk = evmDispacther::Cbk;
    using TestParam = std::tuple<uint8_t, uint8_t, Cbk>;
    using TestParams = std::vector<TestParam>;

    auto cbk = [](std::vector<uint8_t> data, int32_t msg_status){
        std::ignore = data;
        std::ignore = msg_status;
    };

    TestParams params {
        {MASTER_SOC, READ_DID_REQUEST, cbk}
    };

    for(const auto& param : params)
    {
        uint8_t src;
        uint8_t msg_id;
        Cbk cbk;
        std::tie(src, msg_id, cbk) = param;
        std::vector<uint8_t> data{0x01, 0x02, 0x03, 0x04};
        EXPECT_FALSE(mTestee.dispatchMsg(src, msg_id, data));
        mTestee.registCallback(src, msg_id, cbk);
        EXPECT_TRUE(mTestee.dispatchMsg(src, msg_id, data));
    }
}


TEST_F(evmDispactherTest, sendIncMsg)
{
    using Data = std::vector<uint8_t>;
    using TestParam = std::tuple<bool, uint8_t, uint8_t, Data>;
    using TestParams = std::vector<TestParam>;

    Data data{1,2,3,4,5};

    TestParams params {
        {true, MASTER_SOC, READ_DID_REQUEST, data}
    };

    for(const auto& param : params)
    {
        bool async;
        uint8_t src;
        uint8_t msg_id;
        Data d;
        EXPECT_CALL(evmIncHandler::getInstance(), sendIncMsg).Times(testing::AtLeast(1));
        std::tie(async, src, msg_id, d) = param;
        EXPECT_TRUE(mTestee.sendIncMsg(async, src, msg_id, d));
    }
    EXPECT_CALL(evmIncHandler::getInstance(), stop).Times(testing::AtLeast(1));
    mTestee.stop();
}


TEST_F(evmDispactherTest, dispatchMsg)
{
    std::vector<uint8_t> data{1,2,3,4,5};
    mTestee.registCallback(3, 5, nullptr);
    mTestee.dispatchMsg(3, 5, data);
}

// test static functions to increase coverage of UT
// these tests must be then end of UT to avoid effect other tests
TEST_F(evmDispactherTest, static_functions)
{
    evmDispacther::getInstance();
}