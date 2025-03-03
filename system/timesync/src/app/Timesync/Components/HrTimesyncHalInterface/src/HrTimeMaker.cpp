#include "HrTimeMaker.hpp"
#include "hbre/hbre_timesync.hpp"

namespace com{
namespace bosch{
namespace timesync{

HrTimeMaker::HrTimeMaker()
    :mLogger(ara::log::CreateLogger("TSYN", "timesync", ara::log::LogLevel::kVerbose))
{

}

int32_t HrTimeMaker::getHrCurrentTime(struct timespec& ts)
{
    timesyncClock rtc_clock;
    constexpr enum timesynClockID rtc_id = CLOCK_EXRTC_32768_ID;
    int32_t ret = timesyncOpenClock(rtc_id, &rtc_clock);
    if (ret < 0) {
        mLogger.LogError() << "timesyncOpenClock fail = " << ret;
        return -1;
    }

    ret = timesyncGetCurrentTime(&rtc_clock, &ts);
    if (ret < 0) {
        mLogger.LogError() << "timesyncGetCurrentTime fail = " << ret;
        return -1;
    }

    mLogger.LogWarn() << "timesyncGetCurrentTime  = " << ts.tv_sec << "s" << ts.tv_nsec << "ns";
    timesyncCloseClock(&rtc_clock);
    return 0;
}

}
}
}
