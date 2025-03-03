#ifndef HRTIMEMAKER_HPP
#define HRTIMEMAKER_HPP

#include "ara/log/logger.h"
#include <cstdint>

namespace com{
namespace bosch{
namespace timesync{

class HrTimeMaker
{
public:
    HrTimeMaker();
    int32_t getHrCurrentTime(struct timespec& ts);

private:
    ara::log::Logger& mLogger;
};

}
}
}
#endif // HRTIMEMAKER_HPP
