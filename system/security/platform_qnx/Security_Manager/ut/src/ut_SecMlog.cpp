#include "gtest/gtest.h"
#include <gmock/gmock.h>
#include "SecMLog.h"

#include <chrono>
#include <thread>

#include "hb_mock.h"

using namespace std;

class SecMLogTest : public ::testing::Test {

 protected:
    void SetUp() override { cout << "SetUp runs before each case." << endl; }

    void TearDown() override {
        cout << "TearDown runs after each case." << endl;
    }
};

TEST_F(SecMLogTest, TestInit) {
    EXPECT_EQ(secmLogger, nullptr);
    SecMLogInit();
    EXPECT_NE(secmLogger, nullptr);
}

TEST_F(SecMLogTest, TestInitNotnullptr) {
    EXPECT_NE(secmLogger, nullptr);
    SecMLogInit();
}
