#include "gtest/gtest.h"
#define protected public
#define private public

#include "TimesyncHandler.hpp"
#include "sys/mman.h"
#include <fstream>
#include <future>
#include <chrono>
#include <time.h>

using namespace com::bosch::timesync;

class TimesyncHandlerUT : public ::testing::Test
{
protected:
    void SetUp()
    {
    }
    void TearDown()
    {
    }

};

TEST_F(TimesyncHandlerUT, startTimesync_test)
{
    std::shared_ptr<TimesyncHandler> tsHandler = std::make_shared<TimesyncHandler>();
    auto future = std::async(std::launch::async, [&]() {
        tsHandler->syncThreadRunning = true;
        tsHandler->intervalTime = 2;
        tsHandler->startTimesync();
    });
    if (future.wait_for(std::chrono::seconds(3)) == std::future_status::timeout) {
        tsHandler->syncThreadRunning = false;
    } else {
        tsHandler->syncThreadRunning = false;
    }
    sleep(2);
    tsHandler->syncThreadRunning.store(true);
    tsHandler->stop();
    tsHandler->syncThreadRunning.store(false);
    tsHandler->stop();
}

TEST_F(TimesyncHandlerUT, isPositiveInteger_test)
{
    std::string str{"20250115"};
    std::shared_ptr<TimesyncHandler> tsHandler = std::make_shared<TimesyncHandler>();
    tsHandler->isPositiveInteger(str);
}

TEST_F(TimesyncHandlerUT, createTimeMaker_test)
{
    std::string str{"hr"};
    std::shared_ptr<TimesyncHandler> tsHandler = std::make_shared<TimesyncHandler>();
    tsHandler->createTimeMaker(str);
    str.clear();
    str = "123";
    tsHandler->createTimeMaker(str);
}
TEST_F(TimesyncHandlerUT, receiveHandleEvent_test)
{
    std::vector<uint8_t> data;
    std::shared_ptr<TimesyncHandler> tsHandler = std::make_shared<TimesyncHandler>();
    data.push_back(0);
    time_t nowtime;
    time(&nowtime);
    for(int i = 0 ;i<8;i++)
    {
        data.push_back(i+1);
    }
    tsHandler->isNeedRequireStbmTime = false;
    data.clear();
    data.push_back(0);
    uint8_t tmp = 0;
    for(int i = 0;i<8;i++)
    {
        tmp = (uint8_t)(nowtime>>(8*i)&0xff);
        data.push_back(tmp);
    }
    tsHandler->receiveHandleEvent(data);
    for(int i = 0 ;i<8;i++)
    {
        data.push_back(i+2);
    }
    data[0]=2;
    tsHandler->isNeedRequireStbmTime = true;
    tsHandler->receiveHandleEvent(data);
    data.clear();
    for(int i = 0 ;i<17;i++)
    {
        data.push_back(i+2);
    }
    tsHandler->receiveHandleEvent(data);
    sleep(2);
}

TEST_F(TimesyncHandlerUT, checkStbmTimeConfig_test)
{
    std::shared_ptr<TimesyncHandler> tsHandler = std::make_shared<TimesyncHandler>();
    system("echo NeedRequireStbmTime=true > /tmp/stbm_config.txt");
    system("echo SendIntervalTime=30 >> /tmp/stbm_config.txt");
    tsHandler->checkStbmTimeConfig("/tmp/stbm_config.txt");

    system("rm -f /tmp/stbm_config.txt");
    system("echo NeedRequireStbmTime=false > /tmp/stbm_config.txt");
    system("echo SendIntervalTime=0 >> /tmp/stbm_config.txt");
    tsHandler->checkStbmTimeConfig("/tmp/stbm_config.txt");

    system("rm -f /tmp/stbm_config.txt");
    system("echo test > /tmp/stbm_config.txt");
    tsHandler->checkStbmTimeConfig("/tmp/stbm_config.txt");
    system("rm -f /tmp/stbm_config.txt");
}
TEST_F(TimesyncHandlerUT, syncTime2System_test)
{
    std::shared_ptr<TimesyncHandler> tsHandler = std::make_shared<TimesyncHandler>();
    tsHandler->syncThreadRunning = true;
    tsHandler->intervalTime = 2;
    auto future = std::async(std::launch::async, [&]() {
        tsHandler->syncThreadRunning = false;
        tsHandler->isNeedRequireStbmTime = true;
        tsHandler->syncTime2System();
        tsHandler->syncThreadRunning = true;
        tsHandler->isNeedRequireStbmTime = false;
        tsHandler->syncTime2System();
    });
    if (future.wait_for(std::chrono::seconds(3)) == std::future_status::timeout) {
        tsHandler->syncThreadRunning = false;
    } else {
        tsHandler->syncThreadRunning = false;
    }
    sleep(2);
}