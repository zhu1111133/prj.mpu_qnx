#ifndef TIMESYNCHANDLER_HPP
#define TIMESYNCHANDLER_HPP

#include <condition_variable>
#include <memory>
#include <mutex>
#include <future>
#include <atomic>
#include "ara/log/logger.h"
#include "ITimeMaker.hpp"
#include "EincClientImpl.hpp"

namespace com{
namespace bosch{
namespace timesync{

class TimesyncHandler
{
public:
    TimesyncHandler();
    ~TimesyncHandler()=default;

    void startTimesync();
    void stop();
private:
    void syncTime2System();
    std::unique_ptr<ITimeMaker> createTimeMaker(const std::string& interfaceType);
    void receiveHandleEvent(const std::vector<uint8_t>& data);
    void checkStbmTimeConfig(const std::string& path);
    bool isPositiveInteger(const std::string& str);

private:
    ara::log::Logger& mLogger;
    EincClientImpl *eincClient;
    std::atomic<bool> syncThreadRunning;
    std::future<void> tsFuture;
    std::condition_variable condVar;
    std::mutex mtx;
    int32_t intervalTime;
    bool isNeedRequireStbmTime;
};

}
}
}

#endif
