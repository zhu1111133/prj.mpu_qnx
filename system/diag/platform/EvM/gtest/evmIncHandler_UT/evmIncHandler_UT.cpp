#include <iostream>
#include <tuple>
#include <vector>


#include "ara/core/promise.h"

#include "gtest/gtest.h"
#include "evmDispacther.h"
#include "evmIncHandler.h"

#include "gmock/gmock.h"

using ::testing::Eq;
using namespace Diag::EvM;

class evmIncHandlerTest: public ::testing::Test
{
protected:
    void SetUp() override {
        std::cout << "SetUp runs before each case." << std::endl;
    }

    void TearDown() override {
        std::cout << "TearDown runs after each case." << std::endl;
    }

};

// Test case for evmIncHandler::processIncMsg
TEST(EvmIncHandlerTest, ProcessIncMsgCallsDispatchMsg) {
    // Arrange
    evmIncHandler handler; // Assuming it's a simple class with no special constructor needs
    evmDispacther& mockDispatcher = evmDispacther::getInstance();
    // Sample IncData to pass to processIncMsg
    IncData sampleData;
    sampleData.origin = 1;
    sampleData.msg_id = 42;
    sampleData.msg_data = {0x10, 0x20, 0x30}; // Example message data
    sampleData.msg_status = 0;

    std::vector<uint8_t> expectedData(sampleData.msg_data.begin(), sampleData.msg_data.end());

    // Set up expectation
    EXPECT_CALL(mockDispatcher, dispatchMsg(sampleData.origin, sampleData.msg_id, testing::Eq(expectedData), sampleData.msg_status))
        .Times(1); // Expect it to be called once

    // Act
    handler.processIncMsg(sampleData);

    // Assert: Verified by EXPECT_CALL
}

TEST_F(evmIncHandlerTest, sendIncMsg)
{
    evmIncHandler handler;

    std::vector<uint8_t> vendor_request = {1, 2, 0x12, 0x34, 5};

    // Act
    int32_t result = handler.sendIncMsg(1,1, 1, vendor_request,"diag");

    // Assert
    EXPECT_EQ(result, false);
}
// // test static functions to increase coverage of UT
// // these tests must be then end of UT to avoid effect other tests
TEST_F(evmIncHandlerTest, static_functions)
{

    evmIncHandler mTestee;

    evmIncHandler::getInstance();

    mTestee.stop();
}

TEST_F(evmIncHandlerTest, receiveIncMsg)
{

    evmIncHandler mTestee;

    evmIncHandler::getInstance();

    mTestee.receiveIncMsg();
}

TEST_F(evmIncHandlerTest, receiveIncStatus)
{

    evmIncHandler mTestee;

    evmIncHandler::getInstance();

    mTestee.receiveIncStatus();
}
