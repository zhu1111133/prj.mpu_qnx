#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <google/stub.h>

#include <vector>

#include "log/logger.h"

namespace platform {
namespace inc {
namespace test {

class IncLoggerTest : public ::testing::Test {
protected:
    void SetUp() override {
    }

    void TearDown() override {

    }

    void INC_UT_TooLongFuncationName()
    {
        INC_LOGI << "INC SO UT";
    }
};


TEST_F(IncLoggerTest, INC_UT_TooLongFuncationName) {
    INC_UT_TooLongFuncationName();
}

TEST_F(IncLoggerTest, traceMsgData) {
    std::vector<uint8_t> test_data(10, 0);
    IncLogUtil::getInstance().traceMsgData(test_data);
}

static int pthread_getname_np_stub(pthread_t thread, char *name, size_t len)
{
    return 0;
}



TEST_F(IncLoggerTest, ThreadHelper) {
    
    INC_LOGI << "INC SO UT, ThreadId : " << ThreadHelper::getCurrentThreadId();

    ThreadHelper::setThreadName("inc_ut_so_log");

    INC_LOGI << "INC SO UT, ThreadName : " << ThreadHelper::getThreadName();

    Stub stub;
    stub.set(pthread_getname_np, pthread_getname_np_stub);
    INC_LOGI << "INC SO UT, ThreadName : " << ThreadHelper::getThreadName();
    stub.reset(pthread_getname_np);
}

}
}
}