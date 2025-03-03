#ifndef TIMEADAPTER_HPP
#define TIMEADAPTER_HPP

#include "ITimeMaker.hpp"
#include <functional>

namespace com{
namespace bosch{
namespace timesync{

template<typename T>
class TimeAdapter : public ITimeMaker
{
private:
    std::function<int32_t(struct timespec&)> mFetchCurrentTime;
public:
    TimeAdapter(T *obj, int32_t (T::*func)(struct timespec&))
    {
        mFetchCurrentTime = [obj,func](struct timespec& ts){return (obj->*func)(ts);};
    }

    int32_t getCurrentTime(struct timespec& ts) override
    {
        return mFetchCurrentTime(ts);
    }
};

}
}
}

#endif // TIMEADAPTER_HPP
