#include "esmLog.h"

#include <iostream>

#include "gtest/gtest.h"

using namespace std;

class EsmLogTest : public ::testing::Test {

protected:

void SetUp() override {
    cout << "SetUp runs before each case." << endl;
}

void TearDown() override {
    cout << "TearDown runs after each case." << endl;
}
};


TEST_F(EsmLogTest, TestInit) {
    EXPECT_EQ(esmLogger, nullptr);
    EsmLogInit();
    EXPECT_NE(esmLogger, nullptr);
}

