#include <time.h>
#include <thread>
#include <string>
#include <regex>
#include <fstream>
#include "TimeAdapter.hpp"
#include "HrTimeMaker.hpp"
#include "TimesyncHandler.hpp"

namespace com{
namespace bosch{
namespace timesync{

static constexpr uint8_t DESTINATION = 0x02;
static constexpr uint8_t MSGID = 0x01;
static constexpr int32_t UTCTIME_END_INDEX = 9;
static constexpr int32_t MCU_PAYLOAD_LENGTH = 17;
static const std::string CONFIG_PATH = "/log/check_stbmtime.txt";

TimesyncHandler::TimesyncHandler()
    :mLogger(ara::log::CreateLogger("TSYN", "timesync", ara::log::LogLevel::kVerbose))
    ,eincClient(new EincClientImpl())
    ,syncThreadRunning(true)
    ,tsFuture()
    ,condVar()
    ,mtx()
    ,intervalTime(30)
    ,isNeedRequireStbmTime(false)
{
    eincClient->setOnHandleDataCb(std::bind(&TimesyncHandler::receiveHandleEvent, this, std::placeholders::_1));
}

void TimesyncHandler::stop()
{
    if(syncThreadRunning.load())
    {
        syncThreadRunning.store(false, std::memory_order_release);
        {
            std::unique_lock<std::mutex> const lck(mtx);
            condVar.notify_one();
        }
        tsFuture.get();
    }

    if (eincClient != nullptr)
    {
        eincClient->stop();
        delete eincClient;
        eincClient = nullptr;
    }
}

void TimesyncHandler::startTimesync()
{
    mLogger.LogInfo() << "startTimesync";
    checkStbmTimeConfig(CONFIG_PATH);
    tsFuture = std::async(std::launch::async, [this](){
        pthread_setname_np(pthread_self(), "timesyncThread");
        syncTime2System();
    });
}

/*
the content of check_stbmtime.txt as follows:
    NeedRequireStbmTime=true
    SendIntervalTime=1
*/
void TimesyncHandler::checkStbmTimeConfig(const std::string& path)
{
    std::ifstream ifs;
    ifs.open(path);/*qacpp-6.2.0:4117*/
    if (!ifs.is_open()) {
        mLogger.LogWarn() << path << ", No matched file.";
        return;
    }

    std::regex const pattern(R"(([^=\s]+)=([^=\s]+))");
    std::smatch result;
    std::string line;
    while (std::getline(ifs, line))
    {
        if(std::regex_search(line, result, pattern))
        {
            if(result[1].str() == "NeedRequireStbmTime")
            {
                isNeedRequireStbmTime = (result[2].str() == "true")?true:false;
            }
            if(result[1].str() == "SendIntervalTime")
            {
                if (isPositiveInteger(result[2].str()))
                {
                    intervalTime = std::stoi(result[2].str());
                }
                else
                {
                    isNeedRequireStbmTime = false;
                    mLogger.LogWarn() << "SendIntervalTime value is not positive integer, config failed.";
                    break;
                }
            }
        }
    }
    ifs.close();
}

bool TimesyncHandler::isPositiveInteger(const std::string& str)
{
    std::regex const pattern("^[1-9][0-9]*$");
    return std::regex_match(str, pattern);
}

std::unique_ptr<ITimeMaker> TimesyncHandler::createTimeMaker(const std::string& interfaceType)
{
    if(interfaceType == "Hr")
    {
        std::unique_ptr<HrTimeMaker> hrMaker = std::make_unique<HrTimeMaker>();
        return std::make_unique<TimeAdapter<HrTimeMaker>>(hrMaker.release(), &HrTimeMaker::getHrCurrentTime);
    }
    else
    {
        return nullptr;
    }
}

void TimesyncHandler::syncTime2System()
{
    // 0: only request mcu time
    // 1: request mcu time + stbm time
    std::vector<uint8_t> sendCmd(1,0x1);
    if (!isNeedRequireStbmTime)
    {
        sendCmd[0] = 0x0;
    }

    while(syncThreadRunning.load())
    {
        eincClient->sendReqToEinc(DESTINATION, MSGID, sendCmd);
        mLogger.LogWarn() << "send request to MCU at:" << time(nullptr);

        std::unique_lock<std::mutex> lck(mtx);
        if (condVar.wait_until(lck, std::chrono::steady_clock::now() + std::chrono::seconds(this->intervalTime), [this]()->bool{
            return !syncThreadRunning.load(); }))
        {
            return;
        }
    }
}

void TimesyncHandler::receiveHandleEvent(const std::vector<uint8_t>& data)
{
    //MCU payload data: 1byte(mcu sync status) + 8byte(UTC time) + 8byte(StbM time)
    int64_t utcTimeValue = 0;
    int64_t stbmTimeValue = 0;
    uint8_t const timeStatus = data[0];
    mLogger.LogWarn() << "MCU sync time state:" << timeStatus;

    //parse payload. Compatible with previous versions
    for (int32_t i = 1; i < UTCTIME_END_INDEX; i++)
    {
        utcTimeValue |= static_cast<uint64_t>(data[i]) << 8*(i-1);
    }

    if (data.size() == MCU_PAYLOAD_LENGTH)
    {
        for (int32_t i = UTCTIME_END_INDEX; i < MCU_PAYLOAD_LENGTH; i++)
        {
            stbmTimeValue |= static_cast<uint64_t>(data[i]) << 8*(i-9);
        }
    }

    mLogger.LogWarn() << "receive mcu utc time:" << utcTimeValue;
    if(isNeedRequireStbmTime)
    {
        mLogger.LogWarn() << "receive mcu stbm time:" << stbmTimeValue;
    }

    //
    struct timespec currentTime;
    std::unique_ptr<ITimeMaker> const timeAdapter = createTimeMaker("Hr");
    std::ignore = timeAdapter->getCurrentTime(currentTime);

    time_t ct = 0;
    time(&ct);

    struct tm* localTime = nullptr;/*qac for qacpp-6.2.0:4117*/
    localTime = localtime(&ct);

    char timeStr[64]={'\0'};/* qac for qacpp-6.2.0:3137*/
    strftime(&timeStr[0], sizeof(timeStr), "%Y-%m-%d %H:%M:%S", localTime);/*qac for qacpp-6.2.0:3840*/

    struct timespec monotime;
    clock_gettime(CLOCK_MONOTONIC, &monotime);

    mLogger.LogWarn() << "print local system time:" << ct
                    << ", utc = " << &timeStr[0]
                    << ", monotonic time:" <<  monotime.tv_sec << "s.";/*qac for qacpp-6.2.0:3840*/

    // busoff or timeout
    if (timeStatus == 0U || timeStatus == 1U)
    {
        mLogger.LogWarn() << "invalid state, return";
        return ;
    }

    int64_t const deltaTime = utcTimeValue - ct;
    if (deltaTime > 3 || deltaTime < -3)
    {
        const struct timespec mcuTime =
        {
            .tv_sec = utcTimeValue,
		    .tv_nsec = 0,
        };
        mLogger.LogWarn() << "need to set system time with MCU time";
        clock_settime(CLOCK_REALTIME, &mcuTime);
    }
    else
    {
        mLogger.LogWarn() << "delta time <3s, no need to set system time";
    }

}

}
}
}
