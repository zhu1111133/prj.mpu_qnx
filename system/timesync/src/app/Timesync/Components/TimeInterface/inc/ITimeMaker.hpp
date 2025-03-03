#ifndef ITIMEMAKER_HPP
#define ITIMEMAKER_HPP

#include <cstdint>

namespace com{
namespace bosch{
namespace timesync{

class ITimeMaker
{
public:
    virtual int32_t getCurrentTime(struct timespec& ts) = 0;
    virtual ~ITimeMaker()=default;
};

}
}
}

#endif // ITIMEMAKER_HPP
